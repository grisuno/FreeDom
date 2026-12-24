# Subsystem: include (page 7 of 11)
Previous: [KB_include_p6.md](KB_include_p6.md)

## include/js_range.h
- Doc: js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md).
- Layer: utility
- Language: h
- Symbols:
  - `jrg_install` (function, line 13) `int jrg_install(js_context *ctx);`
  - `FREEDOM_JS_RANGE_H` (macro, line 3) `#define FREEDOM_JS_RANGE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_range.c`

## include/js_reflect.h
- Doc: jrf_install: js_reflect -- the DOM surface every browser has and pages call unguarded...
- Layer: utility
- Language: h
- Symbols:
  - `jrf_install` (function, line 13) `int jrf_install(js_context *ctx);`
  - `jrf_install_navigator` (function, line 17) `int jrf_install_navigator(js_context *ctx);`
  - `FREEDOM_JS_REFLECT_H` (macro, line 2) `#define FREEDOM_JS_REFLECT_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_reflect.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`

## include/js_sandbox.h
- Doc: js_limits: Per-evaluation resource limits.
- Layer: utility
- Language: h
- Symbols:
  - `js_limits` (struct, line 39)
  - `js_result` (struct, line 49)
  - `js_status` (enum, line 24)
  - `max_source_bytes` (type_alias, line 39) `typedef struct js_limits { size_t max_source_bytes;`
  - `js_context` (type_alias, line 47) `typedef struct js_context js_context;`
  - `status` (type_alias, line 48) `typedef struct js_result { js_status status;`
  - `js_stack_limit_for` (function, line 75) `size_t js_stack_limit_for(size_t soft_stack);`
  - `js_prime_stack_limit` (function, line 79) `void js_prime_stack_limit(void);`
  - `js_context_free` (function, line 96) `void js_context_free(js_context *ctx);`
  - `loaded` (function, line 134) `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
  - `js_set_module_host` (function, line 139) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);`
  - `js_loc_from_stack` (function, line 161) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);`
  - `js_task_begin` (function, line 167) `void js_task_begin(js_context *ctx);`
  - `js_set_time_budget` (function, line 174) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);`
  - `out` (function, line 179) `* into out (NUL-terminated, truncated at cap);`
  - `js_profile_enable` (function, line 182) `void js_profile_enable(js_context *ctx);`
  - `js_profile_report` (function, line 183) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `silently` (function, line 187) `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
  - `js_throws_report` (function, line 192) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `global` (function, line 197) `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
  - `js_result_free` (function, line 203) `void js_result_free(js_result *res);`
  - `js_pump_jobs` (function, line 211) `int js_pump_jobs(js_context *ctx, int max_jobs);`
  - `handle` (function, line 214) `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
  - `js_set_current_script` (function, line 223) `void js_set_current_script(js_context *ctx, const char *src, const char *type);`
  - `js_world_prepare` (function, line 244) `int js_world_prepare(js_context *ctx);`
  - `js_world_open` (function, line 245) `int js_world_open(js_context *ctx, uint32_t key);`
  - `js_world_share` (function, line 248) `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);`
  - `FREEDOM_JS_SANDBOX_H` (macro, line 2) `#define FREEDOM_JS_SANDBOX_H`
  - `JS_LOC_FILE_MAX` (macro, line 64) `#define JS_LOC_FILE_MAX`
  - `JS_DEFAULT_MAX_SOURCE` (macro, line 66) `#define JS_DEFAULT_MAX_SOURCE`
  - `JS_DEFAULT_MEM_LIMIT` (macro, line 67) `#define JS_DEFAULT_MEM_LIMIT`
  - `JS_MIN_STACK_LIMIT` (macro, line 68) `#define JS_MIN_STACK_LIMIT`
  - `JS_MAX_STACK_LIMIT` (macro, line 69) `#define JS_MAX_STACK_LIMIT`
  - `JS_DEFAULT_STACK_LIMIT` (macro, line 70) `#define JS_DEFAULT_STACK_LIMIT`
  - `JS_DEFAULT_TIME_BUDGET` (macro, line 71) `#define JS_DEFAULT_TIME_BUDGET`
  - `JS_MODULE_MAX` (macro, line 125) `#define JS_MODULE_MAX`
  - `JS_MODULE_BYTES_MAX` (macro, line 126) `#define JS_MODULE_BYTES_MAX`
  - `JS_PROFILE_PERIOD_MS` (macro, line 181) `#define JS_PROFILE_PERIOD_MS`
  - `JS_THROW_SLOTS` (macro, line 190) `#define JS_THROW_SLOTS`
  - `JS_REALM_MAX` (macro, line 231) `#define JS_REALM_MAX`
  - `JS_WORLD_MAX` (macro, line 243) `#define JS_WORLD_MAX`
  - `JS_REJECT_MAX` (macro, line 253) `#define JS_REJECT_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_addons.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_text.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_web.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_console.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_sandbox.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`

