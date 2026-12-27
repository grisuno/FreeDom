# Subsystem: include (page 6 of 13)
Previous: [KB_include_p5.md](KB_include_p5.md)

## include/gl_wire.h
- Doc: glw_reply: /* Bytes of d such images one after another; 0 also past GLW_MAX_DEPTH or...
- Layer: utility
- Language: h
- Symbols:
  - `glw_cmd` (struct, line 184)
  - `glw_hdr` (struct, line 200)
  - `glw_reply` (struct, line 237)
  - `glw_status` (enum, line 38)
  - `glw_op` (enum, line 50)
  - `glw_ukind` (enum, line 175)
  - `op` (type_alias, line 183) `typedef struct glw_cmd { uint16_t op;`
  - `flags` (type_alias, line 199) `typedef struct glw_hdr { uint32_t ctx, w, h, flags;`
  - `seq` (type_alias, line 237) `typedef struct glw_reply { uint32_t seq;`
  - `glw_write_hdr` (function, line 205) `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);`
  - `glw_next` (function, line 209) `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);`
  - `glw_image_bytes` (function, line 222) `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);`
  - `glw_volume_bytes` (function, line 225) `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type);`
  - `glw_sized_format` (function, line 228) `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type);`
  - `glw_uniform_comps` (function, line 231) `uint32_t glw_uniform_comps(uint32_t kind);`
  - `glw_is_query` (function, line 234) `int glw_is_query(uint16_t op);`
  - `glw_reply_next` (function, line 238) `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);`
  - `FREEDOM_GL_WIRE_H` (macro, line 2) `#define FREEDOM_GL_WIRE_H`
  - `GLW_MAX_STREAM` (macro, line 19) `#define GLW_MAX_STREAM`
  - `GLW_MAX_ARGS` (macro, line 20) `#define GLW_MAX_ARGS`
  - `GLW_MAX_OBJECTS` (macro, line 21) `#define GLW_MAX_OBJECTS`
  - `GLW_MAX_DIM` (macro, line 22) `#define GLW_MAX_DIM`
  - `GLW_MAX_SHADER` (macro, line 23) `#define GLW_MAX_SHADER`
  - `GLW_MAX_NAME` (macro, line 24) `#define GLW_MAX_NAME`
  - `GLW_MAX_BUFFER` (macro, line 25) `#define GLW_MAX_BUFFER`
  - `GLW_MAX_ATTRIBS` (macro, line 26) `#define GLW_MAX_ATTRIBS`
  - `GLW_MAX_UNITS` (macro, line 27) `#define GLW_MAX_UNITS`
  - `GLW_MAX_UNIFORM` (macro, line 28) `#define GLW_MAX_UNIFORM`
  - `GLW_MAX_DEPTH` (macro, line 29) `#define GLW_MAX_DEPTH`
  - `GLW_MAX_TEXELS` (macro, line 30) `#define GLW_MAX_TEXELS`
  - `GLW_MAX_LEVELS` (macro, line 31) `#define GLW_MAX_LEVELS`
  - `GLW_MAX_SAMPLES` (macro, line 32) `#define GLW_MAX_SAMPLES`
  - `GLW_MAX_BINDINGS` (macro, line 33) `#define GLW_MAX_BINDINGS`
  - `GLW_MAX_VARYINGS` (macro, line 34) `#define GLW_MAX_VARYINGS`
  - `GLW_MAX_DRAW` (macro, line 35) `#define GLW_MAX_DRAW`
  - `GLW_MAX_REPLY` (macro, line 36) `#define GLW_MAX_REPLY`
  - `GLW_HDR_BYTES` (macro, line 193) `#define GLW_HDR_BYTES`
  - `GLW_FLAG_WEBGL2` (macro, line 194) `#define GLW_FLAG_WEBGL2`
  - `GLW_FLAG_ALPHA` (macro, line 195) `#define GLW_FLAG_ALPHA`
  - `GLW_FLAG_DEPTH` (macro, line 196) `#define GLW_FLAG_DEPTH`
  - `GLW_FLAG_STENCIL` (macro, line 197) `#define GLW_FLAG_STENCIL`
  - `GLW_MAX_CONTEXTS` (macro, line 198) `#define GLW_MAX_CONTEXTS`
- Imported by: `fuzz/fuzz_gl_wire.c`, `fuzz/fuzz_gpu_exec.c`, `src/gl_wire.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/js_webgl.c`, `src/tab_child.c`, `src/tab_parent.c`, `tests/test_gl_wire.c`, `tests/test_gpu_proc.c`

## include/gpu_proc.h
- Doc: gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with...
- Layer: utility
- Language: h
- Symbols:
  - `gpu_status` (enum, line 25)
  - `gpu_client` (type_alias, line 33) `typedef struct gpu_client gpu_client;`
  - `gpu_exec` (type_alias, line 52) `typedef struct gpu_exec gpu_exec;`
  - `gpu_client_new` (function, line 38) `gpu_client *gpu_client_new(const char *exe);`
  - `gpu_client_reset` (function, line 45) `void gpu_client_reset(gpu_client *g);`
  - `gpu_client_free` (function, line 46) `void gpu_client_free(gpu_client *g);`
  - `gpu_proc_main` (function, line 49) `void gpu_proc_main(int in_fd, int out_fd);`
  - `gpu_exec_open` (function, line 54) `gpu_exec *gpu_exec_open(void);`
  - `gpu_exec_run` (function, line 56) `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);`
  - `gpu_exec_close` (function, line 58) `void gpu_exec_close(gpu_exec *x);`
  - `FREEDOM_GPU_PROC_H` (macro, line 2) `#define FREEDOM_GPU_PROC_H`
  - `GPU_DEADLINE_MS` (macro, line 32) `#define GPU_DEADLINE_MS`
- Imported by: `fuzz/fuzz_gpu_exec.c`, `src/freedom.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/tab.c`, `src/tab_parent.c`, `tests/test_gpu_proc.c`

## include/grid_tracks.h
- Doc: Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8).
- Layer: utility
- Language: h
- Symbols:
  - `gtk_item` (struct, line 24)
  - `gtk_mode` (enum, line 18)
  - `span` (type_alias, line 23) `typedef struct gtk_item { size_t col, span;`
  - `gtk_needs` (function, line 33) `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t...`
  - `gtk_columns` (function, line 39) `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t...`
  - `FREEDOM_GRID_TRACKS_H` (macro, line 2) `#define FREEDOM_GRID_TRACKS_H`
- Depends on: `include/flex_layout.h`
- Imported by: `fuzz/fuzz_grid_tracks.c`, `gui/bui_container.c`, `gui/bui_items.c`, `gui/bui_minsize.c`, `src/grid_tracks.c`, `tests/test_grid_tracks.c`

## include/group_index.h
- Doc: gi_build: Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out).
- Layer: utility
- Language: h
- Symbols:
  - `group_index` (function, line 9) `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...`
  - `gi_build` (function, line 20) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);`
  - `FREEDOM_GROUP_INDEX_H` (macro, line 2) `#define FREEDOM_GROUP_INDEX_H`
- Imported by: `fuzz/fuzz_group_index.c`, `gui/bui_window.h`, `src/group_index.c`, `tests/test_group_index.c`

## include/header_ops.h
- Doc: ho_op: 1 when the answer whose header lines these are lets origin read it without credentials...
- Layer: utility
- Language: h
- Symbols:
  - `ho_op` (struct, line 52)
  - `op` (type_alias, line 52) `typedef struct ho_op { char op;`
  - `ho_allowed` (function, line 26) `int ho_allowed(ho_side side, char op, const char *name, size_t name_len);`
  - `ho_add` (function, line 30) `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len, const char *value...`
  - `ho_merge` (function, line 35) `void ho_merge(char *dst, size_t cap, const char *src, int same_ext);`
  - `ho_removes` (function, line 38) `int ho_removes(const char *block, const char *name);`
  - `ho_apply` (function, line 41) `char *ho_apply(const char *lines, const char *block);`
  - `ho_value` (function, line 45) `long ho_value(const char *lines, const char *name, char *out, size_t cap);`
  - `ho_cors_admits` (function, line 49) `int ho_cors_admits(const char *lines, const char *origin);`
  - `ho_next` (function, line 53) `int ho_next(const char **p, ho_op *out);`
  - `FREEDOM_HEADER_OPS_H` (macro, line 2) `#define FREEDOM_HEADER_OPS_H`
  - `HO_BLOCK_MAX` (macro, line 17) `#define HO_BLOCK_MAX`
  - `HO_NAME_MAX` (macro, line 18) `#define HO_NAME_MAX`
  - `HO_VALUE_MAX` (macro, line 19) `#define HO_VALUE_MAX`
- Imported by: `fuzz/fuzz_dnr.c`, `gui/bui_load.c`, `include/web_request.h`, `src/dnr.c`, `src/header_ops.c`, `src/secure_fetch.c`, `src/webext_store.c`, `tests/test_dnr.c`

## include/hit_stack.h
- Doc: hs_pick: e[0,n) in tree order (a parent before its children, siblings in order).
- Layer: utility
- Language: h
- Symbols:
  - `hs_elem` (struct, line 21)
  - `node` (type_alias, line 20) `typedef struct hs_elem { dom_node_id node;`
  - `together` (function, line 40) `* do not fit shrink together (5.5). */ int hs_holds(double w, double h, const double radius[4], double x, double y);`
  - `hs_pick` (function, line 45) `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap);`
  - `FREEDOM_HIT_STACK_H` (macro, line 2) `#define FREEDOM_HIT_STACK_H`
  - `HS_MAX_ELEMS` (macro, line 18) `#define HS_MAX_ELEMS`
  - `HS_MAX_CHAIN` (macro, line 19) `#define HS_MAX_CHAIN`
