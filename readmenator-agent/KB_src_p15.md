# Subsystem: src (page 15 of 16)
Previous: [KB_src_p14.md](KB_src_p14.md)

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 39)
  - `ft_lib` (struct, line 107)
  - `ft_owned` (struct, line 155)
  - `tsh_web` (struct, line 274)
  - `tsh_lfam` (struct, line 658)
  - `tsh_llist` (struct, line 664)
  - `tsh_fb` (struct, line 860)
  - `tsh_cover_ctx` (struct, line 1004)
  - `tsh_fb_cp` (struct, line 876)
  - `tsh_measure_slot` (struct, line 1135)
  - `loaded` (type_alias, line 38) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 107) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 154) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 273) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 657) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 859) `typedef struct tsh_fb { char file[512];`
  - `entry_opsz_for` (function, line 57) `static int entry_opsz_for(const tsh_entry *e, double px)`
  - `entry_apply_size` (function, line 66) `static void entry_apply_size(tsh_entry *e, double px)`
  - `generic_name` (function, line 93) `static const char *generic_name(int family)`
  - `lib_unref` (function, line 113) `static void lib_unref(ft_lib *l)`
  - `backend_init` (function, line 119) `static int backend_init(void)`
  - `read_font_file` (function, line 139) `static unsigned char *read_font_file(const char *path, long *out_n)`
  - `ft_owned_free` (function, line 161) `static void ft_owned_free(void *p)`
  - `cairo_owning` (function, line 170) `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)`
  - `load_entry_named` (function, line 193) `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
  - `load_entry_file` (function, line 223) `static int load_entry_file(tsh_entry *e, const char *path, int index)`
  - `load_entry` (function, line 252) `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
  - `get_entry` (function, line 256) `static tsh_entry *get_entry(int family, int bold, int italic)`
  - `web_entry_free` (function, line 285) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 296) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 353) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
  - `key_weight` (function, line 405) `static double key_weight(int bold)`
  - `tsh_face_generation` (function, line 410) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 412) `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
  - `tsh_webfont_clear` (function, line 471) `void tsh_webfont_clear(void)`
  - `web_slot` (function, line 477) `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
  - `web_weighted` (function, line 491) `static tsh_entry *web_weighted(unsigned face, int bold, int italic)`
  - `web_find` (function, line 515) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 520) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 531) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 540) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 552) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 573) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 586) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 629) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 674) `static void local_clear(void)`
  - `lfam_index` (function, line 685) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 693) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 712) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 732) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 744) `int tsh_ready(void)`
  - `tsh_shape` (function, line 749) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 799) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 818) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 823) `static int rides_previous(unsigned cp)`
  - `tsh_segment` (function, line 831) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 884) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 904) `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)`
  - `fb_entry` (function, line 926) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `fb_entry_uncached` (function, line 943) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `cover_cp` (function, line 1013) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 1027) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1064) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1145) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1180) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1187) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_shutdown` (function, line 1193) `void tsh_shutdown(void)`
  - `characters` (function, line 190) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 295) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 372) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 33) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 37) `#define TSH_CACHE_SLOTS`
  - `TSH_WEB_SLOTS` (macro, line 272) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 311) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 312) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 313) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 600) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 815) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 857) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 858) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 875) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1060) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1133) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1134) `#define TSH_MEASURE_TEXT_MAX`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`

## src/textfield.c
- Layer: utility
- Language: c
- Symbols:
  - `whole` (function, line 6) `* the buffer is rejected whole (fail closed), never applied partially.
 */

