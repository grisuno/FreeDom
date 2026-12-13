# Subsystem: src (page 13 of 13)
Previous: [KB_src_p12.md](KB_src_p12.md)

## src/url.c
- Doc: ci_prefix: produced; every assembly is bounded and reports overflow rather than truncate....
- Layer: utility
- Language: c
- Symbols:
  - `ci_prefix` (function, line 20) `static int ci_prefix(const char *haystack, const char *prefix)`
  - `copy_checked` (function, line 32) `static int copy_checked(char *out, size_t outsz, const char *src)`
  - `cat_checked` (function, line 40) `static int cat_checked(char *out, size_t outsz, const char *src)`
  - `ncat_checked` (function, line 49) `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)`
  - `url_has_scheme` (function, line 59) `int url_has_scheme(const char *s)`
  - `url_is_https` (function, line 73) `int url_is_https(const char *s)`
  - `url_validate_https` (function, line 80) `url_status url_validate_https(const char *url)`
  - `url_authority_len` (function, line 91) `size_t url_authority_len(const char *url)`
  - `out_pop_segment` (function, line 102) `static void out_pop_segment(char *out, size_t *olen)`
  - `url_remove_dot_segments` (function, line 109) `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)`
  - `dir_len` (function, line 159) `static size_t dir_len(const char *base)`
  - `url_resolve_https` (function, line 170) `url_status url_resolve_https(const char *base, const char *ref,
                             char...`
  - `is_space` (function, line 218) `static int is_space(int c)`
  - `is_unreserved` (function, line 222) `static int is_unreserved(int c)`
  - `append_query_encoded` (function, line 229) `static int append_query_encoded(char *out, size_t outsz, const char *src)`
  - `assumed` (function, line 254) `* assumed (the caller already routed whitespace to search). */
static int looks_like_host(const c...`
  - `build_search` (function, line 303) `static url_status build_search(const char *query, char *out, size_t outsz)`
  - `url_omnibox` (function, line 309) `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)`
  - `host_equals` (function, line 378) `static int host_equals(const url_parts *p, const char *want)`
  - `query_find_q` (function, line 393) `static const char *query_find_q(const char *search, size_t len, size_t *vlen)`
  - `url_search_rewrite` (function, line 411) `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
  - `url_extract_userinfo` (function, line 431) `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
  - `url_is_file` (function, line 525) `int url_is_file(const char *s)`
  - `url_file_path` (function, line 531) `const char *url_file_path(const char *s)`
  - `url_resolve_file` (function, line 535) `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split` (function, line 584) `url_status url_split(const char *url, url_parts *out)`
  - `copy_bounded` (function, line 645) `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
  - `url_history_target` (function, line 654) `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split_location` (function, line 688) `url_status url_split_location(const char *url, url_parts *out)`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/url.h`

## src/url_whatwg.c
- Doc: url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md.
- Layer: utility
- Language: c
- Symbols:
  - `sink` (struct, line 14)
  - `mark` (struct, line 44)
  - `enc` (type_alias, line 44) `typedef struct mark { char raw[4], enc[10];`
  - `put` (function, line 16) `static void put(sink *k, const char *d, size_t n)`
  - `sink_cb` (function, line 31) `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)`
  - `is_hex` (function, line 46) `static int is_hex(char c)`
  - `lone_percent` (function, line 50) `static int lone_percent(const char *s, size_t n, size_t i)`
  - `has_lone` (function, line 54) `static int has_lone(const char *s, size_t n)`
  - `contains` (function, line 60) `static int contains(const char *s, size_t n, const char *pat, size_t pn)`
  - `mark_pick` (function, line 67) `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)`
  - `marked` (function, line 86) `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)`
  - `unmark` (function, line 100) `static void unmark(const mark *m, sink *k)`
  - `valid_utf8` (function, line 113) `static int valid_utf8(const char *s, size_t n)`
  - `emit` (function, line 128) `static int emit(sink *k, const mark *m, uw_span *out)`
  - `has_tuple_origin` (function, line 136) `static int has_tuple_origin(const uw_span *proto)`
  - `origin_of` (function, line 143) `static int origin_of(uw_url *u, int nested)`
  - `fill` (function, line 164) `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)`
  - `parser_open` (function, line 200) `static lxb_url_parser_t *parser_open(void)`
  - `parser_close` (function, line 206) `static void parser_close(lxb_url_parser_t *p)`
  - `uw_parse` (function, line 212) `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)`
  - `uw_set` (function, line 241) `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)`
  - `uw_free` (function, line 292) `void uw_free(uw_url *u)`
  - `LX` (macro, line 11) `#define LX(s)`
  - `MARK_N` (macro, line 43) `#define MARK_N`