- Depends on: `include/dom.h`
- Imported by: `fuzz/fuzz_hit_stack.c`, `gui/bui_hit.c`, `src/hit_stack.c`, `src/tab_child_point.c`, `tests/test_hit_stack.c`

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
- Imported by: `fuzz/fuzz_hls.c`, `gui/bui_window.h`, `include/video_controls.h`, `src/freedom.c`, `src/hls.c`, `tests/test_hls.c`

## include/host_conf.h
- Doc: hcf_shipped_dir: Pure.
- Layer: utility
- Language: h
- Symbols:
  - `hcf_dirs` (struct, line 20)
  - `hcf_shipped_dir` (function, line 29) `int hcf_shipped_dir(const char *exe, char *out, size_t cap);`
  - `hcf_search_dirs` (function, line 35) `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);`
  - `hcf_search_dirs_from_env` (function, line 38) `void hcf_search_dirs_from_env(hcf_dirs *out);`
  - `hcf_load_filter` (function, line 42) `hb_set *hcf_load_filter(const hcf_dirs *dirs);`
  - `hcf_load_allowlist` (function, line 46) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);`
  - `FREEDOM_HOST_CONF_H` (macro, line 2) `#define FREEDOM_HOST_CONF_H`
  - `HCF_MAX_DIRS` (macro, line 15) `#define HCF_MAX_DIRS`
  - `HCF_PATH_MAX` (macro, line 16) `#define HCF_PATH_MAX`
  - `HCF_MAX_FILE_BYTES` (macro, line 18) `#define HCF_MAX_FILE_BYTES`
