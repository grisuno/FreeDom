# API (page 27 of 28)
Previous: [API_p26.md](API_p26.md)

## src/ui_layout.c
Depends on: `include/ui.h`
- `layout_push` (function) `src/ui_layout.c:13` `static int layout_push(ui_layout *lay, size_t offset, size_t len)`
- `ui_wrap_text` (function) `src/ui_layout.c:27` `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)`
- `ui_layout_free` (function) `src/ui_layout.c:91` `void ui_layout_free(ui_layout *lay)`
- `ui_clamp_scroll` (function) `src/ui_layout.c:99` `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)`

## src/url.c
Depends on: `include/url.h`
- `ci_prefix` (function) `src/url.c:20` `static int ci_prefix(const char *haystack, const char *prefix)` -- produced; every assembly is bounded and reports overflow rather than truncate.  #define _POSIX_C_SOURCE 200809L...
- `copy_checked` (function) `src/url.c:32` `static int copy_checked(char *out, size_t outsz, const char *src)` -- /* Case-insensitive: does haystack start with prefix? static int ci_prefix(const char *haystack, const char *prefix)...
- `cat_checked` (function) `src/url.c:40` `static int cat_checked(char *out, size_t outsz, const char *src)` -- +haystack; ++prefix; } return 1; } /* Bounded copy: out gets src (NUL-terminated).
- `ncat_checked` (function) `src/url.c:49` `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` -- memcpy(out, src, n + 1); return 0; } /* Bounded append: out += src.
- `url_has_scheme` (function) `src/url.c:59` `int url_has_scheme(const char *s)`
- `url_is_https` (function) `src/url.c:73` `int url_is_https(const char *s)`
- `url_validate_https` (function) `src/url.c:80` `url_status url_validate_https(const char *url)`
- `url_authority_len` (function) `src/url.c:91` `size_t url_authority_len(const char *url)`
- `out_pop_segment` (function) `src/url.c:102` `static void out_pop_segment(char *out, size_t *olen)` -- RFC 3986 3.2: the authority ends at the first '/', '?' or '#'.
- `url_remove_dot_segments` (function) `src/url.c:109` `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)`
- `dir_len` (function) `src/url.c:159` `static size_t dir_len(const char *base)` -- Length of base up to and including the last path '/', ignoring query/fragment. * If the path carries no slash...
- `url_resolve_https` (function) `src/url.c:170` `url_status url_resolve_https(const char *base, const char *ref,
                             char...`
- `is_space` (function) `src/url.c:218` `static int is_space(int c)`
- `is_unreserved` (function) `src/url.c:222` `static int is_unreserved(int c)`
- `append_query_encoded` (function) `src/url.c:229` `static int append_query_encoded(char *out, size_t outsz, const char *src)` -- Percent-encodes src into a query value appended to out (space -> '+', every * non-unreserved byte -> %XX).
- `assumed` (function) `src/url.c:254` `* assumed (the caller already routed whitespace to search). */
static int looks_like_host(const c...`
- `se_of` (function) `src/url.c:312` `static const se_row *se_of(url_search_engine e)`
- `url_search_endpoint` (function) `src/url.c:316` `const char *url_search_endpoint(url_search_engine e)`
- `url_search_engine_name` (function) `src/url.c:317` `const char *url_search_engine_name(url_search_engine e)`
- `url_search_engine_host` (function) `src/url.c:318` `const char *url_search_engine_host(url_search_engine e)`
- `build_search` (function) `src/url.c:320` `static url_status build_search(url_search_engine e, const char *query, char *out, size_t outsz)`
- `url_omnibox` (function) `src/url.c:326` `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)`
- `url_search_url` (function) `src/url.c:330` `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)`
- `url_omnibox_engine` (function) `src/url.c:335` `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,
      ...`
- `host_equals` (function) `src/url.c:405` `static int host_equals(const url_parts *p, const char *want)` -- Any remaining explicit scheme is never executed nor downgraded: search for it * (so "javascript:...", "file:..."...
- `query_find_q` (function) `src/url.c:420` `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` -- Returns a pointer to the value of the "q" parameter within a "?a=b&q=v&..." search span, with its length in *vlen...
- `url_search_rewrite` (function) `src/url.c:438` `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
- `url_extract_userinfo` (function) `src/url.c:458` `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
- `url_is_file` (function) `src/url.c:552` `int url_is_file(const char *s)`
- `url_file_path` (function) `src/url.c:558` `const char *url_file_path(const char *s)`
- `url_resolve_file` (function) `src/url.c:562` `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
- `url_split` (function) `src/url.c:611` `url_status url_split(const char *url, url_parts *out)`
- `copy_bounded` (function) `src/url.c:672` `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
- `url_history_target` (function) `src/url.c:681` `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
- `url_is_extension` (function) `src/url.c:719` `int url_is_extension(const char *s)`
- `split_tail` (function) `src/url.c:727` `static void split_tail(const char *rem, url_parts *out)` -- || strncasecmp(pb.origin, po.origin, pb.origin_len) != 0) return URL_ERR_NOT_HTTPS; return URL_OK; } static const...
- `url_split_location` (function) `src/url.c:736` `url_status url_split_location(const char *url, url_parts *out)`
- `url_resolve_extension` (function) `src/url.c:767` `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
- `url_resolve_page` (function) `src/url.c:808` `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)`
- `url_document` (function) `src/url.c:815` `int url_document(const char *requested, const char *final_url, char *out, size_t cap)`

## src/url_whatwg.c
Depends on: `include/url.h`, `include/url_whatwg.h`
- `put` (function) `src/url_whatwg.c:16` `static void put(sink *k, const char *d, size_t n)`
- `sink_cb` (function) `src/url_whatwg.c:31` `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)`
- `is_hex` (function) `src/url_whatwg.c:46` `static int is_hex(char c)`
- `lone_percent` (function) `src/url_whatwg.c:50` `static int lone_percent(const char *s, size_t n, size_t i)`
- `has_lone` (function) `src/url_whatwg.c:54` `static int has_lone(const char *s, size_t n)`
- `contains` (function) `src/url_whatwg.c:60` `static int contains(const char *s, size_t n, const char *pat, size_t pn)`
- `mark_pick` (function) `src/url_whatwg.c:67` `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` -- static int has_lone(const char *s, size_t n) { for (size_t i = 0; i < n; ++i) if (lone_percent(s, n, i)) return 1...
- `marked` (function) `src/url_whatwg.c:86` `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` -- const unsigned char u[3] = { 0xEE, 0x80, (unsigned char)(0x80u + k) }; for (int i = 0; i < 3; ++i) { m->raw[i] =...
- `unmark` (function) `src/url_whatwg.c:100` `static void unmark(const mark *m, sink *k)`
- `valid_utf8` (function) `src/url_whatwg.c:113` `static int valid_utf8(const char *s, size_t n)` -- static void unmark(const mark *m, sink *k) { if (m == NULL || m->raw[0] == 0 || k->s == NULL) return; size_t w = 0...
- `emit` (function) `src/url_whatwg.c:128` `static int emit(sink *k, const mark *m, uw_span *out)`
- `has_tuple_origin` (function) `src/url_whatwg.c:136` `static int has_tuple_origin(const uw_span *proto)`
- `origin_of` (function) `src/url_whatwg.c:143` `static int origin_of(uw_url *u, int nested)`
- `fill` (function) `src/url_whatwg.c:164` `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` -- } else { uw_url in; const uw_span *path = &u->part[UW_PATHNAME]; if (!nested && strcmp(p->s, "blob:") == 0 &&...
- `parser_open` (function) `src/url_whatwg.c:200` `static lxb_url_parser_t *parser_open(void)`
- `parser_close` (function) `src/url_whatwg.c:206` `static void parser_close(lxb_url_parser_t *p)`
- `uw_parse` (function) `src/url_whatwg.c:212` `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)`
- `uw_set` (function) `src/url_whatwg.c:241` `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)`
- `uw_free` (function) `src/url_whatwg.c:292` `void uw_free(uw_url *u)`

## src/video_controls.c
Depends on: `include/video_controls.h`
- `finite4` (function) `src/video_controls.c:7` `static int finite4(double a, double b, double c, double d)`
- `in_rect` (function) `src/video_controls.c:11` `static int in_rect(const vcl_rect *r, double px, double py)`
- `vcl_layout` (function) `src/video_controls.c:15` `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
- `vcl_clamp_frac` (function) `src/video_controls.c:34` `double vcl_clamp_frac(double f)`
- `vcl_hit` (function) `src/video_controls.c:39` `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
- `vcl_seg_duration` (function) `src/video_controls.c:54` `double vcl_seg_duration(double d)`
- `vcl_total` (function) `src/video_controls.c:59` `double vcl_total(const hls_playlist *pl)`
- `vcl_segment_at` (function) `src/video_controls.c:66` `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
- `vcl_segment_start` (function) `src/video_controls.c:82` `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
- `vcl_position` (function) `src/video_controls.c:90` `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
- `vcl_format_time` (function) `src/video_controls.c:99` `size_t vcl_format_time(double seconds, char *buf, size_t cap)`