- Depends on: `include/url.h`, `include/url_whatwg.h`

## src/video_controls.c
- Layer: utility
- Language: c
- Symbols:
  - `finite4` (function, line 7) `static int finite4(double a, double b, double c, double d)`
  - `in_rect` (function, line 11) `static int in_rect(const vcl_rect *r, double px, double py)`
  - `vcl_layout` (function, line 15) `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
  - `vcl_clamp_frac` (function, line 34) `double vcl_clamp_frac(double f)`
  - `vcl_hit` (function, line 39) `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
  - `vcl_seg_duration` (function, line 54) `double vcl_seg_duration(double d)`
  - `vcl_total` (function, line 59) `double vcl_total(const hls_playlist *pl)`
  - `vcl_segment_at` (function, line 66) `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
  - `vcl_segment_start` (function, line 82) `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
  - `vcl_position` (function, line 90) `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
  - `vcl_format_time` (function, line 99) `size_t vcl_format_time(double seconds, char *buf, size_t cap)`
- Depends on: `include/video_controls.h`

## src/video_pick.c
- Doc: Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script stored...
- Layer: utility
- Language: c
- Symbols:
  - `vpk_first_video` (function, line 15) `const char *vpk_first_video(const pv_view *v)`
  - `vpk_for_frame` (function, line 26) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`
- Depends on: `include/video_pick.h`

## src/video_scan.c
- Doc: vsc_document: Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.
- Layer: utility
- Language: c
- Symbols:
  - `vsc_document` (function, line 11) `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)`
- Depends on: `include/video_scan.h`

## src/wamr_glue.c
- Layer: utility
- Language: c
- Symbols:
  - `rt_of` (function, line 16) `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)`
  - `wg_set_budget` (function, line 20) `int wg_set_budget(struct wasm_instance_t *inst, int instructions)`
  - `wg_memory` (function, line 29) `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)`
  - `wg_memory_grow` (function, line 42) `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)`
  - `wg_quiet` (function, line 53) `void wg_quiet(void)`
  - `wg_prime_stack` (function, line 57) `void wg_prime_stack(void)`
  - `wg_malloc` (function, line 67) `static void *wg_malloc(unsigned int size)`
  - `memcpy` (function, line 71) `memcpy(p, &(size_t)`
  - `wg_free` (function, line 76) `static void wg_free(void *ptr)`
  - `wg_realloc` (function, line 85) `static void *wg_realloc(void *ptr, unsigned int size)`
  - `memcpy` (function, line 94) `memcpy(q, &(size_t)`
  - `wg_engine_new` (function, line 99) `struct wasm_engine_t *wg_engine_new(size_t budget)`
  - `wg_heap_used` (function, line 109) `size_t wg_heap_used(void)`
  - `configuration` (function, line 3) `* configuration (WAMR_CFLAGS);`
  - `WG_HDR` (macro, line 65) `#define WG_HDR`
- Depends on: `include/wamr_glue.h`

