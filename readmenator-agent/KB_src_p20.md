# Subsystem: src (page 20 of 22)
Previous: [KB_src_p19.md](KB_src_p19.md)

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 44)
  - `ft_lib` (struct, line 119)
  - `ft_owned` (struct, line 167)
  - `tsh_web` (struct, line 354)
  - `tsh_webset` (struct, line 363)
  - `tsh_lfam` (struct, line 788)
  - `tsh_llist` (struct, line 794)
  - `tsh_fb` (struct, line 1017)
  - `tsh_cover_ctx` (struct, line 1198)
  - `tsh_fb_cp` (struct, line 1034)
  - `tsh_measure_slot` (struct, line 1353)
  - `loaded` (type_alias, line 43) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 119) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 166) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 353) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 787) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 1016) `typedef struct tsh_fb { char file[512];`
  - `entry_opsz_for` (function, line 69) `static int entry_opsz_for(const tsh_entry *e, double px)`
  - `entry_apply_size` (function, line 78) `static void entry_apply_size(tsh_entry *e, double px)`
  - `generic_name` (function, line 105) `static const char *generic_name(int family)`
  - `lib_unref` (function, line 125) `static void lib_unref(ft_lib *l)`
  - `backend_init` (function, line 131) `static int backend_init(void)`
  - `read_font_file` (function, line 151) `static unsigned char *read_font_file(const char *path, long *out_n)`
  - `ft_owned_free` (function, line 173) `static void ft_owned_free(void *p)`
  - `cairo_owning` (function, line 182) `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)`
  - `instance_weight` (function, line 203) `static int instance_weight(FT_Face ft)`
  - `entry_describe` (function, line 217) `static void entry_describe(tsh_entry *e)`
  - `entry_synth` (function, line 227) `static int entry_synth(const tsh_entry *e, int bold, int italic)`
  - `synth_bold_advance` (function, line 233) `static double synth_bold_advance(double px)`
  - `synth_base_free` (function, line 235) `static void synth_base_free(void *p)`
  - `entry_face` (function, line 239) `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)`
  - `set_run_font` (function, line 260) `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
  - `load_entry_named` (function, line 272) `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
  - `load_entry_file` (function, line 302) `static int load_entry_file(tsh_entry *e, const char *path, int index)`
  - `load_entry` (function, line 332) `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
  - `get_entry` (function, line 336) `static tsh_entry *get_entry(int family, int bold, int italic)`
  - `next_gen` (function, line 373) `static unsigned next_gen(void)`
  - `web_entry_free` (function, line 379) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 390) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 447) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
  - `key_weight` (function, line 500) `static double key_weight(int bold)`
  - `tsh_face_generation` (function, line 503) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 507) `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, i...`
  - `tsh_webfont_register_weight` (function, line 511) `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes,
    ...`
  - `tsh_webfont_clear` (function, line 571) `void tsh_webfont_clear(void)`
  - `tsh_webset_new` (function, line 577) `tsh_webset *tsh_webset_new(void)`
  - `tsh_webset_use` (function, line 583) `tsh_webset *tsh_webset_use(tsh_webset *s)`
  - `tsh_webset_free` (function, line 589) `void tsh_webset_free(tsh_webset *s)`
  - `web_slot` (function, line 597) `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
  - `web_weighted` (function, line 611) `static tsh_entry *web_weighted(unsigned face, int bold, int italic)`
  - `web_find` (function, line 640) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 649) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 661) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 670) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 682) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 703) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 716) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 759) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 804) `static void local_clear(void)`
  - `lfam_index` (function, line 815) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 823) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 842) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 862) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 874) `int tsh_ready(void)`
  - `tsh_shape` (function, line 879) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 929) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 948) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 953) `static int rides_previous(unsigned cp)`
  - `emoji_by_default` (function, line 962) `static int emoji_by_default(unsigned cp)`
  - `tsh_segment` (function, line 977) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 1042) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 1062) `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)`
  - `fb_entry` (function, line 1086) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `cjk_family` (function, line 1105) `static const char *cjk_family(unsigned cp)`
  - `fb_load` (function, line 1115) `static size_t fb_load(FcPattern *match, int bold)`
  - `fb_entry_uncached` (function, line 1137) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `emoji_entry` (function, line 1177) `static tsh_entry *emoji_entry(void)`
  - `entry_has` (function, line 1205) `static int entry_has(tsh_entry *e, unsigned cp)`
  - `cover_cp` (function, line 1218) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 1239) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1276) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1363) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1403) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1410) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_forget_text` (function, line 1416) `void tsh_forget_text(void)`
  - `tsh_shutdown` (function, line 1418) `void tsh_shutdown(void)`
  - `characters` (function, line 269) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 389) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 466) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `_DEFAULT_SOURCE` (macro, line 14) `#define _DEFAULT_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 35) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 39) `#define TSH_CACHE_SLOTS`
  - `TSH_WGHT_SEMIBOLD` (macro, line 42) `#define TSH_WGHT_SEMIBOLD`
  - `TSH_OBLIQUE_SKEW` (macro, line 258) `#define TSH_OBLIQUE_SKEW`
  - `TSH_WEB_SLOTS` (macro, line 352) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 405) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 406) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 407) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 730) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 945) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 1014) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 1015) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 1033) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1272) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1351) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1352) `#define TSH_MEASURE_TEXT_MAX`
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
  - `char_class` (enum, line 203)
  - `v` (type_alias, line 12) `typedef struct stack { snap v[TF_UNDO_MAX];`
  - `wipe` (function, line 23) `static void wipe(char *p, size_t n)`
  - `stack_drop_oldest` (function, line 27) `static void stack_drop_oldest(stack *k)`
  - `stack_clear` (function, line 34) `static void stack_clear(stack *k)`
  - `stack_push` (function, line 36) `static void stack_push(stack *k, const tf_field *f)`
  - `history_free` (function, line 45) `static void history_free(struct tf_history *h)`
  - `remember` (function, line 53) `static void remember(tf_field *f, edit_kind kind)`
  - `changed` (function, line 63) `static void changed(tf_field *f)`
  - `tf_init` (function, line 68) `void tf_init(tf_field *f)`
  - `tf_free` (function, line 70) `void tf_free(tf_field *f)`
  - `tf_take` (function, line 78) `void tf_take(tf_field *dst, tf_field *src)`
  - `reserve` (function, line 89) `static int reserve(tf_field *f, size_t len)`
  - `tf_set` (function, line 102) `tf_status tf_set(tf_field *f, const char *s)`
  - `tf_clear` (function, line 116) `void tf_clear(tf_field *f)`
  - `tf_selection` (function, line 118) `int tf_selection(const tf_field *f, size_t *a, size_t *b)`
  - `splice` (function, line 126) `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...`
  - `tf_insert` (function, line 141) `tf_status tf_insert(tf_field *f, char c)`
  - `tf_insert_text` (function, line 148) `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)`
  - `erase` (function, line 172) `static void erase(tf_field *f, int dir)`
  - `tf_backspace` (function, line 181) `void tf_backspace(tf_field *f)`
  - `tf_delete` (function, line 182) `void tf_delete(tf_field *f)`
  - `place` (function, line 184) `static void place(tf_field *f, size_t pos, int extend)`
  - `tf_step` (function, line 189) `void tf_step(tf_field *f, long delta, int extend)`
  - `tf_move` (function, line 201) `void tf_move(tf_field *f, long delta)`
  - `class_of` (function, line 205) `static char_class class_of(char ch)`
  - `tf_word` (function, line 212) `void tf_word(tf_field *f, int dir, int extend)`
  - `tf_edge` (function, line 226) `void tf_edge(tf_field *f, int dir, int extend)`
  - `tf_to` (function, line 235) `void tf_to(tf_field *f, size_t pos, int extend)`
  - `tf_home` (function, line 242) `void tf_home(tf_field *f)`
  - `tf_end` (function, line 243) `void tf_end(tf_field *f)`
  - `tf_select_all` (function, line 245) `void tf_select_all(tf_field *f)`
  - `tf_pick_word` (function, line 251) `void tf_pick_word(tf_field *f, size_t pos)`
  - `travel` (function, line 264) `static int travel(tf_field *f, stack *from, stack *to)`
  - `tf_undo` (function, line 281) `int tf_undo(tf_field *f)`
  - `tf_redo` (function, line 282) `int tf_redo(tf_field *f)`
  - `tf_text` (function, line 284) `const char *tf_text(const tf_field *f)`
  - `tf_len` (function, line 285) `size_t tf_len(const tf_field *f)`
  - `tf_cursor` (function, line 286) `size_t tf_cursor(const tf_field *f)`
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
  - `url_serialize` (function, line 815) `url_status url_serialize(const char *url, char *out, size_t cap)`
  - `url_document` (function, line 832) `int url_document(const char *requested, const char *final_url, char *out, size_t cap)`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/url.h`

## src/url_clean.c
- Doc: rewrite: #include <string.h> static int is_click_id(const char *name, size_t n) { static const...
- Layer: utility
- Language: c
- Symbols:
  - `is_click_id` (function, line 8) `static int is_click_id(const char *name, size_t n)`
  - `rewrite` (function, line 20) `static size_t rewrite(const char *url, char *out)`
  - `ucl_strip` (function, line 46) `int ucl_strip(const char *url, char *out, size_t cap)`
- Depends on: `include/url_clean.h`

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
- Doc: fill_bar: #include <stdio.h> #include <string.h> static double place_on(const vcl_rect *line...
- Layer: utility
- Language: c
- Symbols:
  - `finite4` (function, line 9) `static int finite4(double a, double b, double c, double d)`
  - `in_rect` (function, line 13) `static int in_rect(const vcl_rect *r, double px, double py)`
  - `fill_bar` (function, line 18) `static void fill_bar(double x, double y, double w, double bh, vcl_geom *g)`
  - `vcl_layout` (function, line 33) `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
  - `vcl_layout_audio` (function, line 41) `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g)`
  - `take_room` (function, line 53) `static int take_room(vcl_geom *g, double w)`
  - `vcl_add_buttons` (function, line 61) `void vcl_add_buttons(vcl_geom *g, int sound, int full)`
  - `place_on` (function, line 78) `static double place_on(const vcl_rect *line, double px)`
  - `vcl_clamp_frac` (function, line 82) `double vcl_clamp_frac(double f)`
  - `vcl_hit` (function, line 87) `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
  - `vcl_seg_duration` (function, line 107) `double vcl_seg_duration(double d)`
  - `vcl_total` (function, line 112) `double vcl_total(const hls_playlist *pl)`
  - `vcl_segment_at` (function, line 119) `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
  - `vcl_segment_start` (function, line 135) `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
  - `vcl_position` (function, line 143) `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
  - `vcl_format_time` (function, line 152) `size_t vcl_format_time(double seconds, char *buf, size_t cap)`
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