- Depends on: `include/hostblock.h`
- Imported by: `gui/bui_window.h`, `include/webext_store.h`, `src/freedom.c`, `src/host_conf.c`, `tests/test_host_conf.c`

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
  - `walked` (function, line 66) `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...`
  - `hb_is_allowlisted` (function, line 76) `int hb_is_allowlisted(const hb_set *s, const char *host);`
  - `hb_refuse_google` (function, line 86) `void hb_refuse_google(hb_set *s, int on);`
  - `hb_is_google` (function, line 89) `int hb_is_google(const char *host);`
  - `hb_count` (function, line 93) `size_t hb_count(const hb_set *s, hb_list list);`
  - `hb_each` (function, line 97) `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx);`
  - `hb_lists` (function, line 100) `int hb_lists(const hb_set *s, hb_list list, const char *host);`
  - `FREEDOM_HOSTBLOCK_H` (macro, line 2) `#define FREEDOM_HOSTBLOCK_H`
- Imported by: `gui/bui_window.h`, `include/host_conf.h`, `src/freedom.c`, `src/hostblock.c`, `tests/test_hostblock.c`

## include/hostedit.h
- Doc: he_edit: Rewrites a hosts-format text without any mention of host (nor of "!host"), then appends...
- Layer: utility
- Language: h
- Symbols:
  - `he_status` (enum, line 24)
  - `he_edit` (enum, line 52)
  - `he_cdn_kind_t` (enum, line 68)
  - `he_text_has_host` (function, line 46) `int he_text_has_host(const char *text, const char *host);`
  - `he_suggest` (function, line 62) `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);`
  - `he_cdn_kind` (function, line 69) `he_cdn_kind_t he_cdn_kind(const char *url);`
  - `FREEDOM_HOSTEDIT_H` (macro, line 2) `#define FREEDOM_HOSTEDIT_H`
  - `HE_MAX_HOST` (macro, line 32) `#define HE_MAX_HOST`
- Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/hostedit.c`, `tests/test_hostedit.c`

## include/html_parse.h
- Doc: hp_script: One executable <script>.
- Layer: utility
- Language: h
- Symbols:
  - `hp_config` (struct, line 32)
  - `hp_script` (struct, line 80)
  - `hp_stylesheet` (struct, line 135)
  - `hp_status` (enum, line 22)
  - `max_bytes` (type_alias, line 31) `typedef struct hp_config { size_t max_bytes;`
  - `hp_document` (type_alias, line 43) `typedef struct hp_document hp_document;`
  - `dropped` (function, line 51) `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...`
  - `cfg` (function, line 61) `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...`
  - `hp_element_count` (function, line 67) `size_t hp_element_count(const hp_document *doc);`
  - `hp_script_count` (function, line 68) `size_t hp_script_count(const hp_document *doc);`
  - `hp_event_handler_count` (function, line 69) `size_t hp_event_handler_count(const hp_document *doc);`
  - `hp_extract_text` (function, line 73) `char *hp_extract_text(const hp_document *doc, size_t *out_len);`
  - `hp_get_title` (function, line 74) `char *hp_get_title(const hp_document *doc, size_t *out_len);`
  - `hp_line_of` (function, line 98) `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);`
  - `src` (function, line 102) `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...`
  - `modules` (function, line 106) `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...`
  - `hp_free_scripts` (function, line 123) `void hp_free_scripts(hp_script *scripts, size_t count);`
  - `hp_meta_csp` (function, line 127) `char *hp_meta_csp(const hp_document *doc, int *bad);`
  - `NULL` (function, line 145) `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...`
  - `hp_free_stylesheets` (function, line 150) `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);`
  - `hp_free` (function, line 153) `void hp_free(char *buf);`
  - `hp_document_free` (function, line 156) `void hp_document_free(hp_document *doc);`
  - `hp_document_root` (function, line 162) `const void *hp_document_root(const hp_document *doc);`
  - `FREEDOM_HTML_PARSE_H` (macro, line 2) `#define FREEDOM_HTML_PARSE_H`
  - `HP_DEFAULT_MAX_BYTES` (macro, line 45) `#define HP_DEFAULT_MAX_BYTES`
  - `HP_MAX_SCRIPTS` (macro, line 52) `#define HP_MAX_SCRIPTS`
  - `HP_MAX_STYLESHEETS` (macro, line 131) `#define HP_MAX_STYLESHEETS`
- Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_html_parse.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`, `gui/freedom_view.c`, `include/dom.h`, `include/page_view.h`, `src/dom.c`, `src/freedom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/page_view_internal.h`, `src/renderer.c`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_html_parse.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`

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
  - `hc_suspend` (function, line 75) `void hc_suspend(hc_store *s);`
  - `hc_body_free` (function, line 82) `void hc_body_free(uint8_t *body, size_t len);`
  - `hc_clear` (function, line 88) `void hc_clear(hc_store *s);`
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
- Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/freedom.c`, `src/identity.c`, `src/tab_internal.h`, `tests/test_identity.c`

## include/idle_lock.h
- Doc: idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7).
- Layer: utility
- Language: h
- Symbols:
  - `ilk_minutes` (function, line 12) `int ilk_minutes(long asked);`
  - `ilk_wait_ms` (function, line 16) `int ilk_wait_ms(uint64_t now, uint64_t used, int minutes);`
  - `FREEDOM_IDLE_LOCK_H` (macro, line 2) `#define FREEDOM_IDLE_LOCK_H`
  - `ILK_DEFAULT_MIN` (macro, line 9) `#define ILK_DEFAULT_MIN`
- Imported by: `gui/bui_unlock.c`, `src/idle_lock.c`, `src/prefs.c`, `tests/test_idle_lock.c`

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
  - `img_dimensions_ok` (function, line 85) `int img_dimensions_ok(uint32_t w, uint32_t h);`
  - `inputs` (function, line 88) `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...`
  - `decode` (function, line 99) `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...`
  - `img_pixels_free` (function, line 128) `void img_pixels_free(img_pixels *p);`
  - `img_format_name` (function, line 131) `const char *img_format_name(img_format f);`
  - `FREEDOM_IMAGE_DECODE_H` (macro, line 2) `#define FREEDOM_IMAGE_DECODE_H`
  - `IMG_MAX_SCALE` (macro, line 68) `#define IMG_MAX_SCALE`
  - `IMG_MAX_DIM` (macro, line 72) `#define IMG_MAX_DIM`
  - `IMG_MAX_PIXELS` (macro, line 73) `#define IMG_MAX_PIXELS`