## src/web_storage.c
- Doc: utf8_ok: Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone...
- Layer: data_access
- Language: c
- Symbols:
  - `wst_origin` (struct, line 12)
  - `wst_db` (struct, line 20)
  - `key_ref` (struct, line 54)
  - `get_u32` (function, line 25) `static uint32_t get_u32(const unsigned char *p)`
  - `utf8_ok` (function, line 32) `static int utf8_ok(const unsigned char *s, size_t n)`
  - `key_cmp` (function, line 56) `static int key_cmp(const void *a, const void *b)`
  - `check` (function, line 65) `static int check(const char *blob, size_t len, size_t *bytes_out)`
  - `wst_decode_check` (function, line 101) `int wst_decode_check(const char *blob, size_t len)`
  - `wst_new` (function, line 105) `wst_db *wst_new(void)`
  - `wst_free` (function, line 109) `void wst_free(wst_db *db)`
  - `find` (function, line 118) `static wst_origin *find(const wst_db *db, const char *origin)`
  - `wst_encode` (function, line 125) `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)`
  - `wst_replace` (function, line 140) `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)`
  - `wst_origin_bytes` (function, line 175) `size_t wst_origin_bytes(const wst_db *db, const char *origin)`
  - `wst_foreach` (function, line 181) `int wst_foreach(const char *blob, size_t len,
                void (*fn)(void *ctx, const char *k...`
  - `put_u32` (function, line 201) `static void put_u32(char *b, uint32_t v)`
  - `wst_pack` (function, line 206) `int wst_pack(const char *const *keys, const size_t *klens,
             const char *const *vals, ...`
- Depends on: `include/web_storage.h`

## src/webcaps.c
- Layer: utility
- Language: c
- Symbols:
  - `wc_safe` (function, line 12) `wc_caps wc_safe(void)`
  - `wc_derive` (function, line 17) `wc_caps wc_derive(wc_input in)`
  - `wc_from_flags` (function, line 45) `wc_caps wc_from_flags(bool js, bool css, bool images)`
  - `wc_render_caps` (function, line 56) `rdp_caps wc_render_caps(wc_caps c)`
  - `wc_tick_quota` (function, line 63) `int wc_tick_quota(const wc_caps *c)`
- Depends on: `include/webcaps.h`