#include "textfield.h...`
  - `tf_clear` (function, line 22) `void tf_clear(tf_field *f)`
  - `tf_set` (function, line 26) `tf_status tf_set(tf_field *f, const char *s)`
  - `tf_insert` (function, line 37) `tf_status tf_insert(tf_field *f, char c)`
  - `cut` (function, line 49) `static void cut(tf_field *f, size_t from, size_t to)`
  - `tf_backspace` (function, line 55) `void tf_backspace(tf_field *f)`
  - `tf_delete` (function, line 62) `void tf_delete(tf_field *f)`
  - `tf_move` (function, line 67) `void tf_move(tf_field *f, long delta)`
  - `tf_home` (function, line 73) `void tf_home(tf_field *f)`
  - `tf_end` (function, line 78) `void tf_end(tf_field *f)`
  - `tf_text` (function, line 83) `const char *tf_text(const tf_field *f)`
  - `tf_len` (function, line 87) `size_t tf_len(const tf_field *f)`
  - `tf_cursor` (function, line 91) `size_t tf_cursor(const tf_field *f)`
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
  - `url_is_extension` (function, line 718) `int url_is_extension(const char *s)`
  - `url_resolve_extension` (function, line 725) `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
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
  - `url_parts` (struct, line 74)
  - `sbuf` (struct, line 756)
  - `dup_n` (function, line 16) `static char *dup_n(const char *s, size_t n)`
  - `lower` (function, line 25) `static char lower(char c)`
  - `eq_ci` (function, line 27) `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
  - `list_free` (function, line 33) `static void list_free(wx_list *l)`
  - `star_match` (function, line 41) `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)`
  - `wx_path_ok` (function, line 55) `int wx_path_ok(const char *rel)`
  - `split_url` (function, line 80) `static int split_url(const char *url, url_parts *u)`
  - `scheme_is` (function, line 108) `static int scheme_is(const url_parts *u, const char *s)`
  - `web_scheme` (function, line 110) `static int web_scheme(const url_parts *u)`
  - `wx_match_pattern` (function, line 114) `int wx_match_pattern(const char *pattern, const char *url)`
  - `wx_glob` (function, line 161) `int wx_glob(const char *glob, const char *url)`
  - `url_no_fragment` (function, line 166) `static size_t url_no_fragment(const char *url)`
  - `any_pattern` (function, line 168) `static int any_pattern(const wx_list *l, const char *url)`
  - `any_glob` (function, line 173) `static int any_glob(const wx_list *l, const char *url)`
  - `wx_cscript_applies` (function, line 182) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
  - `cscript_free` (function, line 220) `static void cscript_free(wx_cscript *c)`
  - `read_cscript` (function, line 226) `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)`
  - `sanitized_id` (function, line 248) `static char *sanitized_id(const char *s, int braces)`
  - `text_field` (function, line 262) `static char *text_field(const jsl_doc *d, int root, const char *key)`
  - `gecko_id` (function, line 269) `static const char *gecko_id(const jsl_doc *d, int root)`
  - `wx_manifest_free` (function, line 279) `void wx_manifest_free(wx_manifest *m)`
  - `has_permission` (function, line 294) `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
  - `read_dnr` (function, line 306) `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)`
  - `page_path` (function, line 365) `static char *page_path(const jsl_doc *d, int obj, const char *key, int *oom)`
  - `read_pages` (function, line 377) `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
  - `wx_ext_url` (function, line 390) `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
  - `wx_manifest_parse` (function, line 417) `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
  - `name_char` (function, line 460) `static int name_char(char c)`
  - `message_of` (function, line 464) `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
  - `wx_i18n_expand` (function, line 474) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
  - `le32` (function, line 505) `static void le32(uint8_t *p, uint32_t v)`
  - `rd32` (function, line 506) `static uint32_t rd32(const uint8_t *p)`
  - `wx_buf_init` (function, line 508) `void wx_buf_init(wx_buf *b)`
  - `wx_buf_free` (function, line 510) `void wx_buf_free(wx_buf *b)`
  - `wx_buf_add` (function, line 512) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
  - `wx_buf_mark` (function, line 540) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
  - `wx_buf_rollback` (function, line 545) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
  - `wx_buf_take` (function, line 551) `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
  - `wx_bundle_ext_mask` (function, line 562) `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
  - `wx_bundle_decode` (function, line 579) `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
  - `sput` (function, line 758) `static void sput(sbuf *s, const char *t, size_t l)`
  - `ident_ok` (function, line 776) `static int ident_ok(const char *c)`
  - `wx_js_program_ch` (function, line 785) `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
  - `SLIT` (function, line 798) `SLIT(&s, "(function()`
  - `wx_js_program` (function, line 827) `char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)`
  - `WX_MAX_PATTERN_LEN` (macro, line 8) `#define WX_MAX_PATTERN_LEN`
  - `WX_MAX_PATH_LEN` (macro, line 9) `#define WX_MAX_PATH_LEN`
  - `WX_ID_MAX` (macro, line 10) `#define WX_ID_MAX`
  - `WX_HDR` (macro, line 11) `#define WX_HDR`
  - `WX_ITEM_HDR` (macro, line 12) `#define WX_ITEM_HDR`
  - `SLIT` (macro, line 774) `#define SLIT(s, lit)`
- Depends on: `include/json_lite.h`, `include/webext.h`

## src/webext_store.c
- Doc: wxs_src: Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip *...
- Layer: data_access
- Language: c
- Symbols:
  - `wxs_file` (struct, line 21)
  - `wxs_entry` (struct, line 26)
  - `wxs_src` (struct, line 32)
  - `wxs_ext` (struct, line 37)
  - `wxs_dyn` (struct, line 60)
  - `wxs_store` (struct, line 66)
  - `dfd` (type_alias, line 32) `typedef struct wxs_src { int dfd;`
  - `m` (type_alias, line 36) `typedef struct wxs_ext { wx_manifest m;`
  - `m` (type_alias, line 60) `typedef struct wxs_dyn { wx_manifest m;`
  - `read_beneath` (function, line 77) `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)`
  - `src_read` (function, line 122) `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
  - `files_free` (function, line 131) `static void files_free(wxs_file *f, size_t n)`
  - `entries_free` (function, line 139) `static void entries_free(wxs_entry *en, const wx_manifest *m)`
  - `dyn_free` (function, line 147) `static void dyn_free(wxs_dyn *d)`
  - `ext_free` (function, line 154) `static void ext_free(wxs_ext *x)`
  - `read_list` (function, line 170) `static wxs_file *read_list(const wxs_src *src, const wx_list *l)`
  - `messages_of` (function, line 183) `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)`
  - `package_suffix` (function, line 200) `static const char *package_suffix(const char *name)`
  - `src_close` (function, line 237) `static void src_close(wxs_src *src, char *pkg)`
  - `net_build` (function, line 245) `static dnr_engine *net_build(const wxs_store *s, int verbose)`
  - `war_extend` (function, line 269) `static void war_extend(wxs_store *s, const dnr_engine *e)`
  - `net_start` (function, line 294) `static void net_start(wxs_store *s)`
  - `load_one` (function, line 299) `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
  - `name_cmp` (function, line 368) `static int name_cmp(const void *a, const void *b)`
  - `load_into` (function, line 370) `static void load_into(wxs_store *s, const char *root)`
  - `wxs_is_disabled` (function, line 392) `int wxs_is_disabled(const char *name)`
  - `store_new` (function, line 397) `static wxs_store *store_new(void)`
  - `wxs_load_root` (function, line 411) `wxs_store *wxs_load_root(const char *root)`
  - `wxs_load_dirs` (function, line 419) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
  - `wxs_count` (function, line 432) `size_t wxs_count(const wxs_store *s)`
  - `wxs_id` (function, line 433) `const char *wxs_id(const wxs_store *s, size_t i)`
  - `wxs_name` (function, line 434) `const char *wxs_name(const wxs_store *s, size_t i)`
  - `wxs_bundle_for` (function, line 454) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
  - `wxs_styles` (function, line 475) `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
  - `wxs_ext_applies` (function, line 486) `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
  - `wxs_manifest_json` (function, line 498) `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_set_dynamic` (function, line 505) `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
  - `dnr_type_of` (function, line 541) `static dnr_type dnr_type_of(int dest)`
  - `wxs_net_decide` (function, line 557) `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
  - `wxs_redirect_body` (function, line 567) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
  - `wxs_mime_of` (function, line 580) `const char *wxs_mime_of(const char *path)`
  - `wxs_net_rule_count` (function, line 596) `size_t wxs_net_rule_count(const wxs_store *s)`
  - `wxs_set_net` (function, line 605) `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
  - `wxs_free` (function, line 651) `void wxs_free(wxs_store *s)`
  - `wxs_ext_id` (function, line 663) `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
  - `wxs_read` (function, line 667) `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
  - `wxs_bg_bundle` (function, line 676) `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_ext_index` (function, line 693) `size_t wxs_ext_index(const wxs_store *s, const char *id)`
  - `wxs_popup` (function, line 700) `const char *wxs_popup(const wxs_store *s, size_t ext)`
  - `wxs_options` (function, line 704) `const char *wxs_options(const wxs_store *s, size_t ext)`
  - `wxs_page_bundle` (function, line 708) `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_page_read` (function, line 723) `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
  - `wxs_bg_doc` (function, line 741) `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_apply_api` (function, line 774) `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `WXS_MAX_RULES_FILE` (macro, line 54) `#define WXS_MAX_RULES_FILE`
  - `WXS_MAX_REDIRECTS` (macro, line 55) `#define WXS_MAX_REDIRECTS`
  - `WXS_ID_CAP` (macro, line 56) `#define WXS_ID_CAP`
- Depends on: `include/ext_api.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`


Next: [KB_src_p16.md](KB_src_p16.md)