- Imported by: `fuzz/fuzz_image_decode.c`, `gui/bui_window.h`, `include/svg_raster.h`, `src/image_decode.c`, `src/js_canvas.c`, `src/tab_internal.h`, `tests/test_freedom.c`, `tests/test_image_decode.c`

## include/image_loader.h
- Doc: il_result: #ifdef __cplusplus #error "Freedom is pure C (C11).
- Layer: utility
- Language: h
- Symbols:
  - `il_result` (struct, line 22)
  - `il_loader` (type_alias, line 18) `typedef struct il_loader il_loader;`
  - `uid` (type_alias, line 22) `typedef struct il_result { uint64_t uid;`
  - `il_new` (function, line 30) `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);`
  - `il_request` (function, line 34) `int il_request(il_loader *l, const char *href, const char *data);`
  - `il_uid` (function, line 35) `uint64_t il_uid(const il_loader *l);`
  - `il_close` (function, line 38) `void il_close(il_loader *l);`
  - `il_result_free` (function, line 39) `void il_result_free(il_result *r);`
  - `FREEDOM_IMAGE_LOADER_H` (macro, line 6) `#define FREEDOM_IMAGE_LOADER_H`
  - `IL_MAX_PENDING` (macro, line 17) `#define IL_MAX_PENDING`
- Depends on: `include/tab.h`
- Imported by: `gui/bui_window.h`, `src/image_loader.c`, `tests/test_page_load.c`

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
- Imported by: `fuzz/fuzz_img_memo.c`, `gui/bui_window.h`, `src/img_memo.c`, `tests/test_img_memo.c`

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
- Imported by: `fuzz/fuzz_import_map.c`, `src/import_map.c`, `src/prefetch.c`, `src/tab_internal.h`, `tests/test_import_map.c`

## include/inner_scroll.h
- Doc: isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry...
- Layer: utility
- Language: h
- Symbols:
  - `isc_entry` (struct, line 22)
  - `isc_table` (struct, line 24)
  - `node` (type_alias, line 21) `typedef struct isc_entry { uint32_t node;`
  - `e` (type_alias, line 23) `typedef struct isc_table { isc_entry e[ISC_MAX];`
  - `isc_clear` (function, line 30) `void isc_clear(isc_table *t);`
  - `isc_get` (function, line 31) `double isc_get(const isc_table *t, uint32_t node);`
  - `isc_set` (function, line 32) `void isc_set(isc_table *t, uint32_t node, double top);`
  - `isc_clamp` (function, line 35) `double isc_clamp(double top, double max);`
  - `isc_can_move` (function, line 38) `int isc_can_move(double top, double max, double delta);`
  - `isc_thumb` (function, line 42) `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);`
  - `isc_from_thumb` (function, line 45) `double isc_from_thumb(double track_h, double thumb_h, double max, double y);`
  - `isc_stick` (function, line 50) `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom...`
  - `FREEDOM_INNER_SCROLL_H` (macro, line 2) `#define FREEDOM_INNER_SCROLL_H`
  - `ISC_MAX` (macro, line 19) `#define ISC_MAX`
  - `ISC_THUMB_MIN` (macro, line 20) `#define ISC_THUMB_MIN`
- Imported by: `fuzz/fuzz_inner_scroll.c`, `gui/bui_field.c`, `gui/bui_window.h`, `src/inner_scroll.c`, `tests/test_inner_scroll.c`

