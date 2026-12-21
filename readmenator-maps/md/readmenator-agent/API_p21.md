# API (page 21 of 22)
Previous: [API_p20.md](API_p20.md)

## src/text_shape.c
Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`
- `entry_opsz_for` (function) `src/text_shape.c:57` `static int entry_opsz_for(const tsh_entry *e, double px)` -- The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1, * font-optical-sizing:auto): the...
- `entry_apply_size` (function) `src/text_shape.c:66` `static void entry_apply_size(tsh_entry *e, double px)` -- Points the entry's HarfBuzz font at the instance for this size.
- `generic_name` (function) `src/text_shape.c:93` `static const char *generic_name(int family)`
- `lib_unref` (function) `src/text_shape.c:113` `static void lib_unref(ft_lib *l)`
- `backend_init` (function) `src/text_shape.c:119` `static int backend_init(void)`
- `read_font_file` (function) `src/text_shape.c:139` `static unsigned char *read_font_file(const char *path, long *out_n)`
- `ft_owned_free` (function) `src/text_shape.c:161` `static void ft_owned_free(void *p)`
- `cairo_owning` (function) `src/text_shape.c:170` `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` -- FT_Face        face; unsigned char *bytes; ft_lib        *lib; } ft_owned; static void ft_owned_free(void *p) {...
- `characters` (function) `src/text_shape.c:190` `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
- `load_entry_named` (function) `src/text_shape.c:193` `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
- `load_entry_file` (function) `src/text_shape.c:223` `static int load_entry_file(tsh_entry *e, const char *path, int index)` -- Loads face `index` of the font file at `path` into e (FreeType + cairo + * HarfBuzz over one owned copy of the bytes).
- `load_entry` (function) `src/text_shape.c:252` `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
- `get_entry` (function) `src/text_shape.c:256` `static tsh_entry *get_entry(int family, int bold, int italic)`
- `web_entry_free` (function) `src/text_shape.c:285` `static void web_entry_free(tsh_web *w)`
- `slice` (function) `src/text_shape.c:295` `* woff2 slice (spec/webfont.md);`
- `web_magic_ok` (function) `src/text_shape.c:296` `static int web_magic_ok(const unsigned char *b, size_t n)` -- True for font programs FreeType parses without new decoders: wOFF/TrueType/ CFF-OpenType (and the mac aliases). wOF2...
- `web_make_entry` (function) `src/text_shape.c:353` `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
- `blob` (function) `src/text_shape.c:372` `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
- `key_weight` (function) `src/text_shape.c:405` `static double key_weight(int bold)`
- `tsh_face_generation` (function) `src/text_shape.c:410` `unsigned tsh_face_generation(void)`
- `tsh_webfont_register` (function) `src/text_shape.c:412` `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
- `tsh_webfont_clear` (function) `src/text_shape.c:471` `void tsh_webfont_clear(void)`
- `web_slot` (function) `src/text_shape.c:477` `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
- `web_weighted` (function) `src/text_shape.c:491` `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` -- The instance wf_weight_face names: made once from the family's variable face, or the family's own * 400/700 face...
- `web_find` (function) `src/text_shape.c:515` `static tsh_entry *web_find(unsigned h, int bold, int italic)`
- `entry_free` (function) `src/text_shape.c:520` `static void entry_free(tsh_entry *e)`
- `ascii_ieq` (function) `src/text_shape.c:531` `static int ascii_ieq(const char *a, const char *b)`
- `tsh_family_is_generic` (function) `src/text_shape.c:540` `int tsh_family_is_generic(const char *name)`
- `tsh_pick_from_list` (function) `src/text_shape.c:552` `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
- `tsh_pick_family` (function) `src/text_shape.c:573` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
- `fc_installed` (function) `src/text_shape.c:586` `static int fc_installed(const char *name, void *ctx)` -- const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...
- `fc_resolve` (function) `src/text_shape.c:629` `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
- `local_clear` (function) `src/text_shape.c:674` `static void local_clear(void)`
- `lfam_index` (function) `src/text_shape.c:685` `static int lfam_index(const char *fam)`
- `tsh_local_handle` (function) `src/text_shape.c:693` `int tsh_local_handle(const char *list)`
- `local_entry` (function) `src/text_shape.c:712` `static tsh_entry *local_entry(int handle, int bold, int italic)`
- `get_entry_ex` (function) `src/text_shape.c:732` `static tsh_entry *get_entry_ex(const tsh_font *f)` -- Entry for a full font selector: a registered @font-face wins over the local bucket stack; a set-but-unregistered...
- `tsh_ready` (function) `src/text_shape.c:744` `int tsh_ready(void)`
- `tsh_shape` (function) `src/text_shape.c:749` `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
- `utf8_next` (function) `src/text_shape.c:799` `static unsigned utf8_next(const char *s, size_t n, size_t *len)` -- Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed * sequence) and its byte length (>= 1...
- `is_private_use` (function) `src/text_shape.c:818` `static int is_private_use(unsigned cp)` -- if (l > n) l = 1; if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; } unsigned cp = c & (0x7fu >> l); for...
- `rides_previous` (function) `src/text_shape.c:823` `static int rides_previous(unsigned cp)` -- cp = (cp << 6) | (u[k] & 0x3fu); } len = l; return cp; } #define TSH_BLANK_GLYPH ((unsigned long)-1) /* Private Use...
- `tsh_segment` (function) `src/text_shape.c:831` `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
- `fb_clear` (function) `src/text_shape.c:884` `static void fb_clear(void)`
- `fb_match_covering` (function) `src/text_shape.c:904` `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)` -- Best fontconfig match for `pat` among the installed fonts that contain every code point of `cs`.
- `fb_entry` (function) `src/text_shape.c:926` `static tsh_entry *fb_entry(unsigned cp, int bold)`
- `fb_entry_uncached` (function) `src/text_shape.c:943` `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
- `cover_cp` (function) `src/text_shape.c:1013` `static int cover_cp(unsigned cp, void *vctx)` -- cover callback: 0 when the requested face has the glyph (or nothing else * does), else the id of the fallback face...
- `shape_entry` (function) `src/text_shape.c:1027` `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...` -- static int cover_cp(unsigned cp, void *vctx) { tsh_cover_ctx *c = (tsh_cover_ctx *)vctx; hb_codepoint_t g; if (cp ==...
- `shape_runs` (function) `src/text_shape.c:1064` `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...` -- Measures (cr == NULL) or draws [text,len) run by run, each with the face that * has its glyphs.
- `tsh_measure` (function) `src/text_shape.c:1145` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
- `tsh_draw` (function) `src/text_shape.c:1180` `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
- `tsh_face` (function) `src/text_shape.c:1187` `cairo_font_face_t *tsh_face(const tsh_font *f)`
- `tsh_shutdown` (function) `src/text_shape.c:1193` `void tsh_shutdown(void)`