## include/js_text.h
- Doc: js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md).
- Layer: utility
- Language: h
- Symbols:
  - `jtx_install` (function, line 8) `int jtx_install(js_context *ctx);`
  - `FREEDOM_JS_TEXT_H` (macro, line 3) `#define FREEDOM_JS_TEXT_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_text.c`

## include/js_trusted.h
- Doc: jt_take_opens: Drains the recorded window.open targets as "token\turl\n" lines (token 0 =...
- Layer: utility
- Language: h
- Symbols:
  - `jt_ws_op` (struct, line 80)
  - `jt_ws_kind` (enum, line 56)
  - `jt_ws_event_kind` (enum, line 87)
  - `kind` (type_alias, line 79) `typedef struct jt_ws_op { int kind;`
  - `null` (function, line 24) `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
  - `scripts` (function, line 42) `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
  - `jt_take_opens` (function, line 47) `char *jt_take_opens(js_context *ctx);`
  - `parent` (function, line 111) `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
  - `jt_take_ws` (function, line 117) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);`
  - `jt_ws_ops_free` (function, line 118) `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
  - `jt_ws_event` (function, line 123) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);`
  - `jt_take_storage` (function, line 135) `int jt_take_storage(js_context *ctx, char **out, size_t *len);`
  - `realm` (function, line 138) `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`
  - `FREEDOM_JS_TRUSTED_H` (macro, line 2) `#define FREEDOM_JS_TRUSTED_H`
  - `JT_WS_MAX` (macro, line 51) `#define JT_WS_MAX`
  - `JT_WS_MAX_OPS` (macro, line 52) `#define JT_WS_MAX_OPS`
  - `JT_WS_MAX_UPLOAD` (macro, line 53) `#define JT_WS_MAX_UPLOAD`
  - `JT_WS_MAX_BYTES` (macro, line 54) `#define JT_WS_MAX_BYTES`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `tests/test_js_dom.c`

## include/js_url.h
- Doc: js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md).
- Layer: utility
- Language: h
- Symbols:
  - `ju_install` (function, line 8) `int ju_install(js_context *ctx);`
  - `FREEDOM_JS_URL_H` (macro, line 3) `#define FREEDOM_JS_URL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_url.c`

## include/js_wasm.h
- Layer: utility
- Language: h
- Symbols:
  - `page` (function, line 12) `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...`
  - `FREEDOM_JS_WASM_H` (macro, line 2) `#define FREEDOM_JS_WASM_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_wasm.c`, `src/tab_internal.h`

## include/js_web.h
- Doc: jwb_install: #ifndef FREEDOM_JS_WEB_H #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C...
- Layer: utility
- Language: h
- Symbols:
  - `jwb_install` (function, line 22) `int jwb_install(js_context *ctx);`
  - `jwb_install_page` (function, line 24) `int jwb_install_page(js_context *ctx);`
  - `jwb_install_workers` (function, line 26) `int jwb_install_workers(js_context *ctx);`
  - `jwb_no_network` (function, line 28) `int jwb_no_network(js_context *ctx);`
  - `FREEDOM_JS_WEB_H` (macro, line 10) `#define FREEDOM_JS_WEB_H`
  - `JWB_MAX_INFLATE` (macro, line 19) `#define JWB_MAX_INFLATE`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_trusted.c`, `src/js_web.c`, `src/tab_internal.h`

## include/js_web_data.h
- Doc: The host scripts of src/shims, embedded by tools/gen_shims.c in the order the Makefile lists them.
- Layer: data_access
- Language: h
- Symbols:
  - `jwb_source` (struct, line 7)
  - `JWB_SOURCES` (variable, line 13) `extern const jwb_source JWB_SOURCES[];`
  - `JWB_NSOURCES` (variable, line 14) `extern const size_t JWB_NSOURCES;`
  - `FREEDOM_JS_WEB_DATA_H` (macro, line 3) `#define FREEDOM_JS_WEB_DATA_H`