## src/video_pick.c
Depends on: `include/video_pick.h`
- `vpk_first_video` (function) `src/video_pick.c:15` `const char *vpk_first_video(const pv_view *v)`
- `vpk_own_player` (function) `src/video_pick.c:26` `int vpk_own_player(const pv_view *v)`
- `vpk_for_frame` (function) `src/video_pick.c:35` `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`

## src/video_scan.c
Depends on: `include/video_scan.h`
- `vsc_document` (function) `src/video_scan.c:11` `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` -- Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.

## src/wamr_glue.c
Depends on: `include/wamr_glue.h`
- `configuration` (function) `src/wamr_glue.c:3` `* configuration (WAMR_CFLAGS);`
- `rt_of` (function) `src/wamr_glue.c:16` `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)`
- `wg_set_budget` (function) `src/wamr_glue.c:20` `int wg_set_budget(struct wasm_instance_t *inst, int instructions)`
- `wg_memory` (function) `src/wamr_glue.c:29` `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)`
- `wg_memory_grow` (function) `src/wamr_glue.c:42` `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)`
- `wg_quiet` (function) `src/wamr_glue.c:53` `void wg_quiet(void)`
- `wg_prime_stack` (function) `src/wamr_glue.c:57` `void wg_prime_stack(void)`
- `wg_malloc` (function) `src/wamr_glue.c:67` `static void *wg_malloc(unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:71` `memcpy(p, &(size_t)`
- `wg_free` (function) `src/wamr_glue.c:76` `static void wg_free(void *ptr)`
- `wg_realloc` (function) `src/wamr_glue.c:85` `static void *wg_realloc(void *ptr, unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:94` `memcpy(q, &(size_t)`
- `wg_engine_new` (function) `src/wamr_glue.c:99` `struct wasm_engine_t *wg_engine_new(size_t budget)`
- `wg_heap_used` (function) `src/wamr_glue.c:109` `size_t wg_heap_used(void)`

