# Subsystem: src (page 18 of 19)
Previous: [KB_src_p17.md](KB_src_p17.md)

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 43)
  - `ft_lib` (struct, line 118)
  - `ft_owned` (struct, line 166)
  - `tsh_web` (struct, line 353)
  - `tsh_webset` (struct, line 362)
  - `tsh_lfam` (struct, line 782)
  - `tsh_llist` (struct, line 788)
  - `tsh_fb` (struct, line 1011)
  - `tsh_cover_ctx` (struct, line 1192)
  - `tsh_fb_cp` (struct, line 1028)
  - `tsh_measure_slot` (struct, line 1347)
  - `loaded` (type_alias, line 42) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 118) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 165) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 352) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 781) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 1010) `typedef struct tsh_fb { char file[512];`
  - `entry_opsz_for` (function, line 68) `static int entry_opsz_for(const tsh_entry *e, double px)`
  - `entry_apply_size` (function, line 77) `static void entry_apply_size(tsh_entry *e, double px)`
  - `generic_name` (function, line 104) `static const char *generic_name(int family)`
  - `lib_unref` (function, line 124) `static void lib_unref(ft_lib *l)`
  - `backend_init` (function, line 130) `static int backend_init(void)`
  - `read_font_file` (function, line 150) `static unsigned char *read_font_file(const char *path, long *out_n)`
  - `ft_owned_free` (function, line 172) `static void ft_owned_free(void *p)`
  - `cairo_owning` (function, line 181) `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)`
  - `instance_weight` (function, line 202) `static int instance_weight(FT_Face ft)`
  - `entry_describe` (function, line 216) `static void entry_describe(tsh_entry *e)`
  - `entry_synth` (function, line 226) `static int entry_synth(const tsh_entry *e, int bold, int italic)`
  - `synth_bold_advance` (function, line 232) `static double synth_bold_advance(double px)`
  - `synth_base_free` (function, line 234) `static void synth_base_free(void *p)`
  - `entry_face` (function, line 238) `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)`
  - `set_run_font` (function, line 259) `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
  - `load_entry_named` (function, line 271) `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
  - `load_entry_file` (function, line 301) `static int load_entry_file(tsh_entry *e, const char *path, int index)`
  - `load_entry` (function, line 331) `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
  - `get_entry` (function, line 335) `static tsh_entry *get_entry(int family, int bold, int italic)`
  - `next_gen` (function, line 372) `static unsigned next_gen(void)`
  - `web_entry_free` (function, line 378) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 389) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 446) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
  - `key_weight` (function, line 499) `static double key_weight(int bold)`
  - `tsh_face_generation` (function, line 502) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 506) `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
  - `tsh_webfont_clear` (function, line 565) `void tsh_webfont_clear(void)`
  - `tsh_webset_new` (function, line 571) `tsh_webset *tsh_webset_new(void)`
  - `tsh_webset_use` (function, line 577) `tsh_webset *tsh_webset_use(tsh_webset *s)`
  - `tsh_webset_free` (function, line 583) `void tsh_webset_free(tsh_webset *s)`
  - `web_slot` (function, line 591) `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
  - `web_weighted` (function, line 605) `static tsh_entry *web_weighted(unsigned face, int bold, int italic)`
  - `web_find` (function, line 634) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 643) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 655) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 664) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 676) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 697) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 710) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 753) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 798) `static void local_clear(void)`
  - `lfam_index` (function, line 809) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 817) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 836) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 856) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 868) `int tsh_ready(void)`
  - `tsh_shape` (function, line 873) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 923) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 942) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 947) `static int rides_previous(unsigned cp)`
  - `emoji_by_default` (function, line 956) `static int emoji_by_default(unsigned cp)`
  - `tsh_segment` (function, line 971) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 1036) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 1056) `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)`
  - `fb_entry` (function, line 1080) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `cjk_family` (function, line 1099) `static const char *cjk_family(unsigned cp)`
  - `fb_load` (function, line 1109) `static size_t fb_load(FcPattern *match, int bold)`
  - `fb_entry_uncached` (function, line 1131) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `emoji_entry` (function, line 1171) `static tsh_entry *emoji_entry(void)`
  - `entry_has` (function, line 1199) `static int entry_has(tsh_entry *e, unsigned cp)`
  - `cover_cp` (function, line 1212) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 1233) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1270) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1357) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1397) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1404) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_shutdown` (function, line 1410) `void tsh_shutdown(void)`
  - `characters` (function, line 268) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 388) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 465) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 34) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 38) `#define TSH_CACHE_SLOTS`
  - `TSH_WGHT_SEMIBOLD` (macro, line 41) `#define TSH_WGHT_SEMIBOLD`
  - `TSH_OBLIQUE_SKEW` (macro, line 257) `#define TSH_OBLIQUE_SKEW`
  - `TSH_WEB_SLOTS` (macro, line 351) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 404) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 405) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 406) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 724) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 939) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 1008) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 1009) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 1027) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1266) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1345) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1346) `#define TSH_MEASURE_TEXT_MAX`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`, `src/emoji_pres.inc`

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
  - `url_is_extension` (function, line 719) `int url_is_extension(const char *s)`
  - `split_tail` (function, line 727) `static void split_tail(const char *rem, url_parts *out)`
  - `url_split_location` (function, line 736) `url_status url_split_location(const char *url, url_parts *out)`
  - `url_resolve_extension` (function, line 767) `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_resolve_page` (function, line 808) `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_document` (function, line 815) `int url_document(const char *requested, const char *final_url, char *out, size_t cap)`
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
  - `wr_filter` (struct, line 40)
  - `wr_state` (struct, line 42)
  - `out` (struct, line 277)
  - `hdr` (struct, line 453)
  - `id` (type_alias, line 23) `typedef struct wr_listener { uint64_t id;`
  - `perm_block` (type_alias, line 32) `typedef struct wr_ext { int perm, perm_block;`
  - `id` (type_alias, line 39) `typedef struct wr_filter { uint64_t id;`
  - `can_block` (function, line 20) `static int can_block(wr_event ev)`
  - `wr_type_name` (function, line 48) `const char *wr_type_name(int dest)`
  - `list_free` (function, line 64) `static void list_free(wr_list *l)`
  - `list_add` (function, line 71) `static int list_add(wr_list *l, const char *s)`
  - `list_read` (function, line 81) `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)`
  - `listener_free` (function, line 91) `static void listener_free(wr_listener *l)`
  - `listeners_clear` (function, line 96) `static void listeners_clear(wr_ext *x)`
  - `wr_new` (function, line 103) `wr_state *wr_new(void)`
  - `wr_ext_gone` (function, line 105) `void wr_ext_gone(wr_state *s, uint16_t ext)`
  - `ext_clear` (function, line 113) `static void ext_clear(wr_ext *x)`
  - `wr_free` (function, line 119) `void wr_free(wr_state *s)`
  - `wr_set_ext` (function, line 125) `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
  - `wr_may_block` (function, line 150) `int wr_may_block(const wr_state *s, uint16_t ext)`
  - `split` (function, line 155) `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)`
  - `unlisten` (function, line 169) `static void unlisten(wr_ext *x, uint64_t id)`
  - `listen_to` (function, line 179) `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
  - `filter_drop` (function, line 208) `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)`
  - `filter_add` (function, line 218) `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)`
  - `wr_message` (function, line 225) `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
  - `matchable` (function, line 238) `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])`
  - `any_match` (function, line 246) `static int any_match(const wr_list *l, const char *url)`
  - `has` (function, line 251) `static int has(const wr_list *l, const char *s)`
  - `covered` (function, line 257) `static int covered(const wr_ext *x, const wr_request *r)`
  - `wr_filter_take` (function, line 263) `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)`
  - `wr_filter_piece` (function, line 268) `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...`
  - `put` (function, line 279) `static void put(out *o, const char *s, size_t l)`
  - `puts_` (function, line 294) `static void puts_(out *o, const char *s)`
  - `put_field` (function, line 297) `static void put_field(out *o, const char *key, const char *v, size_t max)`
  - `next_line` (function, line 309) `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)`
  - `put_headers` (function, line 326) `static void put_headers(out *o, const char *key, const char *lines)`
  - `wr_question` (function, line 351) `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
  - `wr_answer_id` (function, line 413) `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
  - `wr_answer` (function, line 423) `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
  - `ieq` (function, line 442) `static int ieq(const char *a, size_t n, const char *b, size_t m)`
  - `nth_answer` (function, line 456) `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)`
  - `nth_line` (function, line 466) `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
  - `add_op` (function, line 473) `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)`
  - `diff_name` (function, line 480) `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...`
  - `wr_answer_headers` (function, line 501) `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`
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