- Imported by: `src/js_web.c`

## include/js_webauthn.h
- Doc: js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md).
- Layer: utility
- Language: h
- Symbols:
  - `jwa_install` (function, line 13) `int jwa_install(js_context *ctx);`
  - `FREEDOM_JS_WEBAUTHN_H` (macro, line 3) `#define FREEDOM_JS_WEBAUTHN_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`

## include/js_webgl.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_H` (macro, line 2) `#define FREEDOM_JS_WEBGL_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_webgl.c`, `src/tab_child_js.c`

## include/json_lite.h
- Doc: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- Layer: utility
- Language: h
- Symbols:
  - `jsl_doc` (type_alias, line 30) `typedef struct jsl_doc jsl_doc;`
  - `jsl_parse` (function, line 35) `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);`
  - `jsl_root` (function, line 38) `int jsl_root(const jsl_doc *d);`
  - `jsl_str` (function, line 44) `const char *jsl_str(const jsl_doc *d, int node, size_t *len);`
  - `jsl_num` (function, line 47) `double jsl_num(const jsl_doc *d, int node);`
  - `jsl_len` (function, line 50) `size_t jsl_len(const jsl_doc *d, int node);`
  - `jsl_at` (function, line 53) `int jsl_at(const jsl_doc *d, int node, size_t i);`
  - `jsl_first` (function, line 57) `int jsl_first(const jsl_doc *d, int node);`
  - `jsl_next` (function, line 58) `int jsl_next(const jsl_doc *d, int child);`
  - `jsl_key_at` (function, line 61) `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);`
  - `jsl_key_of` (function, line 65) `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);`
  - `jsl_get` (function, line 68) `int jsl_get(const jsl_doc *d, int node, const char *key);`
  - `jsl_get_str` (function, line 71) `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);`
  - `expression` (function, line 74) `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...`
  - `jsl_quote` (function, line 80) `char *jsl_quote(const char *s, size_t n, size_t *len);`
  - `jsl_free` (function, line 83) `void jsl_free(jsl_doc *d);`
  - `FREEDOM_JSON_LITE_H` (macro, line 2) `#define FREEDOM_JSON_LITE_H`
  - `JSL_MAX_TEXT` (macro, line 18) `#define JSL_MAX_TEXT`
  - `JSL_MAX_NODES` (macro, line 19) `#define JSL_MAX_NODES`
  - `JSL_MAX_NODES_LARGE` (macro, line 20) `#define JSL_MAX_NODES_LARGE`
  - `JSL_MAX_DEPTH` (macro, line 21) `#define JSL_MAX_DEPTH`
  - `JSL_COMMENTS` (macro, line 28) `#define JSL_COMMENTS`
  - `JSL_LARGE` (macro, line 29) `#define JSL_LARGE`
- Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`

## include/lazy_load.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_LAZY_LOAD_H` (macro, line 2) `#define FREEDOM_LAZY_LOAD_H`
- Imported by: `gui/bui_window.h`, `tests/test_ui.c`

## include/line_break.h
- Doc: soft wrap opportunities inside a word (UAX 14, as Firefox takes them).
- Layer: utility
- Language: h
- Symbols:
  - `lbk_iter` (struct, line 15)
  - `lbk_init` (function, line 25) `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);`
  - `lbk_next` (function, line 29) `size_t lbk_next(lbk_iter *it);`
  - `lbk_between` (function, line 33) `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);`
  - `lbk_last` (function, line 36) `size_t lbk_last(const char *s, size_t n, int keep_all);`
  - `lbk_soft_hyphen` (function, line 39) `int lbk_soft_hyphen(const char *s, size_t cut);`
  - `LINE_BREAK_H` (macro, line 6) `#define LINE_BREAK_H`
