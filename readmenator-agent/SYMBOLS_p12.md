# Symbols (page 12 of 23)
Previous: [SYMBOLS_p11.md](SYMBOLS_p11.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `print_usage` | function | `src/freedom.c:56` | `static void print_usage(FILE *fp, const char *prog)` |
| `read_file` | function | `src/freedom.c:244` | `static char *read_file(const char *path, size_t *out_len)` |
| `render_page` | function | `src/freedom.c:724` | `static int render_page(const char *html, size_t len, const char *top_url,                        ...` |
| `run_dump_video` | function | `src/freedom.c:1305` | `static int run_dump_video(const char *url)` |
| `run_headless` | function | `src/freedom.c:1157` | `static int run_headless(const char *target)` |
| `sf_reason` | function | `src/freedom.c:1004` | `static const char *sf_reason(sf_status ss)` |
| `timings_dump` | function | `src/freedom.c:164` | `static void timings_dump(void)` |
| `timings_enabled` | function | `src/freedom.c:160` | `static int timings_enabled(void)` |
| `timings_ensure_init` | function | `src/freedom.c:156` | `static void timings_ensure_init(void)` |
| `user_impersonate_enabled` | function | `src/freedom.c:237` | `static int user_impersonate_enabled(void)` |
| `video_fetch_with_fallback` | function | `src/freedom.c:1194` | `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,                      ...` |
| `ANY` | macro | `src/gl_wire.c:109` | `#define ANY(v, ...)` |
| `any_of` | function | `src/gl_wire.c:105` | `static int any_of(uint32_t v, const uint32_t *set, size_t n)` |
| `arg_ok` | function | `src/gl_wire.c:155` | `static glw_status arg_ok(char k, uint32_t v)` |
| `blob_kind` | enum | `src/gl_wire.c:14` | `` |
| `blob_ok` | function | `src/gl_wire.c:219` | `static glw_status blob_ok(const glw_cmd *c)` |
| `feedback` | function | `src/gl_wire.c:115` | `* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);` |
| `glw_append` | function | `src/gl_wire.c:322` | `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,                      ...` |
| `glw_check` | function | `src/gl_wire.c:295` | `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)` |
| `glw_image_bytes` | function | `src/gl_wire.c:181` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)` |
| `glw_is_query` | function | `src/gl_wire.c:211` | `int glw_is_query(uint16_t op)` |
| `glw_next` | function | `src/gl_wire.c:245` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)` |
| `glw_read_hdr` | function | `src/gl_wire.c:280` | `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)` |
| `glw_reply_append` | function | `src/gl_wire.c:359` | `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...` |
| `glw_reply_next` | function | `src/gl_wire.c:343` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)` |
| `glw_uniform_comps` | function | `src/gl_wire.c:206` | `uint32_t glw_uniform_comps(uint32_t kind)` |
| `glw_write_hdr` | function | `src/gl_wire.c:291` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)` |
| `grow` | function | `src/gl_wire.c:311` | `static int grow(uint8_t **buf, size_t *cap, size_t need)` |
| `has_nul` | function | `src/gl_wire.c:213` | `static int has_nul(const uint8_t *b, uint32_t n)` |
| `in_set` | function | `src/gl_wire.c:112` | `static int in_set(char k, uint32_t v)` |
| `op_def` | struct | `src/gl_wire.c:16` | `` |
| `rd32` | function | `src/gl_wire.c:174` | `static uint32_t rd32(const uint8_t *p)` |
| `wr32` | function | `src/gl_wire.c:177` | `static void wr32(uint8_t *p, uint32_t v)` |
| `CREATE` | macro | `src/gpu_exec.c:308` | `#define CREATE(KIND, GEN)` |
| `DELETE` | macro | `src/gpu_exec.c:310` | `#define DELETE(KIND, DEL)` |
| `_POSIX_C_SOURCE` | macro | `src/gpu_exec.c:15` | `#define _POSIX_C_SOURCE` |
| `attribs_backed` | function | `src/gpu_exec.c:182` | `static int attribs_backed(gctx *c)` |
| `canvas_storage` | function | `src/gpu_exec.c:96` | `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)` |
| `ctx_free` | function | `src/gpu_exec.c:76` | `static void ctx_free(gpu_exec *x, gctx *c)` |
| `ctx_get` | function | `src/gpu_exec.c:123` | `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)` |
| `do_uniform` | function | `src/gpu_exec.c:200` | `static void do_uniform(gctx *c, const glw_cmd *m)` |
| `elements_backed` | function | `src/gpu_exec.c:193` | `static int elements_backed(gctx *c)` |
| `fbits` | function | `src/gpu_exec.c:163` | `static float fbits(uint32_t v)` |
| `fbo_target_bind` | function | `src/gpu_exec.c:275` | `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)` |
| `gctx` | struct | `src/gpu_exec.c:31` | `` |
| `gpu_exec` | struct | `src/gpu_exec.c:44` | `` |
| `gpu_exec_close` | function | `src/gpu_exec.c:88` | `void gpu_exec_close(gpu_exec *x)` |
| `gpu_exec_open` | function | `src/gpu_exec.c:57` | `gpu_exec *gpu_exec_open(void)` |
| `gpu_exec_run` | function | `src/gpu_exec.c:293` | `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)` |
| `has_ext` | function | `src/gpu_exec.c:49` | `static int has_ext(const char *list, const char *name)` |
| `live` | type_alias | `src/gpu_exec.c:30` | `typedef struct gctx { int live;` |
| `loc` | type_alias | `src/gpu_exec.c:28` | `typedef struct ulocation { GLint loc;` |
| `name_of` | function | `src/gpu_exec.c:233` | `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])` |
| `obj` | function | `src/gpu_exec.c:157` | `static GLuint obj(gctx *c, int k, uint32_t id)` |
| `present` | function | `src/gpu_exec.c:252` | `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)` |
| `process` | function | `src/gpu_exec.c:3` | `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...` |
| `raise_err` | function | `src/gpu_exec.c:154` | `static void raise_err(gctx *c, GLenum e)` |
| `read_rgba` | function | `src/gpu_exec.c:239` | `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)` |
| `reply` | function | `src/gpu_exec.c:165` | `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...` |
| `take_error` | function | `src/gpu_exec.c:286` | `static GLenum take_error(gctx *c)` |
| `ulocation` | struct | `src/gpu_exec.c:29` | `` |
| `_GNU_SOURCE` | macro | `src/gpu_proc.c:6` | `#define _GNU_SOURCE` |
| `confine` | function | `src/gpu_proc.c:52` | `static int confine(void)` |
| `denylist` | function | `src/gpu_proc.c:55` | `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();` |
| `gpu_client` | struct | `src/gpu_proc.c:108` | `` |
| `gpu_client_exec` | function | `src/gpu_proc.c:198` | `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,                     ...` |
| `gpu_client_free` | function | `src/gpu_proc.c:140` | `void gpu_client_free(gpu_client *g)` |
| `gpu_client_new` | function | `src/gpu_proc.c:115` | `gpu_client *gpu_client_new(const char *exe)` |
| `gpu_client_reset` | function | `src/gpu_proc.c:128` | `void gpu_client_reset(gpu_client *g)` |
| `gpu_proc_main` | function | `src/gpu_proc.c:75` | `void gpu_proc_main(int in_fd, int out_fd)` |
| `now_ms` | function | `src/gpu_proc.c:173` | `static int64_t now_ms(void)` |
| `rd_all` | function | `src/gpu_proc.c:35` | `static int rd_all(int fd, void *b, size_t n)` |
| `rd_deadline` | function | `src/gpu_proc.c:180` | `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)` |
| `spawn` | function | `src/gpu_proc.c:147` | `static int spawn(gpu_client *g)` |
| `wr_all` | function | `src/gpu_proc.c:24` | `static int wr_all(int fd, const void *b, size_t n)` |
| `gi_build` | function | `src/group_index.c:10` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)` |
| `key_ok` | function | `src/group_index.c:6` | `static int key_ok(int k, size_t nkeys)` |
| `HLS_HOST_MAX` | macro | `src/hls.c:305` | `#define HLS_HOST_MAX` |
| `HLS_TAG_MAX` | macro | `src/hls.c:32` | `#define HLS_TAG_MAX` |
| `HLS_TS_PACKET` | macro | `src/hls.c:277` | `#define HLS_TS_PACKET` |
| `HLS_TS_PROBE` | macro | `src/hls.c:278` | `#define HLS_TS_PROBE` |
| `_GNU_SOURCE` | macro | `src/hls.c:21` | `#define _GNU_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/hls.c:22` | `#define _POSIX_C_SOURCE` |
| `authority_seen_before` | function | `src/hls.c:338` | `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)` |
| `hls_mirror_url` | function | `src/hls.c:348` | `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,                     ...` |
| `hls_parse` | function | `src/hls.c:85` | `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)` |
| `hls_playlist_free` | function | `src/hls.c:266` | `void hls_playlist_free(hls_playlist *pl)` |
| `hls_resolve_url` | function | `src/hls.c:236` | `size_t hls_resolve_url(const char *base_url, const char *segment_url,                        char...` |
| `hls_segment_payload` | function | `src/hls.c:290` | `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)` |
| `hls_select_variant` | function | `src/hls.c:215` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)` |
| `host_parts` | function | `src/hls.c:321` | `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...` |
| `https_authority` | function | `src/hls.c:309` | `static int https_authority(const char *url, const char **a, size_t *alen)` |
| `last_char` | function | `src/hls.c:43` | `static const char *last_char(const char *s, size_t n, int c)` |
| `name` | function | `src/hls.c:51` | `* attr is the attribute name (e.g. "BANDWIDTH=");` |
| `parse_attr_long` | function | `src/hls.c:53` | `static int parse_attr_long(const char *attrs, const char *end,                            const c...` |
| `parse_attr_resolution` | function | `src/hls.c:67` | `static void parse_attr_resolution(const char *attrs, const char *end,                            ...` |
| `ts_sync_at` | function | `src/hls.c:281` | `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)` |
| `HCF_REPO_DIR` | macro | `src/host_conf.c:8` | `#define HCF_REPO_DIR` |
| `HCF_USER_SUBDIR` | macro | `src/host_conf.c:7` | `#define HCF_USER_SUBDIR` |
| `add_dir` | function | `src/host_conf.c:10` | `static void add_dir(hcf_dirs *out, const char *path)` |
| `hcf_load_allowlist` | function | `src/host_conf.c:76` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)` |
| `hcf_load_filter` | function | `src/host_conf.c:65` | `hb_set *hcf_load_filter(const hcf_dirs *dirs)` |
| `hcf_search_dirs` | function | `src/host_conf.c:20` | `void hcf_search_dirs(const char *env, const char *home, hcf_dirs *out)` |
| `hcf_search_dirs_from_env` | function | `src/host_conf.c:32` | `void hcf_search_dirs_from_env(hcf_dirs *out)` |
| `load_into` | function | `src/host_conf.c:58` | `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)` |
| `read_conf` | function | `src/host_conf.c:37` | `static char *read_conf(const char *dir, const char *name)` |
| `HB_INIT_CAP` | macro | `src/hostblock.c:20` | `#define HB_INIT_CAP` |
| `HB_MAX_HOST` | macro | `src/hostblock.c:19` | `#define HB_MAX_HOST` |
| `hb_check` | function | `src/hostblock.c:193` | `hb_decision hb_check(const hb_set *s, const char *host)` |
| `hb_check_subresource` | function | `src/hostblock.c:218` | `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)` |
| `hb_count` | function | `src/hostblock.c:243` | `size_t hb_count(const hb_set *s, hb_list list)` |
| `hb_free` | function | `src/hostblock.c:149` | `void hb_free(hb_set *s)` |
| `hb_is_allowlisted` | function | `src/hostblock.c:223` | `int hb_is_allowlisted(const hb_set *s, const char *host)` |
| `hb_load` | function | `src/hostblock.c:156` | `hb_status hb_load(hb_set *s, const char *text, hb_list list)` |
| `hb_new` | function | `src/hostblock.c:144` | `hb_set *hb_new(void)` |
| `hb_set` | struct | `src/hostblock.c:30` | `` |
| `hb_table` | struct | `src/hostblock.c:24` | `` |
| `is_domain_char` | function | `src/hostblock.c:122` | `static int is_domain_char(char c)` |
| `is_ip_token` | function | `src/hostblock.c:113` | `static int is_ip_token(const char *s, size_t n)` |
| `lower` | function | `src/hostblock.c:107` | `static char lower(char c)` |
| `table_contains` | function | `src/hostblock.c:92` | `static int table_contains(const hb_table *t, const char *key)` |
| `table_free` | function | `src/hostblock.c:98` | `static void table_free(hb_table *t)` |
| `table_grow` | function | `src/hostblock.c:49` | `static int table_grow(hb_table *t, size_t newcap)` |
| `table_insert` | function | `src/hostblock.c:71` | `static int table_insert(hb_table *t, const char *key, size_t klen)` |
| `table_probe` | function | `src/hostblock.c:38` | `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` |
| `contains_ci` | function | `src/hostedit.c:115` | `static int contains_ci(const char *hs, size_t hl, const char *needle)` |
| `has_host_cb` | function | `src/hostedit.c:105` | `static int has_host_cb(const char *ts, size_t tl, void *ctx)` |
| `he_cdn_kind` | function | `src/hostedit.c:173` | `he_cdn_kind_t he_cdn_kind(const char *url)` |
| `he_lower` | function | `src/hostedit.c:12` | `static char he_lower(char c)` |
| `he_make_line` | function | `src/hostedit.c:41` | `he_status he_make_line(const char *host, char *out, size_t cap)` |
| `he_scan` | function | `src/hostedit.c:80` | `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` |
| `he_suggest` | function | `src/hostedit.c:164` | `int he_suggest(const char *text, const char *query,                char results[][HE_MAX_HOST + 1...` |
| `he_text_has_host` | function | `src/hostedit.c:109` | `int he_text_has_host(const char *text, const char *host)` |
| `is_ip_token` | function | `src/hostedit.c:67` | `static int is_ip_token(const char *ts, const char *te)` |
| `is_label_char` | function | `src/hostedit.c:16` | `static int is_label_char(char c)` |
| `starts_with_ci` | function | `src/hostedit.c:128` | `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)` |
| `suggest_cb` | function | `src/hostedit.c:144` | `static int suggest_cb(const char *ts, size_t tl, void *vctx)` |
| `suggest_ctx` | struct | `src/hostedit.c:136` | `` |
| `valid_host` | function | `src/hostedit.c:22` | `static int valid_host(const char *host, size_t n)` |
| `_POSIX_C_SOURCE` | macro | `src/html_parse.c:9` | `#define _POSIX_C_SOURCE` |
| `attr_has_token_ci` | function | `src/html_parse.c:267` | `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` |
| `attr_is_event_handler` | function | `src/html_parse.c:47` | `static int attr_is_event_handler(const lxb_dom_attr_t *attr)` |
| `dup_bytes` | function | `src/html_parse.c:27` | `static char *dup_bytes(const lxb_char_t *src, size_t len)` |
| `hp_config_default` | function | `src/html_parse.c:365` | `hp_config hp_config_default(void)` |
| `hp_document` | struct | `src/html_parse.c:21` | `` |
| `hp_document_free` | function | `src/html_parse.c:494` | `void hp_document_free(hp_document *doc)` |
| `hp_document_root` | function | `src/html_parse.c:500` | `const void *hp_document_root(const hp_document *doc)` |
| `hp_element_count` | function | `src/html_parse.c:420` | `size_t hp_element_count(const hp_document *doc)` |
| `hp_event_handler_count` | function | `src/html_parse.c:440` | `size_t hp_event_handler_count(const hp_document *doc)` |
| `hp_extract_script_list` | function | `src/html_parse.c:180` | `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` |
| `hp_extract_stylesheets` | function | `src/html_parse.c:307` | `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)` |
| `hp_extract_text` | function | `src/html_parse.c:456` | `char *hp_extract_text(const hp_document *doc, size_t *out_len)` |
| `hp_free` | function | `src/html_parse.c:490` | `void hp_free(char *buf)` |
| `hp_free_scripts` | function | `src/html_parse.c:254` | `void hp_free_scripts(hp_script *scripts, size_t count)` |
| `hp_free_stylesheets` | function | `src/html_parse.c:336` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)` |
| `hp_get_title` | function | `src/html_parse.c:475` | `char *hp_get_title(const hp_document *doc, size_t *out_len)` |
| `hp_line_of` | function | `src/html_parse.c:505` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)` |
| `hp_parse` | function | `src/html_parse.c:384` | `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)` |
| `hp_script_count` | function | `src/html_parse.c:430` | `size_t hp_script_count(const hp_document *doc)` |
| `hp_validate_input` | function | `src/html_parse.c:374` | `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)` |
| `link_is_stylesheet` | function | `src/html_parse.c:288` | `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,      ...` |
| `lxb_dom_element_has_attribute` | function | `src/html_parse.c:246` | `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);` |
| `node_is_script` | function | `src/html_parse.c:54` | `static int node_is_script(const lxb_dom_node_t *node)` |
| `node_next` | function | `src/html_parse.c:37` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `script_classify` | function | `src/html_parse.c:139` | `static int script_classify(const lxb_dom_node_t *n,                            const lxb_char_t *...` |
| `strip_event_handlers` | function | `src/html_parse.c:342` | `static void strip_event_handlers(lxb_html_document_t *document)` |
| `strip_scripts` | function | `src/html_parse.c:60` | `static void strip_scripts(lxb_html_document_t *document)` |
| `type_is` | function | `src/html_parse.c:100` | `static int type_is(const lxb_char_t *t, size_t len, const char *word)` |
| `type_is_javascript` | function | `src/html_parse.c:124` | `static int type_is_javascript(const lxb_char_t *t, size_t len)` |
| `type_is_module` | function | `src/html_parse.c:117` | `static int type_is_module(const lxb_char_t *t, size_t len)` |
| `HC_EVICT_EVERY` | macro | `src/http_cache.c:34` | `#define HC_EVICT_EVERY` |
| `HC_KEY_FILE` | macro | `src/http_cache.c:31` | `#define HC_KEY_FILE` |
| `HC_MAGIC` | macro | `src/http_cache.c:32` | `#define HC_MAGIC` |
| `HC_MAX_AGE_CAP` | macro | `src/http_cache.c:35` | `#define HC_MAX_AGE_CAP` |
| `HC_NAME_HEX` | macro | `src/http_cache.c:33` | `#define HC_NAME_HEX` |
| `_POSIX_C_SOURCE` | macro | `src/http_cache.c:7` | `#define _POSIX_C_SOURCE` |
| `cc_find` | function | `src/http_cache.c:74` | `static int cc_find(const char *cc, const char *name, const char **val)` |
| `cc_max_age` | function | `src/http_cache.c:92` | `static int cc_max_age(const char *cc, long *out)` |
| `days_from_civil` | function | `src/http_cache.c:46` | `static long days_from_civil(int y, int m, int d)` |
| `days_in_month` | function | `src/http_cache.c:39` | `static int days_in_month(int y, int m)` |
| `ent` | struct | `src/http_cache.c:397` | `` |
| `entry_path` | function | `src/http_cache.c:162` | `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,      ...` |
| `evict` | function | `src/http_cache.c:396` | `static void evict(hc_store *s)` |
| `get_locked` | function | `src/http_cache.c:385` | `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,  ...` |
| `has_nl` | function | `src/http_cache.c:293` | `static int has_nl(const char *s)` |
| `hc_body_free` | function | `src/http_cache.c:287` | `void hc_body_free(uint8_t *body, size_t len)` |
| `hc_classify` | function | `src/http_cache.c:136` | `hc_class hc_classify(const hc_meta *m, time_t now)` |
| `hc_clear` | function | `src/http_cache.c:473` | `void hc_clear(hc_store *s)` |
| `hc_close` | function | `src/http_cache.c:279` | `void hc_close(hc_store *s)` |
| `hc_get` | function | `src/http_cache.c:480` | `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,             ...` |
| `hc_lifetime` | function | `src/http_cache.c:115` | `long hc_lifetime(const hc_meta *m)` |
| `hc_open` | function | `src/http_cache.c:230` | `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])` |
| `hc_parse_http_date` | function | `src/http_cache.c:55` | `time_t hc_parse_http_date(const char *s)` |
| `hc_put` | function | `src/http_cache.c:489` | `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,       ...` |
| `hc_redirect_get` | function | `src/http_cache.c:506` | `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)` |
| `hc_redirect_put` | function | `src/http_cache.c:498` | `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)` |
| `hc_storable` | function | `src/http_cache.c:107` | `int hc_storable(long http_code, const hc_meta *m, size_t body_len)` |
| `hc_store` | struct | `src/http_cache.c:146` | `` |
| `hex_of` | function | `src/http_cache.c:155` | `static void hex_of(const uint8_t *b, size_t n, char *out)` |
| `load_entry` | function | `src/http_cache.c:327` | `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,           ...` |
| `meta_ok` | function | `src/http_cache.c:295` | `static int meta_ok(const hc_meta *m)` |
| `put_locked` | function | `src/http_cache.c:434` | `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...` |
| `read_file` | function | `src/http_cache.c:208` | `static uint8_t *read_file(const char *path, size_t max, size_t *len)` |
| `redirect_get_locked` | function | `src/http_cache.c:459` | `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...` |
| `redirect_put_locked` | function | `src/http_cache.c:446` | `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)` |
| `remove_entries` | function | `src/http_cache.c:180` | `static void remove_entries(const char *dir)` |
| `store_entry` | function | `src/http_cache.c:302` | `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,                    ...` |
| `write_atomic` | function | `src/http_cache.c:192` | `static int write_atomic(const char *path, const uint8_t *data, size_t len)` |
| `IDN_QUERY_FIELD_MAX` | macro | `src/identity.c:18` | `#define IDN_QUERY_FIELD_MAX` |
| `_GNU_SOURCE` | macro | `src/identity.c:7` | `#define _GNU_SOURCE` |
| `append` | function | `src/identity.c:187` | `static int append(char *buf, size_t *n, size_t cap, const char *fmt, ...)` |
| `append_pct` | function | `src/identity.c:198` | `static int append_pct(char *buf, size_t *n, size_t cap, const char *s)` |
| `hexval` | function | `src/identity.c:158` | `static int hexval(int ch)` |
| `idn_accept_language` | function | `src/identity.c:114` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap)` |
| `idn_apply_query` | function | `src/identity.c:282` | `unsigned idn_apply_query(idn_config *c, const char *query)` |
| `idn_clear_geo` | function | `src/identity.c:104` | `void idn_clear_geo(idn_config *c)` |
| `idn_defaults` | function | `src/identity.c:23` | `void idn_defaults(idn_config *c)` |
| `idn_is_default` | function | `src/identity.c:29` | `int idn_is_default(const idn_config *c)` |
| `idn_parse` | function | `src/identity.c:241` | `void idn_parse(idn_config *c, const char *text)` |
| `idn_primary_language` | function | `src/identity.c:144` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap)` |
| `idn_serialize` | function | `src/identity.c:207` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap)` |
| `idn_set_geo` | function | `src/identity.c:92` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m)` |
| `idn_set_languages` | function | `src/identity.c:64` | `int idn_set_languages(idn_config *c, const char *list)` |
| `idn_set_user_agent` | function | `src/identity.c:35` | `int idn_set_user_agent(idn_config *c, const char *ua)` |
| `idn_user_agent` | function | `src/identity.c:110` | `const char *idn_user_agent(const idn_config *c)` |
| `is_alnum` | function | `src/identity.c:21` | `static int is_alnum(char c)` |
| `is_alpha` | function | `src/identity.c:20` | `static int is_alpha(char c)` |
| `parse_geo` | function | `src/identity.c:228` | `static int parse_geo(const char *s, double *lat, double *lon, double *acc)` |
| `parse_number` | function | `src/identity.c:275` | `static int parse_number(const char *s, double *out)` |
| `pct_decode` | function | `src/identity.c:167` | `static long pct_decode(const char *s, size_t n, char *out, size_t cap, int plus)` |
| `tag_valid` | function | `src/identity.c:51` | `static int tag_valid(const char *s, size_t n)` |
| `GIF_LZW_MAX_CODES` | macro | `src/image_decode.c:254` | `#define GIF_LZW_MAX_CODES` |
| `PNG_IHDR_MIN` | macro | `src/image_decode.c:34` | `#define PNG_IHDR_MIN` |
| `exit` | function | `src/image_decode.c:6` | `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....` |
| `gb_next_code` | function | `src/image_decode.c:299` | `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)` |
| `gif_bits` | struct | `src/image_decode.c:291` | `` |
| `gif_deinterlace_row` | function | `src/image_decode.c:320` | `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)` |
| `gif_put_pixel` | function | `src/image_decode.c:335` | `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,                           u...` |
| `gif_reader` | struct | `src/image_decode.c:256` | `` |
| `gr_skip` | function | `src/image_decode.c:274` | `static int gr_skip(gif_reader *r, size_t n)` |
| `gr_skip_subblocks` | function | `src/image_decode.c:281` | `static int gr_skip_subblocks(gif_reader *r)` |
| `gr_u16le` | function | `src/image_decode.c:267` | `static int gr_u16le(gif_reader *r, uint16_t *out)` |
| `gr_u8` | function | `src/image_decode.c:261` | `static int gr_u8(gif_reader *r, uint8_t *out)` |
| `img_decode` | function | `src/image_decode.c:554` | `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_gif` | function | `src/image_decode.c:355` | `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_jpeg` | function | `src/image_decode.c:167` | `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_png` | function | `src/image_decode.c:102` | `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_webp` | function | `src/image_decode.c:521` | `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_dimensions_ok` | function | `src/image_decode.c:68` | `int img_dimensions_ok(uint32_t w, uint32_t h)` |
| `img_fit` | function | `src/image_decode.c:76` | `void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h,              double *out_w, do...` |
| `img_format_name` | function | `src/image_decode.c:576` | `const char *img_format_name(img_format f)` |
| `img_pixels_free` | function | `src/image_decode.c:567` | `void img_pixels_free(img_pixels *p)` |
| `img_png_dimensions` | function | `src/image_decode.c:57` | `img_status img_png_dimensions(const uint8_t *bytes, size_t len,                               uin...` |
| `jpeg_err_ctx` | struct | `src/image_decode.c:154` | `` |
| `jpeg_error_longjmp` | function | `src/image_decode.c:159` | `static void jpeg_error_longjmp(j_common_ptr cinfo)` |
| `jpeg_silence` | function | `src/image_decode.c:165` | `static void jpeg_silence(j_common_ptr cinfo)` |
| `premultiply` | function | `src/image_decode.c:90` | `static void premultiply(uint8_t *data, size_t pixels)` |
| `read_be32` | function | `src/image_decode.c:52` | `static uint32_t read_be32(const uint8_t *p)` |
| `_GNU_SOURCE` | macro | `src/image_loader.c:4` | `#define _GNU_SOURCE` |
| `decode` | function | `src/image_loader.c:72` | `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)` |
| `destroy` | function | `src/image_loader.c:64` | `static void destroy(il_loader *l)` |
| `il_close` | function | `src/image_loader.c:151` | `void il_close(il_loader *l)` |
| `il_loader` | struct | `src/image_loader.c:22` | `` |
| `il_new` | function | `src/image_loader.c:47` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)` |
| `il_req` | struct | `src/image_loader.c:17` | `` |
| `il_request` | function | `src/image_loader.c:126` | `int il_request(il_loader *l, const char *href)` |
| `il_result_free` | function | `src/image_loader.c:38` | `void il_result_free(il_result *r)` |
| `il_uid` | function | `src/image_loader.c:45` | `uint64_t il_uid(const il_loader *l)` |
| `serve` | function | `src/image_loader.c:87` | `static void serve(il_loader *l, char *href)` |
| `thread_main` | function | `src/image_loader.c:106` | `static void *thread_main(void *arg)` |
| `_POSIX_C_SOURCE` | macro | `src/img_memo.c:4` | `#define _POSIX_C_SOURCE` |
| `drop` | function | `src/img_memo.c:38` | `static void drop(imc_cache *c, size_t i)` |
| `evict_lru` | function | `src/img_memo.c:74` | `static void evict_lru(imc_cache *c)` |
| `find` | function | `src/img_memo.c:58` | `static long find(const imc_cache *c, const char *key)` |
| `imc_bytes` | function | `src/img_memo.c:103` | `size_t imc_bytes(const imc_cache *c)` |
| `imc_cache` | struct | `src/img_memo.c:19` | `` |
| `imc_clear` | function | `src/img_memo.c:46` | `void imc_clear(imc_cache *c)` |
| `imc_count` | function | `src/img_memo.c:102` | `size_t imc_count(const imc_cache *c)` |
| `imc_entry` | struct | `src/img_memo.c:11` | `` |
| `imc_free` | function | `src/img_memo.c:51` | `void imc_free(imc_cache *c)` |
| `imc_get` | function | `src/img_memo.c:64` | `void *imc_get(imc_cache *c, const char *key, int *w, int *h)` |
| `imc_new` | function | `src/img_memo.c:26` | `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn)` |
| `imc_put` | function | `src/img_memo.c:81` | `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes)` |
| `IM_MAX_DEPTH` | macro | `src/import_map.c:16` | `#define IM_MAX_DEPTH` |
| `IM_URL_MAX` | macro | `src/import_map.c:17` | `#define IM_URL_MAX` |
| `add` | function | `src/import_map.c:185` | `static int add(im_map *m, int scope, const char *key, const char *addr, const char *doc_url,     ...` |
| `clear` | function | `src/import_map.c:175` | `static void clear(im_map *m)` |
| `dup_s` | function | `src/import_map.c:168` | `static char *dup_s(const char *s)` |
| `eat` | function | `src/import_map.c:44` | `static int eat(jr *r, char c)` |
| `hex4` | function | `src/import_map.c:50` | `static int hex4(const char *s, uint32_t *out)` |
| `im_count` | function | `src/import_map.c:339` | `size_t im_count(const im_map *m)` |
| `im_entry` | struct | `src/import_map.c:19` | `` |
| `im_free` | function | `src/import_map.c:343` | `void im_free(im_map *m)` |
| `im_map` | struct | `src/import_map.c:25` | `` |
| `im_parse` | function | `src/import_map.c:225` | `im_map *im_parse(const char *json, size_t len, const char *doc_url, im_url_fn resolve, void *ctx)` |
| `im_resolve` | function | `src/import_map.c:301` | `int im_resolve(const im_map *m, const char *base, const char *specifier,                im_url_fn...` |
| `jr` | struct | `src/import_map.c:34` | `` |
| `match` | function | `src/import_map.c:272` | `static int match(const im_map *m, int scope, const char *key, char *out, size_t outsz)` |
| `put_utf8` | function | `src/import_map.c:64` | `static size_t put_utf8(char *o, uint32_t cp)` |
| `scope` | type_alias | `src/import_map.c:18` | `typedef struct im_entry { int scope;` |
| `skip` | function | `src/import_map.c:128` | `static void skip(jr *r, int depth)` |
| `specifier_map` | function | `src/import_map.c:209` | `static void specifier_map(jr *r, im_map *m, int scope, const char *doc_url,                      ...` |
| `str` | function | `src/import_map.c:78` | `static char *str(jr *r)` |
| `url_like` | function | `src/import_map.c:156` | `static int url_like(const char *s)` |
| `ws` | function | `src/import_map.c:39` | `static void ws(jr *r)` |
| `at` | function | `src/input_queue.c:24` | `static iq_item *at(const iq_queue *q, size_t i)` |
| `coalesce` | function | `src/input_queue.c:44` | `static int coalesce(iq_queue *q, const iq_item *it)` |
| `drop_tail` | function | `src/input_queue.c:36` | `static void drop_tail(iq_queue *q)` |
| `iq_clear` | function | `src/input_queue.c:104` | `void iq_clear(iq_queue *q)` |
| `iq_has_text` | function | `src/input_queue.c:88` | `int iq_has_text(const iq_queue *q, int node)` |
| `iq_item_free` | function | `src/input_queue.c:16` | `void iq_item_free(iq_item *it)` |
| `iq_item_init` | function | `src/input_queue.c:9` | `void iq_item_init(iq_item *it, iq_kind kind, int node)` |
| `iq_pop` | function | `src/input_queue.c:78` | `int iq_pop(iq_queue *q, iq_item *out)` |
| `iq_push` | function | `src/input_queue.c:62` | `int iq_push(iq_queue *q, iq_item *it)` |
| `iq_take_key` | function | `src/input_queue.c:94` | `unsigned iq_take_key(iq_queue *q)` |
| `is_motion` | function | `src/input_queue.c:27` | `static int is_motion(const iq_item *it)` |
| `is_type` | function | `src/input_queue.c:32` | `static int is_type(const iq_item *it, const char *type)` |
| `anim_effective_dir` | function | `src/interp.c:232` | `static int anim_effective_dir(const ip_anim *a)` |
| `anim_effective_dir_for` | function | `src/interp.c:222` | `static int anim_effective_dir_for(const ip_anim *a, int iter)` |
| `ip_anim_current` | function | `src/interp.c:282` | `double ip_anim_current(const ip_anim *a)` |
| `ip_anim_done` | function | `src/interp.c:320` | `int ip_anim_done(const ip_anim *a)` |
| `ip_anim_init` | function | `src/interp.c:196` | `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease,                   const ip_...` |
| `ip_anim_tick` | function | `src/interp.c:236` | `int ip_anim_tick(ip_anim *a, double dt_ms)` |
| `ip_ease` | function | `src/interp.c:55` | `double ip_ease(double t, const ip_ease_fn *fn)` |
| `ip_ease` | function | `src/interp.c:64` | `case IP_EASE_EASE:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:70` | `case IP_EASE_EASE_IN:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:76` | `case IP_EASE_EASE_OUT:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:82` | `case IP_EASE_EASE_IN_OUT:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_interp` | function | `src/interp.c:162` | `double ip_interp(ip_val_kind kind, double a, double b, double t)` |
| `ip_kf_interp` | function | `src/interp.c:175` | `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf,                     int n_kf, do...` |
| `ip_lerp` | function | `src/interp.c:134` | `double ip_lerp(double a, double b, double t)` |
| `ip_lerp_color` | function | `src/interp.c:139` | `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t)` |
| `sample_bezier_dx` | function | `src/interp.c:23` | `static double sample_bezier_dx(double t, double cx1, double cx2)` |
| `sample_bezier_x` | function | `src/interp.c:18` | `static double sample_bezier_x(double t, double cx1, double cx2)` |
| `sample_bezier_y` | function | `src/interp.c:29` | `static double sample_bezier_y(double t, double cy1, double cy2)` |
| `solve_bezier_t` | function | `src/interp.c:35` | `static double solve_bezier_t(double x, double cx1, double cx2)` |
| `_GNU_SOURCE` | macro | `src/js_canvas.c:5` | `#define _GNU_SOURCE` |
| `arg_num` | function | `src/js_canvas.c:105` | `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `array_len` | function | `src/js_canvas.c:292` | `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)` |
| `canvas_alloc` | function | `src/js_canvas.c:117` | `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` |
| `canvas_finalizer` | function | `src/js_canvas.c:75` | `static void canvas_finalizer(JSRuntime *rt, JSValue val)` |
| `canvas_of` | function | `src/js_canvas.c:101` | `static jc_canvas *canvas_of(JSValueConst v)` |
| `canvas_release` | function | `src/js_canvas.c:61` | `static void canvas_release(jc_canvas *cv)` |
| `decode_bytes` | function | `src/js_canvas.c:445` | `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)` |
| `dim_of` | function | `src/js_canvas.c:110` | `static uint32_t dim_of(double d)` |
| `image_finalizer` | function | `src/js_canvas.c:84` | `static void image_finalizer(JSRuntime *rt, JSValue val)` |
| `jc_canvas` | type_alias | `src/js_canvas.c:25` | `typedef struct jc_canvas jc_canvas;` |
| `jc_canvas` | struct | `src/js_canvas.c:36` | `` |
| `jc_canvas_pixels` | function | `src/js_canvas.c:895` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)` |
| `jc_image` | struct | `src/js_canvas.c:43` | `` |
| `jc_install` | function | `src/js_canvas.c:836` | `jd_status jc_install(js_context *ctx, int load_images)` |
| `jc_state` | struct | `src/js_canvas.c:26` | `` |
| `jc_take_dirty` | function | `src/js_canvas.c:887` | `int jc_take_dirty(js_context *ctx)` |
| `n_bind` | function | `src/js_canvas.c:160` | `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_color` | function | `src/js_canvas.c:276` | `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_composite` | function | `src/js_canvas.c:250` | `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_create` | function | `src/js_canvas.c:135` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dash` | function | `src/js_canvas.c:337` | `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode` | function | `src/js_canvas.c:454` | `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode_data` | function | `src/js_canvas.c:463` | `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dims` | function | `src/js_canvas.c:222` | `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_draw` | function | `src/js_canvas.c:357` | `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_argb` | function | `src/js_canvas.c:501` | `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_rgba` | function | `src/js_canvas.c:479` | `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_data` | function | `src/js_canvas.c:386` | `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_transform` | function | `src/js_canvas.c:240` | `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_grad` | function | `src/js_canvas.c:300` | `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_norm` | function | `src/js_canvas.c:262` | `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_canvas.c:176` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_put_data` | function | `src/js_canvas.c:405` | `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_resize` | function | `src/js_canvas.c:152` | `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_snap` | function | `src/js_canvas.c:516` | `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `new_image` | function | `src/js_canvas.c:425` | `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` |
| `refs` | type_alias | `src/js_canvas.c:26` | `typedef struct jc_state { int refs;` |
| `state_finalizer` | function | `src/js_canvas.c:71` | `static void state_finalizer(JSRuntime *rt, JSValue val)` |
| `state_from` | function | `src/js_canvas.c:876` | `static jc_state *state_from(js_context *ctx)` |
| `state_of` | function | `src/js_canvas.c:98` | `static jc_state *state_of(JSValueConst this_val)` |
| `state_unref` | function | `src/js_canvas.c:50` | `static void state_unref(jc_state *s)` |
| `unbind` | function | `src/js_canvas.c:54` | `static void unbind(jc_canvas *cv)` |
| `jdce_install` | function | `src/js_custom_elements.c:200` | `int jdce_install(JSContext *ctx)` |
| `FREEDOM_JS_CUSTOM_ELEMENTS_H` | macro | `src/js_custom_elements.h:2` | `#define FREEDOM_JS_CUSTOM_ELEMENTS_H` |
| `jdce_install` | function | `src/js_custom_elements.h:9` | `int jdce_install(JSContext *ctx);` |
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:414` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:477` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `attrNames` | function | `src/js_dom.c:716` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1514` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:995` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1531` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1136` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `fails` | function | `src/js_dom.c:2226` | `* cap is reached or an allocation fails (caller stops), else 0. */ static int cb_append(char **bu...` |
| `geometry` | function | `src/js_dom.c:1533` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2212` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:611` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_get_cookies` | function | `src/js_dom.c:2397` | `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)` |
| `jd_handle` | function | `src/js_dom.c:40` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:47` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:31` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2118` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2340` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:605` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:456` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:27` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:70` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2202` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2420` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_cookies` | function | `src/js_dom.c:2377` | `jd_status jd_set_cookies(js_context *ctx, const char *cookies)` |
| `jd_set_geometry` | function | `src/js_dom.c:2431` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `js_env` | function | `src/js_dom.c:1539` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `m_append_child` | function | `src/js_dom.c:264` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_attr_names` | function | `src/js_dom.c:538` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_node` | function | `src/js_dom.c:159` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:289` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:526` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:420` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:174` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:252` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:143` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_get_attribute` | function | `src/js_dom.c:122` | `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_get_by_class` | function | `src/js_dom.c:106` | `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_get_by_tag` | function | `src/js_dom.c:100` | `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_get_element_by_id` | function | `src/js_dom.c:59` | `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_get_inner_html` | function | `src/js_dom.c:364` | `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_title` | function | `src/js_dom.c:231` | `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_insert_before` | function | `src/js_dom.c:299` | `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_matches` | function | `src/js_dom.c:514` | `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_move_children` | function | `src/js_dom.c:275` | `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_next_sibling` | function | `src/js_dom.c:188` | `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_node_count` | function | `src/js_dom.c:53` | `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_node_kind` | function | `src/js_dom.c:152` | `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_parent` | function | `src/js_dom.c:135` | `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,                         int argc, ...` |
| `m_precedes` | function | `src/js_dom.c:196` | `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_query_selector` | function | `src/js_dom.c:465` | `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector_all` | function | `src/js_dom.c:480` | `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,                       ...` |
| `m_rect` | function | `src/js_dom.c:399` | `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_remove_attribute` | function | `src/js_dom.c:336` | `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_remove_child` | function | `src/js_dom.c:311` | `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_set_attribute` | function | `src/js_dom.c:320` | `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_set_inner_html` | function | `src/js_dom.c:348` | `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_set_text` | function | `src/js_dom.c:217` | `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_set_title` | function | `src/js_dom.c:239` | `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_sibling_node` | function | `src/js_dom.c:166` | `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_tag_name` | function | `src/js_dom.c:112` | `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_text_content` | function | `src/js_dom.c:207` | `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,                             ...` |
| `ms` | function | `src/js_dom.c:1285` | `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);` |
| `scripts` | function | `src/js_dom.c:958` | `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...` |
| `size` | function | `src/js_dom.c:1536` | `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);` |
| `table` | function | `src/js_dom.c:645` | `* a table (dom.viewport() non-null);` |
| `cancels` | function | `src/js_dom_ext.c:1115` | `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);` |
| `focus` | function | `src/js_dom_ext.c:1549` | `* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...` |
| `identity` | function | `src/js_dom_ext.c:109` | `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...` |
| `jd_install_geolocation` | function | `src/js_dom_ext.c:1611` | `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)` |
| `jd_install_indexeddb` | function | `src/js_dom_ext.c:1630` | `jd_status jd_install_indexeddb(js_context *ctx)` |
| `jd_install_repl_api` | function | `src/js_dom_ext.c:1590` | `jd_status jd_install_repl_api(js_context *ctx)` |
| `jd_set_repl_css` | function | `src/js_dom_ext.c:1598` | `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)` |
| `jdx_install` | function | `src/js_dom_ext.c:1580` | `int jdx_install(JSContext *ctx)` |
| `order` | function | `src/js_dom_ext.c:1479` | `* run in insertion order (HTML's "list of scripts that will execute in order as soon as  * possib...` |
| `registration` | function | `src/js_dom_ext.c:556` | `* registration (options, attributeFilter, subtree) and delivered in one microtask. An  * observer...` |
| `run` | function | `src/js_dom_ext.c:1464` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `FREEDOM_JS_DOM_EXT_H` | macro | `src/js_dom_ext.h:2` | `#define FREEDOM_JS_DOM_EXT_H` |
| `jdx_install` | function | `src/js_dom_ext.h:10` | `int jdx_install(JSContext *ctx);` |
| `FREEDOM_JS_DOM_INTERNAL_H` | macro | `src/js_dom_internal.h:2` | `#define FREEDOM_JS_DOM_INTERNAL_H` |
| `jd_handle` | function | `src/js_dom_internal.h:14` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` |
| `jd_idx` | function | `src/js_dom_internal.h:12` | `dom_index *jd_idx(JSContext *ctx);` |
| `jd_opaque_get` | function | `src/js_dom_internal.h:11` | `jd_opaque *jd_opaque_get(JSContext *ctx);` |
| `_GNU_SOURCE` | macro | `src/js_embed.c:6` | `#define _GNU_SOURCE` |
| `jd_inject_video_shim` | function | `src/js_embed.c:243` | `jd_status jd_inject_video_shim(js_context *ctx)` |
| `jd_process_iframes` | function | `src/js_embed.c:295` | `void jd_process_iframes(js_context *ctx, dom_index *idx,                         jd_fetch_fn fn, ...` |
| `jd_video_from_scripts` | function | `src/js_embed.c:204` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,                    ...` |
| `scan_video_url` | function | `src/js_embed.c:257` | `static int scan_video_url(const char *body, size_t blen,                            char *out, si...` |
| `try_create_iframe_from_script` | function | `src/js_embed.c:87` | `static int try_create_iframe_from_script(dom_index *idx,                                         ...` |
| `PERF_ORIGIN_EPOCH` | macro | `src/js_env.c:467` | `#define PERF_ORIGIN_EPOCH` |
| `_POSIX_C_SOURCE` | macro | `src/js_env.c:17` | `#define _POSIX_C_SOURCE` |
| `build_crypto` | function | `src/js_env.c:469` | `static int build_crypto(JSContext *ctx, JSValueConst global)` |
| `build_languages` | function | `src/js_env.c:264` | `static JSValue build_languages(JSContext *ctx, const char *langs)` |
| `build_navigator` | function | `src/js_env.c:332` | `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,         ...` |
| `build_perf_navigation` | function | `src/js_env.c:511` | `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)` |
| `build_perf_timing` | function | `src/js_env.c:497` | `static int build_perf_timing(JSContext *ctx, JSValueConst perf)` |
| `build_performance` | function | `src/js_env.c:523` | `static int build_performance(JSContext *ctx, JSValueConst global, int exact)` |
| `build_readback_obj` | function | `src/js_env.c:607` | `static int build_readback_obj(JSContext *ctx, JSValueConst global,                               ...` |
| `build_screen` | function | `src/js_env.c:425` | `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)` |
| `def_fn` | function | `src/js_env.c:257` | `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,                   JSCFuncti...` |
| `def_int` | function | `src/js_env.c:253` | `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)` |
| `def_str` | function | `src/js_env.c:249` | `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)` |
| `def_val` | function | `src/js_env.c:243` | `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` |
| `je_install` | function | `src/js_env.c:620` | `je_status je_install(js_context *ctx, int screen_w, int screen_h)` |
| `je_install_canvas` | function | `src/js_env.c:650` | `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)` |
| `je_install_identity` | function | `src/js_env.c:624` | `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,                       ...` |
| `je_install_identity_trusted` | function | `src/js_env.c:629` | `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,               ...` |
| `m_captured` | function | `src/js_env.c:299` | `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,   ...` |
| `m_date_now` | function | `src/js_env.c:51` | `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_date_now_exact` | function | `src/js_env.c:73` | `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_empty_array` | function | `src/js_env.c:99` | `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,                              ...` |

Next: [SYMBOLS_p13.md](SYMBOLS_p13.md)