## src/web_request.c
Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/request_policy.h`, `include/web_request.h`, `include/webext.h`
- `can_block` (function) `src/web_request.c:20` `static int can_block(wr_event ev)` -- #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h" #include "req_meta.h" #include...
- `wr_type_name` (function) `src/web_request.c:48` `const char *wr_type_name(int dest)`
- `list_free` (function) `src/web_request.c:64` `static void list_free(wr_list *l)`
- `list_add` (function) `src/web_request.c:71` `static int list_add(wr_list *l, const char *s)`
- `list_read` (function) `src/web_request.c:81` `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` -- l->v = NULL; l->n = 0; } static int list_add(wr_list *l, const char *s) { char **g = (char **)realloc(l->v, (l->n +...
- `listener_free` (function) `src/web_request.c:91` `static void listener_free(wr_listener *l)`
- `listeners_clear` (function) `src/web_request.c:96` `static void listeners_clear(wr_ext *x)`
- `wr_new` (function) `src/web_request.c:103` `wr_state *wr_new(void)`
- `wr_ext_gone` (function) `src/web_request.c:105` `void wr_ext_gone(wr_state *s, uint16_t ext)`
- `ext_clear` (function) `src/web_request.c:113` `static void ext_clear(wr_ext *x)`
- `wr_free` (function) `src/web_request.c:119` `void wr_free(wr_state *s)`
- `wr_set_ext` (function) `src/web_request.c:125` `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
- `wr_may_block` (function) `src/web_request.c:150` `int wr_may_block(const wr_state *s, uint16_t ext)`
- `split` (function) `src/web_request.c:155` `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` -- else if (k == 0 && strcmp(v, "webRequest") == 0) x->perm = 1; else if (k == 0 && strcmp(v, "webRequestBlocking") ==...
- `unlisten` (function) `src/web_request.c:169` `static void unlisten(wr_ext *x, uint64_t id)`
- `listen_to` (function) `src/web_request.c:179` `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
- `filter_drop` (function) `src/web_request.c:208` `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)`
- `filter_add` (function) `src/web_request.c:218` `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)`
- `wr_message` (function) `src/web_request.c:225` `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
- `matchable` (function) `src/web_request.c:238` `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` -- The part of url the patterns are held against: they match its start, so the tail of an * over-long one (a tracker's...
- `any_match` (function) `src/web_request.c:246` `static int any_match(const wr_list *l, const char *url)`
- `has` (function) `src/web_request.c:251` `static int has(const wr_list *l, const char *s)`
- `covered` (function) `src/web_request.c:257` `static int covered(const wr_ext *x, const wr_request *r)` -- return buf; } static int any_match(const wr_list *l, const char *url) { for (size_t i = 0; i < l->n; ++i) if...
- `wr_filter_take` (function) `src/web_request.c:263` `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)`
- `wr_filter_piece` (function) `src/web_request.c:268` `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...`
- `put` (function) `src/web_request.c:279` `static void put(out *o, const char *s, size_t l)`
- `puts_` (function) `src/web_request.c:294` `static void puts_(out *o, const char *s)`
- `put_field` (function) `src/web_request.c:297` `static void put_field(out *o, const char *key, const char *v, size_t max)` -- size_t nc = (o->n + l + 1) * 2; char *g = (char *)realloc(o->p, nc); if (g == NULL) { o->bad = 1; return; } o->p =...
- `next_line` (function) `src/web_request.c:309` `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` -- /* ,"key":"value" static void put_field(out *o, const char *key, const char *v, size_t max) { size_t n = strlen(v)...
- `put_headers` (function) `src/web_request.c:326` `static void put_headers(out *o, const char *key, const char *lines)` -- const char *c = (const char *)memchr(s, ':', (size_t)(e - s)); p = *e == '\n' ? e + 1 : e; if (c == NULL || c == s)...
- `wr_question` (function) `src/web_request.c:351` `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
- `wr_answer_id` (function) `src/web_request.c:413` `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
- `wr_answer` (function) `src/web_request.c:423` `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
- `ieq` (function) `src/web_request.c:442` `static int ieq(const char *a, size_t n, const char *b, size_t m)`
- `nth_answer` (function) `src/web_request.c:456` `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` -- static int ieq(const char *a, size_t n, const char *b, size_t m) { if (n != m) return 0; for (size_t i = 0; i < n...
- `nth_line` (function) `src/web_request.c:466` `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
- `add_op` (function) `src/web_request.c:473` `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` -- if (h->n == NULL || !ieq(h->n, h->nl, name, nl) || k-- > 0) continue; h->v = jsl_str(d, jsl_get(d, c, "value")...
- `diff_name` (function) `src/web_request.c:480` `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` -- static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h) { while (next_line(&lines...
- `wr_answer_headers` (function) `src/web_request.c:501` `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`

## src/web_storage.c
Depends on: `include/web_storage.h`
- `get_u32` (function) `src/web_storage.c:25` `static uint32_t get_u32(const unsigned char *p)`
- `utf8_ok` (function) `src/web_storage.c:32` `static int utf8_ok(const unsigned char *s, size_t n)` -- Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone surrogate and rejecting it would...
- `key_cmp` (function) `src/web_storage.c:56` `static int key_cmp(const void *a, const void *b)`
- `check` (function) `src/web_storage.c:65` `static int check(const char *blob, size_t len, size_t *bytes_out)` -- return 1; } typedef struct key_ref { const unsigned char *p; uint32_t n; } key_ref; static int key_cmp(const void...
- `wst_decode_check` (function) `src/web_storage.c:101` `int wst_decode_check(const char *blob, size_t len)`
- `wst_new` (function) `src/web_storage.c:105` `wst_db *wst_new(void)`
- `wst_free` (function) `src/web_storage.c:109` `void wst_free(wst_db *db)`
- `find` (function) `src/web_storage.c:118` `static wst_origin *find(const wst_db *db, const char *origin)`
- `wst_encode` (function) `src/web_storage.c:125` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)`
- `wst_replace` (function) `src/web_storage.c:140` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)`
- `wst_origin_bytes` (function) `src/web_storage.c:175` `size_t wst_origin_bytes(const wst_db *db, const char *origin)`
- `wst_foreach` (function) `src/web_storage.c:181` `int wst_foreach(const char *blob, size_t len,
                void (*fn)(void *ctx, const char *k...`
- `put_u32` (function) `src/web_storage.c:201` `static void put_u32(char *b, uint32_t v)`
- `wst_pack` (function) `src/web_storage.c:206` `int wst_pack(const char *const *keys, const size_t *klens,
             const char *const *vals, ...`

## src/web_store.c
Depends on: `include/web_store.h`
- `id_ok` (function) `src/web_store.c:33` `static int id_ok(const char *s, size_t n)`
- `cws_item_id` (function) `src/web_store.c:40` `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])`
- `cws_crx_url` (function) `src/web_store.c:63` `int cws_crx_url(const char *id, char *out, size_t cap)`
- `varint` (function) `src/web_store.c:73` `static int varint(span *s, uint64_t *v)`
- `field` (function) `src/web_store.c:86` `static int field(span *s, uint64_t *no, span *body)` -- The next field of a protobuf message.
- `parse` (function) `src/web_store.c:110` `static int parse(const uint8_t *d, size_t len, crx3 *c)`
- `id_text` (function) `src/web_store.c:138` `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])`
- `cws_crx_id` (function) `src/web_store.c:146` `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
- `signs` (function) `src/web_store.c:155` `static int signs(const crx3 *c, size_t i)`
- `cws_crx_verify` (function) `src/web_store.c:179` `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`

## src/webcaps.c
Depends on: `include/webcaps.h`
- `wc_safe` (function) `src/webcaps.c:12` `wc_caps wc_safe(void)`
- `wc_derive` (function) `src/webcaps.c:17` `wc_caps wc_derive(wc_input in)`
- `wc_from_flags` (function) `src/webcaps.c:45` `wc_caps wc_from_flags(bool js, bool css, bool images)`
- `wc_render_caps` (function) `src/webcaps.c:56` `rdp_caps wc_render_caps(wc_caps c)`
- `wc_tick_quota` (function) `src/webcaps.c:63` `int wc_tick_quota(const wc_caps *c)`

## src/webcrypto.c
Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`
- `wcr_scalar_len` (function) `src/webcrypto.c:22` `size_t wcr_scalar_len(wcr_curve c)`
- `wcr_point_len` (function) `src/webcrypto.c:23` `size_t wcr_point_len(wcr_curve c)`
- `wcr_hash_len` (function) `src/webcrypto.c:24` `size_t wcr_hash_len(wcr_hash h)`
- `wcr_random` (function) `src/webcrypto.c:26` `int wcr_random(uint8_t *out, size_t n)`
- `ec_key` (function) `src/webcrypto.c:32` `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` -- static const size_t SCALAR[WCR_CURVE_COUNT] = { 32, 48, 66 }; static const char *const HASH_NAME[WCR_HASH_COUNT] = {...
- `ec_parts` (function) `src/webcrypto.c:61` `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` -- OSSL_PARAM_free(params); OSSL_PARAM_BLD_free(b); BN_clear_free(bn); EVP_PKEY_CTX_free(ctx); if (pkey == NULL) return...
- `curve_of` (function) `src/webcrypto.c:77` `static wcr_curve curve_of(EVP_PKEY *pkey)` -- if (q != NULL && (EVP_PKEY_get_octet_string_param(pkey, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c], &ql) != 1 ||...
- `wcr_ec_generate` (function) `src/webcrypto.c:89` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
- `wcr_ec_check` (function) `src/webcrypto.c:97` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
- `wcr_ec_pair_check` (function) `src/webcrypto.c:104` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
- `wcr_ecdh` (function) `src/webcrypto.c:111` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
- `p1363_from_der` (function) `src/webcrypto.c:143` `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` -- EVP_PKEY_CTX_free(fc); int rc = -1; EVP_PKEY_CTX *ctx = (own != NULL) ?
- `wcr_ecdsa_sign` (function) `src/webcrypto.c:154` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
- `wcr_ecdsa_verify` (function) `src/webcrypto.c:171` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
- `wcr_hmac` (function) `src/webcrypto.c:201` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
- `aes` (function) `src/webcrypto.c:210` `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
- `wcr_aes_gcm` (function) `src/webcrypto.c:219` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
- `wcr_aes_cbc` (function) `src/webcrypto.c:260` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
- `wcr_aes_ctr` (function) `src/webcrypto.c:278` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
- `wcr_hkdf` (function) `src/webcrypto.c:304` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
- `wcr_pbkdf2` (function) `src/webcrypto.c:324` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
- `wcr_spki_encode` (function) `src/webcrypto.c:336` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
- `wcr_spki_decode` (function) `src/webcrypto.c:349` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
- `wcr_pkcs8_encode` (function) `src/webcrypto.c:364` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
- `wcr_pkcs8_decode` (function) `src/webcrypto.c:378` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
- `wcr_prime` (function) `src/webcrypto.c:396` `void wcr_prime(void)`

## src/webcrypto_rsa.c
Depends on: `include/webcrypto_rsa.h`
- `encode` (function) `src/webcrypto_rsa.c:20` `static int encode(EVP_PKEY *k, int priv, wrs_key *out)`
- `decode` (function) `src/webcrypto_rsa.c:41` `static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv)`
- `key_of` (function) `src/webcrypto_rsa.c:59` `static EVP_PKEY *key_of(const wrs_key *k, int priv)`
- `sound` (function) `src/webcrypto_rsa.c:64` `static int sound(EVP_PKEY *k, int priv)` -- k = d2i_PUBKEY(NULL, &p, (long)n); } if (k != NULL && (p != der + n || !EVP_PKEY_is_a(k, "RSA"))) {...
- `generate` (function) `src/webcrypto_rsa.c:81` `static EVP_PKEY *generate(unsigned bits, unsigned e)`
- `wrs_generate` (function) `src/webcrypto_rsa.c:94` `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)`
- `wrs_import` (function) `src/webcrypto_rsa.c:103` `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)`
- `wrs_parts` (function) `src/webcrypto_rsa.c:112` `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)`
- `wrs_from_parts` (function) `src/webcrypto_rsa.c:128` `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)`
- `oaep` (function) `src/webcrypto_rsa.c:152` `static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const u...`
- `wrs_encrypt` (function) `src/webcrypto_rsa.c:176` `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *i...`
- `wrs_decrypt` (function) `src/webcrypto_rsa.c:181` `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *...`
- `signature` (function) `src/webcrypto_rsa.c:187` `static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint...` -- return ok ?
- `wrs_sign` (function) `src/webcrypto_rsa.c:215` `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t ...`
- `wrs_verify` (function) `src/webcrypto_rsa.c:224` `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t...`
- `wrs_prime` (function) `src/webcrypto_rsa.c:229` `void wrs_prime(void)`

## src/webext.c
Depends on: `include/json_lite.h`, `include/webext.h`
- `dup_n` (function) `src/webext.c:17` `static char *dup_n(const char *s, size_t n)`
- `lower` (function) `src/webext.c:26` `static char lower(char c)`
- `eq_ci` (function) `src/webext.c:28` `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
- `list_free` (function) `src/webext.c:34` `static void list_free(wx_list *l)`
- `star_match` (function) `src/webext.c:42` `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` -- static int eq_ci(const char *a, size_t al, const char *b, size_t bl) { if (al != bl) return 0; for (size_t i = 0; i...
- `wx_path_ok` (function) `src/webext.c:56` `int wx_path_ok(const char *rel)`
- `split_url` (function) `src/webext.c:81` `static int split_url(const char *url, url_parts *u)`
- `scheme_is` (function) `src/webext.c:109` `static int scheme_is(const url_parts *u, const char *s)`
- `web_scheme` (function) `src/webext.c:111` `static int web_scheme(const url_parts *u)`
- `wx_match_pattern` (function) `src/webext.c:115` `int wx_match_pattern(const char *pattern, const char *url)`
- `wx_glob` (function) `src/webext.c:162` `int wx_glob(const char *glob, const char *url)`
- `url_no_fragment` (function) `src/webext.c:167` `static size_t url_no_fragment(const char *url)`
- `any_pattern` (function) `src/webext.c:169` `static int any_pattern(const wx_list *l, const char *url)`
- `any_glob` (function) `src/webext.c:174` `static int any_glob(const wx_list *l, const char *url)`
- `wx_cscript_applies` (function) `src/webext.c:183` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
- `ok` (function) `src/webext.c:197` `* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per...`
- `read_list` (function) `src/webext.c:199` `static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint3...`
- `cscript_free` (function) `src/webext.c:230` `static void cscript_free(wx_cscript *c)`
- `read_cscript` (function) `src/webext.c:238` `static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c)`
- `read_cscripts` (function) `src/webext.c:266` `static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out)` -- else if (strcmp(ra, "document_end") == 0) c->run_at = WX_RUN_END; else if (strcmp(ra, "document_idle") == 0)...
- `wx_cscripts_parse` (function) `src/webext.c:277` `wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)`
- `sanitized_id` (function) `src/webext.c:290` `static char *sanitized_id(const char *s, int braces)`
- `text_field` (function) `src/webext.c:304` `static char *text_field(const jsl_doc *d, int root, const char *key)`
- `gecko_id` (function) `src/webext.c:311` `static const char *gecko_id(const jsl_doc *d, int root)`
- `wx_manifest_free` (function) `src/webext.c:321` `void wx_manifest_free(wx_manifest *m)`
- `has_permission` (function) `src/webext.c:338` `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
- `read_dnr` (function) `src/webext.c:350` `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` -- The declared static rulesets of declarative_net_request, with their ids and which are enabled * (the first...
- `read_bg` (function) `src/webext.c:399` `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)`
- `read_pages` (function) `src/webext.c:429` `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
- `wx_ext_url` (function) `src/webext.c:444` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
- `wx_ext_canonical` (function) `src/webext.c:471` `int wx_ext_canonical(const char *url, char *out, size_t cap)`
- `wx_manifest_parse` (function) `src/webext.c:485` `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
- `name_char` (function) `src/webext.c:524` `static int name_char(char c)`
- `message_of` (function) `src/webext.c:528` `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
- `wx_i18n_expand` (function) `src/webext.c:538` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
- `le32` (function) `src/webext.c:569` `static void le32(uint8_t *p, uint32_t v)`
- `rd32` (function) `src/webext.c:570` `static uint32_t rd32(const uint8_t *p)`
- `wx_buf_init` (function) `src/webext.c:572` `void wx_buf_init(wx_buf *b)`
- `wx_buf_free` (function) `src/webext.c:574` `void wx_buf_free(wx_buf *b)`
- `wx_buf_add` (function) `src/webext.c:576` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
- `wx_buf_mark` (function) `src/webext.c:604` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
- `wx_buf_rollback` (function) `src/webext.c:609` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
- `wx_buf_take` (function) `src/webext.c:615` `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
- `wx_empty_bundle` (function) `src/webext.c:626` `uint8_t *wx_empty_bundle(size_t *len)`
- `wx_bundle_ext_mask` (function) `src/webext.c:635` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
- `wx_bundle_decode` (function) `src/webext.c:652` `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
- `sput` (function) `src/webext.c:1001` `static void sput(sbuf *s, const char *t, size_t l)`
- `ident_ok` (function) `src/webext.c:1019` `static int ident_ok(const char *c)`
- `leads` (function) `src/webext.c:1031` `* page code leads (through .constructor) to the PAGE's Function, never to this global. */
static ...`
- `wx_js_world` (function) `src/webext.c:1070` `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)`
- `SLIT` (function) `src/webext.c:1074` `SLIT(&s, "(function()`
- `wx_js_user_world` (function) `src/webext.c:1095` `char *wx_js_user_world(size_t *len)`
- `SLIT` (function) `src/webext.c:1098` `SLIT(&s, "(function()`
- `wx_js_user_begin` (function) `src/webext.c:1106` `char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)`
- `SLIT` (function) `src/webext.c:1110` `SLIT(&s, "(function()`
- `wx_js_inject_main` (function) `src/webext.c:1119` `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)`
- `SLIT` (function) `src/webext.c:1126` `SLIT(&s, "(function()`
- `wx_js_program_ch` (function) `src/webext.c:1139` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
- `SLIT` (function) `src/webext.c:1153` `SLIT(&s, "(function()`

## src/webext_store.c
Depends on: `include/ext_api.h`, `include/header_ops.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`
- `read_beneath` (function) `src/webext_store.c:80` `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` -- Opens rel (a wx_path_ok path) beneath dirfd without following any symlink, and reads it * whole when it is a regular...
- `src_read` (function) `src/webext_store.c:125` `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
- `files_free` (function) `src/webext_store.c:134` `static void files_free(wxs_file *f, size_t n)`
- `entries_free` (function) `src/webext_store.c:142` `static void entries_free(wxs_entry *en, const wx_manifest *m)`
- `dyn_free` (function) `src/webext_store.c:150` `static void dyn_free(wxs_dyn *d)`
- `ext_free` (function) `src/webext_store.c:158` `static void ext_free(wxs_ext *x)`
- `read_list` (function) `src/webext_store.c:175` `static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code)` -- free(x->war); free(x->war_body); free(x->net_on); free(x->net_rules); files_free(x->bg, x->m.bg_scripts.n)...
- `messages_of` (function) `src/webext_store.c:188` `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` -- /* code: bit i set when entry i is the text itself (wx_cscripts_parse). static wxs_file *read_list(const wxs_src...
- `package_suffix` (function) `src/webext_store.c:205` `static const char *package_suffix(const char *name)`
- `src_close` (function) `src/webext_store.c:242` `static void src_close(wxs_src *src, char *pkg)`
- `net_build` (function) `src/webext_store.c:250` `static dnr_engine *net_build(const wxs_store *s, int verbose)` -- A new engine from every extension's enabled rulesets and run-time rules (spec/dnr.md 1b), * read again from its package.
- `war_extend` (function) `src/webext_store.c:274` `static void war_extend(wxs_store *s, const dnr_engine *e)` -- The files the engine's redirects name, read from each package and appended to its table. * Only this (the writer)...
- `net_start` (function) `src/webext_store.c:299` `static void net_start(wxs_store *s)` -- char *b = src_read(&x->src, paths[k], WX_MAX_FILE_BYTES, &n); char *p = b ? strdup(paths[k]) : NULL; if (p == NULL)...
- `load_one` (function) `src/webext_store.c:304` `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
- `name_cmp` (function) `src/webext_store.c:383` `static int name_cmp(const void *a, const void *b)`
- `load_into` (function) `src/webext_store.c:385` `static void load_into(wxs_store *s, const char *root)`
- `wxs_is_disabled` (function) `src/webext_store.c:407` `int wxs_is_disabled(const char *name)`
- `store_new` (function) `src/webext_store.c:412` `static wxs_store *store_new(void)`
- `wxs_load_root` (function) `src/webext_store.c:426` `wxs_store *wxs_load_root(const char *root)`
- `wxs_load_dirs` (function) `src/webext_store.c:434` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
- `wxs_count` (function) `src/webext_store.c:447` `size_t wxs_count(const wxs_store *s)`
- `wxs_id` (function) `src/webext_store.c:448` `const char *wxs_id(const wxs_store *s, size_t i)`
- `wxs_name` (function) `src/webext_store.c:449` `const char *wxs_name(const wxs_store *s, size_t i)`
- `wxs_bundle_for` (function) `src/webext_store.c:478` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
- `wxs_styles` (function) `src/webext_store.c:502` `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
- `wxs_ext_applies` (function) `src/webext_store.c:513` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
- `wxs_manifest_json` (function) `src/webext_store.c:525` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_meta` (function) `src/webext_store.c:532` `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_set_dynamic` (function) `src/webext_store.c:539` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
- `dnr_type_of` (function) `src/webext_store.c:566` `static dnr_type dnr_type_of(int dest)`
- `ext_may` (function) `src/webext_store.c:585` `static int ext_may(void *ctx, int ext)` -- case RQM_SCRIPT: case RQM_MODULE: case RQM_WORKER: return DNR_T_SCRIPT; case RQM_IMAGE:    return DNR_T_IMAGE; case...
- `wxs_net_route` (function) `src/webext_store.c:591` `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...`
- `wxs_net_decide` (function) `src/webext_store.c:604` `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
- `header_block` (function) `src/webext_store.c:608` `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...`
- `wxs_request_headers` (function) `src/webext_store.c:620` `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `wxs_response_headers` (function) `src/webext_store.c:625` `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...`
- `wxs_redirect_body` (function) `src/webext_store.c:632` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
- `wxs_mime_of` (function) `src/webext_store.c:645` `const char *wxs_mime_of(const char *path)`
- `wxs_net_rule_count` (function) `src/webext_store.c:661` `size_t wxs_net_rule_count(const wxs_store *s)`
- `wxs_set_net` (function) `src/webext_store.c:670` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
- `wxs_free` (function) `src/webext_store.c:716` `void wxs_free(wxs_store *s)`
- `wxs_ext_id` (function) `src/webext_store.c:728` `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
- `wxs_read` (function) `src/webext_store.c:732` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
- `wxs_bg_bundle` (function) `src/webext_store.c:741` `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_ext_index` (function) `src/webext_store.c:758` `size_t wxs_ext_index(const wxs_store *s, const char *id)`
- `wxs_has_action` (function) `src/webext_store.c:765` `int wxs_has_action(const wxs_store *s, size_t ext)`
- `wxs_popup` (function) `src/webext_store.c:769` `const char *wxs_popup(const wxs_store *s, size_t ext)`
- `wxs_options` (function) `src/webext_store.c:773` `const char *wxs_options(const wxs_store *s, size_t ext)`
- `wxs_page_bundle` (function) `src/webext_store.c:777` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)`
- `wxs_page_read` (function) `src/webext_store.c:795` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
- `wxs_bg_path` (function) `src/webext_store.c:813` `const char *wxs_bg_path(const wxs_store *s, size_t ext)`
- `wxs_bg_doc` (function) `src/webext_store.c:818` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_apply_api` (function) `src/webext_store.c:852` `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
- `wxs_host_allowed` (function) `src/webext_store.c:872` `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)`