- Imported by: `fuzz/fuzz_line_break.c`, `gui/bui_window.h`, `src/line_break.c`, `tests/test_line_break.c`

## include/link_nav.h
- Doc: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for *...
- Layer: utility
- Language: h
- Symbols:
  - `ln_result` (struct, line 62)
  - `ln_action` (enum, line 40)
  - `ln_target_kind` (enum, line 46)
  - `ln_block_reason` (enum, line 54)
  - `ln_status` (enum, line 70)
  - `action` (type_alias, line 61) `typedef struct ln_result { ln_action action;`
  - `dropped` (function, line 36) `* A longer fragment is dropped (stored as "");`
  - `ln_block_reason_text` (function, line 85) `const char *ln_block_reason_text(ln_block_reason reason);`
  - `FREEDOM_LINK_NAV_H` (macro, line 2) `#define FREEDOM_LINK_NAV_H`
  - `LN_MAX_TARGET` (macro, line 33) `#define LN_MAX_TARGET`
  - `LN_MAX_FRAGMENT` (macro, line 38) `#define LN_MAX_FRAGMENT`
- Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`

## include/link_preview.h
- Layer: utility
- Language: h
- Symbols:
  - `lp_preview` (struct, line 29)
  - `lp_kind` (enum, line 23)
  - `lp_status` (enum, line 36)
  - `kind` (type_alias, line 28) `typedef struct lp_preview { lp_kind kind;`
  - `FREEDOM_LINK_PREVIEW_H` (macro, line 2) `#define FREEDOM_LINK_PREVIEW_H`
  - `LP_TEXT_MAX` (macro, line 21) `#define LP_TEXT_MAX`
- Imported by: `fuzz/fuzz_link_preview.c`, `gui/browser_ui_internal.h`, `src/link_preview.c`, `tests/test_link_preview.c`

## include/link_sheets.h
- Doc: lks_item: #include <stddef.h> #include <stdint.h> #define LKS_MAX 2048u           /* links...
- Layer: utility
- Language: h
- Symbols:
  - `lks_item` (struct, line 25)
  - `lks_entry` (struct, line 33)
  - `node` (type_alias, line 25) `typedef struct lks_item { uint32_t node;`
  - `id` (type_alias, line 32) `typedef struct lks_entry { uint32_t id;`
  - `lks_set` (type_alias, line 46) `typedef struct lks_set lks_set;`
  - `lks_new` (function, line 49) `lks_set *lks_new(void);`
  - `lks_free` (function, line 50) `void lks_free(lks_set *s);`
  - `lks_sync` (function, line 55) `int lks_sync(lks_set *s, const lks_item *items, size_t n);`
  - `lks_count` (function, line 58) `size_t lks_count(const lks_set *s);`
  - `lks_at` (function, line 59) `const lks_entry *lks_at(const lks_set *s, size_t i);`
  - `lks_take_new` (function, line 62) `const lks_entry *lks_take_new(lks_set *s);`
  - `lks_deliver` (function, line 66) `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);`
  - `lks_keep_source` (function, line 69) `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);`
  - `lks_replace` (function, line 72) `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);`
  - `lks_applies` (function, line 75) `int lks_applies(const lks_entry *e);`
  - `FREEDOM_LINK_SHEETS_H` (macro, line 2) `#define FREEDOM_LINK_SHEETS_H`
  - `LKS_MAX` (macro, line 16) `#define LKS_MAX`
- Imported by: `src/link_sheets.c`, `src/tab_child_css.c`, `src/tab_internal.h`, `tests/test_link_sheets.c`

## include/load_status.h
- Doc: lds_state: load_status (lds_) -- how far a navigation is and what the window says about it: a...
- Layer: utility
- Language: h
- Symbols:
  - `lds_state` (struct, line 23)
  - `lds_phase` (enum, line 20)
  - `nav` (type_alias, line 23) `typedef struct lds_state { uint64_t nav;`
  - `lds_step` (function, line 34) `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);`
  - `lds_alpha` (function, line 37) `double lds_alpha(const lds_state *st, uint64_t t_ms);`
  - `lds_text` (function, line 40) `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);`
  - `FREEDOM_LOAD_STATUS_H` (macro, line 2) `#define FREEDOM_LOAD_STATUS_H`
  - `LDS_FADE_MS` (macro, line 17) `#define LDS_FADE_MS`
  - `LDS_TEXT_MAX` (macro, line 18) `#define LDS_TEXT_MAX`
- Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_window.h`, `src/load_status.c`, `tests/test_load_status.c`

## include/local_store.h
- Doc: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and...
- Layer: data_access
- Language: h
- Symbols:
  - `ls_aead` (enum, line 34)
  - `ls_status` (enum, line 39)
  - `ls_free` (function, line 80) `void ls_free(uint8_t *buf, size_t len);`
  - `FREEDOM_LOCAL_STORE_H` (macro, line 2) `#define FREEDOM_LOCAL_STORE_H`
  - `LS_KEY_LEN` (macro, line 26) `#define LS_KEY_LEN`
  - `LS_SALT_LEN` (macro, line 27) `#define LS_SALT_LEN`
  - `LS_NONCE_LEN` (macro, line 28) `#define LS_NONCE_LEN`
  - `LS_TAG_LEN` (macro, line 29) `#define LS_TAG_LEN`
  - `LS_HEADER_LEN` (macro, line 30) `#define LS_HEADER_LEN`
  - `LS_OVERHEAD` (macro, line 31) `#define LS_OVERHEAD`
  - `LS_MAX_PLAINTEXT` (macro, line 32) `#define LS_MAX_PLAINTEXT`
- Imported by: `include/disk_store.h`, `include/ext_persist.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`

## include/mask_cache.h
- Doc: mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md).
- Layer: infrastructure
- Language: h
- Symbols:
  - `mkc_key` (struct, line 17)
  - `h` (type_alias, line 17) `typedef struct mkc_key { int w, h;`
  - `mkc_cache` (type_alias, line 24) `typedef struct mkc_cache mkc_cache;`
  - `mkc_new` (function, line 29) `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);`
  - `mkc_free` (function, line 32) `void mkc_free(mkc_cache *c);`
  - `mkc_clear` (function, line 35) `void mkc_clear(mkc_cache *c);`
  - `mkc_get` (function, line 39) `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);`
  - `mkc_put` (function, line 45) `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);`
  - `mkc_bytes` (function, line 48) `size_t mkc_bytes(const mkc_cache *c);`
  - `mkc_count` (function, line 49) `size_t mkc_count(const mkc_cache *c);`
  - `FREEDOM_MASK_CACHE_H` (macro, line 2) `#define FREEDOM_MASK_CACHE_H`
