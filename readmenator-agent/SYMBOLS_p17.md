# Symbols (page 17 of 24)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `_POSIX_C_SOURCE` | macro | `src/url.c:9` | `#define _POSIX_C_SOURCE` |
| `append_query_encoded` | function | `src/url.c:229` | `static int append_query_encoded(char *out, size_t outsz, const char *src)` |
| `assumed` | function | `src/url.c:254` | `* assumed (the caller already routed whitespace to search). */ static int looks_like_host(const c...` |
| `build_search` | function | `src/url.c:303` | `static url_status build_search(const char *query, char *out, size_t outsz)` |
| `cat_checked` | function | `src/url.c:40` | `static int cat_checked(char *out, size_t outsz, const char *src)` |
| `ci_prefix` | function | `src/url.c:20` | `static int ci_prefix(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/url.c:645` | `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,              ...` |
| `copy_checked` | function | `src/url.c:32` | `static int copy_checked(char *out, size_t outsz, const char *src)` |
| `dir_len` | function | `src/url.c:159` | `static size_t dir_len(const char *base)` |
| `host_equals` | function | `src/url.c:378` | `static int host_equals(const url_parts *p, const char *want)` |
| `is_space` | function | `src/url.c:218` | `static int is_space(int c)` |
| `is_unreserved` | function | `src/url.c:222` | `static int is_unreserved(int c)` |
| `ncat_checked` | function | `src/url.c:49` | `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` |
| `out_pop_segment` | function | `src/url.c:102` | `static void out_pop_segment(char *out, size_t *olen)` |
| `query_find_q` | function | `src/url.c:393` | `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` |
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_extract_userinfo` | function | `src/url.c:431` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:531` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:654` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_file` | function | `src/url.c:525` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:309` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:535` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_search_rewrite` | function | `src/url.c:411` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_split` | function | `src/url.c:584` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:688` | `url_status url_split_location(const char *url, url_parts *out)` |
| `url_validate_https` | function | `src/url.c:80` | `url_status url_validate_https(const char *url)` |
| `LX` | macro | `src/url_whatwg.c:11` | `#define LX(s)` |
| `MARK_N` | macro | `src/url_whatwg.c:43` | `#define MARK_N` |
| `contains` | function | `src/url_whatwg.c:60` | `static int contains(const char *s, size_t n, const char *pat, size_t pn)` |
| `emit` | function | `src/url_whatwg.c:128` | `static int emit(sink *k, const mark *m, uw_span *out)` |
| `enc` | type_alias | `src/url_whatwg.c:44` | `typedef struct mark { char raw[4], enc[10];` |
| `fill` | function | `src/url_whatwg.c:164` | `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` |
| `has_lone` | function | `src/url_whatwg.c:54` | `static int has_lone(const char *s, size_t n)` |
| `has_tuple_origin` | function | `src/url_whatwg.c:136` | `static int has_tuple_origin(const uw_span *proto)` |
| `is_hex` | function | `src/url_whatwg.c:46` | `static int is_hex(char c)` |
| `lone_percent` | function | `src/url_whatwg.c:50` | `static int lone_percent(const char *s, size_t n, size_t i)` |
| `mark` | struct | `src/url_whatwg.c:44` | `` |
| `mark_pick` | function | `src/url_whatwg.c:67` | `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` |
| `marked` | function | `src/url_whatwg.c:86` | `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` |
| `origin_of` | function | `src/url_whatwg.c:143` | `static int origin_of(uw_url *u, int nested)` |
| `parser_close` | function | `src/url_whatwg.c:206` | `static void parser_close(lxb_url_parser_t *p)` |
| `parser_open` | function | `src/url_whatwg.c:200` | `static lxb_url_parser_t *parser_open(void)` |
| `put` | function | `src/url_whatwg.c:16` | `static void put(sink *k, const char *d, size_t n)` |
| `sink` | struct | `src/url_whatwg.c:14` | `` |
| `sink_cb` | function | `src/url_whatwg.c:31` | `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)` |
| `unmark` | function | `src/url_whatwg.c:100` | `static void unmark(const mark *m, sink *k)` |
| `uw_free` | function | `src/url_whatwg.c:292` | `void uw_free(uw_url *u)` |
| `uw_parse` | function | `src/url_whatwg.c:212` | `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)` |
| `uw_set` | function | `src/url_whatwg.c:241` | `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)` |
| `valid_utf8` | function | `src/url_whatwg.c:113` | `static int valid_utf8(const char *s, size_t n)` |
| `finite4` | function | `src/video_controls.c:7` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:11` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:34` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:99` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:39` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |
| `vcl_layout` | function | `src/video_controls.c:15` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:90` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:54` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:66` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:82` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:59` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:26` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)` |
| `vsc_document` | function | `src/video_scan.c:11` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` |
| `WG_HDR` | macro | `src/wamr_glue.c:65` | `#define WG_HDR` |
| `configuration` | function | `src/wamr_glue.c:3` | `* configuration (WAMR_CFLAGS);` |
| `memcpy` | function | `src/wamr_glue.c:71` | `memcpy(p, &(size_t)` |
| `memcpy` | function | `src/wamr_glue.c:94` | `memcpy(q, &(size_t)` |
| `rt_of` | function | `src/wamr_glue.c:16` | `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)` |
| `wg_engine_new` | function | `src/wamr_glue.c:99` | `struct wasm_engine_t *wg_engine_new(size_t budget)` |
| `wg_free` | function | `src/wamr_glue.c:76` | `static void wg_free(void *ptr)` |
| `wg_heap_used` | function | `src/wamr_glue.c:109` | `size_t wg_heap_used(void)` |
| `wg_malloc` | function | `src/wamr_glue.c:67` | `static void *wg_malloc(unsigned int size)` |
| `wg_memory` | function | `src/wamr_glue.c:29` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)` |
| `wg_memory_grow` | function | `src/wamr_glue.c:42` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)` |
| `wg_prime_stack` | function | `src/wamr_glue.c:57` | `void wg_prime_stack(void)` |
| `wg_quiet` | function | `src/wamr_glue.c:53` | `void wg_quiet(void)` |
| `wg_realloc` | function | `src/wamr_glue.c:85` | `static void *wg_realloc(void *ptr, unsigned int size)` |
| `wg_set_budget` | function | `src/wamr_glue.c:20` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions)` |
| `check` | function | `src/web_storage.c:65` | `static int check(const char *blob, size_t len, size_t *bytes_out)` |
| `find` | function | `src/web_storage.c:118` | `static wst_origin *find(const wst_db *db, const char *origin)` |
| `get_u32` | function | `src/web_storage.c:25` | `static uint32_t get_u32(const unsigned char *p)` |
| `key_cmp` | function | `src/web_storage.c:56` | `static int key_cmp(const void *a, const void *b)` |
| `key_ref` | struct | `src/web_storage.c:54` | `` |
| `put_u32` | function | `src/web_storage.c:201` | `static void put_u32(char *b, uint32_t v)` |
| `utf8_ok` | function | `src/web_storage.c:32` | `static int utf8_ok(const unsigned char *s, size_t n)` |
| `wst_db` | struct | `src/web_storage.c:20` | `` |
| `wst_decode_check` | function | `src/web_storage.c:101` | `int wst_decode_check(const char *blob, size_t len)` |
| `wst_encode` | function | `src/web_storage.c:125` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)` |
| `wst_foreach` | function | `src/web_storage.c:181` | `int wst_foreach(const char *blob, size_t len,                 void (*fn)(void *ctx, const char *k...` |
| `wst_free` | function | `src/web_storage.c:109` | `void wst_free(wst_db *db)` |
| `wst_new` | function | `src/web_storage.c:105` | `wst_db *wst_new(void)` |
| `wst_origin` | struct | `src/web_storage.c:12` | `` |
| `wst_origin_bytes` | function | `src/web_storage.c:175` | `size_t wst_origin_bytes(const wst_db *db, const char *origin)` |
| `wst_pack` | function | `src/web_storage.c:206` | `int wst_pack(const char *const *keys, const size_t *klens,              const char *const *vals, ...` |
| `wst_replace` | function | `src/web_storage.c:140` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)` |
| `wc_derive` | function | `src/webcaps.c:17` | `wc_caps wc_derive(wc_input in)` |
| `wc_from_flags` | function | `src/webcaps.c:45` | `wc_caps wc_from_flags(bool js, bool css, bool images)` |
| `wc_render_caps` | function | `src/webcaps.c:56` | `rdp_caps wc_render_caps(wc_caps c)` |
| `wc_safe` | function | `src/webcaps.c:12` | `wc_caps wc_safe(void)` |
| `wc_tick_quota` | function | `src/webcaps.c:63` | `int wc_tick_quota(const wc_caps *c)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:28` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:129` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:145` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:101` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:86` | `static wf_ref *emit_slot(wf_list *out)` |
| `is_ws` | function | `src/webfont.c:19` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:23` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:313` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `scan_face_block` | function | `src/webfont.c:182` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:117` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_list_free` | function | `src/webfont.c:49` | `void wf_list_free(wf_list *l)` |
| `wf_ref_move` | function | `src/webfont.c:64` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:429` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:74` | `int wf_supported_format(const char *fmt)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:93` | `#define WF_DATA_URL_MAX` |
| `ctype_ok` | function | `src/webfont_load.c:25` | `static int ctype_ok(const char *ct)` |
| `document_pass` | function | `src/webfont_load.c:234` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:57` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `hash` | type_alias | `src/webfont_load.c:47` | `typedef struct wf_key { unsigned hash;` |
| `here` | function | `src/webfont_load.c:23` | `* filtered here (a "" hint may still name one);` |
| `key_find` | function | `src/webfont_load.c:68` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `ref` | function | `src/webfont_load.c:172` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:183` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:57` | `` |
| `wf_key` | struct | `src/webfont_load.c:47` | `` |
| `wf_load_document` | function | `src/webfont_load.c:269` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:275` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `WD_MAX_NAMES` | macro | `src/wl_display.c:10` | `#define WD_MAX_NAMES` |
| `WD_NAME_MAX` | macro | `src/wl_display.c:11` | `#define WD_NAME_MAX` |
| `WD_PREFIX` | macro | `src/wl_display.c:8` | `#define WD_PREFIX` |
| `WD_PREFIX_LEN` | macro | `src/wl_display.c:9` | `#define WD_PREFIX_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/wl_display.c:1` | `#define _POSIX_C_SOURCE` |
| `wd_index` | function | `src/wl_display.c:13` | `static int wd_index(const char *name, unsigned long *idx)` |
| `wd_pick` | function | `src/wl_display.c:27` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)` |
| `wd_resolve_env` | function | `src/wl_display.c:42` | `int wd_resolve_env(void)` |
| `WLG_POLL_MS` | macro | `src/wl_guard.c:17` | `#define WLG_POLL_MS` |
| `_DEFAULT_SOURCE` | macro | `src/wl_guard.c:5` | `#define _DEFAULT_SOURCE` |
| `guard_main` | function | `src/wl_guard.c:26` | `static void *guard_main(void *arg)` |
| `wl_guard` | struct | `src/wl_guard.c:19` | `` |
| `wlg_start` | function | `src/wl_guard.c:45` | `wl_guard *wlg_start(struct wl_display *display)` |
| `wlg_stop` | function | `src/wl_guard.c:61` | `void wlg_stop(wl_guard *g)` |
| `WH_READS_PER_PUMP` | macro | `src/ws_hub.c:21` | `#define WH_READS_PER_PUMP` |
| `WH_RECV_CHUNK` | macro | `src/ws_hub.c:22` | `#define WH_RECV_CHUNK` |
| `_POSIX_C_SOURCE` | macro | `src/ws_hub.c:6` | `#define _POSIX_C_SOURCE` |
| `conn_clear` | function | `src/ws_hub.c:98` | `static void conn_clear(wh_conn *c)` |
| `dup_str` | function | `src/ws_hub.c:54` | `static char *dup_str(const char *s)` |
| `fail_conn` | function | `src/ws_hub.c:257` | `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` |
| `find_id` | function | `src/ws_hub.c:104` | `static wh_conn *find_id(wh_hub *h, int id)` |
| `find_token` | function | `src/ws_hub.c:110` | `static wh_conn *find_token(wh_hub *h, uint64_t token)` |
| `job_free` | function | `src/ws_hub.c:63` | `static void job_free(wh_job *j)` |
| `job_str` | function | `src/ws_hub.c:71` | `static int job_str(wh_job *j, size_t slot, const char **field)` |
| `open_thread` | function | `src/ws_hub.c:79` | `static void *open_thread(void *arg)` |
| `used` | type_alias | `src/ws_hub.c:23` | `typedef struct wh_conn { int used;` |
| `wfd` | type_alias | `src/ws_hub.c:43` | `typedef struct wh_job { int wfd;` |
| `wh_close` | function | `src/ws_hub.c:227` | `void wh_close(wh_hub *h, int id)` |
| `wh_close_all` | function | `src/ws_hub.c:233` | `void wh_close_all(wh_hub *h)` |
| `wh_conn` | struct | `src/ws_hub.c:24` | `` |
| `wh_count` | function | `src/ws_hub.c:313` | `size_t wh_count(const wh_hub *h)` |
| `wh_free` | function | `src/ws_hub.c:129` | `void wh_free(wh_hub *h)` |
| `wh_hub` | struct | `src/ws_hub.c:35` | `` |
| `wh_job` | struct | `src/ws_hub.c:43` | `` |
| `wh_new` | function | `src/ws_hub.c:116` | `wh_hub *wh_new(void)` |
| `wh_notify_fd` | function | `src/ws_hub.c:144` | `int wh_notify_fd(const wh_hub *h)` |
| `wh_on_notify` | function | `src/ws_hub.c:191` | `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)` |
| `wh_on_readable` | function | `src/ws_hub.c:265` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)` |
| `wh_open_async` | function | `src/ws_hub.c:148` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)` |
| `wh_poll_fds` | function | `src/ws_hub.c:239` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)` |
| `wh_send` | function | `src/ws_hub.c:220` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)` |
| `ZM_LADDER_N` | macro | `src/zoom.c:12` | `#define ZM_LADDER_N` |
| `zm_apply` | function | `src/zoom.c:44` | `double zm_apply(double base_px, int pct)` |
| `zm_clamp` | function | `src/zoom.c:14` | `int zm_clamp(int pct)` |
| `zm_reset` | function | `src/zoom.c:36` | `int zm_reset(void)` |
| `zm_scale` | function | `src/zoom.c:40` | `double zm_scale(int pct)` |
| `zm_zoom_in` | function | `src/zoom.c:20` | `int zm_zoom_in(int pct)` |
| `zm_zoom_out` | function | `src/zoom.c:28` | `int zm_zoom_out(int pct)` |
| `CHECK` | macro | `tests/itest_secure_fetch.c:18` | `#define CHECK(cond, msg)` |
| `always_cancel` | function | `tests/itest_secure_fetch.c:16` | `static int always_cancel(void *ctx)` |
| `main` | function | `tests/itest_secure_fetch.c:28` | `int main(void)` |
| `main` | function | `tests/test_about_page.c:61` | `int main(void)` |
| `test_canonical` | function | `tests/test_about_page.c:52` | `static void test_canonical(void **state)` |
| `test_names_and_aliases` | function | `tests/test_about_page.c:10` | `static void test_names_and_aliases(void **state)` |
| `test_query_and_fragment` | function | `tests/test_about_page.c:35` | `static void test_query_and_fragment(void **state)` |
| `test_rejects_loose_names` | function | `tests/test_about_page.c:21` | `static void test_rejects_loose_names(void **state)` |
| `attr` | function | `tests/test_anchor.c:33` | `static const char *attr(const fixture *f, dom_node_id n, const char *name)` |
| `fixture` | struct | `tests/test_anchor.c:15` | `` |
| `load` | function | `tests/test_anchor.c:17` | `static int load(fixture *f, const char *html)` |
| `main` | function | `tests/test_anchor.c:222` | `int main(void)` |
| `tag` | function | `tests/test_anchor.c:29` | `static const char *tag(const fixture *f, dom_node_id n)` |
| `test_collect_subtree_then_following` | function | `tests/test_anchor.c:134` | `static void test_collect_subtree_then_following(void **state)` |
| `test_percent_decode` | function | `tests/test_anchor.c:37` | `static void test_percent_decode(void **state)` |
| `test_resolve_decoded` | function | `tests/test_anchor.c:97` | `static void test_resolve_decoded(void **state)` |
| `test_resolve_id_then_name` | function | `tests/test_anchor.c:54` | `static void test_resolve_id_then_name(void **state)` |
| `test_resolve_name_only_on_a` | function | `tests/test_anchor.c:71` | `static void test_resolve_name_only_on_a(void **state)` |
| `test_resolve_rejects_detached_and_bad_args` | function | `tests/test_anchor.c:112` | `static void test_resolve_rejects_detached_and_bad_args(void **state)` |
| `test_resolve_top_and_empty` | function | `tests/test_anchor.c:80` | `static void test_resolve_top_and_empty(void **state)` |
| `test_scroll_for` | function | `tests/test_anchor.c:212` | `static void test_scroll_for(void **state)` |
| `test_target_box` | function | `tests/test_anchor.c:163` | `static void test_target_box(void **state)` |
| `test_target_top` | function | `tests/test_anchor.c:186` | `static void test_target_top(void **state)` |
| `unload` | function | `tests/test_anchor.c:24` | `static void unload(fixture *f)` |
| `main` | function | `tests/test_anti_fp.c:197` | `int main(void)` |
| `test_boolean_props` | function | `tests/test_anti_fp.c:74` | `static void test_boolean_props(void **state)` |
| `test_bucket_screen` | function | `tests/test_anti_fp.c:83` | `static void test_bucket_screen(void **state)` |
| `test_coarsen_time` | function | `tests/test_anti_fp.c:18` | `static void test_coarsen_time(void **state)` |
| `test_identity_is_fixed` | function | `tests/test_anti_fp.c:34` | `static void test_identity_is_fixed(void **state)` |
| `test_legacy_identity_fixed` | function | `tests/test_anti_fp.c:61` | `static void test_legacy_identity_fixed(void **state)` |
| `test_origin_key_deterministic` | function | `tests/test_anti_fp.c:146` | `static void test_origin_key_deterministic(void **state)` |
| `test_origin_key_empty_namespace` | function | `tests/test_anti_fp.c:171` | `static void test_origin_key_empty_namespace(void **state)` |
| `test_origin_key_per_session` | function | `tests/test_anti_fp.c:165` | `static void test_origin_key_per_session(void **state)` |
| `test_origin_key_per_site` | function | `tests/test_anti_fp.c:153` | `static void test_origin_key_per_site(void **state)` |
| `test_origin_key_unlinks_readback` | function | `tests/test_anti_fp.c:183` | `static void test_origin_key_unlinks_readback(void **state)` |
| `test_perturb_bounded_lsb` | function | `tests/test_anti_fp.c:111` | `static void test_perturb_bounded_lsb(void **state)` |
| `test_perturb_deterministic` | function | `tests/test_anti_fp.c:101` | `static void test_perturb_deterministic(void **state)` |
| `test_perturb_key_sensitive` | function | `tests/test_anti_fp.c:126` | `static void test_perturb_key_sensitive(void **state)` |
| `test_perturb_safe_edges` | function | `tests/test_anti_fp.c:136` | `static void test_perturb_safe_edges(void **state)` |
| `cx` | function | `tests/test_app_menu.c:11` | `static double cx(am_rect r)` |
| `cy` | function | `tests/test_app_menu.c:12` | `static double cy(am_rect r)` |
| `main` | function | `tests/test_app_menu.c:122` | `int main(void)` |
| `test_hit_matches_geometry` | function | `tests/test_app_menu.c:62` | `static void test_hit_matches_geometry(void **state)` |
| `test_keyboard_step_skips_separators` | function | `tests/test_app_menu.c:105` | `static void test_keyboard_step_skips_separators(void **state)` |
| `test_layout_right_aligned_and_stacked` | function | `tests/test_app_menu.c:37` | `static void test_layout_right_aligned_and_stacked(void **state)` |
| `test_model_is_firefox_like` | function | `tests/test_app_menu.c:14` | `static void test_model_is_firefox_like(void **state)` |
| `test_short_window_compresses_inside_panel` | function | `tests/test_app_menu.c:90` | `static void test_short_window_compresses_inside_panel(void **state)` |
| `dbl_eq` | function | `tests/test_block_flow.c:21` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_block_flow.c:105` | `int main(void)` |
| `test_collapse_n_edges` | function | `tests/test_block_flow.c:84` | `static void test_collapse_n_edges(void **state)` |
| `test_collapse_n_matches_binary` | function | `tests/test_block_flow.c:70` | `static void test_collapse_n_matches_binary(void **state)` |
| `test_margins_adjoin` | function | `tests/test_block_flow.c:95` | `static void test_margins_adjoin(void **state)` |
| `test_non_finite_is_absent` | function | `tests/test_block_flow.c:59` | `static void test_non_finite_is_absent(void **state)` |
| `test_two_negative_take_the_most_negative` | function | `tests/test_block_flow.c:50` | `static void test_two_negative_take_the_most_negative(void **state)` |
| `test_two_positive_collapse_to_max` | function | `tests/test_block_flow.c:29` | `static void test_two_positive_collapse_to_max(void **state)` |
| `main` | function | `tests/test_box_blur.c:181` | `int main(void)` |
| `mass` | function | `tests/test_box_blur.c:11` | `static long mass(const unsigned char *b, int n)` |
| `put_px` | function | `tests/test_box_blur.c:80` | `static void put_px(unsigned char *d, int stride, int x, int y, unsigned char a)` |
| `ref_blur` | function | `tests/test_box_blur.c:147` | `static void ref_blur(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `ref_line` | function | `tests/test_box_blur.c:134` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `rng_next` | function | `tests/test_box_blur.c:159` | `static unsigned rng_next(unsigned *s)` |
| `test_blur_matches_reference_byte_for_byte` | function | `tests/test_box_blur.c:161` | `static void test_blur_matches_reference_byte_for_byte(void **state)` |
| `test_box_sizes` | function | `tests/test_box_blur.c:17` | `static void test_box_sizes(void **state)` |
| `test_impulse_conserves_mass_and_is_symmetric` | function | `tests/test_box_blur.c:34` | `static void test_impulse_conserves_mass_and_is_symmetric(void **state)` |
| `test_ink_rect_covers_every_pixel_the_blur_can_touch` | function | `tests/test_box_blur.c:112` | `static void test_ink_rect_covers_every_pixel_the_blur_can_touch(void **state)` |
| `test_ink_rect_empty_surface_has_no_ink` | function | `tests/test_box_blur.c:85` | `static void test_ink_rect_empty_surface_has_no_ink(void **state)` |
| `test_ink_rect_grows_by_the_blur_reach_and_clamps` | function | `tests/test_box_blur.c:93` | `static void test_ink_rect_grows_by_the_blur_reach_and_clamps(void **state)` |
| `test_invalid_arguments` | function | `tests/test_box_blur.c:69` | `static void test_invalid_arguments(void **state)` |
| `test_uniform_interior_unchanged` | function | `tests/test_box_blur.c:58` | `static void test_uniform_interior_unchanged(void **state)` |
| `test_zero_sigma_is_identity` | function | `tests/test_box_blur.c:50` | `static void test_zero_sigma_is_identity(void **state)` |
| `main` | function | `tests/test_box_hit.c:84` | `int main(void)` |
| `test_degenerate_skipped` | function | `tests/test_box_hit.c:50` | `static void test_degenerate_skipped(void **state)` |
| `test_descendant_beats_smaller_ancestor` | function | `tests/test_box_hit.c:68` | `static void test_descendant_beats_smaller_ancestor(void **state)` |
| `test_half_open_edges` | function | `tests/test_box_hit.c:28` | `static void test_half_open_edges(void **state)` |
| `test_innermost_wins` | function | `tests/test_box_hit.c:14` | `static void test_innermost_wins(void **state)` |
| `test_ties_layer_then_order` | function | `tests/test_box_hit.c:37` | `static void test_ties_layer_then_order(void **state)` |
| `assert_edges` | function | `tests/test_box_style.c:28` | `static void assert_edges(bx_edges e, double t, double r, double b, double l)` |
| `dbl_eq` | function | `tests/test_box_style.c:23` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_box_style.c:726` | `int main(void)` |
| `percentage` | function | `tests/test_box_style.c:543` | `* percentage (a plain `width:50%` leaves the px half UNSET, a plain `width:300px`  * leaves the p...` |
| `test_block_ua_box_heading_level_wins` | function | `tests/test_box_style.c:206` | `static void test_block_ua_box_heading_level_wins(void **state)` |
| `test_block_ua_box_is_content_independent` | function | `tests/test_box_style.c:195` | `static void test_block_ua_box_is_content_independent(void **state)` |
| `test_block_ua_box_is_total` | function | `tests/test_box_style.c:228` | `static void test_block_ua_box_is_total(void **state)` |
| `test_block_ua_box_list_item_wins_over_ancestor` | function | `tests/test_box_style.c:219` | `static void test_block_ua_box_list_item_wins_over_ancestor(void **state)` |
| `test_blockquote` | function | `tests/test_box_style.c:77` | `static void test_blockquote(void **state)` |
| `test_body_has_no_margin` | function | `tests/test_box_style.c:35` | `static void test_body_has_no_margin(void **state)` |
| `test_border_box_height` | function | `tests/test_box_style.c:475` | `static void test_border_box_height(void **state)` |
| `test_border_span` | function | `tests/test_box_style.c:646` | `static void test_border_span(void **state)` |
| `test_case_insensitive` | function | `tests/test_box_style.c:111` | `static void test_case_insensitive(void **state)` |
| `test_content_clipped` | function | `tests/test_box_style.c:493` | `static void test_content_clipped(void **state)` |
| `test_definite_content_h` | function | `tests/test_box_style.c:688` | `static void test_definite_content_h(void **state)` |
| `test_display_name` | function | `tests/test_box_style.c:375` | `static void test_display_name(void **state)` |
| `test_display_none_for_non_rendered` | function | `tests/test_box_style.c:102` | `static void test_display_none_for_non_rendered(void **state)` |
| `test_div_is_block` | function | `tests/test_box_style.c:134` | `static void test_div_is_block(void **state)` |
| `test_flex_max_clamp` | function | `tests/test_box_style.c:611` | `static void test_flex_max_clamp(void **state)` |
| `test_flex_min_clamp` | function | `tests/test_box_style.c:659` | `static void test_flex_min_clamp(void **state)` |
| `test_heading_ladder` | function | `tests/test_box_style.c:50` | `static void test_heading_ladder(void **state)` |
| `test_hr` | function | `tests/test_box_style.c:84` | `static void test_hr(void **state)` |
| `test_inline_and_inline_block` | function | `tests/test_box_style.c:91` | `static void test_inline_and_inline_block(void **state)` |
| `test_line_height_px` | function | `tests/test_box_style.c:701` | `static void test_line_height_px(void **state)` |
| `test_lists` | function | `tests/test_box_style.c:66` | `static void test_lists(void **state)` |
| `test_paragraph` | function | `tests/test_box_style.c:43` | `static void test_paragraph(void **state)` |
| `test_parse_display_case_and_trim` | function | `tests/test_box_style.c:348` | `static void test_parse_display_case_and_trim(void **state)` |
| `test_parse_display_errors` | function | `tests/test_box_style.c:357` | `static void test_parse_display_errors(void **state)` |
| `test_parse_display_inline_aliases` | function | `tests/test_box_style.c:339` | `static void test_parse_display_inline_aliases(void **state)` |
| `test_parse_display_keywords` | function | `tests/test_box_style.c:320` | `static void test_parse_display_keywords(void **state)` |
| `test_pct_block_size` | function | `tests/test_box_style.c:672` | `static void test_pct_block_size(void **state)` |
| `test_place_centering` | function | `tests/test_box_style.c:408` | `static void test_place_centering(void **state)` |
| `test_place_declared_width_overflows` | function | `tests/test_box_style.c:627` | `static void test_place_declared_width_overflows(void **state)` |
| `test_place_failclosed_bounds` | function | `tests/test_box_style.c:432` | `static void test_place_failclosed_bounds(void **state)` |
| `test_place_insets` | function | `tests/test_box_style.c:420` | `static void test_place_insets(void **state)` |
| `test_place_max_width_caps` | function | `tests/test_box_style.c:397` | `static void test_place_max_width_caps(void **state)` |
| `test_place_no_box_is_identity` | function | `tests/test_box_style.c:390` | `static void test_place_no_box_is_identity(void **state)` |
| `test_rel_shift` | function | `tests/test_box_style.c:713` | `static void test_rel_shift(void **state)` |
| `test_table_role_from_tag` | function | `tests/test_box_style.c:243` | `static void test_table_role_from_tag(void **state)` |
| `test_table_role_is_total` | function | `tests/test_box_style.c:273` | `static void test_table_role_is_total(void **state)` |
| `test_ua_case_insensitive_and_trimmed` | function | `tests/test_box_style.c:283` | `static void test_ua_case_insensitive_and_trimmed(void **state)` |
| `test_ua_code_space_is_total` | function | `tests/test_box_style.c:309` | `static void test_ua_code_space_is_total(void **state)` |
| `test_ua_fails_closed` | function | `tests/test_box_style.c:291` | `static void test_ua_fails_closed(void **state)` |
| `test_ua_list_item_is_distinct_but_unspaced` | function | `tests/test_box_style.c:182` | `static void test_ua_list_item_is_distinct_but_unspaced(void **state)` |
| `test_ua_spaced_tags_round_trip` | function | `tests/test_box_style.c:162` | `static void test_ua_spaced_tags_round_trip(void **state)` |
| `test_ua_structural_wrappers_have_no_margin` | function | `tests/test_box_style.c:145` | `static void test_ua_structural_wrappers_have_no_margin(void **state)` |
| `test_unknown_and_null_are_neutral_inline` | function | `tests/test_box_style.c:119` | `static void test_unknown_and_null_are_neutral_inline(void **state)` |
| `test_width_cap2_is_min_of_two_values` | function | `tests/test_box_style.c:524` | `static void test_width_cap2_is_min_of_two_values(void **state)` |
| `test_width_cap_pct` | function | `tests/test_box_style.c:509` | `static void test_width_cap_pct(void **state)` |
| `width` | function | `tests/test_box_style.c:553` | `* a negative width (CSS Values 4 section 10.1: out-of-range calc() results are * clamped at used-value time). */...` |
| `UNSET4` | macro | `tests/test_box_tree.c:633` | `#define UNSET4` |
| `assert_rect` | function | `tests/test_box_tree.c:29` | `static void assert_rect(const bt_node *n, double x, double y, double w, double h)` |
| `card` | function | `tests/test_box_tree.c:772` | `* containing block climbs the unplaced card(1) → placed ancestor(0, x=100). */ assert_true(dbl_eq(out[2].x, 100));` |
| `dbox` | function | `tests/test_box_tree.c:1143` | `static pv_box_def dbox(int parent, int position, int z)` |
| `main` | function | `tests/test_box_tree.c:1393` | `int main(void)` |
| `naive_order` | function | `tests/test_box_tree.c:1361` | `static void naive_order(const pv_box_def *b, size_t n, size_t i, char *seen, size_t *rank, size_t...` |
| `pin_box` | function | `tests/test_box_tree.c:857` | `static pv_box_def pin_box(int parent, int position)` |
| `test_abspos_resolves_against_placed_ancestor` | function | `tests/test_box_tree.c:747` | `static void test_abspos_resolves_against_placed_ancestor(void **state)` |
| `test_abspos_unplaced_without_anchor_falls_to_viewport` | function | `tests/test_box_tree.c:777` | `static void test_abspos_unplaced_without_anchor_falls_to_viewport(void **state)` |
| `test_block_stacking_with_collapse` | function | `tests/test_box_tree.c:63` | `static void test_block_stacking_with_collapse(void **state)` |
| `test_box_hidden_ancestor` | function | `tests/test_box_tree.c:809` | `static void test_box_hidden_ancestor(void **state)` |
| `test_box_hidden_fail_closed` | function | `tests/test_box_tree.c:822` | `static void test_box_hidden_fail_closed(void **state)` |
| `test_box_hidden_self` | function | `tests/test_box_tree.c:797` | `static void test_box_hidden_self(void **state)` |
| `test_child_of_negative_context_follows_it` | function | `tests/test_box_tree.c:1203` | `static void test_child_of_negative_context_follows_it(void **state)` |
| `test_children_cap` | function | `tests/test_box_tree.c:389` | `static void test_children_cap(void **state)` |
| `test_defer_fails_open` | function | `tests/test_box_tree.c:1346` | `static void test_defer_fails_open(void **state)` |
| `test_defer_nested_higher_z_keeps_own_turn` | function | `tests/test_box_tree.c:1308` | `static void test_defer_nested_higher_z_keeps_own_turn(void **state)` |
| `test_defer_outermost_root_and_negative_z` | function | `tests/test_box_tree.c:1284` | `static void test_defer_outermost_root_and_negative_z(void **state)` |
| `test_defer_relative_after_abs` | function | `tests/test_box_tree.c:1240` | `static void test_defer_relative_after_abs(void **state)` |
| `test_defer_relative_before_abs_is_not_deferred` | function | `tests/test_box_tree.c:1257` | `static void test_defer_relative_before_abs_is_not_deferred(void **state)` |
| `test_defer_respects_z_order` | function | `tests/test_box_tree.c:1269` | `static void test_defer_respects_z_order(void **state)` |
| `test_defer_uses_tree_order_not_index` | function | `tests/test_box_tree.c:1330` | `static void test_defer_uses_tree_order_not_index(void **state)` |
| `test_depth_cap` | function | `tests/test_box_tree.c:399` | `static void test_depth_cap(void **state)` |
| `test_display_none_skipped` | function | `tests/test_box_tree.c:354` | `static void test_display_none_skipped(void **state)` |
| `test_fixed_pinned_absolute_is_not` | function | `tests/test_box_tree.c:878` | `static void test_fixed_pinned_absolute_is_not(void **state)` |
| `test_fixed_pinned_captured_by_transform_or_filter` | function | `tests/test_box_tree.c:888` | `static void test_fixed_pinned_captured_by_transform_or_filter(void **state)` |
| `test_fixed_pinned_fails_open` | function | `tests/test_box_tree.c:913` | `static void test_fixed_pinned_fails_open(void **state)` |
| `test_fixed_pinned_self_and_subtree` | function | `tests/test_box_tree.c:867` | `static void test_fixed_pinned_self_and_subtree(void **state)` |
| `test_flex_auto_margin_pushes_item` | function | `tests/test_box_tree.c:96` | `static void test_flex_auto_margin_pushes_item(void **state)` |
| `test_flex_cross_axis_align` | function | `tests/test_box_tree.c:214` | `static void test_flex_cross_axis_align(void **state)` |
| `test_flex_gap_and_justify_center` | function | `tests/test_box_tree.c:114` | `static void test_flex_gap_and_justify_center(void **state)` |
| `test_flex_negative_gap` | function | `tests/test_box_tree.c:379` | `static void test_flex_negative_gap(void **state)` |
| `test_flex_nowrap_default_single_line_unchanged` | function | `tests/test_box_tree.c:152` | `static void test_flex_nowrap_default_single_line_unchanged(void **state)` |
| `test_flex_row_grow` | function | `tests/test_box_tree.c:76` | `static void test_flex_row_grow(void **state)` |
| `test_flex_single_line_definite_height` | function | `tests/test_box_tree.c:1090` | `static void test_flex_single_line_definite_height(void **state)` |
| `test_flex_wrap_reverse_two_lines` | function | `tests/test_box_tree.c:172` | `static void test_flex_wrap_reverse_two_lines(void **state)` |
| `test_flex_wrap_row_gap_distinct_from_gap` | function | `tests/test_box_tree.c:194` | `static void test_flex_wrap_row_gap_distinct_from_gap(void **state)` |
| `test_flex_wrap_two_lines` | function | `tests/test_box_tree.c:130` | `static void test_flex_wrap_two_lines(void **state)` |
| `test_grid` | function | `tests/test_box_tree.c:271` | `static void test_grid(void **state)` |
| `test_grid_bad_columns` | function | `tests/test_box_tree.c:369` | `static void test_grid_bad_columns(void **state)` |
| `test_grid_column_span` | function | `tests/test_box_tree.c:310` | `static void test_grid_column_span(void **state)` |
| `test_grid_justify_self` | function | `tests/test_box_tree.c:1117` | `static void test_grid_justify_self(void **state)` |
| `test_grid_row_gap_distinct_from_gap` | function | `tests/test_box_tree.c:232` | `static void test_grid_row_gap_distinct_from_gap(void **state)` |
| `test_grid_row_tracks_definite_height` | function | `tests/test_box_tree.c:1027` | `static void test_grid_row_tracks_definite_height(void **state)` |
| `test_grid_spanning_item_fits_tracked_rows` | function | `tests/test_box_tree.c:1066` | `static void test_grid_spanning_item_fits_tracked_rows(void **state)` |
| `test_grid_weighted_tracks` | function | `tests/test_box_tree.c:292` | `static void test_grid_weighted_tracks(void **state)` |
| `test_grid_without_row_gap_falls_back_to_gap` | function | `tests/test_box_tree.c:255` | `static void test_grid_without_row_gap_falls_back_to_gap(void **state)` |
| `test_leaf` | function | `tests/test_box_tree.c:41` | `static void test_leaf(void **state)` |
| `test_leaf_with_padding` | function | `tests/test_box_tree.c:48` | `static void test_leaf_with_padding(void **state)` |
| `test_nested_flex_in_block` | function | `tests/test_box_tree.c:330` | `static void test_nested_flex_in_block(void **state)` |
| `test_null_root` | function | `tests/test_box_tree.c:36` | `static void test_null_root(void **state)` |
| `test_oof_anchor_none_on_static_chain` | function | `tests/test_box_tree.c:925` | `static void test_oof_anchor_none_on_static_chain(void **state)` |
| `test_oof_anchor_self` | function | `tests/test_box_tree.c:935` | `static void test_oof_anchor_self(void **state)` |
| `test_oof_anchor_via_ancestor` | function | `tests/test_box_tree.c:942` | `static void test_oof_anchor_via_ancestor(void **state)` |
| `test_oof_avail_stretch_and_shrink` | function | `tests/test_box_tree.c:1006` | `static void test_oof_avail_stretch_and_shrink(void **state)` |
| `test_oof_fail_open` | function | `tests/test_box_tree.c:984` | `static void test_oof_fail_open(void **state)` |
| `test_oof_nested_absolute_anchor_vs_root` | function | `tests/test_box_tree.c:955` | `static void test_oof_nested_absolute_anchor_vs_root(void **state)` |
| `test_oof_relative_does_not_anchor` | function | `tests/test_box_tree.c:970` | `static void test_oof_relative_does_not_anchor(void **state)` |
| `test_positioning_absolute_against_ancestor` | function | `tests/test_box_tree.c:463` | `static void test_positioning_absolute_against_ancestor(void **state)` |
| `test_positioning_absolute_against_viewport` | function | `tests/test_box_tree.c:486` | `static void test_positioning_absolute_against_viewport(void **state)` |
| `test_positioning_doc_order_tiebreak` | function | `tests/test_box_tree.c:560` | `static void test_positioning_doc_order_tiebreak(void **state)` |
| `test_positioning_fixed_against_viewport` | function | `tests/test_box_tree.c:503` | `static void test_positioning_fixed_against_viewport(void **state)` |
| `test_positioning_nbox_cap` | function | `tests/test_box_tree.c:612` | `static void test_positioning_nbox_cap(void **state)` |
| `test_positioning_no_insets` | function | `tests/test_box_tree.c:578` | `static void test_positioning_no_insets(void **state)` |
| `test_positioning_null_args` | function | `tests/test_box_tree.c:416` | `static void test_positioning_null_args(void **state)` |
| `test_positioning_null_geometry` | function | `tests/test_box_tree.c:595` | `static void test_positioning_null_geometry(void **state)` |
| `test_positioning_relative_offset` | function | `tests/test_box_tree.c:442` | `static void test_positioning_relative_offset(void **state)` |
| `test_positioning_stacking_order` | function | `tests/test_box_tree.c:540` | `static void test_positioning_stacking_order(void **state)` |
| `test_positioning_static_unchanged` | function | `tests/test_box_tree.c:430` | `static void test_positioning_static_unchanged(void **state)` |
| `test_positioning_sticky_treated_as_relative` | function | `tests/test_box_tree.c:522` | `static void test_positioning_sticky_treated_as_relative(void **state)` |
| `test_relative_context_does_not_capture` | function | `tests/test_box_tree.c:1222` | `static void test_relative_context_does_not_capture(void **state)` |
| `test_static_position_absolute_auto_insets` | function | `tests/test_box_tree.c:636` | `static void test_static_position_absolute_auto_insets(void **state)` |
| `test_static_position_explicit_insets_win` | function | `tests/test_box_tree.c:668` | `static void test_static_position_explicit_insets_win(void **state)` |
| `test_static_position_fixed_auto_insets` | function | `tests/test_box_tree.c:652` | `static void test_static_position_fixed_auto_insets(void **state)` |
| `test_static_position_mixed_axis` | function | `tests/test_box_tree.c:689` | `static void test_static_position_mixed_axis(void **state)` |
| `test_static_position_null_arrays_legacy` | function | `tests/test_box_tree.c:729` | `static void test_static_position_null_arrays_legacy(void **state)` |
| `test_static_position_right_inset_keeps_anchor` | function | `tests/test_box_tree.c:709` | `static void test_static_position_right_inset_keeps_anchor(void **state)` |
| `test_tree_order_matches_recursive_walk` | function | `tests/test_box_tree.c:1368` | `static void test_tree_order_matches_recursive_walk(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_browser.c:8` | `#define _POSIX_C_SOURCE` |
| `back` | function | `tests/test_browser.c:28` | `static browser_status back(browser_state *bs)` |
| `entry` | function | `tests/test_browser.c:522` | `* returns to the COMMITTED entry (c), with its whole history intact. */ assert_int_equal(browser_back(&bs), BROWSER_OK);` |
| `fwd` | function | `tests/test_browser.c:33` | `static browser_status fwd(browser_state *bs)` |
| `main` | function | `tests/test_browser.c:594` | `int main(void)` |
| `nav` | function | `tests/test_browser.c:23` | `static browser_status nav(browser_state *bs, const char *url)` |
| `test_accepts_https_and_file` | function | `tests/test_browser.c:127` | `static void test_accepts_https_and_file(void **state)` |
| `test_back_forward_bounds` | function | `tests/test_browser.c:98` | `static void test_back_forward_bounds(void **state)` |
| `test_closed_tabs` | function | `tests/test_browser.c:397` | `static void test_closed_tabs(void **state)` |
| `test_commit_keeps_entry` | function | `tests/test_browser.c:460` | `static void test_commit_keeps_entry(void **state)` |
| `test_entry_scroll` | function | `tests/test_browser.c:560` | `static void test_entry_scroll(void **state)` |
| `test_exceptions` | function | `tests/test_browser.c:271` | `static void test_exceptions(void **state)` |
| `test_init` | function | `tests/test_browser.c:39` | `static void test_init(void **state)` |
| `test_multi_step_back_is_one_pending` | function | `tests/test_browser.c:506` | `static void test_multi_step_back_is_one_pending(void **state)` |
| `test_navigate_from_middle_discards_future` | function | `tests/test_browser.c:80` | `static void test_navigate_from_middle_discards_future(void **state)` |
| `test_navigate_history` | function | `tests/test_browser.c:50` | `static void test_navigate_history(void **state)` |
| `test_navigate_replaces_pending` | function | `tests/test_browser.c:478` | `static void test_navigate_replaces_pending(void **state)` |
| `test_pending_guards_push_state` | function | `tests/test_browser.c:531` | `static void test_pending_guards_push_state(void **state)` |
| `test_push_state_rejects_and_guards` | function | `tests/test_browser.c:380` | `static void test_push_state_rejects_and_guards(void **state)` |
| `test_push_state_same_document` | function | `tests/test_browser.c:347` | `static void test_push_state_same_document(void **state)` |
| `test_rejects_invalid_url` | function | `tests/test_browser.c:114` | `static void test_rejects_invalid_url(void **state)` |
| `test_set_page` | function | `tests/test_browser.c:215` | `static void test_set_page(void **state)` |
| `test_set_page_sanitizes_invalid_utf8` | function | `tests/test_browser.c:237` | `static void test_set_page_sanitizes_invalid_utf8(void **state)` |
| `test_status_toast` | function | `tests/test_browser.c:296` | `static void test_status_toast(void **state)` |
| `test_status_truncates` | function | `tests/test_browser.c:328` | `static void test_status_truncates(void **state)` |
| `test_stop_restores_history` | function | `tests/test_browser.c:432` | `static void test_stop_restores_history(void **state)` |
| `test_url_bar_editing` | function | `tests/test_browser.c:141` | `static void test_url_bar_editing(void **state)` |
| `test_url_bar_selection` | function | `tests/test_browser.c:171` | `static void test_url_bar_selection(void **state)` |
| `NOW` | macro | `tests/test_cached_fetch.c:12` | `#define NOW` |
| `_GNU_SOURCE` | macro | `tests/test_cached_fetch.c:1` | `#define _GNU_SOURCE` |
| `fake_fetch` | function | `tests/test_cached_fetch.c:23` | `static sf_status fake_fetch(const char *url, sf_config *cfg, sf_response *out, int *dg, int al)` |
| `get` | function | `tests/test_cached_fetch.c:61` | `static sf_status get(const char *part, const char *url, sf_config *cfg, sf_response *r, time_t now)` |
| `main` | function | `tests/test_cached_fetch.c:173` | `int main(void)` |
| `setup` | function | `tests/test_cached_fetch.c:44` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_cached_fetch.c:53` | `static int teardown(void **state)` |
| `test_miss_fetches_stores_then_fresh_hit_skips_network` | function | `tests/test_cached_fetch.c:66` | `static void test_miss_fetches_stores_then_fresh_hit_skips_network(void **state)` |
| `test_no_store_credentials_range_and_non_200_are_never_cached` | function | `tests/test_cached_fetch.c:129` | `static void test_no_store_credentials_range_and_non_200_are_never_cached(void **state)` |
| `test_non_https_url_bypasses_the_cache` | function | `tests/test_cached_fetch.c:154` | `static void test_non_https_url_bypasses_the_cache(void **state)` |
| `test_null_store_is_a_plain_fetch` | function | `tests/test_cached_fetch.c:163` | `static void test_null_store_is_a_plain_fetch(void **state)` |
| `test_partitions_isolated` | function | `tests/test_cached_fetch.c:118` | `static void test_partitions_isolated(void **state)` |
| `test_stale_entry_revalidates_and_304_serves_cached_body` | function | `tests/test_cached_fetch.c:82` | `static void test_stale_entry_revalidates_and_304_serves_cached_body(void **state)` |
| `test_stale_entry_with_new_200_replaces_the_body` | function | `tests/test_cached_fetch.c:101` | `static void test_stale_entry_with_new_200_replaces_the_body(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_canvas2d.c:4` | `#define _GNU_SOURCE` |
| `assert_px` | function | `tests/test_canvas2d.c:22` | `static void assert_px(c2d_canvas *c, int x, int y, int r, int g, int b, int a)` |
| `main` | function | `tests/test_canvas2d.c:402` | `int main(void)` |
| `mk` | function | `tests/test_canvas2d.c:29` | `static c2d_canvas *mk(uint32_t w, uint32_t h)` |
| `px` | function | `tests/test_canvas2d.c:18` | `static void px(c2d_canvas *c, int x, int y, uint8_t out[4])` |
| `set_fill` | function | `tests/test_canvas2d.c:36` | `static void set_fill(c2d_canvas *c, const char *css)` |
| `test_arc_fill` | function | `tests/test_canvas2d.c:71` | `static void test_arc_fill(void **state)` |
| `test_bounds_and_resize` | function | `tests/test_canvas2d.c:216` | `static void test_bounds_and_resize(void **state)` |
| `test_clear_rect_and_composite` | function | `tests/test_canvas2d.c:174` | `static void test_clear_rect_and_composite(void **state)` |
| `test_clip` | function | `tests/test_canvas2d.c:106` | `static void test_clip(void **state)` |
| `test_colors` | function | `tests/test_canvas2d.c:238` | `static void test_colors(void **state)` |
| `test_dash_work_is_bounded` | function | `tests/test_canvas2d.c:291` | `static void test_dash_work_is_bounded(void **state)` |
| `test_draw_image_scaled` | function | `tests/test_canvas2d.c:120` | `static void test_draw_image_scaled(void **state)` |
| `test_fill_rect_and_readback` | function | `tests/test_canvas2d.c:42` | `static void test_fill_rect_and_readback(void **state)` |
| `test_global_alpha_unpremultiplied` | function | `tests/test_canvas2d.c:56` | `static void test_global_alpha_unpremultiplied(void **state)` |
| `test_gradient_and_dash` | function | `tests/test_canvas2d.c:261` | `static void test_gradient_and_dash(void **state)` |
| `test_non_finite_is_noop` | function | `tests/test_canvas2d.c:191` | `static void test_non_finite_is_noop(void **state)` |
| `test_path_work_is_bounded` | function | `tests/test_canvas2d.c:311` | `static void test_path_work_is_bounded(void **state)` |
| `test_point_in_path` | function | `tests/test_canvas2d.c:279` | `static void test_point_in_path(void **state)` |
| `test_put_image_data_replaces` | function | `tests/test_canvas2d.c:156` | `static void test_put_image_data_replaces(void **state)` |
| `test_transform_and_state` | function | `tests/test_canvas2d.c:84` | `static void test_transform_and_state(void **state)` |
| `cx` | function | `tests/test_chrome_layout.c:16` | `static double cx(chl_rect r)` |
| `cy` | function | `tests/test_chrome_layout.c:17` | `static double cy(chl_rect r)` |
| `main` | function | `tests/test_chrome_layout.c:359` | `int main(void)` |
| `overlaps` | function | `tests/test_chrome_layout.c:11` | `static int overlaps(chl_rect a, chl_rect b)` |
| `test_bookmark_star` | function | `tests/test_chrome_layout.c:126` | `static void test_bookmark_star(void **state)` |
| `test_close_buttons` | function | `tests/test_chrome_layout.c:78` | `static void test_close_buttons(void **state)` |
| `test_csd_single_tab` | function | `tests/test_chrome_layout.c:31` | `static void test_csd_single_tab(void **state)` |
| `test_findbar` | function | `tests/test_chrome_layout.c:229` | `static void test_findbar(void **state)` |
| `test_hidden_tab_indicators` | function | `tests/test_chrome_layout.c:270` | `static void test_hidden_tab_indicators(void **state)` |
| `test_identity_labels` | function | `tests/test_chrome_layout.c:219` | `static void test_identity_labels(void **state)` |
| `test_identity_table` | function | `tests/test_chrome_layout.c:189` | `static void test_identity_table(void **state)` |
| `test_many_tabs_keep_minimum_and_drag` | function | `tests/test_chrome_layout.c:58` | `static void test_many_tabs_keep_minimum_and_drag(void **state)` |
| `test_move_index` | function | `tests/test_chrome_layout.c:342` | `static void test_move_index(void **state)` |
| `test_rejects_bad_input` | function | `tests/test_chrome_layout.c:19` | `static void test_rejects_bad_input(void **state)` |
| `test_ssd_has_no_window_buttons` | function | `tests/test_chrome_layout.c:48` | `static void test_ssd_has_no_window_buttons(void **state)` |
| `test_tab_drop_index` | function | `tests/test_chrome_layout.c:308` | `static void test_tab_drop_index(void **state)` |
| `test_tab_fallback_title` | function | `tests/test_chrome_layout.c:149` | `static void test_tab_fallback_title(void **state)` |
| `test_tab_for_digit` | function | `tests/test_chrome_layout.c:329` | `static void test_tab_for_digit(void **state)` |
| `test_tiny_and_hostile_widths` | function | `tests/test_chrome_layout.c:170` | `static void test_tiny_and_hostile_widths(void **state)` |
| `test_toolbar_hits` | function | `tests/test_chrome_layout.c:100` | `static void test_toolbar_hits(void **state)` |
| `main` | function | `tests/test_compositor.c:297` | `int main(void)` |
| `mk` | function | `tests/test_compositor.c:134` | `static cx_item mk(cx_layer layer, int z, int z_auto, size_t doc, size_t ref)` |
| `test_compare_layer_then_z_then_doc` | function | `tests/test_compositor.c:140` | `static void test_compare_layer_then_z_then_doc(void **state)` |
| `test_ink_reach` | function | `tests/test_compositor.c:233` | `static void test_ink_reach(void **state)` |
| `test_layer_float` | function | `tests/test_compositor.c:117` | `static void test_layer_float(void **state)` |
| `test_layer_inline_and_block` | function | `tests/test_compositor.c:124` | `static void test_layer_inline_and_block(void **state)` |
| `test_layer_negative_z` | function | `tests/test_compositor.c:87` | `static void test_layer_negative_z(void **state)` |
| `test_layer_positive_z` | function | `tests/test_compositor.c:94` | `static void test_layer_positive_z(void **state)` |
| `test_layer_zero_z_context` | function | `tests/test_compositor.c:101` | `static void test_layer_zero_z_context(void **state)` |
| `test_layer_zero_z_positioned_auto` | function | `tests/test_compositor.c:110` | `static void test_layer_zero_z_positioned_auto(void **state)` |
| `test_sc_fixed_sticky_always` | function | `tests/test_compositor.c:71` | `static void test_sc_fixed_sticky_always(void **state)` |
| `test_sc_isolation` | function | `tests/test_compositor.c:44` | `static void test_sc_isolation(void **state)` |
| `test_sc_mix_blend` | function | `tests/test_compositor.c:36` | `static void test_sc_mix_blend(void **state)` |
| `test_sc_opacity` | function | `tests/test_compositor.c:27` | `static void test_sc_opacity(void **state)` |
| `test_sc_positioned_z` | function | `tests/test_compositor.c:59` | `static void test_sc_positioned_z(void **state)` |
| `test_sc_static_none` | function | `tests/test_compositor.c:78` | `static void test_sc_static_none(void **state)` |
| `test_sc_transform` | function | `tests/test_compositor.c:52` | `static void test_sc_transform(void **state)` |
| `test_sort_full_paint_order` | function | `tests/test_compositor.c:161` | `static void test_sort_full_paint_order(void **state)` |
| `test_sort_large_matches_insertion` | function | `tests/test_compositor.c:267` | `static void test_sort_large_matches_insertion(void **state)` |
| `test_sort_matches_zindex_only_ordering` | function | `tests/test_compositor.c:219` | `static void test_sort_matches_zindex_only_ordering(void **state)` |
| `test_sort_noop_guards` | function | `tests/test_compositor.c:208` | `static void test_sort_noop_guards(void **state)` |
| `test_sort_stability` | function | `tests/test_compositor.c:194` | `static void test_sort_stability(void **state)` |
| `test_sort_z_within_layer` | function | `tests/test_compositor.c:178` | `static void test_sort_z_within_layer(void **state)` |
| `test_span_visible` | function | `tests/test_compositor.c:252` | `static void test_span_visible(void **state)` |
| `assert_int_equal` | function | `tests/test_css.c:1066` | `assert_int_equal(css_parse(         "@supports (display:grid)` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
