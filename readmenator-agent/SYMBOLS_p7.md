# Symbols (page 7 of 27)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `flags` | type_alias | `include/gl_wire.h:148` | `typedef struct glw_hdr { uint32_t ctx, w, h, flags;` |
| `glw_cmd` | struct | `include/gl_wire.h:133` | `` |
| `glw_hdr` | struct | `include/gl_wire.h:149` | `` |
| `glw_image_bytes` | function | `include/gl_wire.h:171` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` |
| `glw_is_query` | function | `include/gl_wire.h:177` | `int glw_is_query(uint16_t op);` |
| `glw_next` | function | `include/gl_wire.h:158` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` |
| `glw_op` | enum | `include/gl_wire.h:44` | `` |
| `glw_reply` | struct | `include/gl_wire.h:180` | `` |
| `glw_reply_next` | function | `include/gl_wire.h:181` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);` |
| `glw_status` | enum | `include/gl_wire.h:32` | `` |
| `glw_ukind` | enum | `include/gl_wire.h:125` | `` |
| `glw_uniform_comps` | function | `include/gl_wire.h:174` | `uint32_t glw_uniform_comps(uint32_t kind);` |
| `glw_write_hdr` | function | `include/gl_wire.h:154` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` |
| `op` | type_alias | `include/gl_wire.h:132` | `typedef struct glw_cmd { uint16_t op;` |
| `seq` | type_alias | `include/gl_wire.h:180` | `typedef struct glw_reply { uint32_t seq;` |
| `FREEDOM_GPU_PROC_H` | macro | `include/gpu_proc.h:2` | `#define FREEDOM_GPU_PROC_H` |
| `GPU_DEADLINE_MS` | macro | `include/gpu_proc.h:32` | `#define GPU_DEADLINE_MS` |
| `gpu_client` | type_alias | `include/gpu_proc.h:33` | `typedef struct gpu_client gpu_client;` |
| `gpu_client_free` | function | `include/gpu_proc.h:46` | `void gpu_client_free(gpu_client *g);` |
| `gpu_client_new` | function | `include/gpu_proc.h:38` | `gpu_client *gpu_client_new(const char *exe);` |
| `gpu_client_reset` | function | `include/gpu_proc.h:45` | `void gpu_client_reset(gpu_client *g);` |
| `gpu_exec` | type_alias | `include/gpu_proc.h:52` | `typedef struct gpu_exec gpu_exec;` |
| `gpu_exec_close` | function | `include/gpu_proc.h:58` | `void gpu_exec_close(gpu_exec *x);` |
| `gpu_exec_open` | function | `include/gpu_proc.h:54` | `gpu_exec *gpu_exec_open(void);` |
| `gpu_exec_run` | function | `include/gpu_proc.h:56` | `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` |
| `gpu_proc_main` | function | `include/gpu_proc.h:49` | `void gpu_proc_main(int in_fd, int out_fd);` |
| `gpu_status` | enum | `include/gpu_proc.h:25` | `` |
| `FREEDOM_GROUP_INDEX_H` | macro | `include/group_index.h:2` | `#define FREEDOM_GROUP_INDEX_H` |
| `gi_build` | function | `include/group_index.h:20` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` |
| `group_index` | function | `include/group_index.h:9` | `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...` |
| `FREEDOM_HLS_H` | macro | `include/hls.h:2` | `#define FREEDOM_HLS_H` |
| `HLS_MAX_MIRRORS` | macro | `include/hls.h:83` | `#define HLS_MAX_MIRRORS` |
| `domain` | function | `include/hls.h:87` | `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...` |
| `hls_playlist` | struct | `include/hls.h:45` | `` |
| `hls_playlist_free` | function | `include/hls.h:74` | `void hls_playlist_free(hls_playlist *pl);` |
| `hls_segment` | struct | `include/hls.h:29` | `` |
| `hls_select_variant` | function | `include/hls.h:65` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` |
| `hls_status` | enum | `include/hls.h:21` | `` |
| `hls_variant` | struct | `include/hls.h:36` | `` |
| `media` | function | `include/hls.h:77` | `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...` |
| `resolved` | function | `include/hls.h:68` | `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...` |
| `FREEDOM_HOST_CONF_H` | macro | `include/host_conf.h:2` | `#define FREEDOM_HOST_CONF_H` |
| `HCF_MAX_DIRS` | macro | `include/host_conf.h:15` | `#define HCF_MAX_DIRS` |
| `HCF_MAX_FILE_BYTES` | macro | `include/host_conf.h:18` | `#define HCF_MAX_FILE_BYTES` |
| `HCF_PATH_MAX` | macro | `include/host_conf.h:16` | `#define HCF_PATH_MAX` |
| `hcf_dirs` | struct | `include/host_conf.h:20` | `` |
| `hcf_load_allowlist` | function | `include/host_conf.h:46` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` |
| `hcf_load_filter` | function | `include/host_conf.h:42` | `hb_set *hcf_load_filter(const hcf_dirs *dirs);` |
| `hcf_search_dirs` | function | `include/host_conf.h:35` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` |
| `hcf_search_dirs_from_env` | function | `include/host_conf.h:38` | `void hcf_search_dirs_from_env(hcf_dirs *out);` |
| `hcf_shipped_dir` | function | `include/host_conf.h:29` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` |
| `FREEDOM_HOSTBLOCK_H` | macro | `include/hostblock.h:2` | `#define FREEDOM_HOSTBLOCK_H` |
| `hb_count` | function | `include/hostblock.h:85` | `size_t hb_count(const hb_set *s, hb_list list);` |
| `hb_decision` | enum | `include/hostblock.h:37` | `` |
| `hb_free` | function | `include/hostblock.h:52` | `void hb_free(hb_set *s);` |
| `hb_is_allowlisted` | function | `include/hostblock.h:75` | `int hb_is_allowlisted(const hb_set *s, const char *host);` |
| `hb_list` | enum | `include/hostblock.h:32` | `` |
| `hb_new` | function | `include/hostblock.h:49` | `hb_set *hb_new(void);` |
| `hb_set` | type_alias | `include/hostblock.h:29` | `typedef struct hb_set hb_set;` |
| `hb_status` | enum | `include/hostblock.h:42` | `` |
| `walked` | function | `include/hostblock.h:65` | `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...` |
| `FREEDOM_HOSTEDIT_H` | macro | `include/hostedit.h:2` | `#define FREEDOM_HOSTEDIT_H` |
| `HE_MAX_HOST` | macro | `include/hostedit.h:32` | `#define HE_MAX_HOST` |
| `he_cdn_kind` | function | `include/hostedit.h:62` | `he_cdn_kind_t he_cdn_kind(const char *url);` |
| `he_cdn_kind_t` | enum | `include/hostedit.h:61` | `` |
| `he_status` | enum | `include/hostedit.h:24` | `` |
| `he_suggest` | function | `include/hostedit.h:55` | `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` |
| `he_text_has_host` | function | `include/hostedit.h:46` | `int he_text_has_host(const char *text, const char *host);` |
| `FREEDOM_HTML_PARSE_H` | macro | `include/html_parse.h:2` | `#define FREEDOM_HTML_PARSE_H` |
| `HP_DEFAULT_MAX_BYTES` | macro | `include/html_parse.h:44` | `#define HP_DEFAULT_MAX_BYTES` |
| `HP_MAX_SCRIPTS` | macro | `include/html_parse.h:51` | `#define HP_MAX_SCRIPTS` |
| `HP_MAX_STYLESHEETS` | macro | `include/html_parse.h:123` | `#define HP_MAX_STYLESHEETS` |
| `NULL` | function | `include/html_parse.h:137` | `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...` |
| `cfg` | function | `include/html_parse.h:60` | `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...` |
| `dropped` | function | `include/html_parse.h:50` | `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...` |
| `hp_config` | struct | `include/html_parse.h:32` | `` |
| `hp_document` | type_alias | `include/html_parse.h:42` | `typedef struct hp_document hp_document;` |
| `hp_document_free` | function | `include/html_parse.h:148` | `void hp_document_free(hp_document *doc);` |
| `hp_document_root` | function | `include/html_parse.h:154` | `const void *hp_document_root(const hp_document *doc);` |
| `hp_element_count` | function | `include/html_parse.h:66` | `size_t hp_element_count(const hp_document *doc);` |
| `hp_event_handler_count` | function | `include/html_parse.h:68` | `size_t hp_event_handler_count(const hp_document *doc);` |
| `hp_extract_text` | function | `include/html_parse.h:72` | `char *hp_extract_text(const hp_document *doc, size_t *out_len);` |
| `hp_free` | function | `include/html_parse.h:145` | `void hp_free(char *buf);` |
| `hp_free_scripts` | function | `include/html_parse.h:119` | `void hp_free_scripts(hp_script *scripts, size_t count);` |
| `hp_free_stylesheets` | function | `include/html_parse.h:142` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);` |
| `hp_get_title` | function | `include/html_parse.h:73` | `char *hp_get_title(const hp_document *doc, size_t *out_len);` |
| `hp_line_of` | function | `include/html_parse.h:94` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);` |
| `hp_script` | struct | `include/html_parse.h:79` | `` |
| `hp_script_count` | function | `include/html_parse.h:67` | `size_t hp_script_count(const hp_document *doc);` |
| `hp_status` | enum | `include/html_parse.h:22` | `` |
| `hp_stylesheet` | struct | `include/html_parse.h:127` | `` |
| `max_bytes` | type_alias | `include/html_parse.h:31` | `typedef struct hp_config { size_t max_bytes;` |
| `modules` | function | `include/html_parse.h:102` | `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...` |
| `src` | function | `include/html_parse.h:98` | `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...` |
| `FREEDOM_HTTP_CACHE_H` | macro | `include/http_cache.h:2` | `#define FREEDOM_HTTP_CACHE_H` |
| `HC_HEURISTIC_CAP` | macro | `include/http_cache.h:26` | `#define HC_HEURISTIC_CAP` |
| `HC_MAX_ENTRY` | macro | `include/http_cache.h:23` | `#define HC_MAX_ENTRY` |
| `HC_MAX_TOTAL` | macro | `include/http_cache.h:24` | `#define HC_MAX_TOTAL` |
| `HC_REDIRECT_TTL` | macro | `include/http_cache.h:25` | `#define HC_REDIRECT_TTL` |
| `HC_TYPE_MAX` | macro | `include/http_cache.h:22` | `#define HC_TYPE_MAX` |
| `HC_URL_MAX` | macro | `include/http_cache.h:21` | `#define HC_URL_MAX` |
| `HC_VAL_MAX` | macro | `include/http_cache.h:20` | `#define HC_VAL_MAX` |
| `by` | function | `include/http_cache.h:59` | `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...` |
| `final_url` | type_alias | `include/http_cache.h:43` | `typedef struct hc_meta { char final_url[HC_URL_MAX];` |
| `hc_body_free` | function | `include/http_cache.h:78` | `void hc_body_free(uint8_t *body, size_t len);` |
| `hc_class` | enum | `include/http_cache.h:38` | `` |
| `hc_clear` | function | `include/http_cache.h:84` | `void hc_clear(hc_store *s);` |
| `hc_close` | function | `include/http_cache.h:72` | `void hc_close(hc_store *s);` |
| `hc_lifetime` | function | `include/http_cache.h:63` | `long hc_lifetime(const hc_meta *m);` |
| `hc_meta` | struct | `include/http_cache.h:44` | `` |
| `hc_parse_http_date` | function | `include/http_cache.h:56` | `time_t hc_parse_http_date(const char *s);` |
| `hc_status` | enum | `include/http_cache.h:28` | `` |
| `hc_store` | type_alias | `include/http_cache.h:66` | `typedef struct hc_store hc_store;` |
| `FREEDOM_IDENTITY_H` | macro | `include/identity.h:2` | `#define FREEDOM_IDENTITY_H` |
| `IDN_GEO_ACC_MAX` | macro | `include/identity.h:22` | `#define IDN_GEO_ACC_MAX` |
| `IDN_GEO_ACC_MIN` | macro | `include/identity.h:21` | `#define IDN_GEO_ACC_MIN` |
| `IDN_LANG_MAX` | macro | `include/identity.h:17` | `#define IDN_LANG_MAX` |
| `IDN_LANG_TAGS_MAX` | macro | `include/identity.h:18` | `#define IDN_LANG_TAGS_MAX` |
| `IDN_SERIAL_MAX` | macro | `include/identity.h:19` | `#define IDN_SERIAL_MAX` |
| `IDN_UA_MAX` | macro | `include/identity.h:16` | `#define IDN_UA_MAX` |
| `idn_accept_language` | function | `include/identity.h:62` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);` |
| `idn_apply_query` | function | `include/identity.h:74` | `unsigned idn_apply_query(idn_config *c, const char *query);` |
| `idn_clear_geo` | function | `include/identity.h:58` | `void idn_clear_geo(idn_config *c);` |
| `idn_config` | struct | `include/identity.h:36` | `` |
| `idn_defaults` | function | `include/identity.h:49` | `void idn_defaults(idn_config *c);` |
| `idn_geo_mode` | enum | `include/identity.h:24` | `` |
| `idn_is_default` | function | `include/identity.h:52` | `int idn_is_default(const idn_config *c);` |
| `idn_parse` | function | `include/identity.h:71` | `void idn_parse(idn_config *c, const char *text);` |
| `idn_primary_language` | function | `include/identity.h:63` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);` |
| `idn_serialize` | function | `include/identity.h:67` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap);` |
| `idn_set_geo` | function | `include/identity.h:57` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);` |
| `idn_set_languages` | function | `include/identity.h:56` | `int idn_set_languages(idn_config *c, const char *list);` |
| `idn_set_user_agent` | function | `include/identity.h:55` | `int idn_set_user_agent(idn_config *c, const char *ua);` |
| `idn_user_agent` | function | `include/identity.h:61` | `const char *idn_user_agent(const idn_config *c);` |
| `user_agent` | type_alias | `include/identity.h:35` | `typedef struct idn_config { char user_agent[IDN_UA_MAX];` |
| `FREEDOM_IMAGE_DECODE_H` | macro | `include/image_decode.h:2` | `#define FREEDOM_IMAGE_DECODE_H` |
| `IMG_MAX_DIM` | macro | `include/image_decode.h:71` | `#define IMG_MAX_DIM` |
| `IMG_MAX_PIXELS` | macro | `include/image_decode.h:72` | `#define IMG_MAX_PIXELS` |
| `IMG_MAX_SCALE` | macro | `include/image_decode.h:67` | `#define IMG_MAX_SCALE` |
| `decode` | function | `include/image_decode.h:98` | `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...` |
| `guards` | function | `include/image_decode.h:25` | `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...` |
| `img_dimensions_ok` | function | `include/image_decode.h:84` | `int img_dimensions_ok(uint32_t w, uint32_t h);` |
| `img_format` | enum | `include/image_decode.h:33` | `` |
| `img_format_name` | function | `include/image_decode.h:130` | `const char *img_format_name(img_format f);` |
| `img_pixels` | struct | `include/image_decode.h:56` | `` |
| `img_pixels_free` | function | `include/image_decode.h:127` | `void img_pixels_free(img_pixels *p);` |
| `img_status` | enum | `include/image_decode.h:41` | `` |
| `inputs` | function | `include/image_decode.h:87` | `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...` |
| `width` | type_alias | `include/image_decode.h:56` | `typedef struct img_pixels { uint32_t width;` |
| `FREEDOM_IMAGE_LOADER_H` | macro | `include/image_loader.h:6` | `#define FREEDOM_IMAGE_LOADER_H` |
| `IL_MAX_PENDING` | macro | `include/image_loader.h:17` | `#define IL_MAX_PENDING` |
| `il_close` | function | `include/image_loader.h:37` | `void il_close(il_loader *l);` |
| `il_loader` | type_alias | `include/image_loader.h:18` | `typedef struct il_loader il_loader;` |
| `il_new` | function | `include/image_loader.h:30` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);` |
| `il_request` | function | `include/image_loader.h:33` | `int il_request(il_loader *l, const char *href);` |
| `il_result` | struct | `include/image_loader.h:22` | `` |
| `il_result_free` | function | `include/image_loader.h:38` | `void il_result_free(il_result *r);` |
| `il_uid` | function | `include/image_loader.h:34` | `uint64_t il_uid(const il_loader *l);` |
| `uid` | type_alias | `include/image_loader.h:22` | `typedef struct il_result { uint64_t uid;` |
| `FREEDOM_IMG_MEMO_H` | macro | `include/img_memo.h:2` | `#define FREEDOM_IMG_MEMO_H` |
| `IMC_KEY_MAX` | macro | `include/img_memo.h:15` | `#define IMC_KEY_MAX` |
| `imc_bytes` | function | `include/img_memo.h:32` | `size_t imc_bytes(const imc_cache *c);` |
| `imc_cache` | type_alias | `include/img_memo.h:18` | `typedef struct imc_cache imc_cache;` |
| `imc_clear` | function | `include/img_memo.h:23` | `void imc_clear(imc_cache *c);` |
| `imc_count` | function | `include/img_memo.h:31` | `size_t imc_count(const imc_cache *c);` |
| `imc_free` | function | `include/img_memo.h:22` | `void imc_free(imc_cache *c);` |
| `imc_get` | function | `include/img_memo.h:26` | `void *imc_get(imc_cache *c, const char *key, int *w, int *h);` |
| `imc_new` | function | `include/img_memo.h:21` | `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);` |
| `imc_put` | function | `include/img_memo.h:29` | `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);` |
| `FREEDOM_IMPORT_MAP_H` | macro | `include/import_map.h:2` | `#define FREEDOM_IMPORT_MAP_H` |
| `IM_MAX_ENTRIES` | macro | `include/import_map.h:18` | `#define IM_MAX_ENTRIES` |
| `IM_MAX_SCOPES` | macro | `include/import_map.h:19` | `#define IM_MAX_SCOPES` |
| `IM_MAX_TEXT` | macro | `include/import_map.h:17` | `#define IM_MAX_TEXT` |
| `algorithm` | function | `include/import_map.h:13` | `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...` |
| `im_count` | function | `include/import_map.h:37` | `size_t im_count(const im_map *m);` |
| `im_free` | function | `include/import_map.h:40` | `void im_free(im_map *m);` |
| `im_map` | type_alias | `include/import_map.h:23` | `typedef struct im_map im_map;` |
| `im_resolve` | function | `include/import_map.h:33` | `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...` |
| `map` | function | `include/import_map.h:28` | `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...` |
| `FREEDOM_INPUT_QUEUE_H` | macro | `include/input_queue.h:6` | `#define FREEDOM_INPUT_QUEUE_H` |
| `IQ_KEPT_MAX` | macro | `include/input_queue.h:16` | `#define IQ_KEPT_MAX` |
| `IQ_MAX` | macro | `include/input_queue.h:14` | `#define IQ_MAX` |
| `IQ_MAX_BYTES` | macro | `include/input_queue.h:15` | `#define IQ_MAX_BYTES` |
| `IQ_T_DOWN` | macro | `include/input_queue.h:22` | `#define IQ_T_DOWN` |
| `IQ_T_MOVE` | macro | `include/input_queue.h:19` | `#define IQ_T_MOVE` |
| `IQ_T_OUT` | macro | `include/input_queue.h:21` | `#define IQ_T_OUT` |
| `IQ_T_OVER` | macro | `include/input_queue.h:20` | `#define IQ_T_OVER` |
| `IQ_T_UP` | macro | `include/input_queue.h:23` | `#define IQ_T_UP` |
| `iq_clear` | function | `include/input_queue.h:62` | `void iq_clear(iq_queue *q);` |
| `iq_has_text` | function | `include/input_queue.h:59` | `int iq_has_text(const iq_queue *q, int node);` |
| `iq_hold` | function | `include/input_queue.h:65` | `void iq_hold(iq_queue *q);` |
| `iq_item` | struct | `include/input_queue.h:27` | `` |
| `iq_item_free` | function | `include/input_queue.h:52` | `void iq_item_free(iq_item *it);` |
| `iq_item_init` | function | `include/input_queue.h:51` | `void iq_item_init(iq_item *it, iq_kind kind, int node);` |
| `iq_kind` | enum | `include/input_queue.h:25` | `` |
| `iq_pop` | function | `include/input_queue.h:57` | `int iq_pop(iq_queue *q, iq_item *out);` |
| `iq_push` | function | `include/input_queue.h:55` | `int iq_push(iq_queue *q, iq_item *it);` |
| `iq_queue` | struct | `include/input_queue.h:43` | `` |
| `iq_release` | function | `include/input_queue.h:68` | `int iq_release(iq_queue *q, iq_item *up);` |
| `iq_take_key` | function | `include/input_queue.h:61` | `unsigned iq_take_key(iq_queue *q);` |
| `kind` | type_alias | `include/input_queue.h:26` | `typedef struct iq_item { iq_kind kind;` |
| `FREEDOM_INTERP_H` | macro | `include/interp.h:2` | `#define FREEDOM_INTERP_H` |
| `IP_ITERATION_INFINITE` | macro | `include/interp.h:85` | `#define IP_ITERATION_INFINITE` |
| `IP_MAX_KEYFRAMES` | macro | `include/interp.h:68` | `#define IP_MAX_KEYFRAMES` |
| `ip_anim` | struct | `include/interp.h:101` | `` |
| `ip_anim_current` | function | `include/interp.h:131` | `double ip_anim_current(const ip_anim *a);` |
| `ip_anim_done` | function | `include/interp.h:134` | `int ip_anim_done(const ip_anim *a);` |
| `ip_anim_init` | function | `include/interp.h:121` | `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease, const ip_keyframe *kf, int n_kf, double...` |
| `ip_anim_tick` | function | `include/interp.h:128` | `int ip_anim_tick(ip_anim *a, double dt_ms);` |
| `ip_direction` | enum | `include/interp.h:87` | `` |
| `ip_ease` | function | `include/interp.h:48` | `double ip_ease(double t, const ip_ease_fn *fn);` |
| `ip_ease_fn` | struct | `include/interp.h:38` | `` |
| `ip_easing` | enum | `include/interp.h:25` | `` |
| `ip_fill_mode` | enum | `include/interp.h:94` | `` |
| `ip_interp` | function | `include/interp.h:62` | `double ip_interp(ip_val_kind kind, double a, double b, double t);` |
| `ip_keyframe` | struct | `include/interp.h:70` | `` |
| `ip_kf_interp` | function | `include/interp.h:78` | `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf, int n_kf, double pct);` |
| `ip_lerp` | function | `include/interp.h:60` | `double ip_lerp(double a, double b, double t);` |
| `ip_lerp_color` | function | `include/interp.h:61` | `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t);` |
| `ip_val_kind` | enum | `include/interp.h:54` | `` |
| `kind` | type_alias | `include/interp.h:37` | `typedef struct ip_ease_fn { ip_easing kind;` |
| `pct` | type_alias | `include/interp.h:69` | `typedef struct ip_keyframe { double pct;` |
| `val_kind` | type_alias | `include/interp.h:100` | `typedef struct ip_anim { ip_val_kind val_kind;` |
| `FREEDOM_JS_ADOPT_H` | macro | `include/js_adopt.h:9` | `#define FREEDOM_JS_ADOPT_H` |
| `JAD_MAX_BYTES` | macro | `include/js_adopt.h:16` | `#define JAD_MAX_BYTES` |
| `change` | function | `include/js_adopt.h:23` | `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...` |
| `jad_install` | function | `include/js_adopt.h:19` | `int jad_install(js_context *ctx);` |
| `text` | function | `include/js_adopt.h:22` | `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);` |
| `FREEDOM_JS_CANVAS_H` | macro | `include/js_canvas.h:2` | `#define FREEDOM_JS_CANVAS_H` |
| `jc_canvas_pixels` | function | `include/js_canvas.h:28` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);` |
| `jc_take_dirty` | function | `include/js_canvas.h:23` | `int jc_take_dirty(js_context *ctx);` |
| `FREEDOM_JS_CRYPTO_H` | macro | `include/js_crypto.h:3` | `#define FREEDOM_JS_CRYPTO_H` |
| `digest` | function | `include/js_crypto.h:10` | `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...` |
| `FREEDOM_JS_CSSOM_H` | macro | `include/js_cssom.h:3` | `#define FREEDOM_JS_CSSOM_H` |
| `jcso_install` | function | `include/js_cssom.h:14` | `int jcso_install(js_context *ctx);` |
| `FREEDOM_JS_DOC_ALL_H` | macro | `include/js_doc_all.h:3` | `#define FREEDOM_JS_DOC_ALL_H` |
| `prototypes` | function | `include/js_doc_all.h:8` | `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);` |
| `FREEDOM_JS_DOM_H` | macro | `include/js_dom.h:2` | `#define FREEDOM_JS_DOM_H` |
| `JD_IFRAME_TRACK_MAX` | macro | `include/js_dom.h:40` | `#define JD_IFRAME_TRACK_MAX` |
| `JD_REPL_CSS_MAX` | macro | `include/js_dom.h:86` | `#define JD_REPL_CSS_MAX` |
| `URLs` | function | `include/js_dom.h:249` | `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...` |
| `getComputedStyle` | function | `include/js_dom.h:115` | `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...` |
| `global` | function | `include/js_dom.h:80` | `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...` |
| `host` | function | `include/js_dom.h:181` | `* for a trusted host (allow.conf AND js.conf);` |
| `is` | function | `include/js_dom.h:139` | `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...` |
| `jd_click_state` | type_alias | `include/js_dom.h:35` | `typedef struct jd_click_state jd_click_state;` |
| `jd_click_state_free` | function | `include/js_dom.h:125` | `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);` |
| `jd_fire_mouse_event` | function | `include/js_dom.h:174` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...` |
| `jd_fire_submit_from` | function | `include/js_dom.h:151` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` |
| `jd_flush_custom_elements` | function | `include/js_dom.h:274` | `void jd_flush_custom_elements(js_context *ctx);` |
| `jd_get_cookies` | function | `include/js_dom.h:192` | `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz);` |
| `jd_iframe_track` | struct | `include/js_dom.h:41` | `` |
| `jd_install_repl_api` | function | `include/js_dom.h:89` | `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...` |
| `jd_opaque` | struct | `include/js_dom.h:46` | `` |
| `jd_process_iframes` | function | `include/js_dom.h:242` | `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...` |
| `jd_status` | enum | `include/js_dom.h:25` | `` |
| `jd_video_from_scripts` | function | `include/js_dom.h:263` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` |
| `opaque` | function | `include/js_dom.h:73` | `* the engine runtime opaque (unreachable from script);` |
| `out_status` | function | `include/js_dom.h:200` | `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...` |
| `place` | function | `include/js_dom.h:94` | `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...` |
| `preventDefault` | function | `include/js_dom.h:144` | `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...` |
| `processed` | type_alias | `include/js_dom.h:41` | `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];` |
| `run` | function | `include/js_dom.h:134` | `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...` |
| `FREEDOM_JS_ENV_H` | macro | `include/js_env.h:2` | `#define FREEDOM_JS_ENV_H` |
| `JE_READBACK_EXACT` | macro | `include/js_env.h:59` | `#define JE_READBACK_EXACT` |
| `je_status` | enum | `include/js_env.h:27` | `` |
| `poisoned` | function | `include/js_env.h:49` | `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...` |
| `FREEDOM_JS_EVENT_MODEL_H` | macro | `include/js_event_model.h:3` | `#define FREEDOM_JS_EVENT_MODEL_H` |
| `jev_install` | function | `include/js_event_model.h:10` | `int jev_install(js_context *ctx);` |
| `AbortController` | function | `include/js_event_target.h:10` | `* AbortController (spec/js_event_target.md). */ #include "js_sandbox.h" /* After jev_install, before the DOM shims...` |
| `FREEDOM_JS_EVENT_TARGET_H` | macro | `include/js_event_target.h:2` | `#define FREEDOM_JS_EVENT_TARGET_H` |
| `FREEDOM_JS_EXT_H` | macro | `include/js_ext.h:2` | `#define FREEDOM_JS_EXT_H` |
| `JX_MAX_LISTEN` | macro | `include/js_ext.h:23` | `#define JX_MAX_LISTEN` |
| `JX_MAX_MSG` | macro | `include/js_ext.h:24` | `#define JX_MAX_MSG` |
| `JX_MAX_PENDING` | macro | `include/js_ext.h:21` | `#define JX_MAX_PENDING` |
| `JX_MAX_PENDING_BYTES` | macro | `include/js_ext.h:22` | `#define JX_MAX_PENDING_BYTES` |
| `JX_MAX_QUEUE` | macro | `include/js_ext.h:19` | `#define JX_MAX_QUEUE` |
| `JX_MAX_QUEUE_BYTES` | macro | `include/js_ext.h:20` | `#define JX_MAX_QUEUE_BYTES` |
| `JX_NAME_LEN` | macro | `include/js_ext.h:18` | `#define JX_NAME_LEN` |
| `ch` | function | `include/js_ext.h:46` | `* ch(string) queues one message (false past the bounds);` |
| `ext` | type_alias | `include/js_ext.h:27` | `typedef struct jx_msg { uint16_t ext;` |
| `jx_msg` | struct | `include/js_ext.h:28` | `` |
| `jx_msgs_free` | function | `include/js_ext.h:58` | `void jx_msgs_free(jx_msg *m, size_t n);` |
| `jx_port` | type_alias | `include/js_ext.h:25` | `typedef struct jx_port jx_port;` |
| `jx_port_deliver` | function | `include/js_ext.h:62` | `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);` |
| `jx_port_free` | function | `include/js_ext.h:41` | `void jx_port_free(jx_port *p);` |
| `jx_port_new` | function | `include/js_ext.h:35` | `jx_port *jx_port_new(js_context *ctx);` |
| `jx_port_push` | function | `include/js_ext.h:53` | `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);` |
| `jx_port_seq` | function | `include/js_ext.h:39` | `int32_t jx_port_seq(const jx_port *p);` |
| `jx_port_set_seq` | function | `include/js_ext.h:40` | `void jx_port_set_seq(jx_port *p, int32_t seq);` |
| `jx_port_take` | function | `include/js_ext.h:57` | `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);` |
| `FREEDOM_JS_GEOM_H` | macro | `include/js_geom.h:2` | `#define FREEDOM_JS_GEOM_H` |
| `JG_BOX` | macro | `include/js_geom.h:30` | `#define JG_BOX` |
| `JG_COORD_MAX` | macro | `include/js_geom.h:26` | `#define JG_COORD_MAX` |
| `JG_HEADER_N` | macro | `include/js_geom.h:27` | `#define JG_HEADER_N` |
| `JG_MAX_DEPTH` | macro | `include/js_geom.h:25` | `#define JG_MAX_DEPTH` |
| `JG_MAX_RECTS` | macro | `include/js_geom.h:24` | `#define JG_MAX_RECTS` |
| `JG_OOF` | macro | `include/js_geom.h:31` | `#define JG_OOF` |
| `JG_RECT_N` | macro | `include/js_geom.h:28` | `#define JG_RECT_N` |
| `jg_add` | function | `include/js_geom.h:57` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);` |
| `jg_add_box` | function | `include/js_geom.h:60` | `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);` |
| `jg_aggregate` | function | `include/js_geom.h:75` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);` |
| `jg_decode` | function | `include/js_geom.h:87` | `int jg_decode(const int32_t *in, size_t n, jg_table *out);` |
| `jg_encode` | function | `include/js_geom.h:81` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap);` |
| `jg_find` | function | `include/js_geom.h:67` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node);` |
| `jg_finish` | function | `include/js_geom.h:64` | `int jg_finish(jg_table *t);` |
| `jg_free` | function | `include/js_geom.h:52` | `void jg_free(jg_table *t);` |
| `jg_hash` | function | `include/js_geom.h:90` | `uint64_t jg_hash(const jg_table *t);` |
| `jg_init` | function | `include/js_geom.h:49` | `void jg_init(jg_table *t);` |
| `jg_rect` | struct | `include/js_geom.h:33` | `` |
| `jg_table` | struct | `include/js_geom.h:40` | `` |
| `jg_wire_len` | function | `include/js_geom.h:78` | `size_t jg_wire_len(const jg_table *t);` |
| `node` | type_alias | `include/js_geom.h:32` | `typedef struct jg_rect { dom_node_id node;` |
| `FREEDOM_JS_IDL_H` | macro | `include/js_idl.h:3` | `#define FREEDOM_JS_IDL_H` |
| `jid_finish` | function | `include/js_idl.h:13` | `int jid_finish(js_context *ctx);` |
| `jid_install` | function | `include/js_idl.h:9` | `int jid_install(js_context *ctx);` |
| `FREEDOM_JS_INNER_TEXT_H` | macro | `include/js_inner_text.h:3` | `#define FREEDOM_JS_INNER_TEXT_H` |
| `jit_install` | function | `include/js_inner_text.h:8` | `int jit_install(js_context *ctx);` |
| `FREEDOM_JS_INTL_H` | macro | `include/js_intl.h:6` | `#define FREEDOM_JS_INTL_H` |
| `ji_install` | function | `include/js_intl.h:16` | `int ji_install(js_context *ctx);` |
| `FREEDOM_JS_LINK_H` | macro | `include/js_link.h:2` | `#define FREEDOM_JS_LINK_H` |
| `accepted` | function | `include/js_link.h:20` | `* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int...` |
| `jl_fire` | function | `include/js_link.h:32` | `int jl_fire(js_context *ctx, dom_node_id h, int ok);` |
| `jl_start` | function | `include/js_link.h:29` | `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);` |
| `FREEDOM_JS_LOCATION_H` | macro | `include/js_location.h:2` | `#define FREEDOM_JS_LOCATION_H` |
| `JD_HIST_MAX` | macro | `include/js_location.h:31` | `#define JD_HIST_MAX` |
| `JD_SCROLL_N` | macro | `include/js_location.h:51` | `#define JD_SCROLL_N` |
| `acting` | function | `include/js_location.h:66` | `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...` |
| `jd_pop_state` | function | `include/js_location.h:44` | `int jd_pop_state(js_context *ctx, int index);` |
| `jd_take_history` | function | `include/js_location.h:38` | `char *jd_take_history(js_context *ctx, int *go);` |
| `kind` | function | `include/js_location.h:48` | `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...` |
| `reads` | function | `include/js_location.h:25` | `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...` |
| `url` | function | `include/js_location.h:55` | `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...` |
| `FREEDOM_JS_MEDIA_H` | macro | `include/js_media.h:2` | `#define FREEDOM_JS_MEDIA_H` |
| `NULL` | function | `include/js_media.h:25` | `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...` |
| `FREEDOM_JS_MSE_H` | macro | `include/js_mse.h:2` | `#define FREEDOM_JS_MSE_H` |
| `here` | function | `include/js_mse.h:10` | `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...` |
| `jme_state` | type_alias | `include/js_mse.h:21` | `typedef struct jme_state jme_state;` |
| `jme_state_free` | function | `include/js_mse.h:23` | `void jme_state_free(jme_state *s);` |
| `jme_state_new` | function | `include/js_mse.h:22` | `jme_state *jme_state_new(jme_request_fn fn, void *ctx);` |
| `FREEDOM_JS_NATIVE_H` | macro | `include/js_native.h:12` | `#define FREEDOM_JS_NATIVE_H` |
| `failure` | function | `include/js_native.h:22` | `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);` |
| `FREEDOM_JS_POLICY_H` | macro | `include/js_policy.h:2` | `#define FREEDOM_JS_POLICY_H` |
| `allowlist` | function | `include/js_policy.h:34` | `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...` |
| `jsp_mode` | enum | `include/js_policy.h:27` | `` |
| `jsp_mode_str` | function | `include/js_policy.h:64` | `const char *jsp_mode_str(jsp_mode mode);` |
| `jsp_present_trusted` | function | `include/js_policy.h:54` | `bool jsp_present_trusted(int host_allowlisted);` |
| `jsp_trusted` | function | `include/js_policy.h:45` | `bool jsp_trusted(bool js_enabled, int host_allowlisted);` |
| `membership` | function | `include/js_policy.h:16` | `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...` |
| `FREEDOM_JS_REFLECT_H` | macro | `include/js_reflect.h:2` | `#define FREEDOM_JS_REFLECT_H` |
| `jrf_install` | function | `include/js_reflect.h:13` | `int jrf_install(js_context *ctx);` |
| `jrf_install_navigator` | function | `include/js_reflect.h:17` | `int jrf_install_navigator(js_context *ctx);` |
| `FREEDOM_JS_SANDBOX_H` | macro | `include/js_sandbox.h:2` | `#define FREEDOM_JS_SANDBOX_H` |
| `JS_DEFAULT_MAX_SOURCE` | macro | `include/js_sandbox.h:66` | `#define JS_DEFAULT_MAX_SOURCE` |
| `JS_DEFAULT_MEM_LIMIT` | macro | `include/js_sandbox.h:67` | `#define JS_DEFAULT_MEM_LIMIT` |
| `JS_DEFAULT_STACK_LIMIT` | macro | `include/js_sandbox.h:70` | `#define JS_DEFAULT_STACK_LIMIT` |
| `JS_DEFAULT_TIME_BUDGET` | macro | `include/js_sandbox.h:71` | `#define JS_DEFAULT_TIME_BUDGET` |
| `JS_LOC_FILE_MAX` | macro | `include/js_sandbox.h:64` | `#define JS_LOC_FILE_MAX` |
| `JS_MAX_STACK_LIMIT` | macro | `include/js_sandbox.h:69` | `#define JS_MAX_STACK_LIMIT` |
| `JS_MIN_STACK_LIMIT` | macro | `include/js_sandbox.h:68` | `#define JS_MIN_STACK_LIMIT` |
| `JS_MODULE_BYTES_MAX` | macro | `include/js_sandbox.h:126` | `#define JS_MODULE_BYTES_MAX` |
| `JS_MODULE_MAX` | macro | `include/js_sandbox.h:125` | `#define JS_MODULE_MAX` |
| `JS_PROFILE_PERIOD_MS` | macro | `include/js_sandbox.h:181` | `#define JS_PROFILE_PERIOD_MS` |
| `JS_REALM_MAX` | macro | `include/js_sandbox.h:231` | `#define JS_REALM_MAX` |
| `JS_REJECT_MAX` | macro | `include/js_sandbox.h:234` | `#define JS_REJECT_MAX` |
| `JS_THROW_SLOTS` | macro | `include/js_sandbox.h:190` | `#define JS_THROW_SLOTS` |
| `global` | function | `include/js_sandbox.h:197` | `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...` |
| `handle` | function | `include/js_sandbox.h:214` | `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....` |
| `js_context` | type_alias | `include/js_sandbox.h:47` | `typedef struct js_context js_context;` |
| `js_context_free` | function | `include/js_sandbox.h:96` | `void js_context_free(js_context *ctx);` |
| `js_limits` | struct | `include/js_sandbox.h:39` | `` |
| `js_loc_from_stack` | function | `include/js_sandbox.h:161` | `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);` |
| `js_prime_stack_limit` | function | `include/js_sandbox.h:79` | `void js_prime_stack_limit(void);` |
| `js_profile_enable` | function | `include/js_sandbox.h:182` | `void js_profile_enable(js_context *ctx);` |
| `js_profile_report` | function | `include/js_sandbox.h:183` | `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);` |
| `js_pump_jobs` | function | `include/js_sandbox.h:211` | `int js_pump_jobs(js_context *ctx, int max_jobs);` |
| `js_result` | struct | `include/js_sandbox.h:49` | `` |
| `js_result_free` | function | `include/js_sandbox.h:203` | `void js_result_free(js_result *res);` |
| `js_set_current_script` | function | `include/js_sandbox.h:223` | `void js_set_current_script(js_context *ctx, const char *src, const char *type);` |
| `js_set_module_host` | function | `include/js_sandbox.h:139` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` |
| `js_set_time_budget` | function | `include/js_sandbox.h:174` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` |
| `js_stack_limit_for` | function | `include/js_sandbox.h:75` | `size_t js_stack_limit_for(size_t soft_stack);` |
| `js_status` | enum | `include/js_sandbox.h:24` | `` |
| `js_task_begin` | function | `include/js_sandbox.h:167` | `void js_task_begin(js_context *ctx);` |
| `js_throws_report` | function | `include/js_sandbox.h:192` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);` |
| `loaded` | function | `include/js_sandbox.h:134` | `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...` |
| `max_source_bytes` | type_alias | `include/js_sandbox.h:39` | `typedef struct js_limits { size_t max_source_bytes;` |
| `out` | function | `include/js_sandbox.h:179` | `* into out (NUL-terminated, truncated at cap);` |
| `silently` | function | `include/js_sandbox.h:187` | `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...` |
| `status` | type_alias | `include/js_sandbox.h:48` | `typedef struct js_result { js_status status;` |
| `FREEDOM_JS_TRUSTED_H` | macro | `include/js_trusted.h:2` | `#define FREEDOM_JS_TRUSTED_H` |
| `JT_WS_MAX` | macro | `include/js_trusted.h:51` | `#define JT_WS_MAX` |
| `JT_WS_MAX_BYTES` | macro | `include/js_trusted.h:53` | `#define JT_WS_MAX_BYTES` |
| `JT_WS_MAX_OPS` | macro | `include/js_trusted.h:52` | `#define JT_WS_MAX_OPS` |
| `jt_take_opens` | function | `include/js_trusted.h:47` | `char *jt_take_opens(js_context *ctx);` |
| `jt_take_storage` | function | `include/js_trusted.h:128` | `int jt_take_storage(js_context *ctx, char **out, size_t *len);` |
| `jt_take_ws` | function | `include/js_trusted.h:110` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` |
| `jt_ws_event` | function | `include/js_trusted.h:116` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `jt_ws_event_kind` | enum | `include/js_trusted.h:82` | `` |
| `jt_ws_kind` | enum | `include/js_trusted.h:55` | `` |
| `jt_ws_op` | struct | `include/js_trusted.h:75` | `` |
| `jt_ws_ops_free` | function | `include/js_trusted.h:111` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n);` |
| `kind` | type_alias | `include/js_trusted.h:74` | `typedef struct jt_ws_op { int kind;` |
| `null` | function | `include/js_trusted.h:24` | `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...` |
| `parent` | function | `include/js_trusted.h:104` | `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);` |
| `realm` | function | `include/js_trusted.h:131` | `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...` |
| `scripts` | function | `include/js_trusted.h:42` | `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...` |
| `FREEDOM_JS_URL_H` | macro | `include/js_url.h:3` | `#define FREEDOM_JS_URL_H` |
| `ju_install` | function | `include/js_url.h:8` | `int ju_install(js_context *ctx);` |
| `FREEDOM_JS_WASM_H` | macro | `include/js_wasm.h:2` | `#define FREEDOM_JS_WASM_H` |
| `page` | function | `include/js_wasm.h:12` | `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...` |
| `FREEDOM_JS_WEBAUTHN_H` | macro | `include/js_webauthn.h:3` | `#define FREEDOM_JS_WEBAUTHN_H` |
| `jwa_install` | function | `include/js_webauthn.h:13` | `int jwa_install(js_context *ctx);` |
| `FREEDOM_JS_WEBGL_H` | macro | `include/js_webgl.h:2` | `#define FREEDOM_JS_WEBGL_H` |
| `FREEDOM_JSON_LITE_H` | macro | `include/json_lite.h:2` | `#define FREEDOM_JSON_LITE_H` |
| `JSL_COMMENTS` | macro | `include/json_lite.h:28` | `#define JSL_COMMENTS` |
| `JSL_LARGE` | macro | `include/json_lite.h:29` | `#define JSL_LARGE` |
| `JSL_MAX_DEPTH` | macro | `include/json_lite.h:21` | `#define JSL_MAX_DEPTH` |
| `JSL_MAX_NODES` | macro | `include/json_lite.h:19` | `#define JSL_MAX_NODES` |
| `JSL_MAX_NODES_LARGE` | macro | `include/json_lite.h:20` | `#define JSL_MAX_NODES_LARGE` |
| `JSL_MAX_TEXT` | macro | `include/json_lite.h:18` | `#define JSL_MAX_TEXT` |
| `expression` | function | `include/json_lite.h:74` | `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...` |
| `jsl_at` | function | `include/json_lite.h:53` | `int jsl_at(const jsl_doc *d, int node, size_t i);` |
| `jsl_doc` | type_alias | `include/json_lite.h:30` | `typedef struct jsl_doc jsl_doc;` |
| `jsl_first` | function | `include/json_lite.h:57` | `int jsl_first(const jsl_doc *d, int node);` |
| `jsl_free` | function | `include/json_lite.h:79` | `void jsl_free(jsl_doc *d);` |
| `jsl_get` | function | `include/json_lite.h:68` | `int jsl_get(const jsl_doc *d, int node, const char *key);` |
| `jsl_get_str` | function | `include/json_lite.h:71` | `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);` |
| `jsl_key_at` | function | `include/json_lite.h:61` | `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);` |
| `jsl_key_of` | function | `include/json_lite.h:65` | `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);` |
| `jsl_len` | function | `include/json_lite.h:50` | `size_t jsl_len(const jsl_doc *d, int node);` |
| `jsl_next` | function | `include/json_lite.h:58` | `int jsl_next(const jsl_doc *d, int child);` |
| `jsl_num` | function | `include/json_lite.h:47` | `double jsl_num(const jsl_doc *d, int node);` |
| `jsl_parse` | function | `include/json_lite.h:35` | `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);` |
| `jsl_root` | function | `include/json_lite.h:38` | `int jsl_root(const jsl_doc *d);` |
| `jsl_str` | function | `include/json_lite.h:44` | `const char *jsl_str(const jsl_doc *d, int node, size_t *len);` |
| `FREEDOM_LAZY_LOAD_H` | macro | `include/lazy_load.h:2` | `#define FREEDOM_LAZY_LOAD_H` |
| `FREEDOM_LINK_NAV_H` | macro | `include/link_nav.h:2` | `#define FREEDOM_LINK_NAV_H` |
| `LN_MAX_FRAGMENT` | macro | `include/link_nav.h:38` | `#define LN_MAX_FRAGMENT` |
| `LN_MAX_TARGET` | macro | `include/link_nav.h:33` | `#define LN_MAX_TARGET` |
| `action` | type_alias | `include/link_nav.h:61` | `typedef struct ln_result { ln_action action;` |
| `dropped` | function | `include/link_nav.h:36` | `* A longer fragment is dropped (stored as "");` |
| `ln_action` | enum | `include/link_nav.h:40` | `` |
| `ln_block_reason` | enum | `include/link_nav.h:54` | `` |
| `ln_block_reason_text` | function | `include/link_nav.h:85` | `const char *ln_block_reason_text(ln_block_reason reason);` |
| `ln_result` | struct | `include/link_nav.h:62` | `` |
| `ln_status` | enum | `include/link_nav.h:70` | `` |
| `ln_target_kind` | enum | `include/link_nav.h:46` | `` |
| `FREEDOM_LINK_PREVIEW_H` | macro | `include/link_preview.h:2` | `#define FREEDOM_LINK_PREVIEW_H` |
| `LP_TEXT_MAX` | macro | `include/link_preview.h:21` | `#define LP_TEXT_MAX` |
| `kind` | type_alias | `include/link_preview.h:28` | `typedef struct lp_preview { lp_kind kind;` |
| `lp_kind` | enum | `include/link_preview.h:23` | `` |
| `lp_preview` | struct | `include/link_preview.h:29` | `` |
| `lp_status` | enum | `include/link_preview.h:36` | `` |
| `FREEDOM_LINK_SHEETS_H` | macro | `include/link_sheets.h:2` | `#define FREEDOM_LINK_SHEETS_H` |
| `LKS_MAX` | macro | `include/link_sheets.h:16` | `#define LKS_MAX` |
| `id` | type_alias | `include/link_sheets.h:32` | `typedef struct lks_entry { uint32_t id;` |
| `lks_applies` | function | `include/link_sheets.h:67` | `int lks_applies(const lks_entry *e);` |
| `lks_at` | function | `include/link_sheets.h:57` | `const lks_entry *lks_at(const lks_set *s, size_t i);` |
| `lks_count` | function | `include/link_sheets.h:56` | `size_t lks_count(const lks_set *s);` |
| `lks_deliver` | function | `include/link_sheets.h:64` | `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);` |
| `lks_entry` | struct | `include/link_sheets.h:33` | `` |
| `lks_free` | function | `include/link_sheets.h:48` | `void lks_free(lks_set *s);` |
| `lks_item` | struct | `include/link_sheets.h:25` | `` |
| `lks_new` | function | `include/link_sheets.h:47` | `lks_set *lks_new(void);` |
| `lks_set` | type_alias | `include/link_sheets.h:44` | `typedef struct lks_set lks_set;` |
| `lks_sync` | function | `include/link_sheets.h:53` | `int lks_sync(lks_set *s, const lks_item *items, size_t n);` |
| `lks_take_new` | function | `include/link_sheets.h:60` | `const lks_entry *lks_take_new(lks_set *s);` |
| `node` | type_alias | `include/link_sheets.h:25` | `typedef struct lks_item { uint32_t node;` |
| `FREEDOM_LOCAL_STORE_H` | macro | `include/local_store.h:2` | `#define FREEDOM_LOCAL_STORE_H` |
| `LS_HEADER_LEN` | macro | `include/local_store.h:30` | `#define LS_HEADER_LEN` |
| `LS_KEY_LEN` | macro | `include/local_store.h:26` | `#define LS_KEY_LEN` |
| `LS_MAX_PLAINTEXT` | macro | `include/local_store.h:32` | `#define LS_MAX_PLAINTEXT` |
| `LS_NONCE_LEN` | macro | `include/local_store.h:28` | `#define LS_NONCE_LEN` |
| `LS_OVERHEAD` | macro | `include/local_store.h:31` | `#define LS_OVERHEAD` |
| `LS_SALT_LEN` | macro | `include/local_store.h:27` | `#define LS_SALT_LEN` |
| `LS_TAG_LEN` | macro | `include/local_store.h:29` | `#define LS_TAG_LEN` |
| `ls_aead` | enum | `include/local_store.h:34` | `` |
| `ls_free` | function | `include/local_store.h:80` | `void ls_free(uint8_t *buf, size_t len);` |
| `ls_status` | enum | `include/local_store.h:39` | `` |
| `FREEDOM_MASK_CACHE_H` | macro | `include/mask_cache.h:2` | `#define FREEDOM_MASK_CACHE_H` |
| `h` | type_alias | `include/mask_cache.h:17` | `typedef struct mkc_key { int w, h;` |
| `mkc_bytes` | function | `include/mask_cache.h:48` | `size_t mkc_bytes(const mkc_cache *c);` |
| `mkc_cache` | type_alias | `include/mask_cache.h:24` | `typedef struct mkc_cache mkc_cache;` |
| `mkc_clear` | function | `include/mask_cache.h:35` | `void mkc_clear(mkc_cache *c);` |
| `mkc_count` | function | `include/mask_cache.h:49` | `size_t mkc_count(const mkc_cache *c);` |
| `mkc_free` | function | `include/mask_cache.h:32` | `void mkc_free(mkc_cache *c);` |
| `mkc_get` | function | `include/mask_cache.h:39` | `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);` |
| `mkc_key` | struct | `include/mask_cache.h:17` | `` |
| `mkc_new` | function | `include/mask_cache.h:29` | `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);` |
| `mkc_put` | function | `include/mask_cache.h:45` | `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);` |
| `FREEDOM_MEDIA_CONVERT_H` | macro | `include/media_convert.h:2` | `#define FREEDOM_MEDIA_CONVERT_H` |
| `MCV_MAX_CHANNELS` | macro | `include/media_convert.h:17` | `#define MCV_MAX_CHANNELS` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