- Imported by: `fuzz/fuzz_mask_cache.c`, `gui/bui_window.h`, `src/mask_cache.c`, `tests/test_mask_cache.c`

## include/media_convert.h
- Doc: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may...
- Layer: utility
- Language: h
- Symbols:
  - `mcv_video_bytes` (function, line 22) `size_t mcv_video_bytes(int w, int h);`
  - `mcv_video` (function, line 26) `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);`
  - `mcv_pcm_bytes` (function, line 29) `size_t mcv_pcm_bytes(int samples, int channels);`
  - `mcv_audio` (function, line 33) `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);`
  - `FREEDOM_MEDIA_CONVERT_H` (macro, line 2) `#define FREEDOM_MEDIA_CONVERT_H`
  - `MCV_MAX_DIM` (macro, line 16) `#define MCV_MAX_DIM`
  - `MCV_MAX_CHANNELS` (macro, line 17) `#define MCV_MAX_CHANNELS`
  - `MCV_MAX_SAMPLES` (macro, line 18) `#define MCV_MAX_SAMPLES`
- Imported by: `fuzz/fuzz_media_convert.c`, `src/media_convert.c`, `src/media_decoder.c`, `tests/test_media_convert.c`

## include/media_decoder.h
- Doc: md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream...
- Layer: utility
- Language: h
- Symbols:
  - `md_pacer` (struct, line 70)
  - `md_cmd` (enum, line 29)
  - `md_resp` (enum, line 41)
  - `epoch_ms` (type_alias, line 69) `typedef struct md_pacer { uint64_t epoch_ms;`
  - `md_pace_due_ms` (function, line 82) `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...`
  - `media_decoder_run` (function, line 102) `void media_decoder_run(int out_fd, int cmd_fd);`
  - `media_decoder_spawn` (function, line 107) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);`
  - `FREEDOM_MEDIA_DECODER_H` (macro, line 2) `#define FREEDOM_MEDIA_DECODER_H`
  - `MD_MAX_SEGMENT_BYTES` (macro, line 49) `#define MD_MAX_SEGMENT_BYTES`
  - `MD_PACE_MAX_LAG_MS` (macro, line 61) `#define MD_PACE_MAX_LAG_MS`
  - `MD_PACE_MAX_STEP_MS` (macro, line 65) `#define MD_PACE_MAX_STEP_MS`
  - `MD_MAX_CATCHUP_READS` (macro, line 68) `#define MD_MAX_CATCHUP_READS`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/media_decoder.c`, `src/media_frames_run.c`, `src/mse_player.c`, `tests/test_media_decoder.c`, `tests/test_media_frames.c`

## include/media_frames.h
- Doc: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages...
- Layer: utility
- Language: h
- Symbols:
  - `mf_frame` (struct, line 26)
  - `mf_set` (struct, line 32)
  - `pts_us` (type_alias, line 26) `typedef struct mf_frame { int64_t pts_us;`
  - `f` (type_alias, line 31) `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];`
  - `mf_init` (function, line 38) `void mf_init(mf_set *s);`
  - `mf_free` (function, line 40) `void mf_free(mf_set *s);`
  - `mf_admit` (function, line 45) `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);`
  - `mf_push` (function, line 49) `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);`
  - `mf_at` (function, line 53) `int mf_at(const mf_set *s, int64_t t_us);`
  - `mf_write` (function, line 57) `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
  - `mf_read` (function, line 60) `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);`
  - `mf_decode_media` (function, line 64) `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);`
  - `FREEDOM_MEDIA_FRAMES_H` (macro, line 2) `#define FREEDOM_MEDIA_FRAMES_H`
  - `MF_MAX_INPUT` (macro, line 17) `#define MF_MAX_INPUT`
  - `MF_MAX_FRAMES` (macro, line 18) `#define MF_MAX_FRAMES`
  - `MF_STEP_US` (macro, line 19) `#define MF_STEP_US`
  - `MF_MAX_SIDE` (macro, line 20) `#define MF_MAX_SIDE`
  - `MF_MAX_TOTAL_BYTES` (macro, line 21) `#define MF_MAX_TOTAL_BYTES`
  - `MF_DEADLINE_MS` (macro, line 22) `#define MF_DEADLINE_MS`
  - `MF_MAX_PTS_US` (macro, line 23) `#define MF_MAX_PTS_US`
- Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## include/media_probe.h
- Layer: utility
- Language: h
- Symbols:
  - `mpr_info` (struct, line 23)
  - `mpr_container` (enum, line 21)
  - `mpr_status` (enum, line 30)
  - `container` (type_alias, line 22) `typedef struct mpr_info { mpr_container container;`
  - `FREEDOM_MEDIA_PROBE_H` (macro, line 2) `#define FREEDOM_MEDIA_PROBE_H`
  - `MPR_MAX_DEPTH` (macro, line 16) `#define MPR_MAX_DEPTH`
  - `MPR_MAX_BOXES` (macro, line 17) `#define MPR_MAX_BOXES`
  - `MPR_MAX_DIM` (macro, line 18) `#define MPR_MAX_DIM`
  - `MPR_MAX_DURATION_S` (macro, line 19) `#define MPR_MAX_DURATION_S`
- Imported by: `fuzz/fuzz_media_probe.c`, `src/js_media.c`, `src/media_probe.c`, `tests/test_media_probe.c`

## include/motion.h
- Doc: mo_reset: #endif #include "css_motion.h" typedef struct mo_state mo_state; /* Events to fire...
- Layer: utility
- Language: h
- Symbols:
  - `mo_state` (type_alias, line 14) `typedef struct mo_state mo_state;`
  - `mo_new` (function, line 22) `mo_state *mo_new(void);`
  - `mo_free` (function, line 23) `void mo_free(mo_state *s);`
  - `mo_reset` (function, line 25) `void mo_reset(mo_state *s);`
  - `mo_update` (function, line 29) `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);`
  - `mo_frame` (function, line 31) `int mo_frame(mo_state *s, double now);`
  - `mo_get` (function, line 33) `const cmo_vals *mo_get(const mo_state *s, int32_t node);`
  - `FREEDOM_MOTION_H` (macro, line 7) `#define FREEDOM_MOTION_H`
