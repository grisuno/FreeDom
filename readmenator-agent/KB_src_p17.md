# Subsystem: src (page 17 of 19)
Previous: [KB_src_p16.md](KB_src_p16.md)

## src/tab_parent.c
- Doc: tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_batch_run_stable` (function, line 28) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 36) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 46) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 69) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 95) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 126) `static int tab_serve_media(tab *t, int net_granted)`
  - `tab_serve_gl` (function, line 148) `static int tab_serve_gl(tab *t, int net_granted)`
  - `fd_read_io` (function, line 174) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `tab_serve_mse` (function, line 177) `static int tab_serve_mse(tab *t, int net_granted)`
  - `tab_serve_cookie` (function, line 190) `static int tab_serve_cookie(tab *t, int net_granted)`
  - `tab_take_preview` (function, line 206) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 221) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 234) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 242) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 307) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 316) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 327) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 373) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 382) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `read_scroll` (function, line 451) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 481) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 503) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 507) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 513) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 518) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 530) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 534) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 745) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 749) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 764) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 769) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 779) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 807) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 855) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 899) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 909) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 913) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 921) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 930) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1052) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1093) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1140) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1147) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1161) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1167) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1171) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1193) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1195) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1203) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1237) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1246) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1258) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1276) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1286) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1300) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1313) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1335) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1353) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1372) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1381) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1385) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1392) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1405) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1415) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1430) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1445) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1467) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1474) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1495) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1501) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1514) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1520) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1525) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 21) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1263) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/table_layout.c
- Doc: table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md.
- Layer: presentation
- Language: c
- Symbols:
  - `tl_fill` (struct, line 265)
  - `tl_spread` (function, line 18) `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)`
  - `tl_measure` (function, line 27) `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...`
  - `tl_intrinsic` (function, line 87) `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_distribute` (function, line 107) `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...`
  - `tl_columns` (function, line 143) `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_columns_fixed` (function, line 219) `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
  - `tl_row_head` (function, line 259) `static int tl_row_head(const double *y, size_t i)`
  - `tl_row_height` (function, line 275) `static double tl_row_height(const tl_fill *f, size_t i, int *fixed)`
  - `tl_fill_rows` (function, line 302) `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, doubl...`
  - `TL_WEIGHT_MIN` (macro, line 15) `#define TL_WEIGHT_MIN`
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

## src/text_codec.c
- Doc: text_codec -- Encoding Standard decoders (spec/text_codec.md).
- Layer: utility
- Language: c
- Symbols:
  - `label_row` (struct, line 7)
  - `is_space` (function, line 29) `static int is_space(char c)`
  - `tcd_label` (function, line 31) `tcd_encoding tcd_label(const char *s, size_t n)`
  - `tcd_name` (function, line 44) `const char *tcd_name(tcd_encoding e)`
  - `put_cp` (function, line 49) `static size_t put_cp(char *o, uint32_t c)`
  - `utf8_at` (function, line 62) `static int utf8_at(const uint8_t *p, size_t n, size_t *len)`
  - `unit_at` (function, line 77) `static uint32_t unit_at(const uint8_t *p, int be)`
  - `utf16_at` (function, line 80) `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp)`
  - `restart` (function, line 95) `static void restart(tcd_state *st)`
  - `tcd_decode` (function, line 97) `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t ...`
  - `tcd_scrub` (function, line 167) `void tcd_scrub(char *s, size_t n)`
- Depends on: `include/text_codec.h`

## src/text_select.c
- Doc: text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md.
- Layer: utility
- Language: c
- Symbols:
  - `sink` (struct, line 135)
  - `txs_cmp` (function, line 6) `int txs_cmp(txs_pos a, txs_pos b)`
  - `txs_order` (function, line 11) `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)`
  - `outside` (function, line 18) `static double outside(double v, double lo, double hi)`
  - `txs_nearest` (function, line 22) `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)`
  - `char_start` (function, line 39) `static size_t char_start(const txs_block *b, size_t off)`
  - `char_end` (function, line 45) `static size_t char_end(const txs_block *b, size_t off)`
  - `is_space` (function, line 51) `static int is_space(char c)`
  - `class_at` (function, line 59) `static int class_at(const txs_block *b, size_t off)`
  - `step_back` (function, line 78) `static int step_back(const txs_block *b, txs_pos *p)`
  - `settle_forward` (function, line 88) `static int settle_forward(const txs_block *b, size_t n, txs_pos *p)`
  - `txs_word` (function, line 97) `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
  - `txs_para` (function, line 113) `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
  - `txs_all` (function, line 123) `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)`
  - `put` (function, line 137) `static void put(sink *k, const char *s, size_t n)`
  - `walk` (function, line 143) `static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k)`
  - `txs_text` (function, line 173) `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)`
  - `reads` (function, line 180) `static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen)`
  - `txs_rebase` (function, line 187) `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
          ...`
- Depends on: `include/text_select.h`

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


Next: [KB_src_p18.md](KB_src_p18.md)