## src/textfield.c
Depends on: `include/textfield.h`, `include/utf8_step.h`
- `whole` (function) `src/textfield.c:6` `* the buffer is rejected whole (fail closed), never applied partially.
 */

#include "textfield.h...`
- `tf_clear` (function) `src/textfield.c:22` `void tf_clear(tf_field *f)`
- `tf_set` (function) `src/textfield.c:26` `tf_status tf_set(tf_field *f, const char *s)`
- `tf_insert` (function) `src/textfield.c:37` `tf_status tf_insert(tf_field *f, char c)`
- `cut` (function) `src/textfield.c:49` `static void cut(tf_field *f, size_t from, size_t to)`
- `tf_backspace` (function) `src/textfield.c:55` `void tf_backspace(tf_field *f)`
- `tf_delete` (function) `src/textfield.c:62` `void tf_delete(tf_field *f)`
- `tf_move` (function) `src/textfield.c:67` `void tf_move(tf_field *f, long delta)`
- `tf_home` (function) `src/textfield.c:73` `void tf_home(tf_field *f)`
- `tf_end` (function) `src/textfield.c:78` `void tf_end(tf_field *f)`
- `tf_text` (function) `src/textfield.c:83` `const char *tf_text(const tf_field *f)`
- `tf_len` (function) `src/textfield.c:87` `size_t tf_len(const tf_field *f)`
- `tf_cursor` (function) `src/textfield.c:91` `size_t tf_cursor(const tf_field *f)`

## src/tls_impersonate.c
Depends on: `include/tls_impersonate.h`
- `ti_should_impersonate` (function) `src/tls_impersonate.c:18` `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,
                          i...`