## src/view_check.c
- Doc: view_check -- see include/view_check.h and spec/ipc_codec.md.
- Layer: presentation
- Language: c
- Symbols:
  - `bound` (function, line 6) `static int bound(int id, size_t n)`
  - `forest` (function, line 9) `static int forest(const pv_view *v, size_t n, int (*up)(const pv_view *, size_t))`
  - `box_up` (function, line 27) `static int box_up(const pv_view *v, size_t i)`
  - `cont_up` (function, line 28) `static int cont_up(const pv_view *v, size_t i)`
  - `vck_links` (function, line 30) `int vck_links(pv_view *v)`
- Depends on: `include/view_check.h`

## src/wa_conv.c
- Doc: cost: for (int i = 0; i < 2; ++i) { free(v->s[i].h); free(v->s[i].x); free(v->s[i].in)...
- Layer: utility
- Language: c
- Symbols:
  - `stage` (struct, line 13)
  - `wa_conv` (struct, line 21)
  - `fill` (type_alias, line 12) `typedef struct stage { size_t b, parts, at, fill;`
  - `nstage` (type_alias, line 20) `typedef struct wa_conv { int ir_ch, wide, nstage;`
  - `wa_conv_free` (function, line 23) `void wa_conv_free(wa_conv *v)`
  - `spectrum` (function, line 29) `static void spectrum(wa_conv *v, const float *src, size_t n, size_t b, const float *tw, float *dst)`
  - `cost` (function, line 39) `static size_t cost(int ch, size_t head, size_t tail)`
  - `wa_ir_ready` (function, line 44) `int wa_ir_ready(wau_ctx *c, wa_node *nd)`
  - `gather` (function, line 93) `static void gather(const stage *g, const float *h, const float *x, float *yr, float *yi)`
  - `turn` (function, line 105) `static void turn(wau_ctx *c, wa_conv *v, stage *g)`
  - `wa_conv_run` (function, line 134) `void wa_conv_run(wau_ctx *c, wa_node *nd)`
  - `BIG` (macro, line 11) `#define BIG`
  - `H` (macro, line 117) `#define H(i)`
- Depends on: `src/web_audio_internal.h`

## src/wa_dsp.c
- Doc: sin_q: wa_dsp -- see include/wa_dsp.h.  #include "wa_dsp.h" #include <math.h> #include...
- Layer: utility
- Language: c
- Symbols:
  - `sin_q` (function, line 12) `static double sin_q(double r)`
  - `cos_q` (function, line 17) `static double cos_q(double r)`
  - `quarter` (function, line 23) `static double quarter(double q)`
  - `wad_sin` (function, line 34) `double wad_sin(double x)`
  - `wad_cos` (function, line 35) `double wad_cos(double x)`
  - `atan_unit` (function, line 37) `static double atan_unit(double t)`
  - `wad_atan2` (function, line 48) `double wad_atan2(double y, double x)`
  - `scale2` (function, line 58) `static double scale2(double m, int e)`
  - `wad_exp2` (function, line 67) `double wad_exp2(double x)`
  - `wad_log2` (function, line 76) `double wad_log2(double x)`
  - `wad_pow` (function, line 93) `double wad_pow(double a, double b)`
  - `wad_exp` (function, line 94) `double wad_exp(double x)`
  - `wad_twiddle` (function, line 96) `void wad_twiddle(float *tw, size_t n)`
  - `wad_fft` (function, line 103) `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse)`
  - `wad_biquad` (function, line 128) `void wad_biquad(int type, double f, double q, double g, double c[5])`
  - `wad_resampled` (function, line 179) `size_t wad_resampled(size_t n, double from, double to)`
  - `wad_resample` (function, line 181) `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to)`
- Depends on: `include/wa_dsp.h`

## src/wa_nodes.c
- Doc: build_wave: nd->ring_n = (size_t)(0.006 * c->rate) + 1; nd->env = 1.0; nd->ring = wa_hold(c, nd...
- Layer: utility
- Language: c
- Symbols:
  - `v3` (struct, line 294)
  - `z` (type_alias, line 293) `typedef struct v3 { double x, y, z;`
  - `db_to_gain` (function, line 14) `static double db_to_gain(double db)`
  - `gain_to_db` (function, line 15) `static double gain_to_db(double g)`
  - `wa_nodes_init` (function, line 17) `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x)`
  - `build_wave` (function, line 43) `static int build_wave(wau_ctx *c, float *t, const float *cosine, const float *sine, size_t n, int...`
  - `wa_wave_ready` (function, line 75) `int wa_wave_ready(wau_ctx *c, wa_node *nd)`
  - `wave_of` (function, line 82) `static const float *wave_of(wau_ctx *c, const wa_node *nd)`
  - `wa_osc` (function, line 92) `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b)`
  - `widen` (function, line 124) `static int widen(wau_ctx *c, wa_node *nd, int ch)`
  - `wa_delay_write` (function, line 138) `void wa_delay_write(wau_ctx *c, wa_node *nd)`
  - `wa_delay_read` (function, line 151) `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle)`
  - `is_flat` (function, line 175) `static int is_flat(const wa_node *nd, unsigned mask)`
  - `coeffs` (function, line 177) `static void coeffs(const wau_ctx *c, const wa_node *nd, const float *pv, int i, double k[5])`
  - `settle` (function, line 183) `static double settle(double v)`
  - `run_biquad` (function, line 185) `static void run_biquad(wau_ctx *c, wa_node *nd, const float *pv)`
  - `wau_iir` (function, line 211) `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb)`
  - `run_iir` (function, line 224) `static void run_iir(wa_node *nd)`
  - `wau_response` (function, line 244) `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n)`
  - `pan_sample` (function, line 279) `static void pan_sample(const wa_bus *in, float *l, float *r, int i, double pan, int stereo)`
  - `run_pan` (function, line 288) `static void run_pan(wa_node *nd, const float *pan)`
  - `cross` (function, line 295) `static v3 cross(v3 a, v3 b)`
  - `dot` (function, line 296) `static double dot(v3 a, v3 b)`
  - `unit` (function, line 297) `static v3 unit(v3 a)`
  - `azimuth` (function, line 302) `static double azimuth(v3 rel, v3 fwd, v3 up)`
  - `distance_gain` (function, line 316) `static double distance_gain(const wa_node *nd, double d)`
  - `cone_gain` (function, line 328) `static double cone_gain(const wa_node *nd, v3 orient, v3 to)`
  - `run_panner` (function, line 339) `static void run_panner(wau_ctx *c, wa_node *nd, const float *pv)`
  - `curve_db` (function, line 368) `static double curve_db(double x, double thr, double knee, double ratio)`
  - `run_compressor` (function, line 375) `static void run_compressor(wau_ctx *c, wa_node *nd, const float *pv)`
  - `wau_reduction` (function, line 401) `double wau_reduction(const wau_ctx *c, int id)`
  - `wa_analyser_size` (function, line 408) `void wa_analyser_size(wa_node *nd)`
  - `run_analyser` (function, line 413) `static void run_analyser(wa_node *nd)`
  - `refresh_spectrum` (function, line 423) `static int refresh_spectrum(wau_ctx *c, wa_node *nd)`
  - `wau_analyse` (function, line 445) `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n)`
  - `run_shaper` (function, line 467) `static void run_shaper(wa_node *nd)`
  - `run_script` (function, line 482) `static void run_script(wa_node *nd)`
  - `wau_script_due` (function, line 497) `int wau_script_due(const wau_ctx *c, int id)`
  - `wau_script_swap` (function, line 502) `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out)`
  - `run_gain` (function, line 515) `static void run_gain(wa_node *nd, const float *g)`
  - `wa_transform` (function, line 521) `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv)`
  - `LOG2_10` (macro, line 10) `#define LOG2_10`
  - `ANALYSER_BINS` (macro, line 11) `#define ANALYSER_BINS`
  - `IIR_MAX` (macro, line 12) `#define IIR_MAX`
  - `P` (macro, line 342) `#define P(i)`
- Depends on: `src/web_audio_internal.h`

## src/wa_param.c
- Doc: held: p->hi = hi; } void wa_param_free(wa_param *p) { for (size_t i = 0; i < p->n; ++i)...
- Layer: utility
- Language: c
- Symbols:
  - `wa_param_init` (function, line 11) `void wa_param_init(wa_param *p, double v, double lo, double hi)`
  - `wa_param_free` (function, line 19) `void wa_param_free(wa_param *p)`
  - `clamp` (function, line 25) `static double clamp(double v, double lo, double hi)`
  - `end_time` (function, line 27) `static double end_time(const wa_ev *e)`
  - `held` (function, line 30) `static double held(const wa_ev *e, double t)`
  - `at_event` (function, line 47) `static double at_event(wa_param *p, long i, double t)`
  - `advance` (function, line 65) `static long advance(wa_param *p, long i, double t)`
  - `prune` (function, line 75) `static void prune(wa_param *p, long i)`
  - `wa_param_run` (function, line 82) `void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat)`
  - `param_of` (function, line 136) `static wa_param *param_of(const wau_ctx *c, int id, int p)`
  - `insert` (function, line 142) `static int insert(wa_param *p, wa_ev e, int over)`
  - `wau_param_event` (function, line 170) `int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const...`
  - `wau_param_set` (function, line 193) `int wau_param_set(wau_ctx *c, int id, int pi, double v)`
  - `wau_param_get` (function, line 201) `double wau_param_get(const wau_ctx *c, int id, int pi)`
  - `wau_param_krate` (function, line 206) `int wau_param_krate(wau_ctx *c, int id, int pi, int on)`
  - `wau_param_cancel` (function, line 213) `int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold)`
  - `insert` (function, line 234) `return insert(p, (wa_ev)`
- Depends on: `src/web_audio_internal.h`


Next: [KB_src_p21.md](KB_src_p21.md)
