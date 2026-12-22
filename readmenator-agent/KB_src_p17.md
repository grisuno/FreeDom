# Subsystem: src (page 17 of 18)
Previous: [KB_src_p16.md](KB_src_p16.md)

## src/textfield.c
- Doc: textfield -- see include/textfield.h and spec/textfield.md.
- Layer: utility
- Language: c
- Symbols:
  - `snap` (struct, line 9)
  - `stack` (struct, line 12)
  - `tf_history` (struct, line 16)
  - `edit_kind` (enum, line 14)
  - `char_class` (enum, line 192)
  - `v` (type_alias, line 12) `typedef struct stack { snap v[TF_UNDO_MAX];`
  - `stack_drop_oldest` (function, line 22) `static void stack_drop_oldest(stack *k)`
  - `stack_clear` (function, line 29) `static void stack_clear(stack *k)`
  - `stack_push` (function, line 31) `static void stack_push(stack *k, const tf_field *f)`
  - `history_free` (function, line 40) `static void history_free(struct tf_history *h)`
  - `remember` (function, line 48) `static void remember(tf_field *f, edit_kind kind)`
  - `changed` (function, line 57) `static void changed(tf_field *f)`
  - `tf_init` (function, line 62) `void tf_init(tf_field *f)`
  - `tf_free` (function, line 64) `void tf_free(tf_field *f)`
  - `tf_take` (function, line 71) `void tf_take(tf_field *dst, tf_field *src)`
  - `reserve` (function, line 82) `static int reserve(tf_field *f, size_t len)`
  - `tf_set` (function, line 94) `tf_status tf_set(tf_field *f, const char *s)`
  - `tf_clear` (function, line 107) `void tf_clear(tf_field *f)`
  - `tf_selection` (function, line 109) `int tf_selection(const tf_field *f, size_t *a, size_t *b)`
  - `splice` (function, line 117) `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...`
  - `tf_insert` (function, line 131) `tf_status tf_insert(tf_field *f, char c)`
  - `tf_insert_text` (function, line 138) `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)`
  - `erase` (function, line 161) `static void erase(tf_field *f, int dir)`
  - `tf_backspace` (function, line 170) `void tf_backspace(tf_field *f)`
  - `tf_delete` (function, line 171) `void tf_delete(tf_field *f)`
  - `place` (function, line 173) `static void place(tf_field *f, size_t pos, int extend)`
  - `tf_step` (function, line 178) `void tf_step(tf_field *f, long delta, int extend)`
  - `tf_move` (function, line 190) `void tf_move(tf_field *f, long delta)`
  - `class_of` (function, line 194) `static char_class class_of(char ch)`
  - `tf_word` (function, line 201) `void tf_word(tf_field *f, int dir, int extend)`
  - `tf_edge` (function, line 215) `void tf_edge(tf_field *f, int dir, int extend)`
  - `tf_to` (function, line 224) `void tf_to(tf_field *f, size_t pos, int extend)`
  - `tf_home` (function, line 231) `void tf_home(tf_field *f)`
  - `tf_end` (function, line 232) `void tf_end(tf_field *f)`
  - `tf_select_all` (function, line 234) `void tf_select_all(tf_field *f)`
  - `tf_pick_word` (function, line 240) `void tf_pick_word(tf_field *f, size_t pos)`
  - `travel` (function, line 253) `static int travel(tf_field *f, stack *from, stack *to)`
  - `tf_undo` (function, line 270) `int tf_undo(tf_field *f)`
  - `tf_redo` (function, line 271) `int tf_redo(tf_field *f)`
  - `tf_text` (function, line 273) `const char *tf_text(const tf_field *f)`
  - `tf_len` (function, line 274) `size_t tf_len(const tf_field *f)`
  - `tf_cursor` (function, line 275) `size_t tf_cursor(const tf_field *f)`
- Depends on: `include/textfield.h`, `include/utf8_step.h`