- `bounded_len` (function) `src/tls_impersonate.c:25` `static size_t bounded_len(const char *s, size_t max)`
- `put_u8` (function) `src/tls_impersonate.c:35` `static void put_u8(ti_wr *w, uint8_t v)`
- `put_u32` (function) `src/tls_impersonate.c:40` `static void put_u32(ti_wr *w, uint32_t v)`
- `put_u64` (function) `src/tls_impersonate.c:48` `static void put_u64(ti_wr *w, uint64_t v)`
- `put_blob` (function) `src/tls_impersonate.c:53` `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)`
- `get_u8` (function) `src/tls_impersonate.c:65` `static uint8_t get_u8(ti_rd *r)`
- `get_u32` (function) `src/tls_impersonate.c:70` `static uint32_t get_u32(ti_rd *r)`
- `get_u64` (function) `src/tls_impersonate.c:80` `static uint64_t get_u64(ti_rd *r)`
- `get_bytes` (function) `src/tls_impersonate.c:89` `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` -- | ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t get_u64(ti_rd *r) { if (r->err ||...
- `get_str` (function) `src/tls_impersonate.c:103` `static char *get_str(ti_rd *r, size_t cap)` -- static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len) { out = NULL; *out_len = 0; uint32_t n =...
- `valid_profile` (function) `src/tls_impersonate.c:116` `static int valid_profile(int p)`
- `ti_encode_req` (function) `src/tls_impersonate.c:122` `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)`
- `ti_decode_req` (function) `src/tls_impersonate.c:140` `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)`
- `ti_req_free` (function) `src/tls_impersonate.c:166` `void ti_req_free(ti_req *r)`
- `ti_encode_resp` (function) `src/tls_impersonate.c:177` `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)`
- `ti_decode_resp` (function) `src/tls_impersonate.c:196` `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)`
- `ti_resp_free` (function) `src/tls_impersonate.c:230` `void ti_resp_free(ti_resp *r)`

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
- `url_omnibox_engine` (function) `src/url.c:330` `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,
      ...`
- `host_equals` (function) `src/url.c:400` `static int host_equals(const url_parts *p, const char *want)` -- Any remaining explicit scheme is never executed nor downgraded: search for it * (so "javascript:...", "file:..."...
- `query_find_q` (function) `src/url.c:415` `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` -- Returns a pointer to the value of the "q" parameter within a "?a=b&q=v&..." search span, with its length in *vlen...
- `url_search_rewrite` (function) `src/url.c:433` `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
- `url_extract_userinfo` (function) `src/url.c:453` `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
- `url_is_file` (function) `src/url.c:547` `int url_is_file(const char *s)`
- `url_file_path` (function) `src/url.c:553` `const char *url_file_path(const char *s)`
- `url_resolve_file` (function) `src/url.c:557` `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
- `url_split` (function) `src/url.c:606` `url_status url_split(const char *url, url_parts *out)`
- `copy_bounded` (function) `src/url.c:667` `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
- `url_history_target` (function) `src/url.c:676` `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
- `url_split_location` (function) `src/url.c:710` `url_status url_split_location(const char *url, url_parts *out)`
- `url_is_extension` (function) `src/url.c:740` `int url_is_extension(const char *s)`
- `url_resolve_extension` (function) `src/url.c:747` `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`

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

## src/webcaps.c
Depends on: `include/webcaps.h`
- `wc_safe` (function) `src/webcaps.c:12` `wc_caps wc_safe(void)`
- `wc_derive` (function) `src/webcaps.c:17` `wc_caps wc_derive(wc_input in)`
- `wc_from_flags` (function) `src/webcaps.c:45` `wc_caps wc_from_flags(bool js, bool css, bool images)`
- `wc_render_caps` (function) `src/webcaps.c:56` `rdp_caps wc_render_caps(wc_caps c)`
- `wc_tick_quota` (function) `src/webcaps.c:63` `int wc_tick_quota(const wc_caps *c)`

## src/webcrypto.c
Depends on: `include/webcrypto.h`
- `wcr_scalar_len` (function) `src/webcrypto.c:21` `size_t wcr_scalar_len(wcr_curve c)`
- `wcr_point_len` (function) `src/webcrypto.c:22` `size_t wcr_point_len(wcr_curve c)`
- `wcr_hash_len` (function) `src/webcrypto.c:23` `size_t wcr_hash_len(wcr_hash h)`
- `wcr_random` (function) `src/webcrypto.c:25` `int wcr_random(uint8_t *out, size_t n)`
- `ec_key` (function) `src/webcrypto.c:31` `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` -- static const size_t SCALAR[WCR_CURVE_COUNT] = { 32, 48, 66 }; static const char *const HASH_NAME[WCR_HASH_COUNT] = {...
- `ec_parts` (function) `src/webcrypto.c:60` `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` -- OSSL_PARAM_free(params); OSSL_PARAM_BLD_free(b); BN_clear_free(bn); EVP_PKEY_CTX_free(ctx); if (pkey == NULL) return...
- `curve_of` (function) `src/webcrypto.c:76` `static wcr_curve curve_of(EVP_PKEY *pkey)` -- if (q != NULL && (EVP_PKEY_get_octet_string_param(pkey, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c], &ql) != 1 ||...
- `wcr_ec_generate` (function) `src/webcrypto.c:88` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
- `wcr_ec_check` (function) `src/webcrypto.c:96` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
- `wcr_ec_pair_check` (function) `src/webcrypto.c:103` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
- `wcr_ecdh` (function) `src/webcrypto.c:110` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
- `p1363_from_der` (function) `src/webcrypto.c:142` `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` -- EVP_PKEY_CTX_free(fc); int rc = -1; EVP_PKEY_CTX *ctx = (own != NULL) ?
- `wcr_ecdsa_sign` (function) `src/webcrypto.c:153` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
- `wcr_ecdsa_verify` (function) `src/webcrypto.c:170` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
- `wcr_hmac` (function) `src/webcrypto.c:200` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
- `aes` (function) `src/webcrypto.c:209` `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
- `wcr_aes_gcm` (function) `src/webcrypto.c:218` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
- `wcr_aes_cbc` (function) `src/webcrypto.c:259` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
- `wcr_aes_ctr` (function) `src/webcrypto.c:277` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
- `wcr_hkdf` (function) `src/webcrypto.c:303` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
- `wcr_pbkdf2` (function) `src/webcrypto.c:323` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
- `wcr_spki_encode` (function) `src/webcrypto.c:335` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
- `wcr_spki_decode` (function) `src/webcrypto.c:348` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
- `wcr_pkcs8_encode` (function) `src/webcrypto.c:363` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
- `wcr_pkcs8_decode` (function) `src/webcrypto.c:377` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
- `wcr_prime` (function) `src/webcrypto.c:395` `void wcr_prime(void)`

## src/webext.c
Depends on: `include/json_lite.h`, `include/webext.h`
- `dup_n` (function) `src/webext.c:16` `static char *dup_n(const char *s, size_t n)`
- `lower` (function) `src/webext.c:25` `static char lower(char c)`
- `eq_ci` (function) `src/webext.c:27` `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
- `list_free` (function) `src/webext.c:33` `static void list_free(wx_list *l)`
- `star_match` (function) `src/webext.c:41` `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` -- static int eq_ci(const char *a, size_t al, const char *b, size_t bl) { if (al != bl) return 0; for (size_t i = 0; i...
- `wx_path_ok` (function) `src/webext.c:55` `int wx_path_ok(const char *rel)`
- `split_url` (function) `src/webext.c:80` `static int split_url(const char *url, url_parts *u)`
- `scheme_is` (function) `src/webext.c:108` `static int scheme_is(const url_parts *u, const char *s)`
- `web_scheme` (function) `src/webext.c:110` `static int web_scheme(const url_parts *u)`
- `wx_match_pattern` (function) `src/webext.c:114` `int wx_match_pattern(const char *pattern, const char *url)`
- `wx_glob` (function) `src/webext.c:161` `int wx_glob(const char *glob, const char *url)`
- `url_no_fragment` (function) `src/webext.c:166` `static size_t url_no_fragment(const char *url)`
- `any_pattern` (function) `src/webext.c:168` `static int any_pattern(const wx_list *l, const char *url)`
- `any_glob` (function) `src/webext.c:173` `static int any_glob(const wx_list *l, const char *url)`
- `wx_cscript_applies` (function) `src/webext.c:182` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
- `cscript_free` (function) `src/webext.c:220` `static void cscript_free(wx_cscript *c)`
- `read_cscript` (function) `src/webext.c:226` `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)`
- `sanitized_id` (function) `src/webext.c:248` `static char *sanitized_id(const char *s, int braces)`
- `text_field` (function) `src/webext.c:262` `static char *text_field(const jsl_doc *d, int root, const char *key)`
- `gecko_id` (function) `src/webext.c:269` `static const char *gecko_id(const jsl_doc *d, int root)`
- `wx_manifest_free` (function) `src/webext.c:279` `void wx_manifest_free(wx_manifest *m)`
- `has_permission` (function) `src/webext.c:294` `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
- `read_dnr` (function) `src/webext.c:306` `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` -- The declared static rulesets of declarative_net_request, with their ids and which are enabled * (the first...
- `page_path` (function) `src/webext.c:365` `static char *page_path(const jsl_doc *d, int obj, const char *key, int *oom)` -- A page of the package named at obj.key: a copy without a leading '/' or "./", or NULL when * absent or unsafe. *oom...
- `read_pages` (function) `src/webext.c:377` `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
- `wx_ext_url` (function) `src/webext.c:390` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
- `wx_manifest_parse` (function) `src/webext.c:417` `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
- `name_char` (function) `src/webext.c:460` `static int name_char(char c)`
- `message_of` (function) `src/webext.c:464` `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
- `wx_i18n_expand` (function) `src/webext.c:474` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
- `le32` (function) `src/webext.c:505` `static void le32(uint8_t *p, uint32_t v)`
- `rd32` (function) `src/webext.c:506` `static uint32_t rd32(const uint8_t *p)`
- `wx_buf_init` (function) `src/webext.c:508` `void wx_buf_init(wx_buf *b)`
- `wx_buf_free` (function) `src/webext.c:510` `void wx_buf_free(wx_buf *b)`
- `wx_buf_add` (function) `src/webext.c:512` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
- `wx_buf_mark` (function) `src/webext.c:540` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
- `wx_buf_rollback` (function) `src/webext.c:545` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
- `wx_buf_take` (function) `src/webext.c:551` `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
- `wx_bundle_ext_mask` (function) `src/webext.c:562` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
- `wx_bundle_decode` (function) `src/webext.c:579` `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
- `sput` (function) `src/webext.c:758` `static void sput(sbuf *s, const char *t, size_t l)`
- `ident_ok` (function) `src/webext.c:776` `static int ident_ok(const char *c)`
- `wx_js_program_ch` (function) `src/webext.c:785` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
- `SLIT` (function) `src/webext.c:798` `SLIT(&s, "(function()`
- `wx_js_program` (function) `src/webext.c:827` `char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)`

## src/webext_store.c
Depends on: `include/ext_api.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`
- `read_beneath` (function) `src/webext_store.c:77` `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` -- Opens rel (a wx_path_ok path) beneath dirfd without following any symlink, and reads it * whole when it is a regular...
- `src_read` (function) `src/webext_store.c:122` `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
- `files_free` (function) `src/webext_store.c:131` `static void files_free(wxs_file *f, size_t n)`
- `entries_free` (function) `src/webext_store.c:139` `static void entries_free(wxs_entry *en, const wx_manifest *m)`
- `dyn_free` (function) `src/webext_store.c:147` `static void dyn_free(wxs_dyn *d)`
- `ext_free` (function) `src/webext_store.c:154` `static void ext_free(wxs_ext *x)`
- `read_list` (function) `src/webext_store.c:170` `static wxs_file *read_list(const wxs_src *src, const wx_list *l)`
- `messages_of` (function) `src/webext_store.c:183` `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` -- static wxs_file *read_list(const wxs_src *src, const wx_list *l) { if (l->n == 0) return NULL; wxs_file *f =...
- `package_suffix` (function) `src/webext_store.c:200` `static const char *package_suffix(const char *name)`
- `src_close` (function) `src/webext_store.c:237` `static void src_close(wxs_src *src, char *pkg)`
- `net_build` (function) `src/webext_store.c:245` `static dnr_engine *net_build(const wxs_store *s, int verbose)` -- A new engine from every extension's enabled rulesets and run-time rules (spec/dnr.md 1b), * read again from its package.
- `war_extend` (function) `src/webext_store.c:269` `static void war_extend(wxs_store *s, const dnr_engine *e)` -- The files the engine's redirects name, read from each package and appended to its table. * Only this (the writer)...
- `net_start` (function) `src/webext_store.c:294` `static void net_start(wxs_store *s)` -- char *b = src_read(&x->src, paths[k], WX_MAX_FILE_BYTES, &n); char *p = b ? strdup(paths[k]) : NULL; if (p == NULL)...
- `load_one` (function) `src/webext_store.c:299` `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
- `name_cmp` (function) `src/webext_store.c:368` `static int name_cmp(const void *a, const void *b)`
- `load_into` (function) `src/webext_store.c:370` `static void load_into(wxs_store *s, const char *root)`
- `wxs_is_disabled` (function) `src/webext_store.c:392` `int wxs_is_disabled(const char *name)`
- `store_new` (function) `src/webext_store.c:397` `static wxs_store *store_new(void)`
- `wxs_load_root` (function) `src/webext_store.c:411` `wxs_store *wxs_load_root(const char *root)`
- `wxs_load_dirs` (function) `src/webext_store.c:419` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
- `wxs_count` (function) `src/webext_store.c:432` `size_t wxs_count(const wxs_store *s)`
- `wxs_id` (function) `src/webext_store.c:433` `const char *wxs_id(const wxs_store *s, size_t i)`
- `wxs_name` (function) `src/webext_store.c:434` `const char *wxs_name(const wxs_store *s, size_t i)`
- `wxs_bundle_for` (function) `src/webext_store.c:454` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
- `wxs_styles` (function) `src/webext_store.c:475` `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
- `wxs_ext_applies` (function) `src/webext_store.c:486` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
- `wxs_manifest_json` (function) `src/webext_store.c:498` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_set_dynamic` (function) `src/webext_store.c:505` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
- `dnr_type_of` (function) `src/webext_store.c:541` `static dnr_type dnr_type_of(int dest)`
- `wxs_net_decide` (function) `src/webext_store.c:557` `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
- `wxs_redirect_body` (function) `src/webext_store.c:567` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
- `wxs_mime_of` (function) `src/webext_store.c:580` `const char *wxs_mime_of(const char *path)`
- `wxs_net_rule_count` (function) `src/webext_store.c:596` `size_t wxs_net_rule_count(const wxs_store *s)`
- `wxs_set_net` (function) `src/webext_store.c:605` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
- `wxs_free` (function) `src/webext_store.c:651` `void wxs_free(wxs_store *s)`
- `wxs_ext_id` (function) `src/webext_store.c:663` `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
- `wxs_read` (function) `src/webext_store.c:667` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
- `wxs_bg_bundle` (function) `src/webext_store.c:676` `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_ext_index` (function) `src/webext_store.c:693` `size_t wxs_ext_index(const wxs_store *s, const char *id)`
- `wxs_popup` (function) `src/webext_store.c:700` `const char *wxs_popup(const wxs_store *s, size_t ext)`
- `wxs_options` (function) `src/webext_store.c:704` `const char *wxs_options(const wxs_store *s, size_t ext)`
- `wxs_page_bundle` (function) `src/webext_store.c:708` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_page_read` (function) `src/webext_store.c:723` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
- `wxs_bg_doc` (function) `src/webext_store.c:741` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_apply_api` (function) `src/webext_store.c:774` `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`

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
- `wf_scan` (function) `src/webfont.c:484` `int wf_scan(const char *css, size_t len, wf_list *out)`

## src/webfont_load.c
Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`
- `here` (function) `src/webfont_load.c:23` `* filtered here (a "" hint may still name one);`
- `ctype_ok` (function) `src/webfont_load.c:25` `static int ctype_ok(const char *ct)` -- Content types worth downloading as fonts.
- `key_find` (function) `src/webfont_load.c:68` `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
- `ref` (function) `src/webfont_load.c:173` `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
- `process_refs` (function) `src/webfont_load.c:181` `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` -- The registry keeps one face per family, weight and slant: the one that holds the letters wins over a script or...
- `scan_inline` (function) `src/webfont_load.c:194` `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...` -- Finds inline <style>...</style> bodies in html (case-insensitive tags) and processes each sheet's refs against the...
- `document_pass` (function) `src/webfont_load.c:245` `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
- `wf_load_document` (function) `src/webfont_load.c:280` `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
- `wf_prefetch_document` (function) `src/webfont_load.c:286` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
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


Next: [API_p22.md](API_p22.md)