- Depends on: `include/css_motion.h`
- Imported by: `fuzz/fuzz_motion.c`, `include/render_doc.h`, `src/motion.c`, `src/tab_internal.h`, `tests/test_motion.c`

## include/mse_player.h
- Doc: msp_new: page.
- Layer: utility
- Language: h
- Symbols:
  - `msp_hub` (type_alias, line 20) `typedef struct msp_hub msp_hub;`
  - `msp_new` (function, line 24) `msp_hub *msp_new(int audio);`
  - `msp_ref` (function, line 25) `msp_hub *msp_ref(msp_hub *h);`
  - `msp_stop` (function, line 29) `void msp_stop(msp_hub *h);`
  - `msp_unref` (function, line 31) `void msp_unref(msp_hub *h);`
  - `msp_request` (function, line 34) `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);`
  - `msp_advance` (function, line 37) `int msp_advance(msp_hub *h);`
  - `msp_next_ms` (function, line 39) `int msp_next_ms(msp_hub *h);`
  - `msp_lock_frame` (function, line 43) `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);`
  - `msp_unlock_frame` (function, line 44) `void msp_unlock_frame(msp_hub *h);`
  - `msp_video_size` (function, line 46) `int msp_video_size(msp_hub *h, int node, int *w, int *h_px);`
  - `msp_size_serial` (function, line 48) `unsigned msp_size_serial(msp_hub *h);`
  - `FREEDOM_MSE_PLAYER_H` (macro, line 2) `#define FREEDOM_MSE_PLAYER_H`
- Depends on: `include/mse_wire.h`
- Imported by: `gui/bui_window.h`, `src/mse_player.c`

## include/mse_store.h
- Doc: mst_remove: Copies a media segment in.
- Layer: data_access
- Language: h
- Symbols:
  - `mst_init` (struct, line 25)
  - `mst_seg` (struct, line 27)
  - `mst_store` (struct, line 35)
  - `mst_range` (struct, line 47)
  - `mst_status` (enum, line 43)
  - `end_us` (type_alias, line 26) `typedef struct mst_seg { int64_t start_us, end_us;`
  - `init` (type_alias, line 34) `typedef struct mst_store { mst_init init[MST_MAX_INITS];`
  - `end_us` (type_alias, line 46) `typedef struct mst_range { int64_t start_us, end_us;`
  - `mst_open` (function, line 49) `void mst_open(mst_store *s, size_t max_bytes);`
  - `mst_close` (function, line 50) `void mst_close(mst_store *s);`
  - `mst_remove` (function, line 59) `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);`
  - `mst_find` (function, line 63) `long mst_find(const mst_store *s, int64_t t_us);`
  - `mst_ranges` (function, line 65) `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);`
  - `FREEDOM_MSE_STORE_H` (macro, line 2) `#define FREEDOM_MSE_STORE_H`
  - `MST_MAX_SEGS` (macro, line 17) `#define MST_MAX_SEGS`
  - `MST_MAX_INITS` (macro, line 18) `#define MST_MAX_INITS`
  - `MST_MAX_INIT_BYTES` (macro, line 19) `#define MST_MAX_INIT_BYTES`
  - `MST_MAX_BYTES_VIDEO` (macro, line 20) `#define MST_MAX_BYTES_VIDEO`
  - `MST_MAX_BYTES_AUDIO` (macro, line 21) `#define MST_MAX_BYTES_AUDIO`
  - `MST_GAP_US` (macro, line 23) `#define MST_GAP_US`
- Imported by: `fuzz/fuzz_fmp4.c`, `include/mse_wire.h`, `src/mse_store.c`, `tests/test_mse.c`


Next: [KB_include_p8.md](KB_include_p8.md)