## src/tls_impersonate.c
- Doc: get_bytes: | ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t...
- Layer: utility
- Language: c
- Symbols:
  - `ti_wr` (struct, line 33)
  - `ti_rd` (struct, line 63)
  - `ti_should_impersonate` (function, line 18) `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,
                          i...`
  - `bounded_len` (function, line 25) `static size_t bounded_len(const char *s, size_t max)`
  - `put_u8` (function, line 35) `static void put_u8(ti_wr *w, uint8_t v)`
  - `put_u32` (function, line 40) `static void put_u32(ti_wr *w, uint32_t v)`
  - `put_u64` (function, line 48) `static void put_u64(ti_wr *w, uint64_t v)`
  - `put_blob` (function, line 53) `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)`
  - `get_u8` (function, line 65) `static uint8_t get_u8(ti_rd *r)`
  - `get_u32` (function, line 70) `static uint32_t get_u32(ti_rd *r)`
  - `get_u64` (function, line 80) `static uint64_t get_u64(ti_rd *r)`
  - `get_bytes` (function, line 89) `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)`
  - `get_str` (function, line 103) `static char *get_str(ti_rd *r, size_t cap)`
  - `valid_profile` (function, line 116) `static int valid_profile(int p)`
  - `ti_encode_req` (function, line 122) `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)`
  - `ti_decode_req` (function, line 140) `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)`
  - `ti_req_free` (function, line 166) `void ti_req_free(ti_req *r)`
  - `ti_encode_resp` (function, line 177) `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)`
  - `ti_decode_resp` (function, line 196) `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)`
  - `ti_resp_free` (function, line 230) `void ti_resp_free(ti_resp *r)`
- Depends on: `include/tls_impersonate.h`

## src/ui_layout.c
- Layer: presentation
- Language: c
- Symbols:
  - `layout_push` (function, line 13) `static int layout_push(ui_layout *lay, size_t offset, size_t len)`
  - `ui_wrap_text` (function, line 27) `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)`
  - `ui_layout_free` (function, line 91) `void ui_layout_free(ui_layout *lay)`
  - `ui_clamp_scroll` (function, line 99) `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)`
- Depends on: `include/ui.h`

## src/url.c
- Doc: ci_prefix: produced; every assembly is bounded and reports overflow rather than truncate....
- Layer: utility
- Language: c
- Symbols:
  - `se_row` (struct, line 303)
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
  - `se_of` (function, line 312) `static const se_row *se_of(url_search_engine e)`
  - `url_search_endpoint` (function, line 316) `const char *url_search_endpoint(url_search_engine e)`
  - `url_search_engine_name` (function, line 317) `const char *url_search_engine_name(url_search_engine e)`
  - `url_search_engine_host` (function, line 318) `const char *url_search_engine_host(url_search_engine e)`
  - `build_search` (function, line 320) `static url_status build_search(url_search_engine e, const char *query, char *out, size_t outsz)`
  - `url_omnibox` (function, line 326) `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)`
  - `url_search_url` (function, line 330) `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)`
  - `url_omnibox_engine` (function, line 335) `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,
      ...`
  - `host_equals` (function, line 405) `static int host_equals(const url_parts *p, const char *want)`
  - `query_find_q` (function, line 420) `static const char *query_find_q(const char *search, size_t len, size_t *vlen)`
  - `url_search_rewrite` (function, line 438) `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
  - `url_extract_userinfo` (function, line 458) `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
  - `url_is_file` (function, line 552) `int url_is_file(const char *s)`
  - `url_file_path` (function, line 558) `const char *url_file_path(const char *s)`
  - `url_resolve_file` (function, line 562) `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split` (function, line 611) `url_status url_split(const char *url, url_parts *out)`
  - `copy_bounded` (function, line 672) `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
  - `url_history_target` (function, line 681) `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split_location` (function, line 717) `url_status url_split_location(const char *url, url_parts *out)`
  - `url_is_extension` (function, line 747) `int url_is_extension(const char *s)`
  - `url_resolve_extension` (function, line 754) `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_resolve_page` (function, line 795) `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)`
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
  - `vpk_own_player` (function, line 26) `int vpk_own_player(const pv_view *v)`
  - `vpk_for_frame` (function, line 35) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`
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