## src/webfont.c
- Doc: ci_eq_span: #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c)...
- Layer: utility
- Language: c
- Symbols:
  - `is_ws` (function, line 19) `static int is_ws(char c)`
  - `lower_ch` (function, line 23) `static int lower_ch(char c)`
  - `ci_eq_span` (function, line 28) `static int ci_eq_span(const char *s, size_t n, const char *kw)`
  - `wf_list_free` (function, line 49) `void wf_list_free(wf_list *l)`
  - `wf_ref_move` (function, line 64) `void wf_ref_move(wf_ref *dst, wf_ref *src)`
  - `wf_supported_format` (function, line 74) `int wf_supported_format(const char *fmt)`
  - `emit_slot` (function, line 86) `static wf_ref *emit_slot(wf_list *out)`
  - `emit_family_format` (function, line 101) `static void emit_family_format(wf_ref *r, const char *family, const char *format)`
  - `span_is_data` (function, line 117) `static int span_is_data(const char *span, size_t slen)`
  - `emit` (function, line 129) `static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,...`
  - `emit_data` (function, line 145) `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...`
  - `scan_face_block` (function, line 182) `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...`
  - `lower_ch` (function, line 313) `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
  - `wf_scan` (function, line 429) `int wf_scan(const char *css, size_t len, wf_list *out)`
  - `candidates` (function, line 7) `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);`
- Depends on: `include/data_url.h`, `include/webfont.h`

## src/webfont_load.c
- Doc: wf_key: size_t k = 0; while (PREF[i][k] != '\0') ++k; size_t j = 0; for (; j < k; ++j) { char a...
- Layer: utility
- Language: c
- Symbols:
  - `wf_key` (struct, line 47)
  - `wf_cursor` (struct, line 57)
  - `hash` (type_alias, line 47) `typedef struct wf_key { unsigned hash;`
  - `fetch` (type_alias, line 57) `typedef struct wf_cursor { wf_fetch_fn fetch;`
  - `ctype_ok` (function, line 25) `static int ctype_ok(const char *ct)`
  - `key_find` (function, line 68) `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
  - `scan_inline` (function, line 183) `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...`
  - `document_pass` (function, line 234) `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `wf_load_document` (function, line 269) `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
  - `wf_prefetch_document` (function, line 275) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `here` (function, line 23) `* filtered here (a "" hint may still name one);`
  - `ref` (function, line 172) `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
  - `WF_DATA_URL_MAX` (macro, line 93) `#define WF_DATA_URL_MAX`
- Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`

## src/wl_display.c
- Layer: utility
- Language: c
- Symbols:
  - `wd_index` (function, line 13) `static int wd_index(const char *name, unsigned long *idx)`
  - `wd_pick` (function, line 27) `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)`
  - `wd_resolve_env` (function, line 42) `int wd_resolve_env(void)`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `WD_PREFIX` (macro, line 8) `#define WD_PREFIX`
  - `WD_PREFIX_LEN` (macro, line 9) `#define WD_PREFIX_LEN`
  - `WD_MAX_NAMES` (macro, line 10) `#define WD_MAX_NAMES`
  - `WD_NAME_MAX` (macro, line 11) `#define WD_NAME_MAX`
- Depends on: `include/wl_display.h`

## src/wl_guard.c
- Layer: utility
- Language: c
- Symbols:
  - `wl_guard` (struct, line 19)
  - `guard_main` (function, line 26) `static void *guard_main(void *arg)`
  - `wlg_start` (function, line 45) `wl_guard *wlg_start(struct wl_display *display)`
  - `wlg_stop` (function, line 61) `void wlg_stop(wl_guard *g)`
  - `_DEFAULT_SOURCE` (macro, line 5) `#define _DEFAULT_SOURCE`
  - `WLG_POLL_MS` (macro, line 17) `#define WLG_POLL_MS`
- Depends on: `include/wl_guard.h`

## src/ws_hub.c
- Doc: wh_job: One open, owned by its thread until handed over through the pipe.
- Layer: utility
- Language: c
- Symbols:
  - `wh_conn` (struct, line 24)
  - `wh_hub` (struct, line 35)
  - `wh_job` (struct, line 43)
  - `used` (type_alias, line 23) `typedef struct wh_conn { int used;`
  - `wfd` (type_alias, line 43) `typedef struct wh_job { int wfd;`
  - `dup_str` (function, line 54) `static char *dup_str(const char *s)`
  - `job_free` (function, line 63) `static void job_free(wh_job *j)`
  - `job_str` (function, line 71) `static int job_str(wh_job *j, size_t slot, const char **field)`
  - `open_thread` (function, line 79) `static void *open_thread(void *arg)`
  - `conn_clear` (function, line 98) `static void conn_clear(wh_conn *c)`
  - `find_id` (function, line 104) `static wh_conn *find_id(wh_hub *h, int id)`
  - `find_token` (function, line 110) `static wh_conn *find_token(wh_hub *h, uint64_t token)`
  - `wh_new` (function, line 116) `wh_hub *wh_new(void)`
  - `wh_free` (function, line 129) `void wh_free(wh_hub *h)`
  - `wh_notify_fd` (function, line 144) `int wh_notify_fd(const wh_hub *h)`
  - `wh_open_async` (function, line 148) `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)`
  - `wh_on_notify` (function, line 191) `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)`
  - `wh_send` (function, line 220) `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)`
  - `wh_close` (function, line 227) `void wh_close(wh_hub *h, int id)`
  - `wh_close_all` (function, line 233) `void wh_close_all(wh_hub *h)`
  - `wh_poll_fds` (function, line 239) `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)`
  - `fail_conn` (function, line 257) `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)`
  - `wh_on_readable` (function, line 265) `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)`
  - `wh_count` (function, line 313) `size_t wh_count(const wh_hub *h)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
  - `WH_READS_PER_PUMP` (macro, line 21) `#define WH_READS_PER_PUMP`
  - `WH_RECV_CHUNK` (macro, line 22) `#define WH_RECV_CHUNK`
- Depends on: `include/ws_hub.h`

## src/zoom.c
- Layer: utility
- Language: c
- Symbols:
  - `zm_clamp` (function, line 14) `int zm_clamp(int pct)`
  - `zm_zoom_in` (function, line 20) `int zm_zoom_in(int pct)`
  - `zm_zoom_out` (function, line 28) `int zm_zoom_out(int pct)`
  - `zm_reset` (function, line 36) `int zm_reset(void)`
  - `zm_scale` (function, line 40) `double zm_scale(int pct)`
  - `zm_apply` (function, line 44) `double zm_apply(double base_px, int pct)`
  - `ZM_LADDER_N` (macro, line 12) `#define ZM_LADDER_N`
- Depends on: `include/zoom.h`

