# Subsystem: include (page 4 of 7)
Previous: [KB_include_p3.md](KB_include_p3.md)

## include/freedom_config.h
- Layer: infrastructure
- Language: h
- Symbols:
  - `FREEDOM_CONFIG_H` (macro, line 14) `#define FREEDOM_CONFIG_H`
  - `FC_PNG_PAGE_W` (macro, line 20) `#define FC_PNG_PAGE_W`
  - `FC_MONO_DEFAULT_PX` (macro, line 26) `#define FC_MONO_DEFAULT_PX`
  - `FC_SMOOTH_SCROLL_MS` (macro, line 31) `#define FC_SMOOTH_SCROLL_MS`
  - `FC_SMOOTH_SCROLL_FRAME_MS` (macro, line 32) `#define FC_SMOOTH_SCROLL_FRAME_MS`
  - `FC_SMOOTH_SCROLL_ANCHOR_MS` (macro, line 35) `#define FC_SMOOTH_SCROLL_ANCHOR_MS`
  - `FC_ANCHOR_HOLD_MS` (macro, line 38) `#define FC_ANCHOR_HOLD_MS`
  - `FC_JS_FRAGMENT_DEPTH` (macro, line 41) `#define FC_JS_FRAGMENT_DEPTH`
  - `FC_HEADLESS_VIEW_H` (macro, line 45) `#define FC_HEADLESS_VIEW_H`
  - `FC_TRUSTED_JS_BUDGET_MS` (macro, line 51) `#define FC_TRUSTED_JS_BUDGET_MS`
  - `FC_TRUSTED_TASK_BUDGET_MS` (macro, line 57) `#define FC_TRUSTED_TASK_BUDGET_MS`
  - `FC_PNG_MARGIN` (macro, line 61) `#define FC_PNG_MARGIN`
  - `FC_PNG_MAX_H` (macro, line 66) `#define FC_PNG_MAX_H`
  - `FC_FLEX_MEASURE_W` (macro, line 72) `#define FC_FLEX_MEASURE_W`
  - `FC_FLEX_MIN_MEASURE_W` (macro, line 78) `#define FC_FLEX_MIN_MEASURE_W`
  - `FC_FONT_CHAIN_MAX` (macro, line 83) `#define FC_FONT_CHAIN_MAX`
  - `FC_MAX_BOXES` (macro, line 88) `#define FC_MAX_BOXES`
  - `FC_FONT_FALLBACK_PX` (macro, line 93) `#define FC_FONT_FALLBACK_PX`
  - `FC_UI_FONT_SIZE` (macro, line 97) `#define FC_UI_FONT_SIZE`
  - `FC_MAX_AUTHOR_CSS_BYTES` (macro, line 105) `#define FC_MAX_AUTHOR_CSS_BYTES`
  - `FC_SHC_MAX_TEXT_BYTES` (macro, line 111) `#define FC_SHC_MAX_TEXT_BYTES`
  - `FC_SHC_MAX_QUERIES` (macro, line 117) `#define FC_SHC_MAX_QUERIES`
  - `FC_MASK_CACHE_BYTES` (macro, line 122) `#define FC_MASK_CACHE_BYTES`
  - `FC_MASK_CACHE_ENTRIES` (macro, line 123) `#define FC_MASK_CACHE_ENTRIES`
  - `FC_LAZY_IMAGE_MARGIN_PX` (macro, line 126) `#define FC_LAZY_IMAGE_MARGIN_PX`
  - `FC_TAB_OP_NET_BUDGET_MS` (macro, line 132) `#define FC_TAB_OP_NET_BUDGET_MS`
  - `FC_NET_LOAD_SETTLE_MS` (macro, line 139) `#define FC_NET_LOAD_SETTLE_MS`
  - `FC_NET_POLL_MS` (macro, line 140) `#define FC_NET_POLL_MS`
  - `FC_NET_TICK_SETTLE_MS` (macro, line 143) `#define FC_NET_TICK_SETTLE_MS`
  - `FC_TABLE_TRACK_MAX_PX` (macro, line 147) `#define FC_TABLE_TRACK_MAX_PX`
  - `FC_WASM_MAX_MODULE_BYTES` (macro, line 150) `#define FC_WASM_MAX_MODULE_BYTES`
  - `FC_WASM_MAX_PAGES` (macro, line 151) `#define FC_WASM_MAX_PAGES`
  - `FC_WASM_STACK_BYTES` (macro, line 152) `#define FC_WASM_STACK_BYTES`
  - `FC_WASM_INSN_PER_CALL` (macro, line 153) `#define FC_WASM_INSN_PER_CALL`
  - `FC_WASM_MAX_IMPORTS` (macro, line 154) `#define FC_WASM_MAX_IMPORTS`
  - `FC_WASM_HEAP_BYTES` (macro, line 155) `#define FC_WASM_HEAP_BYTES`
  - `FC_CANVAS_MAX_PIXELS` (macro, line 158) `#define FC_CANVAS_MAX_PIXELS`
  - `FC_CANVAS_TOTAL_BYTES` (macro, line 159) `#define FC_CANVAS_TOTAL_BYTES`
  - `FC_CANVAS_MAX_LIVE` (macro, line 160) `#define FC_CANVAS_MAX_LIVE`
  - `FC_CANVAS_VIEW_BYTES` (macro, line 161) `#define FC_CANVAS_VIEW_BYTES`
  - `FC_FRAME_IMG_MEMO_ENTRIES` (macro, line 162) `#define FC_FRAME_IMG_MEMO_ENTRIES`
  - `FC_FRAME_IMG_MEMO_BYTES` (macro, line 163) `#define FC_FRAME_IMG_MEMO_BYTES`
  - `FC_JS_IMAGE_BYTES` (macro, line 164) `#define FC_JS_IMAGE_BYTES`