## src/webfont.c
Depends on: `include/data_url.h`, `include/webfont.h`
- `candidates` (function) `src/webfont.c:7` `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);`
- `is_ws` (function) `src/webfont.c:19` `static int is_ws(char c)`
- `lower_ch` (function) `src/webfont.c:23` `static int lower_ch(char c)`
- `ci_eq_span` (function) `src/webfont.c:28` `static int ci_eq_span(const char *s, size_t n, const char *kw)` -- #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c) { return c == ' ' || c == '\t'...
- `wf_list_free` (function) `src/webfont.c:49` `void wf_list_free(wf_list *l)`
- `wf_ref_move` (function) `src/webfont.c:64` `void wf_ref_move(wf_ref *dst, wf_ref *src)`
- `wf_supported_format` (function) `src/webfont.c:74` `int wf_supported_format(const char *fmt)`
- `emit_slot` (function) `src/webfont.c:86` `static wf_ref *emit_slot(wf_list *out)` -- The base token: `woff2-variations` and `woff2 supports variations` (which the * scanner may have truncated) name the...
- `emit_family_format` (function) `src/webfont.c:101` `static void emit_family_format(wf_ref *r, const char *family, const char *format)`
- `span_is_data` (function) `src/webfont.c:117` `static int span_is_data(const char *span, size_t slen)` -- if (fl >= WF_FAMILY_MAX) fl = WF_FAMILY_MAX - 1; memcpy(r->family, family, fl); r->family[fl] = '\0'; if (format !=...
- `emit` (function) `src/webfont.c:129` `static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,...` -- /* True when span[0,slen) is a data: URL (case-insensitive scheme). static int span_is_data(const char *span, size_t...
- `emit_data` (function) `src/webfont.c:146` `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...` -- Appends one data: ref, decoding the bytes NOW (a data: URL never fits url[]; * the bytes ride the ref instead).
- `range_hex` (function) `src/webfont.c:181` `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` -- free(bytes); return; } emit_family_format(r, family, format); r->url[0] = '\0'; r->bold = bold ?
- `range_covers` (function) `src/webfont.c:199` `static int range_covers(const char *s, size_t n, unsigned long cp)` -- Whether a unicode-range value (CSS Fonts 4 4.5) holds cp.
- `has_face` (function) `src/webfont.c:219` `static int has_face(const wf_list *l, const char *family, int bold, int italic)`
- `scan_face_block` (function) `src/webfont.c:230` `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...` -- Parses one @font-face {...} body (bstart..bend, braces excluded) into the block's family/weight/style, then emits...
- `lower_ch` (function) `src/webfont.c:368` `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
- `wf_declares_face` (function) `src/webfont.c:484` `int wf_declares_face(const char *css, size_t len)`
- `wf_scan` (function) `src/webfont.c:496` `int wf_scan(const char *css, size_t len, wf_list *out)`

## src/webfont_load.c
Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`
- `font_magic` (function) `src/webfont_load.c:22` `static int font_magic(const char *b, size_t n)` -- A font by its first bytes.
- `key_find` (function) `src/webfont_load.c:52` `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
- `ref` (function) `src/webfont_load.c:158` `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
- `process_refs` (function) `src/webfont_load.c:166` `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` -- The registry keeps one face per family, weight and slant: the one that holds the letters wins over a script or...
- `scan_inline` (function) `src/webfont_load.c:179` `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...` -- Finds inline <style>...</style> bodies in html (case-insensitive tags) and processes each sheet's refs against the...
- `document_pass` (function) `src/webfont_load.c:230` `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
- `wf_load_document` (function) `src/webfont_load.c:265` `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
- `wf_prefetch_document` (function) `src/webfont_load.c:271` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`

## src/wire_h2.c
Depends on: `include/wire_identity.h`
- `real_of` (function) `src/wire_h2.c:30` `static void *real_of(const char *name)` -- _Static_assert(sizeof(wid_h2_setting) == sizeof(nghttp2_settings_entry), "settings layout")...
- `nghttp2_submit_settings` (function) `src/wire_h2.c:32` `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,
                 ...`
- `nghttp2_session_set_local_window_size` (function) `src/wire_h2.c:42` `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,
   ...`
- `nghttp2_submit_request` (function) `src/wire_h2.c:50` `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,
                             ...`

## src/wire_identity.c
Depends on: `include/wire_identity.h`
- `wid_h2_settings` (function) `src/wire_identity.c:8` `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)`
- `wid_h2_rank` (function) `src/wire_identity.c:20` `int wid_h2_rank(const uint8_t *name, size_t len)`
- `wid_h2_order` (function) `src/wire_identity.c:40` `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)`
- `wid_rsl_parse` (function) `src/wire_identity.c:57` `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)`
- `wid_ech_grease` (function) `src/wire_identity.c:65` `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)`

## src/wire_tls.c
Depends on: `include/wire_identity.h`, `include/wire_tls.h`
- `add_ext` (function) `src/wire_tls.c:10` `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,
  ...`
- `free_ext` (function) `src/wire_tls.c:40` `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,
 ...`
- `parse_ext` (function) `src/wire_tls.c:46` `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,
  ...`
- `wtl_apply` (function) `src/wire_tls.c:68` `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)`

## src/wl_display.c
Depends on: `include/wl_display.h`
- `wd_index` (function) `src/wl_display.c:13` `static int wd_index(const char *name, unsigned long *idx)`
- `wd_pick` (function) `src/wl_display.c:27` `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)`
- `wd_resolve_env` (function) `src/wl_display.c:42` `int wd_resolve_env(void)`

## src/wl_guard.c
Depends on: `include/wl_guard.h`
- `guard_main` (function) `src/wl_guard.c:26` `static void *guard_main(void *arg)`
- `wlg_start` (function) `src/wl_guard.c:45` `wl_guard *wlg_start(struct wl_display *display)`
- `wlg_stop` (function) `src/wl_guard.c:61` `void wlg_stop(wl_guard *g)`

## src/ws_hub.c
Depends on: `include/ws_hub.h`
- `dup_str` (function) `src/ws_hub.c:54` `static char *dup_str(const char *s)`
- `job_free` (function) `src/ws_hub.c:63` `static void job_free(wh_job *j)`
- `job_str` (function) `src/ws_hub.c:71` `static int job_str(wh_job *j, size_t slot, const char **field)` -- if (n == (size_t)-1) return NULL; char *d = (char *)malloc(n + 1); if (d != NULL) memcpy(d, s, n + 1); return d; }...
- `open_thread` (function) `src/ws_hub.c:79` `static void *open_thread(void *arg)`
- `conn_clear` (function) `src/ws_hub.c:98` `static void conn_clear(wh_conn *c)`
- `find_id` (function) `src/ws_hub.c:104` `static wh_conn *find_id(wh_hub *h, int id)`
- `find_token` (function) `src/ws_hub.c:110` `static wh_conn *find_token(wh_hub *h, uint64_t token)`
- `wh_new` (function) `src/ws_hub.c:116` `wh_hub *wh_new(void)`
- `wh_free` (function) `src/ws_hub.c:129` `void wh_free(wh_hub *h)`
- `wh_notify_fd` (function) `src/ws_hub.c:144` `int wh_notify_fd(const wh_hub *h)`
- `wh_open_async` (function) `src/ws_hub.c:148` `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)`
- `wh_on_notify` (function) `src/ws_hub.c:191` `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)`
- `wh_send` (function) `src/ws_hub.c:220` `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)`
- `wh_close` (function) `src/ws_hub.c:227` `void wh_close(wh_hub *h, int id)`
- `wh_close_all` (function) `src/ws_hub.c:233` `void wh_close_all(wh_hub *h)`
- `wh_poll_fds` (function) `src/ws_hub.c:239` `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)`
- `fail_conn` (function) `src/ws_hub.c:257` `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` -- const wh_conn *c = &h->c[i]; if (!c->used || c->pending || c->ws == NULL) continue; int fd = sf_ws_fd(c->ws); if (fd...
- `wh_on_readable` (function) `src/ws_hub.c:265` `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)`
- `wh_count` (function) `src/ws_hub.c:313` `size_t wh_count(const wh_hub *h)`

## src/xfer_loop.c
Depends on: `include/xfer_loop.h`
- `finish` (function) `src/xfer_loop.c:30` `static void finish(xl_job *j, CURLcode rc)`
- `admit_queued` (function) `src/xfer_loop.c:38` `static void admit_queued(void)`
- `collect_finished` (function) `src/xfer_loop.c:51` `static void collect_finished(void)`
- `loop_main` (function) `src/xfer_loop.c:64` `static void *loop_main(void *arg)`
- `start_loop` (function) `src/xfer_loop.c:76` `static void start_loop(void)`
- `xl_run` (function) `src/xfer_loop.c:96` `CURLcode xl_run(CURL *h)`


Next: [API_p28.md](API_p28.md)