## src/web_store.c
- Doc: field: The next field of a protobuf message.
- Layer: data_access
- Language: c
- Symbols:
  - `span` (struct, line 23)
  - `crx3` (struct, line 25)
  - `signed_data` (type_alias, line 24) `typedef struct crx3 { span signed_data;`
  - `id_ok` (function, line 33) `static int id_ok(const char *s, size_t n)`
  - `cws_item_id` (function, line 40) `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])`
  - `cws_crx_url` (function, line 63) `int cws_crx_url(const char *id, char *out, size_t cap)`
  - `varint` (function, line 73) `static int varint(span *s, uint64_t *v)`
  - `field` (function, line 86) `static int field(span *s, uint64_t *no, span *body)`
  - `parse` (function, line 110) `static int parse(const uint8_t *d, size_t len, crx3 *c)`
  - `id_text` (function, line 138) `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])`
  - `cws_crx_id` (function, line 146) `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
  - `signs` (function, line 155) `static int signs(const crx3 *c, size_t i)`
  - `cws_crx_verify` (function, line 179) `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
  - `CRX_HEAD` (macro, line 17) `#define CRX_HEAD`
  - `CRX_ID_BYTES` (macro, line 18) `#define CRX_ID_BYTES`
  - `PB_RSA` (macro, line 19) `#define PB_RSA`
  - `PB_ECDSA` (macro, line 20) `#define PB_ECDSA`
  - `PB_SIGNED` (macro, line 21) `#define PB_SIGNED`
- Depends on: `include/web_store.h`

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


Next: [KB_src_p19.md](KB_src_p19.md)