- Imported by: `fuzz/fuzz_page_view.c`, `fuzz/fuzz_wasm.c`, `gui/browser_ui_internal.h`, `gui/ui_render.c`, `include/canvas2d.h`, `src/js_canvas.c`, `src/js_wasm.c`, `src/page_view.c`, `src/pv_canvas.c`, `src/sheet_cache.c`, `src/svg_paint.c`, `src/tab.c`, `tests/test_sheet_cache.c`, `tests/test_tab.c`

## include/group_index.h
- Doc: gi_build: Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out).
- Layer: utility
- Language: h
- Symbols:
  - `group_index` (function, line 9) `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...`
  - `gi_build` (function, line 20) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);`
  - `FREEDOM_GROUP_INDEX_H` (macro, line 2) `#define FREEDOM_GROUP_INDEX_H`
- Imported by: `fuzz/fuzz_group_index.c`, `gui/browser_ui.c`, `src/group_index.c`, `tests/test_group_index.c`

## include/hls.h
- Doc: hls_segment: or variant info.
- Layer: utility
- Language: h
- Symbols:
  - `hls_segment` (struct, line 29)
  - `hls_variant` (struct, line 36)
  - `hls_playlist` (struct, line 45)
  - `hls_status` (enum, line 21)
  - `hls_select_variant` (function, line 65) `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);`
  - `resolved` (function, line 68) `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...`
  - `hls_playlist_free` (function, line 74) `void hls_playlist_free(hls_playlist *pl);`
  - `media` (function, line 77) `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...`
  - `domain` (function, line 87) `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...`
  - `FREEDOM_HLS_H` (macro, line 2) `#define FREEDOM_HLS_H`
  - `HLS_MAX_MIRRORS` (macro, line 83) `#define HLS_MAX_MIRRORS`
- Imported by: `fuzz/fuzz_hls.c`, `gui/browser_ui.c`, `include/video_controls.h`, `src/freedom.c`, `src/hls.c`, `tests/test_hls.c`

## include/host_conf.h
- Doc: hcf_search_dirs: Pure.
- Layer: utility
- Language: h
- Symbols:
  - `hcf_dirs` (struct, line 20)
  - `hcf_search_dirs` (function, line 28) `void hcf_search_dirs(const char *env, const char *home, hcf_dirs *out);`
  - `hcf_search_dirs_from_env` (function, line 31) `void hcf_search_dirs_from_env(hcf_dirs *out);`
  - `hcf_load_filter` (function, line 35) `hb_set *hcf_load_filter(const hcf_dirs *dirs);`
  - `hcf_load_allowlist` (function, line 39) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);`
  - `FREEDOM_HOST_CONF_H` (macro, line 2) `#define FREEDOM_HOST_CONF_H`
  - `HCF_MAX_DIRS` (macro, line 15) `#define HCF_MAX_DIRS`
  - `HCF_PATH_MAX` (macro, line 16) `#define HCF_PATH_MAX`
  - `HCF_MAX_FILE_BYTES` (macro, line 18) `#define HCF_MAX_FILE_BYTES`
