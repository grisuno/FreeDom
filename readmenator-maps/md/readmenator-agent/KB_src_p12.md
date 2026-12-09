# Subsystem: src (page 12 of 13)
Previous: [KB_src_p11.md](KB_src_p11.md)

## src/tab_parent.c
- Doc: tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_batch_run_stable` (function, line 28) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 36) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 46) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 69) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 93) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 124) `static int tab_serve_media(tab *t, int net_granted)`
  - `tab_serve_gl` (function, line 146) `static int tab_serve_gl(tab *t, int net_granted)`
  - `tab_take_preview` (function, line 172) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 187) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 198) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 206) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 271) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 280) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 291) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 337) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 346) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `read_scroll` (function, line 413) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 439) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 461) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 465) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 471) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 476) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 488) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 492) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 712) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 716) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 731) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 736) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 746) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 774) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 822) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 866) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 876) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 880) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 888) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 897) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1019) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1060) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1107) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1114) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1128) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1134) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1138) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1159) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1161) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1169) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1205) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1214) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1226) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1244) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1254) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1268) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1281) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1303) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1321) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1340) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1349) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1353) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1360) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1373) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1383) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1398) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1413) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1435) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1442) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1461) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1467) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1480) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1486) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1491) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 21) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1231) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/table_layout.c
- Doc: table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md.
- Layer: presentation
- Language: c
- Symbols:
  - `tl_spread` (function, line 14) `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)`
  - `tl_measure` (function, line 23) `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...`
  - `tl_intrinsic` (function, line 78) `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_distribute` (function, line 98) `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...`
  - `tl_columns` (function, line 134) `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- Depends on: `include/table_layout.h`

## src/text_case.c
- Doc: Latin Extended-A and the Cyrillic historic block pair letters on adjacent code
- Layer: utility
- Language: c
- Symbols:
  - `pair_parity` (function, line 8) `static int pair_parity(uint32_t cp)`
  - `tc_upper` (function, line 18) `uint32_t tc_upper(uint32_t cp)`
  - `tc_lower` (function, line 37) `uint32_t tc_lower(uint32_t cp)`
  - `tc_is_lower` (function, line 54) `int tc_is_lower(uint32_t cp)`
  - `utf8_decode` (function, line 61) `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)`
  - `utf8_put` (function, line 79) `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)`
  - `utf8_len_of` (function, line 91) `static size_t utf8_len_of(uint32_t cp)`
  - `tc_transform` (function, line 95) `size_t tc_transform(const char *s, size_t n, int transform, int word_start,
                    c...`
  - `tc_smallcaps_runs` (function, line 117) `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)`
- Depends on: `include/css.h`, `include/text_case.h`

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 39)
  - `ft_lib` (struct, line 107)
  - `ft_owned` (struct, line 155)
  - `tsh_web` (struct, line 274)
  - `tsh_lfam` (struct, line 622)
  - `tsh_llist` (struct, line 628)
  - `tsh_fb` (struct, line 824)
  - `tsh_cover_ctx` (struct, line 968)
  - `tsh_fb_cp` (struct, line 840)
  - `tsh_measure_slot` (struct, line 1099)
  - `loaded` (type_alias, line 38) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 107) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 154) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 273) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 621) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 823) `typedef struct tsh_fb { char file[512];`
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
  - `web_entry_free` (function, line 284) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 295) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 352) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, int bold,
    ...`
  - `tsh_face_generation` (function, line 407) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 409) `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
  - `tsh_webfont_clear` (function, line 466) `void tsh_webfont_clear(void)`
  - `web_find` (function, line 472) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 484) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 495) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 504) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 516) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 537) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 550) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 593) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 638) `static void local_clear(void)`
  - `lfam_index` (function, line 649) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 657) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 676) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 696) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 708) `int tsh_ready(void)`
  - `tsh_shape` (function, line 713) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 763) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 782) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 787) `static int rides_previous(unsigned cp)`
  - `tsh_segment` (function, line 795) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 848) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 868) `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)`
  - `fb_entry` (function, line 890) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `fb_entry_uncached` (function, line 907) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `cover_cp` (function, line 977) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 991) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1028) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1109) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1144) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1151) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_shutdown` (function, line 1157) `void tsh_shutdown(void)`
  - `characters` (function, line 190) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 294) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 371) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 33) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 37) `#define TSH_CACHE_SLOTS`
  - `TSH_WEB_SLOTS` (macro, line 272) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 310) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 311) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 312) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 564) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 779) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 821) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 822) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 839) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1024) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1097) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1098) `#define TSH_MEASURE_TEXT_MAX`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`

## src/textfield.c
- Layer: utility
- Language: c
- Symbols:
  - `whole` (function, line 6) `* the buffer is rejected whole (fail closed), never applied partially.
 */

#include "textfield.h...`
  - `tf_clear` (function, line 20) `void tf_clear(tf_field *f)`
  - `tf_set` (function, line 24) `tf_status tf_set(tf_field *f, const char *s)`
  - `tf_insert` (function, line 35) `tf_status tf_insert(tf_field *f, char c)`
  - `tf_backspace` (function, line 47) `void tf_backspace(tf_field *f)`
  - `tf_delete` (function, line 55) `void tf_delete(tf_field *f)`
  - `tf_move` (function, line 62) `void tf_move(tf_field *f, long delta)`
  - `tf_home` (function, line 73) `void tf_home(tf_field *f)`
  - `tf_end` (function, line 78) `void tf_end(tf_field *f)`
  - `tf_text` (function, line 83) `const char *tf_text(const tf_field *f)`
  - `tf_len` (function, line 87) `size_t tf_len(const tf_field *f)`
  - `tf_cursor` (function, line 91) `size_t tf_cursor(const tf_field *f)`
- Depends on: `include/textfield.h`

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
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/url.h`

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
  - `vpk_for_frame` (function, line 26) `const char *vpk_for_frame(const pv_view *frame_view, const char *top_video)`
- Depends on: `include/video_pick.h`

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
  - `wf_key` (struct, line 46)
  - `wf_cursor` (struct, line 56)
  - `hash` (type_alias, line 46) `typedef struct wf_key { unsigned hash;`
  - `fetch` (type_alias, line 56) `typedef struct wf_cursor { wf_fetch_fn fetch;`
  - `ctype_ok` (function, line 24) `static int ctype_ok(const char *ct)`
  - `key_find` (function, line 67) `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
  - `scan_inline` (function, line 179) `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...`
  - `document_pass` (function, line 230) `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `wf_load_document` (function, line 265) `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
  - `wf_prefetch_document` (function, line 271) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `here` (function, line 22) `* filtered here (a "" hint may still name one);`
  - `ref` (function, line 168) `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
  - `WF_DATA_URL_MAX` (macro, line 92) `#define WF_DATA_URL_MAX`
- Depends on: `include/data_url.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`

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


Next: [KB_src_p13.md](KB_src_p13.md)