## src/web_request.c
- Doc: can_block: #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h"...
- Layer: utility
- Language: c
- Symbols:
  - `wr_list` (struct, line 22)
  - `wr_listener` (struct, line 24)
  - `wr_ext` (struct, line 33)
  - `wr_state` (struct, line 40)
  - `out` (struct, line 228)
  - `hdr` (struct, line 404)
  - `id` (type_alias, line 23) `typedef struct wr_listener { uint64_t id;`
  - `perm_block` (type_alias, line 32) `typedef struct wr_ext { int perm, perm_block;`
  - `can_block` (function, line 20) `static int can_block(wr_event ev)`
  - `wr_type_name` (function, line 42) `const char *wr_type_name(int dest)`
  - `list_free` (function, line 58) `static void list_free(wr_list *l)`
  - `list_add` (function, line 65) `static int list_add(wr_list *l, const char *s)`
  - `list_read` (function, line 75) `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)`
  - `listener_free` (function, line 85) `static void listener_free(wr_listener *l)`
  - `listeners_clear` (function, line 90) `static void listeners_clear(wr_ext *x)`
  - `wr_new` (function, line 97) `wr_state *wr_new(void)`
  - `wr_ext_gone` (function, line 99) `void wr_ext_gone(wr_state *s, uint16_t ext)`
  - `ext_clear` (function, line 103) `static void ext_clear(wr_ext *x)`
  - `wr_free` (function, line 109) `void wr_free(wr_state *s)`
  - `wr_set_ext` (function, line 115) `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
  - `wr_may_block` (function, line 140) `int wr_may_block(const wr_state *s, uint16_t ext)`
  - `split` (function, line 145) `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)`
  - `unlisten` (function, line 159) `static void unlisten(wr_ext *x, uint64_t id)`
  - `listen_to` (function, line 169) `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
  - `wr_message` (function, line 198) `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
  - `matchable` (function, line 210) `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])`
  - `any_match` (function, line 218) `static int any_match(const wr_list *l, const char *url)`
  - `has` (function, line 223) `static int has(const wr_list *l, const char *s)`
  - `put` (function, line 230) `static void put(out *o, const char *s, size_t l)`
  - `puts_` (function, line 245) `static void puts_(out *o, const char *s)`
  - `put_field` (function, line 248) `static void put_field(out *o, const char *key, const char *v, size_t max)`
  - `next_line` (function, line 260) `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)`
  - `put_headers` (function, line 277) `static void put_headers(out *o, const char *key, const char *lines)`
  - `wr_question` (function, line 302) `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
  - `wr_answer_id` (function, line 364) `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
  - `wr_answer` (function, line 374) `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
  - `ieq` (function, line 393) `static int ieq(const char *a, size_t n, const char *b, size_t m)`
  - `nth_answer` (function, line 407) `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)`
  - `nth_line` (function, line 417) `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
  - `add_op` (function, line 424) `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)`
  - `diff_name` (function, line 431) `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...`
  - `wr_answer_headers` (function, line 452) `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/request_policy.h`, `include/web_request.h`, `include/webext.h`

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

## src/webcrypto.c
- Doc: webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md).
- Layer: utility
- Language: c
- Symbols:
  - `wcr_scalar_len` (function, line 21) `size_t wcr_scalar_len(wcr_curve c)`
  - `wcr_point_len` (function, line 22) `size_t wcr_point_len(wcr_curve c)`
  - `wcr_hash_len` (function, line 23) `size_t wcr_hash_len(wcr_hash h)`
  - `wcr_random` (function, line 25) `int wcr_random(uint8_t *out, size_t n)`
  - `ec_key` (function, line 31) `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `ec_parts` (function, line 60) `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)`
  - `curve_of` (function, line 76) `static wcr_curve curve_of(EVP_PKEY *pkey)`
  - `wcr_ec_generate` (function, line 88) `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
  - `wcr_ec_check` (function, line 96) `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
  - `wcr_ec_pair_check` (function, line 103) `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `wcr_ecdh` (function, line 110) `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
  - `p1363_from_der` (function, line 142) `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)`
  - `wcr_ecdsa_sign` (function, line 153) `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
  - `wcr_ecdsa_verify` (function, line 170) `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
  - `wcr_hmac` (function, line 200) `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
  - `aes` (function, line 209) `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
  - `wcr_aes_gcm` (function, line 218) `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
  - `wcr_aes_cbc` (function, line 259) `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
  - `wcr_aes_ctr` (function, line 277) `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
  - `wcr_hkdf` (function, line 303) `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
  - `wcr_pbkdf2` (function, line 323) `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
  - `wcr_spki_encode` (function, line 335) `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
  - `wcr_spki_decode` (function, line 348) `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
  - `wcr_pkcs8_encode` (function, line 363) `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
  - `wcr_pkcs8_decode` (function, line 377) `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
  - `wcr_prime` (function, line 395) `void wcr_prime(void)`
- Depends on: `include/webcrypto.h`

## src/webext.c
- Doc: --- small helpers ---
- Layer: utility
- Language: c
- Symbols:
  - `url_parts` (struct, line 75)
  - `sbuf` (struct, line 912)
  - `dup_n` (function, line 17) `static char *dup_n(const char *s, size_t n)`
  - `lower` (function, line 26) `static char lower(char c)`
  - `eq_ci` (function, line 28) `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
  - `list_free` (function, line 34) `static void list_free(wx_list *l)`
  - `star_match` (function, line 42) `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)`
  - `wx_path_ok` (function, line 56) `int wx_path_ok(const char *rel)`
  - `split_url` (function, line 81) `static int split_url(const char *url, url_parts *u)`
  - `scheme_is` (function, line 109) `static int scheme_is(const url_parts *u, const char *s)`
  - `web_scheme` (function, line 111) `static int web_scheme(const url_parts *u)`
  - `wx_match_pattern` (function, line 115) `int wx_match_pattern(const char *pattern, const char *url)`
  - `wx_glob` (function, line 162) `int wx_glob(const char *glob, const char *url)`
  - `url_no_fragment` (function, line 167) `static size_t url_no_fragment(const char *url)`
  - `any_pattern` (function, line 169) `static int any_pattern(const wx_list *l, const char *url)`
  - `any_glob` (function, line 174) `static int any_glob(const wx_list *l, const char *url)`
  - `wx_cscript_applies` (function, line 183) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
  - `cscript_free` (function, line 221) `static void cscript_free(wx_cscript *c)`
  - `read_cscript` (function, line 227) `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)`
  - `sanitized_id` (function, line 249) `static char *sanitized_id(const char *s, int braces)`
  - `text_field` (function, line 263) `static char *text_field(const jsl_doc *d, int root, const char *key)`
  - `gecko_id` (function, line 270) `static const char *gecko_id(const jsl_doc *d, int root)`
  - `wx_manifest_free` (function, line 280) `void wx_manifest_free(wx_manifest *m)`
  - `has_permission` (function, line 296) `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
  - `read_dnr` (function, line 308) `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)`
  - `read_bg` (function, line 357) `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)`
  - `read_pages` (function, line 387) `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
  - `wx_ext_url` (function, line 402) `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
  - `wx_manifest_parse` (function, line 429) `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
  - `name_char` (function, line 473) `static int name_char(char c)`
  - `message_of` (function, line 477) `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
  - `wx_i18n_expand` (function, line 487) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
  - `le32` (function, line 518) `static void le32(uint8_t *p, uint32_t v)`
  - `rd32` (function, line 519) `static uint32_t rd32(const uint8_t *p)`
  - `wx_buf_init` (function, line 521) `void wx_buf_init(wx_buf *b)`
  - `wx_buf_free` (function, line 523) `void wx_buf_free(wx_buf *b)`
  - `wx_buf_add` (function, line 525) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
  - `wx_buf_mark` (function, line 553) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
  - `wx_buf_rollback` (function, line 558) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
  - `wx_buf_take` (function, line 564) `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
  - `wx_empty_bundle` (function, line 575) `uint8_t *wx_empty_bundle(size_t *len)`
  - `wx_bundle_ext_mask` (function, line 584) `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
  - `wx_bundle_decode` (function, line 601) `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
  - `sput` (function, line 914) `static void sput(sbuf *s, const char *t, size_t l)`
  - `ident_ok` (function, line 932) `static int ident_ok(const char *c)`
  - `leads` (function, line 944) `* page code leads (through .constructor) to the PAGE's Function, never to this global. */
static ...`
  - `wx_js_world` (function, line 983) `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)`
  - `SLIT` (function, line 987) `SLIT(&s, "(function()`
  - `wx_js_inject_main` (function, line 1008) `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)`
  - `SLIT` (function, line 1015) `SLIT(&s, "(function()`
  - `wx_js_program_ch` (function, line 1028) `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
  - `SLIT` (function, line 1042) `SLIT(&s, "(function()`
  - `WX_MAX_PATTERN_LEN` (macro, line 9) `#define WX_MAX_PATTERN_LEN`
  - `WX_MAX_PATH_LEN` (macro, line 10) `#define WX_MAX_PATH_LEN`
  - `WX_ID_MAX` (macro, line 11) `#define WX_ID_MAX`
  - `WX_HDR` (macro, line 12) `#define WX_HDR`
  - `WX_ITEM_HDR` (macro, line 13) `#define WX_ITEM_HDR`
  - `WX_RUN_INJECTION` (macro, line 636) `#define WX_RUN_INJECTION`
  - `SLIT` (macro, line 930) `#define SLIT(s, lit)`
- Depends on: `include/json_lite.h`, `include/webext.h`


Next: [KB_src_p18.md](KB_src_p18.md)
