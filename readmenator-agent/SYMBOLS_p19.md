# Symbols (page 19 of 36)
Previous: [SYMBOLS_p18.md](SYMBOLS_p18.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `gets` | function | `src/freedom.c:503` | `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...` |
| `headless_fetch` | function | `src/freedom.c:622` | `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...` |
| `headless_fetch_hop` | function | `src/freedom.c:507` | `static int headless_fetch_hop(void *ctx, const char *method, const char *url,                    ...` |
| `headless_hop` | struct | `src/freedom.c:483` | `` |
| `headless_hop_ends` | function | `src/freedom.c:485` | `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...` |
| `headless_load_hosts` | function | `src/freedom.c:270` | `static void headless_load_hosts(void)` |
| `hl_css_sink` | function | `src/freedom.c:698` | `static void hl_css_sink(void *vctx, const char *url,                         const char *body, si...` |
| `hl_font_fetch` | function | `src/freedom.c:736` | `static int hl_font_fetch(void *vctx, const char *url,                          int *out_status, c...` |
| `hl_font_stash` | struct | `src/freedom.c:677` | `` |
| `hl_font_stash_free` | function | `src/freedom.c:685` | `static void hl_font_stash_free(hl_font_stash *s)` |
| `hl_frame_top_msg` | function | `src/freedom.c:224` | `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `hl_frames` | struct | `src/freedom.c:219` | `` |
| `is_blank_text` | function | `src/freedom.c:334` | `static int is_blank_text(const char *s)` |
| `is_http_url` | function | `src/freedom.c:95` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `src/freedom.c:91` | `static int is_https_url(const char *s)` |
| `is_overlay_http` | function | `src/freedom.c:100` | `static int is_overlay_http(const char *s)` |
| `main` | function | `src/freedom.c:1450` | `int main(int argc, char **argv)` |
| `now_us` | function | `src/freedom.c:156` | `static uint64_t now_us(void)` |
| `only` | function | `src/freedom.c:923` | `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...` |
| `parent` | function | `src/freedom.c:1192` | `* gated by the parent (ln_resolve: a local target stays under the document's  * directory, a remo...` |
| `pool` | function | `src/freedom.c:842` | `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...` |
| `print_console` | function | `src/freedom.c:436` | `static void print_console(const fb_buffer *log)` |
| `print_css_drops` | function | `src/freedom.c:640` | `static void print_css_drops(const char *html, size_t len)` |
| `print_doc` | function | `src/freedom.c:347` | `static void print_doc(const rd_doc *doc)` |
| `print_dom` | function | `src/freedom.c:453` | `static void print_dom(const rd_doc *doc)` |
| `print_dom_css` | function | `src/freedom.c:468` | `static void print_dom_css(const rd_doc *doc)` |
| `print_usage` | function | `src/freedom.c:61` | `static void print_usage(FILE *fp, const char *prog)` |
| `read_file` | function | `src/freedom.c:252` | `static char *read_file(const char *path, size_t *out_len)` |
| `render_page` | function | `src/freedom.c:772` | `static int render_page(const char *html, size_t len, const char *top_url,                        ...` |
| `run_dump_video` | function | `src/freedom.c:1382` | `static int run_dump_video(const char *url)` |
| `run_ext_backgrounds` | function | `src/freedom.c:1403` | `static int run_ext_backgrounds(long ms)` |
| `run_headless` | function | `src/freedom.c:1234` | `static int run_headless(const char *target)` |
| `sf_reason` | function | `src/freedom.c:1049` | `static const char *sf_reason(sf_status ss)` |
| `timings_dump` | function | `src/freedom.c:170` | `static void timings_dump(void)` |
| `timings_enabled` | function | `src/freedom.c:166` | `static int timings_enabled(void)` |
| `timings_ensure_init` | function | `src/freedom.c:162` | `static void timings_ensure_init(void)` |
| `user_impersonate_enabled` | function | `src/freedom.c:245` | `static int user_impersonate_enabled(void)` |
| `video_fetch_with_fallback` | function | `src/freedom.c:1271` | `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,                      ...` |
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
| `GTK_EPS` | macro | `src/grid_tracks.c:6` | `#define GTK_EPS` |
| `GTK_INF` | macro | `src/grid_tracks.c:5` | `#define GTK_INF` |
| `fr_size` | function | `src/grid_tracks.c:109` | `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)` |
| `grow_to_limits` | function | `src/grid_tracks.c:127` | `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)` |
| `gtk_columns` | function | `src/grid_tracks.c:143` | `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,                    cons...` |
| `gtk_needs` | function | `src/grid_tracks.c:55` | `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...` |
| `gtk_track` | struct | `src/grid_tracks.c:10` | `` |
| `hi` | type_alias | `src/grid_tracks.c:9` | `typedef struct gtk_track { size_kind lo, hi;` |
| `min_ask` | function | `src/grid_tracks.c:64` | `static double min_ask(const gtk_item *it, size_kind lo)` |
| `size_kind` | enum | `src/grid_tracks.c:8` | `` |
| `span_of` | function | `src/grid_tracks.c:70` | `static size_t span_of(const gtk_item *it, size_t ncols)` |
| `spanning_item` | function | `src/grid_tracks.c:77` | `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,         ...` |
| `track_of` | function | `src/grid_tracks.c:15` | `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,        ...` |
| `track_reads` | function | `src/grid_tracks.c:47` | `static unsigned track_reads(gtk_mode mode, gtk_track t)` |
| `gi_build` | function | `src/group_index.c:10` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)` |
| `key_ok` | function | `src/group_index.c:6` | `static int key_ok(int k, size_t nkeys)` |
| `IN` | macro | `src/header_ops.c:20` | `#define IN(l, name, len)` |
| `ho_add` | function | `src/header_ops.c:44` | `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,          ...` |
| `ho_allowed` | function | `src/header_ops.c:32` | `int ho_allowed(ho_side side, char op, const char *name, size_t len)` |
| `ho_apply` | function | `src/header_ops.c:118` | `char *ho_apply(const char *lines, const char *block)` |
| `ho_cors_admits` | function | `src/header_ops.c:175` | `int ho_cors_admits(const char *lines, const char *origin)` |
| `ho_merge` | function | `src/header_ops.c:89` | `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)` |
| `ho_next` | function | `src/header_ops.c:67` | `int ho_next(const char **p, ho_op *out)` |
| `ho_removes` | function | `src/header_ops.c:83` | `int ho_removes(const char *block, const char *name)` |
| `ho_value` | function | `src/header_ops.c:158` | `long ho_value(const char *lines, const char *name, char *out, size_t cap)` |
| `in_list` | function | `src/header_ops.c:15` | `static int in_list(const char *const *l, size_t n, const char *name, size_t len)` |
| `line_at` | function | `src/header_ops.c:110` | `static const char *line_at(const char *s, size_t *name_len)` |
| `low` | function | `src/header_ops.c:7` | `static char low(char c)` |
| `name_ok` | function | `src/header_ops.c:22` | `static int name_ok(const char *s, size_t n)` |
| `same` | function | `src/header_ops.c:9` | `static int same(const char *a, size_t n, const char *b, size_t m)` |
| `chain_of` | function | `src/hit_stack.c:18` | `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)` |
| `hs_chain` | struct | `src/hit_stack.c:12` | `` |
| `hs_key` | struct | `src/hit_stack.c:9` | `` |
| `hs_pick` | function | `src/hit_stack.c:75` | `size_t hs_pick(const hs_elem *e, size_t n, double px, double py, dom_node_id *out, size_t cap)` |
| `inside` | function | `src/hit_stack.c:57` | `static int inside(const hs_elem *e, double px, double py)` |
| `is_layer` | function | `src/hit_stack.c:14` | `static int is_layer(const hs_elem *e)` |
| `k` | type_alias | `src/hit_stack.c:11` | `typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];` |
| `key_cmp` | function | `src/hit_stack.c:42` | `static int key_cmp(const hs_key *a, const hs_key *b)` |
| `over` | function | `src/hit_stack.c:49` | `static int over(const hs_chain *a, const hs_chain *b)` |
| `rank` | type_alias | `src/hit_stack.c:9` | `typedef struct hs_key { int rank;` |
| `targetable` | function | `src/hit_stack.c:62` | `static int targetable(const hs_elem *e, size_t i, double px, double py)` |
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
| `HCF_BIN_DIR` | macro | `src/host_conf.c:10` | `#define HCF_BIN_DIR` |
| `HCF_DATA_SUBDIR` | macro | `src/host_conf.c:11` | `#define HCF_DATA_SUBDIR` |
| `HCF_REPO_SUBDIR` | macro | `src/host_conf.c:12` | `#define HCF_REPO_SUBDIR` |
| `HCF_SELF_EXE` | macro | `src/host_conf.c:13` | `#define HCF_SELF_EXE` |
| `HCF_USER_SUBDIR` | macro | `src/host_conf.c:9` | `#define HCF_USER_SUBDIR` |
| `_DEFAULT_SOURCE` | macro | `src/host_conf.c:1` | `#define _DEFAULT_SOURCE` |
| `add_dir` | function | `src/host_conf.c:15` | `static void add_dir(hcf_dirs *out, const char *path)` |
| `hcf_load_allowlist` | function | `src/host_conf.c:102` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)` |
| `hcf_load_filter` | function | `src/host_conf.c:91` | `hb_set *hcf_load_filter(const hcf_dirs *dirs)` |
| `hcf_search_dirs` | function | `src/host_conf.c:41` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)` |
| `hcf_search_dirs_from_env` | function | `src/host_conf.c:54` | `void hcf_search_dirs_from_env(hcf_dirs *out)` |
| `hcf_shipped_dir` | function | `src/host_conf.c:25` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap)` |
| `load_into` | function | `src/host_conf.c:84` | `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)` |
| `read_conf` | function | `src/host_conf.c:63` | `static char *read_conf(const char *dir, const char *name)` |
| `HB_INIT_CAP` | macro | `src/hostblock.c:20` | `#define HB_INIT_CAP` |
| `HB_MAX_HOST` | macro | `src/hostblock.c:19` | `#define HB_MAX_HOST` |
| `count_one` | function | `src/hostblock.c:268` | `static int count_one(void *ctx, const char *domain)` |
| `hb_check` | function | `src/hostblock.c:203` | `hb_decision hb_check(const hb_set *s, const char *host)` |
| `hb_check_subresource` | function | `src/hostblock.c:228` | `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)` |
| `hb_count` | function | `src/hostblock.c:274` | `size_t hb_count(const hb_set *s, hb_list list)` |
| `hb_each` | function | `src/hostblock.c:253` | `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)` |
| `hb_free` | function | `src/hostblock.c:155` | `void hb_free(hb_set *s)` |
| `hb_is_allowlisted` | function | `src/hostblock.c:233` | `int hb_is_allowlisted(const hb_set *s, const char *host)` |
| `hb_lists` | function | `src/hostblock.c:261` | `int hb_lists(const hb_set *s, hb_list list, const char *host)` |
| `hb_load` | function | `src/hostblock.c:164` | `hb_status hb_load(hb_set *s, const char *text, hb_list list)` |
| `hb_new` | function | `src/hostblock.c:150` | `hb_set *hb_new(void)` |
| `hb_set` | struct | `src/hostblock.c:30` | `` |
| `hb_table` | struct | `src/hostblock.c:24` | `` |
| `is_domain_char` | function | `src/hostblock.c:128` | `static int is_domain_char(char c)` |
| `is_ip_token` | function | `src/hostblock.c:119` | `static int is_ip_token(const char *s, size_t n)` |
| `listed` | function | `src/hostblock.c:100` | `static int listed(const hb_set *s, hb_list list, const char *key)` |
| `lower` | function | `src/hostblock.c:113` | `static char lower(char c)` |
| `table_contains` | function | `src/hostblock.c:93` | `static int table_contains(const hb_table *t, const char *key)` |
| `table_free` | function | `src/hostblock.c:104` | `static void table_free(hb_table *t)` |
| `table_grow` | function | `src/hostblock.c:50` | `static int table_grow(hb_table *t, size_t newcap)` |
| `table_insert` | function | `src/hostblock.c:72` | `static int table_insert(hb_table *t, const char *key, size_t klen)` |
| `table_probe` | function | `src/hostblock.c:39` | `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` |
| `contains_ci` | function | `src/hostedit.c:170` | `static int contains_ci(const char *hs, size_t hl, const char *needle)` |
| `emit` | function | `src/hostedit.c:116` | `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)` |
| `has_host_cb` | function | `src/hostedit.c:106` | `static int has_host_cb(const char *ts, size_t tl, void *ctx)` |
| `he_cdn_kind` | function | `src/hostedit.c:228` | `he_cdn_kind_t he_cdn_kind(const char *url)` |
| `he_lower` | function | `src/hostedit.c:12` | `static char he_lower(char c)` |
| `he_make_line` | function | `src/hostedit.c:41` | `he_status he_make_line(const char *host, char *out, size_t cap)` |
| `he_rewrite` | function | `src/hostedit.c:126` | `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)` |
| `he_scan` | function | `src/hostedit.c:80` | `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` |
| `he_suggest` | function | `src/hostedit.c:219` | `int he_suggest(const char *text, const char *query,                char results[][HE_MAX_HOST + 1...` |
| `he_text_has_host` | function | `src/hostedit.c:110` | `int he_text_has_host(const char *text, const char *host)` |
| `is_blank` | function | `src/hostedit.c:124` | `static int is_blank(char c)` |
| `is_ip_token` | function | `src/hostedit.c:67` | `static int is_ip_token(const char *ts, const char *te)` |
| `is_label_char` | function | `src/hostedit.c:16` | `static int is_label_char(char c)` |
| `starts_with_ci` | function | `src/hostedit.c:183` | `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)` |
| `suggest_cb` | function | `src/hostedit.c:199` | `static int suggest_cb(const char *ts, size_t tl, void *vctx)` |
| `suggest_ctx` | struct | `src/hostedit.c:191` | `` |
| `valid_host` | function | `src/hostedit.c:22` | `static int valid_host(const char *host, size_t n)` |
| `_POSIX_C_SOURCE` | macro | `src/html_parse.c:9` | `#define _POSIX_C_SOURCE` |
| `attr_has_token_ci` | function | `src/html_parse.c:272` | `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` |
| `attr_is_event_handler` | function | `src/html_parse.c:47` | `static int attr_is_event_handler(const lxb_dom_attr_t *attr)` |
| `dup_bytes` | function | `src/html_parse.c:27` | `static char *dup_bytes(const lxb_char_t *src, size_t len)` |
| `hp_config_default` | function | `src/html_parse.c:370` | `hp_config hp_config_default(void)` |
| `hp_document` | struct | `src/html_parse.c:21` | `` |
| `hp_document_free` | function | `src/html_parse.c:499` | `void hp_document_free(hp_document *doc)` |
| `hp_document_root` | function | `src/html_parse.c:505` | `const void *hp_document_root(const hp_document *doc)` |
| `hp_element_count` | function | `src/html_parse.c:425` | `size_t hp_element_count(const hp_document *doc)` |
| `hp_event_handler_count` | function | `src/html_parse.c:445` | `size_t hp_event_handler_count(const hp_document *doc)` |
| `hp_extract_script_list` | function | `src/html_parse.c:180` | `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` |
| `hp_extract_stylesheets` | function | `src/html_parse.c:312` | `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)` |
| `hp_extract_text` | function | `src/html_parse.c:461` | `char *hp_extract_text(const hp_document *doc, size_t *out_len)` |
| `hp_free` | function | `src/html_parse.c:495` | `void hp_free(char *buf)` |
| `hp_free_scripts` | function | `src/html_parse.c:259` | `void hp_free_scripts(hp_script *scripts, size_t count)` |
| `hp_free_stylesheets` | function | `src/html_parse.c:341` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)` |
| `hp_get_title` | function | `src/html_parse.c:480` | `char *hp_get_title(const hp_document *doc, size_t *out_len)` |
| `hp_line_of` | function | `src/html_parse.c:510` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)` |
| `hp_parse` | function | `src/html_parse.c:389` | `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)` |
| `hp_script_count` | function | `src/html_parse.c:435` | `size_t hp_script_count(const hp_document *doc)` |
| `hp_validate_input` | function | `src/html_parse.c:379` | `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)` |
| `link_is_stylesheet` | function | `src/html_parse.c:293` | `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,      ...` |
| `lxb_dom_element_has_attribute` | function | `src/html_parse.c:251` | `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);` |
| `node_is_script` | function | `src/html_parse.c:54` | `static int node_is_script(const lxb_dom_node_t *node)` |
| `node_next` | function | `src/html_parse.c:37` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `script_classify` | function | `src/html_parse.c:139` | `static int script_classify(const lxb_dom_node_t *n,                            const lxb_char_t *...` |
| `strip_event_handlers` | function | `src/html_parse.c:347` | `static void strip_event_handlers(lxb_html_document_t *document)` |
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
| `decode` | function | `src/image_loader.c:73` | `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)` |
| `destroy` | function | `src/image_loader.c:65` | `static void destroy(il_loader *l)` |
| `il_close` | function | `src/image_loader.c:157` | `void il_close(il_loader *l)` |
| `il_loader` | struct | `src/image_loader.c:23` | `` |
| `il_new` | function | `src/image_loader.c:48` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)` |
| `il_req` | struct | `src/image_loader.c:17` | `` |
| `il_request` | function | `src/image_loader.c:128` | `int il_request(il_loader *l, const char *href, const char *data)` |
| `il_result_free` | function | `src/image_loader.c:39` | `void il_result_free(il_result *r)` |
| `il_uid` | function | `src/image_loader.c:46` | `uint64_t il_uid(const il_loader *l)` |
| `serve` | function | `src/image_loader.c:88` | `static void serve(il_loader *l, char *href, char *data)` |
| `thread_main` | function | `src/image_loader.c:108` | `static void *thread_main(void *arg)` |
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
| `finite_or_zero` | function | `src/inner_scroll.c:7` | `static double finite_or_zero(double v)` |
| `isc_can_move` | function | `src/inner_scroll.c:39` | `int isc_can_move(double top, double max, double delta)` |
| `isc_clamp` | function | `src/inner_scroll.c:34` | `double isc_clamp(double top, double max)` |
| `isc_clear` | function | `src/inner_scroll.c:9` | `void isc_clear(isc_table *t)` |
| `isc_from_thumb` | function | `src/inner_scroll.c:55` | `double isc_from_thumb(double track_h, double thumb_h, double max, double y)` |
| `isc_get` | function | `src/inner_scroll.c:13` | `double isc_get(const isc_table *t, uint32_t node)` |
| `isc_set` | function | `src/inner_scroll.c:20` | `void isc_set(isc_table *t, uint32_t node, double top)` |
| `isc_stick` | function | `src/inner_scroll.c:61` | `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,    ...` |
| `isc_thumb` | function | `src/inner_scroll.c:44` | `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h)` |
| `at` | function | `src/input_queue.c:24` | `static iq_item *at(const iq_queue *q, size_t i)` |
| `coalesce` | function | `src/input_queue.c:45` | `static int coalesce(iq_queue *q, const iq_item *it)` |
| `drop_tail` | function | `src/input_queue.c:37` | `static void drop_tail(iq_queue *q)` |
| `iq_clear` | function | `src/input_queue.c:132` | `void iq_clear(iq_queue *q)` |
| `iq_has_text` | function | `src/input_queue.c:102` | `int iq_has_text(const iq_queue *q, int node)` |
| `iq_hold` | function | `src/input_queue.c:118` | `void iq_hold(iq_queue *q)` |
| `iq_item_free` | function | `src/input_queue.c:16` | `void iq_item_free(iq_item *it)` |
| `iq_item_init` | function | `src/input_queue.c:9` | `void iq_item_init(iq_item *it, iq_kind kind, int node)` |
| `iq_pop` | function | `src/input_queue.c:92` | `int iq_pop(iq_queue *q, iq_item *out)` |
| `iq_push` | function | `src/input_queue.c:64` | `int iq_push(iq_queue *q, iq_item *it)` |
| `iq_release` | function | `src/input_queue.c:122` | `int iq_release(iq_queue *q, iq_item *up)` |
| `iq_take_key` | function | `src/input_queue.c:108` | `unsigned iq_take_key(iq_queue *q)` |
| `is_motion` | function | `src/input_queue.c:27` | `static int is_motion(const iq_item *it)` |
| `is_type` | function | `src/input_queue.c:33` | `static int is_type(const iq_item *it, const char *type)` |
| `jam_install` | function | `src/js_addons.c:61` | `int jam_install(js_context *jc, const char *page_url)` |
| `jad_install` | function | `src/js_adopt.c:90` | `int jad_install(js_context *jc)` |
| `jad_take` | function | `src/js_adopt.c:100` | `int jad_take(js_context *jc, char **out, size_t *len)` |
| `Blob` | class | `src/js_blob.c:31` | `` |
| `FileList` | class | `src/js_blob.c:50` | `` |
| `FormData` | class | `src/js_blob.c:88` | `` |
| `STR` | macro | `src/js_blob.c:10` | `#define STR(x)` |
| `STR_` | macro | `src/js_blob.c:9` | `#define STR_(x)` |
| `jbl_install` | function | `src/js_blob.c:160` | `int jbl_install(js_context *ctx)` |
| `jbl_install_input` | function | `src/js_blob.c:162` | `int jbl_install_input(js_context *ctx)` |
| `run` | function | `src/js_blob.c:150` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `X` | macro | `src/js_canvas.c:580` | `#define X(k)` |
| `Y` | macro | `src/js_canvas.c:581` | `#define Y(k)` |
| `_GNU_SOURCE` | macro | `src/js_canvas.c:5` | `#define _GNU_SOURCE` |
| `arg_num` | function | `src/js_canvas.c:107` | `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `array_len` | function | `src/js_canvas.c:294` | `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)` |
| `canvas_alloc` | function | `src/js_canvas.c:119` | `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` |
| `canvas_finalizer` | function | `src/js_canvas.c:77` | `static void canvas_finalizer(JSRuntime *rt, JSValue val)` |
| `canvas_of` | function | `src/js_canvas.c:103` | `static jc_canvas *canvas_of(JSValueConst v)` |
| `canvas_release` | function | `src/js_canvas.c:63` | `static void canvas_release(jc_canvas *cv)` |
| `decode_bytes` | function | `src/js_canvas.c:447` | `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)` |
| `dim_of` | function | `src/js_canvas.c:112` | `static uint32_t dim_of(double d)` |
| `image_finalizer` | function | `src/js_canvas.c:86` | `static void image_finalizer(JSRuntime *rt, JSValue val)` |
| `jc_canvas` | type_alias | `src/js_canvas.c:25` | `typedef struct jc_canvas jc_canvas;` |
| `jc_canvas` | struct | `src/js_canvas.c:38` | `` |
| `jc_canvas_pixels` | function | `src/js_canvas.c:1013` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)` |
| `jc_image` | struct | `src/js_canvas.c:45` | `` |
| `jc_install` | function | `src/js_canvas.c:951` | `jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user)` |
| `jc_state` | struct | `src/js_canvas.c:26` | `` |
| `jc_take_dirty` | function | `src/js_canvas.c:1005` | `int jc_take_dirty(js_context *ctx)` |
| `n_bind` | function | `src/js_canvas.c:162` | `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_color` | function | `src/js_canvas.c:278` | `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_composite` | function | `src/js_canvas.c:252` | `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_create` | function | `src/js_canvas.c:137` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dash` | function | `src/js_canvas.c:339` | `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode` | function | `src/js_canvas.c:456` | `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode_data` | function | `src/js_canvas.c:465` | `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dims` | function | `src/js_canvas.c:224` | `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_draw` | function | `src/js_canvas.c:359` | `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_argb` | function | `src/js_canvas.c:503` | `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_rgba` | function | `src/js_canvas.c:481` | `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_data` | function | `src/js_canvas.c:388` | `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_transform` | function | `src/js_canvas.c:242` | `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_grad` | function | `src/js_canvas.c:302` | `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_layout` | function | `src/js_canvas.c:532` | `static JSValue n_layout(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_norm` | function | `src/js_canvas.c:264` | `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_canvas.c:178` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_put_data` | function | `src/js_canvas.c:407` | `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_resize` | function | `src/js_canvas.c:154` | `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_snap` | function | `src/js_canvas.c:518` | `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_text` | function | `src/js_canvas.c:566` | `static JSValue n_text(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `new_image` | function | `src/js_canvas.c:427` | `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` |
| `refs` | type_alias | `src/js_canvas.c:26` | `typedef struct jc_state { int refs;` |
| `state_finalizer` | function | `src/js_canvas.c:73` | `static void state_finalizer(JSRuntime *rt, JSValue val)` |
| `state_from` | function | `src/js_canvas.c:994` | `static jc_state *state_from(js_context *ctx)` |
| `state_of` | function | `src/js_canvas.c:100` | `static jc_state *state_of(JSValueConst this_val)` |
| `state_unref` | function | `src/js_canvas.c:52` | `static void state_unref(jc_state *s)` |
| `unbind` | function | `src/js_canvas.c:56` | `static void unbind(jc_canvas *cv)` |
| `jcb_install` | function | `src/js_clipboard.c:50` | `int jcb_install(js_context *jc)` |
| `jcl_install` | function | `src/js_collection.c:58` | `int jcl_install(js_context *jc)` |
| `jcn_install` | function | `src/js_console.c:162` | `int jcn_install(JSContext *ctx)` |
| `jcn_page_frame` | function | `src/js_console.c:122` | `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col)` |
| `m_emit` | function | `src/js_console.c:138` | `static JSValue m_emit(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_is_proxy` | function | `src/js_console.c:157` | `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `fn` | type_alias | `src/js_cookie.c:11` | `typedef struct jck_state { jck_fn fn;` |
| `jck_finalize` | function | `src/js_cookie.c:15` | `static void jck_finalize(JSRuntime *rt, JSValueConst v)` |
| `jck_install` | function | `src/js_cookie.c:55` | `jd_status jck_install(js_context *jc, jck_fn fn, void *user)` |
| `jck_io` | function | `src/js_cookie.c:19` | `static JSValue jck_io(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jck_state` | struct | `src/js_cookie.c:12` | `` |
| `JCR_MAX_DATA` | macro | `src/js_crypto.c:18` | `#define JCR_MAX_DATA` |
| `ab` | function | `src/js_crypto.c:21` | `static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n)` |
| `buf` | function | `src/js_crypto.c:40` | `static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n)` |
| `jcr_install` | function | `src/js_crypto.c:614` | `int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)` |
| `n_cbc` | function | `src/js_crypto.c:160` | `static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ctr` | function | `src/js_crypto.c:176` | `static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ec_check` | function | `src/js_crypto.c:68` | `static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ec_gen` | function | `src/js_crypto.c:54` | `static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdh` | function | `src/js_crypto.c:81` | `static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdsa_sign` | function | `src/js_crypto.c:97` | `static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdsa_verify` | function | `src/js_crypto.c:112` | `static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_gcm` | function | `src/js_crypto.c:142` | `static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_hkdf` | function | `src/js_crypto.c:192` | `static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_hmac` | function | `src/js_crypto.c:124` | `static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pbkdf2` | function | `src/js_crypto.c:208` | `static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pkcs8_dec` | function | `src/js_crypto.c:268` | `static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pkcs8_enc` | function | `src/js_crypto.c:252` | `static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_random` | function | `src/js_crypto.c:44` | `static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |

Next: [SYMBOLS_p20.md](SYMBOLS_p20.md)