## include/input_queue.h
- Doc: iq_push: } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated...
- Layer: infrastructure
- Language: h
- Symbols:
  - `iq_item` (struct, line 27)
  - `iq_queue` (struct, line 43)
  - `iq_kind` (enum, line 25)
  - `kind` (type_alias, line 26) `typedef struct iq_item { iq_kind kind;`
  - `iq_item_init` (function, line 51) `void iq_item_init(iq_item *it, iq_kind kind, int node);`
  - `iq_item_free` (function, line 52) `void iq_item_free(iq_item *it);`
  - `iq_push` (function, line 55) `int iq_push(iq_queue *q, iq_item *it);`
  - `iq_pop` (function, line 57) `int iq_pop(iq_queue *q, iq_item *out);`
  - `iq_has_text` (function, line 59) `int iq_has_text(const iq_queue *q, int node);`
  - `iq_take_key` (function, line 61) `unsigned iq_take_key(iq_queue *q);`
  - `iq_clear` (function, line 62) `void iq_clear(iq_queue *q);`
  - `iq_hold` (function, line 65) `void iq_hold(iq_queue *q);`
  - `iq_release` (function, line 68) `int iq_release(iq_queue *q, iq_item *up);`
  - `FREEDOM_INPUT_QUEUE_H` (macro, line 6) `#define FREEDOM_INPUT_QUEUE_H`
  - `IQ_MAX` (macro, line 14) `#define IQ_MAX`
  - `IQ_MAX_BYTES` (macro, line 15) `#define IQ_MAX_BYTES`
  - `IQ_KEPT_MAX` (macro, line 16) `#define IQ_KEPT_MAX`
  - `IQ_T_MOVE` (macro, line 19) `#define IQ_T_MOVE`
  - `IQ_T_OVER` (macro, line 20) `#define IQ_T_OVER`
  - `IQ_T_OUT` (macro, line 21) `#define IQ_T_OUT`
  - `IQ_T_DOWN` (macro, line 22) `#define IQ_T_DOWN`
  - `IQ_T_UP` (macro, line 23) `#define IQ_T_UP`
- Imported by: `fuzz/fuzz_input_queue.c`, `include/tab.h`, `src/input_queue.c`, `tests/test_input_queue.c`

## include/js_addons.h
- Doc: js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md).
- Layer: utility
- Language: h
- Symbols:
  - `jam_install` (function, line 14) `int jam_install(js_context *ctx, const char *page_url);`
  - `FREEDOM_JS_ADDONS_H` (macro, line 3) `#define FREEDOM_JS_ADDONS_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_addons.c`, `src/tab_internal.h`

## include/js_adopt.h
- Doc: jad_install: document or on a shadow root.
- Layer: utility
- Language: h
- Symbols:
  - `jad_install` (function, line 19) `int jad_install(js_context *ctx);`
  - `text` (function, line 22) `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);`
  - `change` (function, line 23) `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...`
  - `FREEDOM_JS_ADOPT_H` (macro, line 9) `#define FREEDOM_JS_ADOPT_H`
  - `JAD_MAX_BYTES` (macro, line 16) `#define JAD_MAX_BYTES`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_adopt.c`, `src/js_dom.c`, `src/tab_child_css.c`

## include/js_blob.h
- Doc: jbl_install: #error "Freedom is pure C (C11).
- Layer: utility
- Language: h
- Symbols:
  - `jbl_install` (function, line 26) `int jbl_install(js_context *ctx);`
  - `jbl_install_input` (function, line 28) `int jbl_install_input(js_context *ctx);`
  - `FREEDOM_JS_BLOB_H` (macro, line 9) `#define FREEDOM_JS_BLOB_H`
  - `JBL_SCHEME` (macro, line 20) `#define JBL_SCHEME`
  - `JBL_PIECE_JS` (macro, line 22) `#define JBL_PIECE_JS`
  - `JBL_PIECE` (macro, line 23) `#define JBL_PIECE`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_blob.c`, `src/js_dom.c`

## include/js_canvas.h
- Doc: jc_take_dirty: Installs the 2D context for every scripted page; with load_images != 0 (a trusted...
- Layer: utility
- Language: h
- Symbols:
  - `jc_take_dirty` (function, line 28) `int jc_take_dirty(js_context *ctx);`
  - `jc_canvas_pixels` (function, line 33) `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);`
  - `FREEDOM_JS_CANVAS_H` (macro, line 2) `#define FREEDOM_JS_CANVAS_H`
- Depends on: `include/canvas_text.h`, `include/js_dom.h`
- Imported by: `src/js_canvas.c`, `src/tab_internal.h`

## include/js_clipboard.h
- Doc: js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md).
- Layer: utility
- Language: h
- Symbols:
  - `jcb_install` (function, line 10) `int jcb_install(js_context *ctx);`
  - `FREEDOM_JS_CLIPBOARD_H` (macro, line 3) `#define FREEDOM_JS_CLIPBOARD_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_clipboard.c`, `src/tab_internal.h`

## include/js_collection.h
- Doc: js_collection -- live HTMLCollection objects (spec/js_collection.md).
- Layer: utility
- Language: h
- Symbols:
  - `jcl_install` (function, line 9) `int jcl_install(js_context *ctx);`
  - `FREEDOM_JS_COLLECTION_H` (macro, line 3) `#define FREEDOM_JS_COLLECTION_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_collection.c`, `src/js_dom.c`


Next: [KB_include_p7.md](KB_include_p7.md)