- Depends on: `include/hostblock.h`
- Imported by: `gui/browser_ui.c`, `src/freedom.c`, `src/host_conf.c`, `tests/test_host_conf.c`

## include/hostblock.h
- Doc: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted...
- Layer: utility
- Language: h
- Symbols:
  - `hb_list` (enum, line 32)
  - `hb_decision` (enum, line 37)
  - `hb_status` (enum, line 42)
  - `hb_set` (type_alias, line 29) `typedef struct hb_set hb_set;`
  - `hb_new` (function, line 49) `hb_set *hb_new(void);`
  - `hb_free` (function, line 52) `void hb_free(hb_set *s);`
  - `walked` (function, line 65) `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...`
  - `hb_is_allowlisted` (function, line 75) `int hb_is_allowlisted(const hb_set *s, const char *host);`
  - `hb_count` (function, line 85) `size_t hb_count(const hb_set *s, hb_list list);`
  - `FREEDOM_HOSTBLOCK_H` (macro, line 2) `#define FREEDOM_HOSTBLOCK_H`
- Imported by: `gui/browser_ui.c`, `include/host_conf.h`, `src/freedom.c`, `src/hostblock.c`, `tests/test_hostblock.c`

## include/hostedit.h
- Doc: he_cdn_kind_t: Which auto-allow switch (config page) a subresource falls under, decided from the...
- Layer: utility
- Language: h
- Symbols:
  - `he_status` (enum, line 24)
  - `he_cdn_kind_t` (enum, line 61)
  - `he_text_has_host` (function, line 46) `int he_text_has_host(const char *text, const char *host);`
  - `he_suggest` (function, line 55) `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);`
  - `he_cdn_kind` (function, line 62) `he_cdn_kind_t he_cdn_kind(const char *url);`
  - `FREEDOM_HOSTEDIT_H` (macro, line 2) `#define FREEDOM_HOSTEDIT_H`
  - `HE_MAX_HOST` (macro, line 32) `#define HE_MAX_HOST`
- Imported by: `fuzz/fuzz_identity.c`, `gui/browser_ui.c`, `src/hostedit.c`, `tests/test_hostedit.c`

## include/html_parse.h
- Doc: hp_script: One executable <script>.
- Layer: utility
- Language: h
- Symbols:
  - `hp_config` (struct, line 32)
  - `hp_script` (struct, line 79)
  - `hp_stylesheet` (struct, line 122)
  - `hp_status` (enum, line 22)
  - `max_bytes` (type_alias, line 31) `typedef struct hp_config { size_t max_bytes;`
  - `hp_document` (type_alias, line 42) `typedef struct hp_document hp_document;`
  - `dropped` (function, line 50) `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...`
  - `cfg` (function, line 60) `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...`
  - `hp_element_count` (function, line 66) `size_t hp_element_count(const hp_document *doc);`
  - `hp_script_count` (function, line 67) `size_t hp_script_count(const hp_document *doc);`
  - `hp_event_handler_count` (function, line 68) `size_t hp_event_handler_count(const hp_document *doc);`
  - `hp_extract_text` (function, line 72) `char *hp_extract_text(const hp_document *doc, size_t *out_len);`
  - `hp_get_title` (function, line 73) `char *hp_get_title(const hp_document *doc, size_t *out_len);`
  - `src` (function, line 93) `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...`
  - `modules` (function, line 97) `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...`
  - `hp_free_scripts` (function, line 114) `void hp_free_scripts(hp_script *scripts, size_t count);`
  - `NULL` (function, line 132) `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...`
  - `hp_free_stylesheets` (function, line 137) `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);`
  - `hp_free` (function, line 140) `void hp_free(char *buf);`
  - `hp_document_free` (function, line 143) `void hp_document_free(hp_document *doc);`
  - `hp_document_root` (function, line 149) `const void *hp_document_root(const hp_document *doc);`
  - `FREEDOM_HTML_PARSE_H` (macro, line 2) `#define FREEDOM_HTML_PARSE_H`
  - `HP_DEFAULT_MAX_BYTES` (macro, line 44) `#define HP_DEFAULT_MAX_BYTES`
  - `HP_MAX_SCRIPTS` (macro, line 51) `#define HP_MAX_SCRIPTS`
  - `HP_MAX_STYLESHEETS` (macro, line 118) `#define HP_MAX_STYLESHEETS`
- Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_html_parse.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`, `gui/freedom_view.c`, `include/dom.h`, `include/page_view.h`, `src/dom.c`, `src/freedom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/page_view.c`, `src/renderer.c`, `src/tab.c`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_html_parse.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_native.c`, `tests/test_page_view.c`

## include/http_cache.h
- Doc: hc_parse_http_date: } hc_class; typedef struct hc_meta { char   final_url[HC_URL_MAX]; char...
- Layer: presentation
- Language: h
- Symbols:
  - `hc_meta` (struct, line 44)
  - `hc_status` (enum, line 28)
  - `hc_class` (enum, line 38)
  - `final_url` (type_alias, line 43) `typedef struct hc_meta { char final_url[HC_URL_MAX];`
  - `hc_store` (type_alias, line 66) `typedef struct hc_store hc_store;`
  - `hc_parse_http_date` (function, line 56) `time_t hc_parse_http_date(const char *s);`
  - `by` (function, line 59) `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...`
  - `hc_lifetime` (function, line 63) `long hc_lifetime(const hc_meta *m);`
  - `hc_close` (function, line 72) `void hc_close(hc_store *s);`
  - `hc_body_free` (function, line 78) `void hc_body_free(uint8_t *body, size_t len);`
  - `hc_clear` (function, line 84) `void hc_clear(hc_store *s);`
  - `FREEDOM_HTTP_CACHE_H` (macro, line 2) `#define FREEDOM_HTTP_CACHE_H`
  - `HC_VAL_MAX` (macro, line 20) `#define HC_VAL_MAX`
  - `HC_URL_MAX` (macro, line 21) `#define HC_URL_MAX`
  - `HC_TYPE_MAX` (macro, line 22) `#define HC_TYPE_MAX`
  - `HC_MAX_ENTRY` (macro, line 23) `#define HC_MAX_ENTRY`
  - `HC_MAX_TOTAL` (macro, line 24) `#define HC_MAX_TOTAL`
  - `HC_REDIRECT_TTL` (macro, line 25) `#define HC_REDIRECT_TTL`
  - `HC_HEURISTIC_CAP` (macro, line 26) `#define HC_HEURISTIC_CAP`
- Depends on: `include/local_store.h`
- Imported by: `include/cached_fetch.h`, `src/http_cache.c`, `tests/test_http_cache.c`

## include/identity.h
- Doc: idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT...
- Layer: utility
- Language: h
- Symbols:
  - `idn_config` (struct, line 36)
  - `idn_geo_mode` (enum, line 24)
  - `user_agent` (type_alias, line 35) `typedef struct idn_config { char user_agent[IDN_UA_MAX];`
  - `idn_defaults` (function, line 49) `void idn_defaults(idn_config *c);`
  - `idn_is_default` (function, line 52) `int idn_is_default(const idn_config *c);`
  - `idn_set_user_agent` (function, line 55) `int idn_set_user_agent(idn_config *c, const char *ua);`
  - `idn_set_languages` (function, line 56) `int idn_set_languages(idn_config *c, const char *list);`
  - `idn_set_geo` (function, line 57) `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);`
  - `idn_clear_geo` (function, line 58) `void idn_clear_geo(idn_config *c);`
  - `idn_user_agent` (function, line 61) `const char *idn_user_agent(const idn_config *c);`
  - `idn_accept_language` (function, line 62) `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);`
  - `idn_primary_language` (function, line 63) `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);`
  - `idn_serialize` (function, line 67) `size_t idn_serialize(const idn_config *c, char *out, size_t cap);`
  - `idn_parse` (function, line 71) `void idn_parse(idn_config *c, const char *text);`
  - `idn_apply_query` (function, line 74) `unsigned idn_apply_query(idn_config *c, const char *query);`
  - `FREEDOM_IDENTITY_H` (macro, line 2) `#define FREEDOM_IDENTITY_H`
  - `IDN_UA_MAX` (macro, line 16) `#define IDN_UA_MAX`
  - `IDN_LANG_MAX` (macro, line 17) `#define IDN_LANG_MAX`
  - `IDN_LANG_TAGS_MAX` (macro, line 18) `#define IDN_LANG_TAGS_MAX`
  - `IDN_SERIAL_MAX` (macro, line 19) `#define IDN_SERIAL_MAX`
  - `IDN_GEO_ACC_MIN` (macro, line 21) `#define IDN_GEO_ACC_MIN`
  - `IDN_GEO_ACC_MAX` (macro, line 22) `#define IDN_GEO_ACC_MAX`
- Imported by: `fuzz/fuzz_identity.c`, `gui/browser_ui.c`, `include/settings_page.h`, `src/freedom.c`, `src/identity.c`, `src/tab.c`, `tests/test_identity.c`

## include/image_decode.h
- Doc: img_pixels: A decoded bitmap that owns its pixel buffer.
- Layer: utility
- Language: h
- Symbols:
  - `img_pixels` (struct, line 56)
  - `img_format` (enum, line 33)
  - `img_status` (enum, line 41)
  - `width` (type_alias, line 56) `typedef struct img_pixels { uint32_t width;`
  - `guards` (function, line 25) `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...`
  - `img_dimensions_ok` (function, line 84) `int img_dimensions_ok(uint32_t w, uint32_t h);`
  - `inputs` (function, line 87) `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...`
  - `decode` (function, line 98) `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...`
  - `img_pixels_free` (function, line 127) `void img_pixels_free(img_pixels *p);`
  - `img_format_name` (function, line 130) `const char *img_format_name(img_format f);`
  - `FREEDOM_IMAGE_DECODE_H` (macro, line 2) `#define FREEDOM_IMAGE_DECODE_H`
  - `IMG_MAX_SCALE` (macro, line 67) `#define IMG_MAX_SCALE`
  - `IMG_MAX_DIM` (macro, line 71) `#define IMG_MAX_DIM`
  - `IMG_MAX_PIXELS` (macro, line 72) `#define IMG_MAX_PIXELS`
- Imported by: `fuzz/fuzz_image_decode.c`, `gui/browser_ui.c`, `include/svg_raster.h`, `src/image_decode.c`, `src/js_canvas.c`, `src/tab.c`, `tests/test_freedom.c`, `tests/test_image_decode.c`

## include/img_memo.h
- Doc: imc_new: img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page...
- Layer: utility
- Language: h
- Symbols:
  - `imc_cache` (type_alias, line 18) `typedef struct imc_cache imc_cache;`
  - `imc_new` (function, line 21) `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);`
  - `imc_free` (function, line 22) `void imc_free(imc_cache *c);`
  - `imc_clear` (function, line 23) `void imc_clear(imc_cache *c);`
  - `imc_get` (function, line 26) `void *imc_get(imc_cache *c, const char *key, int *w, int *h);`
  - `imc_put` (function, line 29) `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);`
  - `imc_count` (function, line 31) `size_t imc_count(const imc_cache *c);`
  - `imc_bytes` (function, line 32) `size_t imc_bytes(const imc_cache *c);`
  - `FREEDOM_IMG_MEMO_H` (macro, line 2) `#define FREEDOM_IMG_MEMO_H`
  - `IMC_KEY_MAX` (macro, line 15) `#define IMC_KEY_MAX`
- Imported by: `fuzz/fuzz_img_memo.c`, `gui/browser_ui.c`, `src/img_memo.c`, `tests/test_img_memo.c`

## include/import_map.h
- Doc: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- Layer: utility
- Language: h
- Symbols:
  - `im_map` (type_alias, line 23) `typedef struct im_map im_map;`
  - `algorithm` (function, line 13) `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...`
  - `map` (function, line 28) `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...`
  - `im_resolve` (function, line 33) `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...`
  - `im_count` (function, line 37) `size_t im_count(const im_map *m);`
  - `im_free` (function, line 40) `void im_free(im_map *m);`
  - `FREEDOM_IMPORT_MAP_H` (macro, line 2) `#define FREEDOM_IMPORT_MAP_H`
  - `IM_MAX_TEXT` (macro, line 17) `#define IM_MAX_TEXT`
  - `IM_MAX_ENTRIES` (macro, line 18) `#define IM_MAX_ENTRIES`
  - `IM_MAX_SCOPES` (macro, line 19) `#define IM_MAX_SCOPES`
- Imported by: `fuzz/fuzz_import_map.c`, `src/import_map.c`, `src/prefetch.c`, `src/tab.c`, `tests/test_import_map.c`

## include/interp.h
- Doc: ip_ease: Compute eased t for normalized t ∈ [0,1].
- Layer: utility
- Language: h
- Symbols:
  - `ip_ease_fn` (struct, line 38)
  - `ip_keyframe` (struct, line 70)
  - `ip_anim` (struct, line 101)
  - `ip_easing` (enum, line 25)
  - `ip_val_kind` (enum, line 54)
  - `ip_direction` (enum, line 87)
  - `ip_fill_mode` (enum, line 94)
  - `kind` (type_alias, line 37) `typedef struct ip_ease_fn { ip_easing kind;`
  - `pct` (type_alias, line 69) `typedef struct ip_keyframe { double pct;`
  - `val_kind` (type_alias, line 100) `typedef struct ip_anim { ip_val_kind val_kind;`
  - `ip_ease` (function, line 48) `double ip_ease(double t, const ip_ease_fn *fn);`
  - `ip_lerp` (function, line 60) `double ip_lerp(double a, double b, double t);`
  - `ip_lerp_color` (function, line 61) `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t);`
  - `ip_interp` (function, line 62) `double ip_interp(ip_val_kind kind, double a, double b, double t);`
  - `ip_kf_interp` (function, line 78) `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf, int n_kf, double pct);`
  - `ip_anim_init` (function, line 121) `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease, const ip_keyframe *kf, int n_kf, double...`
  - `ip_anim_tick` (function, line 128) `int ip_anim_tick(ip_anim *a, double dt_ms);`
  - `ip_anim_current` (function, line 131) `double ip_anim_current(const ip_anim *a);`
  - `ip_anim_done` (function, line 134) `int ip_anim_done(const ip_anim *a);`
  - `FREEDOM_INTERP_H` (macro, line 2) `#define FREEDOM_INTERP_H`
  - `IP_MAX_KEYFRAMES` (macro, line 68) `#define IP_MAX_KEYFRAMES`
  - `IP_ITERATION_INFINITE` (macro, line 85) `#define IP_ITERATION_INFINITE`
- Imported by: `gui/browser_ui.c`, `src/css.c`, `src/interp.c`, `tests/test_interp.c`

## include/js_canvas.h
- Doc: jc_take_dirty: Installs the 2D context for every scripted page; with load_images != 0 (a trusted...
- Layer: utility
- Language: h
- Symbols:
  - `jc_take_dirty` (function, line 23) `int jc_take_dirty(js_context *ctx);`
  - `jc_canvas_pixels` (function, line 28) `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);`
  - `FREEDOM_JS_CANVAS_H` (macro, line 2) `#define FREEDOM_JS_CANVAS_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_canvas.c`, `src/tab.c`

## include/js_dom.h
- Doc: jd_iframe_track: Tracks iframes already processed by jd_process_iframes, to avoid re-fetching...
- Layer: utility
- Language: h
- Symbols:
  - `jd_iframe_track` (struct, line 41)
  - `jd_opaque` (struct, line 46)
  - `jd_status` (enum, line 25)
  - `jd_click_state` (type_alias, line 35) `typedef struct jd_click_state jd_click_state;`
  - `processed` (type_alias, line 41) `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];`
  - `opaque` (function, line 73) `* the engine runtime opaque (unreachable from script);`
  - `global` (function, line 80) `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
  - `jd_install_repl_api` (function, line 89) `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
  - `place` (function, line 94) `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
  - `getComputedStyle` (function, line 115) `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
  - `jd_click_state_free` (function, line 125) `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
  - `run` (function, line 134) `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
  - `is` (function, line 139) `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
  - `preventDefault` (function, line 144) `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
  - `host` (function, line 173) `* for a trusted host (allow.conf AND js.conf);`
  - `jd_get_cookies` (function, line 184) `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz);`
  - `out_status` (function, line 192) `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
  - `jd_process_iframes` (function, line 234) `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
  - `URLs` (function, line 241) `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
  - `jd_video_from_scripts` (function, line 255) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...`
  - `jd_flush_custom_elements` (function, line 266) `void jd_flush_custom_elements(js_context *ctx);`
  - `FREEDOM_JS_DOM_H` (macro, line 2) `#define FREEDOM_JS_DOM_H`
  - `JD_IFRAME_TRACK_MAX` (macro, line 40) `#define JD_IFRAME_TRACK_MAX`
  - `JD_REPL_CSS_MAX` (macro, line 86) `#define JD_REPL_CSS_MAX`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_location.h`, `include/js_media.h`, `include/js_trusted.h`, `include/js_wasm.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/tab.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_native.c`

## include/js_env.h
- Layer: infrastructure
- Language: h
- Symbols:
  - `je_status` (enum, line 27)
  - `poisoned` (function, line 49) `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...`
  - `FREEDOM_JS_ENV_H` (macro, line 2) `#define FREEDOM_JS_ENV_H`
  - `JE_READBACK_EXACT` (macro, line 59) `#define JE_READBACK_EXACT`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_env.c`, `src/tab.c`, `tests/test_js_env.c`, `tests/test_js_native.c`

## include/js_geom.h
- Doc: jg_init: typedef struct jg_rect { dom_node_id node; int32_t     x, y, w, h;       /* document...
- Layer: utility
- Language: h
- Symbols:
  - `jg_rect` (struct, line 30)
  - `jg_table` (struct, line 35)
  - `node` (type_alias, line 29) `typedef struct jg_rect { dom_node_id node;`
  - `jg_init` (function, line 44) `void jg_init(jg_table *t);`
  - `jg_free` (function, line 47) `void jg_free(jg_table *t);`
  - `jg_add` (function, line 52) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);`
  - `jg_finish` (function, line 56) `int jg_finish(jg_table *t);`
  - `jg_find` (function, line 59) `const jg_rect *jg_find(const jg_table *t, dom_node_id node);`
  - `jg_aggregate` (function, line 65) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);`
  - `jg_wire_len` (function, line 68) `size_t jg_wire_len(const jg_table *t);`
  - `jg_encode` (function, line 71) `int jg_encode(const jg_table *t, int32_t *out, size_t cap);`
  - `jg_decode` (function, line 77) `int jg_decode(const int32_t *in, size_t n, jg_table *out);`
  - `jg_hash` (function, line 80) `uint64_t jg_hash(const jg_table *t);`
  - `FREEDOM_JS_GEOM_H` (macro, line 2) `#define FREEDOM_JS_GEOM_H`
  - `JG_MAX_RECTS` (macro, line 24) `#define JG_MAX_RECTS`
  - `JG_MAX_DEPTH` (macro, line 25) `#define JG_MAX_DEPTH`
  - `JG_COORD_MAX` (macro, line 26) `#define JG_COORD_MAX`
  - `JG_HEADER_N` (macro, line 27) `#define JG_HEADER_N`
  - `JG_RECT_N` (macro, line 28) `#define JG_RECT_N`
- Depends on: `include/dom.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `include/anchor.h`, `include/frame_host.h`, `include/js_dom.h`, `include/tab.h`, `src/js_geom.c`, `tests/test_anchor.c`, `tests/test_js_dom.c`, `tests/test_js_geom.c`, `tests/test_tab.c`

## include/js_intl.h
- Doc: ji_install: Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. *...
- Layer: utility
- Language: h
- Symbols:
  - `ji_install` (function, line 16) `int ji_install(js_context *ctx);`
  - `FREEDOM_JS_INTL_H` (macro, line 6) `#define FREEDOM_JS_INTL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_intl.c`, `tests/test_js_intl.c`

## include/js_location.h
- Doc: jd_take_history: Drains the history operations page JS performed since the last call: an owned...
- Layer: utility
- Language: h
- Symbols:
  - `reads` (function, line 25) `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...`
  - `jd_take_history` (function, line 38) `char *jd_take_history(js_context *ctx, int *go);`
  - `jd_pop_state` (function, line 44) `int jd_pop_state(js_context *ctx, int index);`
  - `kind` (function, line 48) `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...`
  - `url` (function, line 55) `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...`
  - `acting` (function, line 66) `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...`
  - `FREEDOM_JS_LOCATION_H` (macro, line 2) `#define FREEDOM_JS_LOCATION_H`
  - `JD_HIST_MAX` (macro, line 31) `#define JD_HIST_MAX`
  - `JD_SCROLL_N` (macro, line 51) `#define JD_SCROLL_N`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `include/js_dom.h`

## include/js_media.h
- Layer: utility
- Language: h
- Symbols:
  - `NULL` (function, line 25) `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...`
  - `FREEDOM_JS_MEDIA_H` (macro, line 2) `#define FREEDOM_JS_MEDIA_H`
- Depends on: `include/js_dom.h`, `include/media_frames.h`
- Imported by: `src/js_media.c`, `src/tab.c`

## include/js_native.h
- Layer: utility
- Language: h
- Symbols:
  - `failure` (function, line 22) `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`
  - `FREEDOM_JS_NATIVE_H` (macro, line 12) `#define FREEDOM_JS_NATIVE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/tab.c`, `tests/test_js_dom.c`, `tests/test_js_native.c`

## include/js_policy.h
- Doc: jsp_trusted: Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its...
- Layer: business_logic
- Language: h
- Symbols:
  - `jsp_mode` (enum, line 27)
  - `membership` (function, line 16) `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...`
  - `allowlist` (function, line 34) `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...`
  - `jsp_trusted` (function, line 45) `bool jsp_trusted(bool js_enabled, int host_allowlisted);`
  - `jsp_present_trusted` (function, line 54) `bool jsp_present_trusted(int host_allowlisted);`
  - `jsp_mode_str` (function, line 64) `const char *jsp_mode_str(jsp_mode mode);`
  - `FREEDOM_JS_POLICY_H` (macro, line 2) `#define FREEDOM_JS_POLICY_H`
- Imported by: `gui/browser_ui.c`, `include/webcaps.h`, `src/freedom.c`, `src/js_policy.c`, `tests/test_js_policy.c`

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
  - `loaded` (function, line 124) `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
  - `js_set_module_host` (function, line 129) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);`
  - `js_loc_from_stack` (function, line 150) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);`
  - `js_set_time_budget` (function, line 158) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);`
  - `out` (function, line 163) `* into out (NUL-terminated, truncated at cap);`
  - `js_profile_enable` (function, line 166) `void js_profile_enable(js_context *ctx);`
  - `js_profile_report` (function, line 167) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `silently` (function, line 171) `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
  - `js_throws_report` (function, line 176) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `global` (function, line 181) `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
  - `js_result_free` (function, line 187) `void js_result_free(js_result *res);`
  - `js_pump_jobs` (function, line 195) `int js_pump_jobs(js_context *ctx, int max_jobs);`
  - `handle` (function, line 198) `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
  - `js_set_current_script` (function, line 207) `void js_set_current_script(js_context *ctx, const char *src, const char *type);`
  - `FREEDOM_JS_SANDBOX_H` (macro, line 2) `#define FREEDOM_JS_SANDBOX_H`
  - `JS_LOC_FILE_MAX` (macro, line 64) `#define JS_LOC_FILE_MAX`
  - `JS_DEFAULT_MAX_SOURCE` (macro, line 66) `#define JS_DEFAULT_MAX_SOURCE`
  - `JS_DEFAULT_MEM_LIMIT` (macro, line 67) `#define JS_DEFAULT_MEM_LIMIT`
  - `JS_MIN_STACK_LIMIT` (macro, line 68) `#define JS_MIN_STACK_LIMIT`
  - `JS_MAX_STACK_LIMIT` (macro, line 69) `#define JS_MAX_STACK_LIMIT`
  - `JS_DEFAULT_STACK_LIMIT` (macro, line 70) `#define JS_DEFAULT_STACK_LIMIT`
  - `JS_DEFAULT_TIME_BUDGET` (macro, line 71) `#define JS_DEFAULT_TIME_BUDGET`
  - `JS_MODULE_MAX` (macro, line 115) `#define JS_MODULE_MAX`
  - `JS_MODULE_BYTES_MAX` (macro, line 116) `#define JS_MODULE_BYTES_MAX`
  - `JS_PROFILE_PERIOD_MS` (macro, line 165) `#define JS_PROFILE_PERIOD_MS`
  - `JS_THROW_SLOTS` (macro, line 174) `#define JS_THROW_SLOTS`
  - `JS_REALM_MAX` (macro, line 215) `#define JS_REALM_MAX`
  - `JS_REJECT_MAX` (macro, line 218) `#define JS_REJECT_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_dom.h`, `include/js_env.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_native.h`, `include/js_trusted.h`, `src/js_canvas.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_media.c`, `src/js_sandbox.c`, `src/tab.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_sandbox.c`


Next: [KB_include_p5.md](KB_include_p5.md)
