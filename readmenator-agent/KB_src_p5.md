# Subsystem: src (page 5 of 15)
Previous: [KB_src_p4.md](KB_src_p4.md)

## src/dom_debug.c
- Doc: dd_cursor: Bounded write cursor: `pos` bytes are committed to `out` (always leaving room for the...
- Layer: utility
- Language: c
- Symbols:
  - `dd_cursor` (struct, line 24)
  - `dd_putc` (function, line 31) `static void dd_putc(dd_cursor *c, char ch)`
  - `dd_emit` (function, line 36) `static void dd_emit(dd_cursor *c, const char *s, size_t len)`
  - `dd_puts` (function, line 40) `static void dd_puts(dd_cursor *c, const char *s)`
  - `dd_printf` (function, line 48) `static void dd_printf(dd_cursor *c, const char *fmt, ...)`
  - `dd_w` (function, line 80) `static int dd_w(int v)`
  - `dd_color` (function, line 83) `static void dd_color(dd_cursor *c, int rgb)`
  - `dd_display_name` (function, line 88) `static const char *dd_display_name(int d)`
  - `dd_justify_name` (function, line 96) `static const char *dd_justify_name(int j)`
  - `dd_align_name` (function, line 108) `static const char *dd_align_name(int a)`
  - `dd_position_name` (function, line 118) `static const char *dd_position_name(int p)`
  - `dd_visibility_name` (function, line 129) `static const char *dd_visibility_name(int v)`
  - `dd_mix_blend_name` (function, line 137) `static const char *dd_mix_blend_name(int m)`
  - `dd_overflow_name` (function, line 157) `static const char *dd_overflow_name(int o)`
  - `dd_cursor_name` (function, line 166) `static const char *dd_cursor_name(int c)`
  - `dd_text_overflow_name` (function, line 199) `static const char *dd_text_overflow_name(int t)`
  - `dd_inset` (function, line 204) `static int dd_inset(int v)`
  - `dd_object_fit_name` (function, line 208) `static const char *dd_object_fit_name(int o)`
  - `dd_image_rendering_name` (function, line 219) `static const char *dd_image_rendering_name(int r)`
  - `dd_border_style_name` (function, line 228) `static const char *dd_border_style_name(int s)`
  - `dd_box_line` (function, line 261) `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)`
  - `dd_block_line` (function, line 323) `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)`
  - `dd_format` (function, line 400) `size_t dd_format(const rd_doc *doc, char *out, size_t cap)`
  - `dd_format_css` (function, line 432) `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)`
- Depends on: `include/box_style.h`, `include/css.h`, `include/dom_debug.h`, `include/flex_layout.h`, `include/page_view.h`

## src/download.c
- Doc: lc: download — pure helpers for "save this resource to disk".
- Layer: utility
- Language: c
- Symbols:
  - `lc` (function, line 13) `static int lc(int c)`
  - `ci_find` (function, line 19) `static const char *ci_find(const char *hay, const char *needle)`
  - `media_type` (function, line 33) `static void media_type(const char *content_type, char *buf, size_t bufsz)`
  - `dl_should_download` (function, line 47) `int dl_should_download(const char *content_type, const char *content_disposition)`
  - `dl_ext_for_type` (function, line 58) `const char *dl_ext_for_type(const char *content_type)`
  - `copy_span` (function, line 85) `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)`
  - `extract_disposition_name` (function, line 96) `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)`
  - `extract_url_name` (function, line 134) `static int extract_url_name(const char *url, char *buf, size_t bufsz)`
  - `has_extension` (function, line 148) `static int has_extension(const char *name)`
  - `dl_pick_name` (function, line 153) `dl_status dl_pick_name(const char *url, const char *content_disposition,
                       c...`
  - `dl_build_path` (function, line 195) `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)`
  - `dl_check_size` (function, line 213) `dl_status dl_check_size(size_t len)`
- Depends on: `include/download.h`, `include/pdf_export.h`

## src/exact_key.c
- Layer: utility
- Language: c
- Symbols:
  - `ek_init` (function, line 6) `void ek_init(ek_key *k)`
  - `ek_reset` (function, line 13) `void ek_reset(ek_key *k)`
  - `ek_put` (function, line 19) `void ek_put(ek_key *k, const void *p, size_t len)`
  - `ek_equal` (function, line 36) `int ek_equal(const ek_key *a, const ek_key *b)`
  - `ek_swap` (function, line 41) `void ek_swap(ek_key *a, ek_key *b)`
  - `ek_free` (function, line 48) `void ek_free(ek_key *k)`
- Depends on: `include/exact_key.h`

## src/ext_api.c
- Doc: sl_from: char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1...
- Layer: presentation
- Language: c
- Symbols:
  - `xb` (struct, line 15)
  - `xa_kv` (struct, line 49)
  - `xa_area` (struct, line 50)
  - `xa_sl` (struct, line 51)
  - `xa_cs` (struct, line 53)
  - `xa_rule` (struct, line 60)
  - `xa_rules` (struct, line 61)
  - `xa_ext` (struct, line 63)
  - `xa_tabrec` (struct, line 74)
  - `xa_state` (struct, line 76)
  - `id` (type_alias, line 59) `typedef struct xa_rule { long id;`
  - `on` (type_alias, line 62) `typedef struct xa_ext { int on;`
  - `id` (type_alias, line 73) `typedef struct xa_tabrec { uint32_t id;`
  - `put` (function, line 17) `static void put(xb *b, const char *s, size_t l)`
  - `puts_` (function, line 33) `static void puts_(xb *b, const char *s)`
  - `put_str` (function, line 35) `static void put_str(xb *b, const char *s, size_t l)`
  - `dupn` (function, line 78) `static char *dupn(const char *s, size_t n)`
  - `sl_free` (function, line 87) `static void sl_free(xa_sl *l)`
  - `sl_add` (function, line 94) `static int sl_add(xa_sl *l, const char *s, size_t n)`
  - `sl_has` (function, line 103) `static int sl_has(const xa_sl *l, const char *s)`
  - `sl_from` (function, line 109) `static int sl_from(const jsl_doc *d, int node, xa_sl *l)`
  - `put_sl` (function, line 120) `static void put_sl(xb *b, const xa_sl *l)`
  - `area_free` (function, line 126) `static void area_free(xa_area *a)`
  - `cs_free` (function, line 132) `static void cs_free(xa_cs *c)`
  - `rules_free` (function, line 141) `static void rules_free(xa_rules *r)`
  - `ext_clear` (function, line 148) `static void ext_clear(xa_ext *x)`
  - `xa_new` (function, line 161) `xa_state *xa_new(void)`
  - `xa_free` (function, line 163) `void xa_free(xa_state *s)`
  - `is_origin` (function, line 171) `static int is_origin(const char *p)`
  - `xa_add_ext` (function, line 175) `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)`
  - `ok_json` (function, line 213) `static void ok_json(xa_result *o, xb *b)`
  - `fail` (function, line 219) `static int fail(xa_result *o, const char *msg)`
  - `answer` (function, line 228) `static int answer(xa_result *o, const char *json)`
  - `answer_b` (function, line 236) `static int answer_b(xa_result *o, xb *b)`
  - `area_find` (function, line 244) `static long area_find(const xa_area *a, const char *k, size_t kl)`
  - `put_kv` (function, line 250) `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)`
  - `st_get` (function, line 258) `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)`
  - `put_change` (function, line 296) `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...`
  - `st_set` (function, line 306) `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
  - `area_drop` (function, line 355) `static void area_drop(xa_area *a, long i)`
  - `st_remove` (function, line 363) `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
  - `st_op` (function, line 378) `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)`
  - `storage` (function, line 386) `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `covers` (function, line 430) `static int covers(const xa_sl *origins, const char *want)`
  - `permissions` (function, line 448) `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `rules_has` (function, line 467) `static int rules_has(const xa_rules *r, long id)`
  - `rules_get` (function, line 472) `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)`
  - `rules_update` (function, line 490) `static int rules_update(xa_rules *r, const jsl_doc *d, int opt, xa_result *o)`
  - `dnr` (function, line 541) `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `cs_find` (function, line 588) `static long cs_find(const xa_ext *x, const char *id)`
  - `cs_take` (function, line 594) `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)`
  - `put_cs` (function, line 621) `static void put_cs(xb *b, const xa_cs *c, int manifest)`
  - `cs_register` (function, line 644) `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, xa_result *o)`
  - `wanted` (function, line 696) `static int wanted(const jsl_doc *d, int filter, const char *id)`
  - `inject` (function, line 708) `static int inject(const jsl_doc *d, int det, int css, xa_result *o)`
  - `scripting` (function, line 754) `static int scripting(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `tab_visible` (function, line 794) `static int tab_visible(const xa_ext *x, const char *url)`
  - `put_tab` (function, line 801) `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)`
  - `tab_passes` (function, line 817) `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)`
  - `tabs` (function, line 843) `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...`
  - `xa_set_tabs` (function, line 874) `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)`
  - `xa_call` (function, line 894) `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)`
  - `xa_wire` (function, line 926) `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
   ...`
  - `xa_inject_message` (function, line 970) `char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len)`
  - `xa_result_free` (function, line 982) `void xa_result_free(xa_result *r)`
  - `xa_scripts_manifest` (function, line 991) `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)`
  - `xa_net_state` (function, line 1004) `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...`
  - `put_u32` (function, line 1040) `static void put_u32(xb *b, size_t v)`
  - `get_u32` (function, line 1045) `static uint32_t get_u32(const uint8_t *p)`
  - `xa_storage_dump` (function, line 1049) `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)`
  - `xa_storage_restore` (function, line 1072) `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)`
  - `XA_IMG_MAGIC` (macro, line 1038) `#define XA_IMG_MAGIC`
- Depends on: `include/ext_api.h`, `include/json_lite.h`, `include/webext.h`

## src/ext_host.c
- Doc: emit_locked: int             efd; xh_host        *h[WX_MAX_EXTS]; size_t          n; xh_out...
- Layer: utility
- Language: c
- Symbols:
  - `xh_msg` (struct, line 22)
  - `xh_host` (struct, line 24)
  - `xh_group` (struct, line 42)
  - `now_ms` (function, line 54) `static uint64_t now_ms(void)`
  - `emit_locked` (function, line 61) `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)`
  - `collect` (function, line 79) `static int collect(xh_host *h, tab_page *p)`
  - `host_main` (function, line 126) `static void *host_main(void *arg)`
  - `xh_group_start` (function, line 201) `xh_group *xh_group_start(const wxs_store *s, int verbose)`
  - `xh_group_fd` (function, line 235) `int xh_group_fd(const xh_group *g)`
  - `host_of` (function, line 237) `static xh_host *host_of(const xh_group *g, uint16_t ext)`
  - `xh_group_has` (function, line 243) `int xh_group_has(const xh_group *g, uint16_t ext)`
  - `xh_group_post` (function, line 252) `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)`
  - `xh_group_take` (function, line 267) `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)`
  - `xh_group_free` (function, line 282) `void xh_group_free(xh_group *g)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/ext_host.h`, `include/tab.h`, `include/webext.h`, `include/webext_store.h`

## src/ext_msg.c
- Doc: json_str: char *p = (char *)malloc(need); if (p == NULL) return 0; int h = snprintf(p, 32...
- Layer: utility
- Language: c
- Symbols:
  - `kind_ok` (function, line 11) `static int kind_ok(char k)`
  - `xm_parse` (function, line 13) `int xm_parse(const char *d, size_t len, xm_parsed *out)`
  - `xm_format` (function, line 36) `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)`
  - `xm_init` (function, line 47) `void xm_init(xm_router *x)`
  - `xm_open` (function, line 51) `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,
  ...`
  - `xm_close` (function, line 72) `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)`
  - `drop_where` (function, line 85) `static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap)`
  - `xm_gone` (function, line 100) `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)`
  - `xm_bg_gone` (function, line 105) `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)`
  - `xm_live` (function, line 109) `size_t xm_live(const xm_router *x)`
  - `deliver` (function, line 118) `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n,
...`
  - `json_str` (function, line 137) `static size_t json_str(const char *s, char *out, size_t cap)`
  - `xm_from_window` (function, line 157) `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
   ...`
  - `xm_from_bg` (function, line 184) `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)`
  - `xm_notice` (function, line 210) `int xm_notice(const xm_req *q, xm_delivery *out)`
  - `xm_delivery_free` (function, line 215) `void xm_delivery_free(xm_delivery *d)`
  - `XM_URL_JSON` (macro, line 155) `#define XM_URL_JSON`
- Depends on: `include/ext_msg.h`

## src/ext_persist.c
- Layer: utility
- Language: c
- Symbols:
  - `xp_file_name` (function, line 16) `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])`
  - `path_of` (function, line 33) `static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_...`
  - `xp_load` (function, line 43) `xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
  - `xp_save` (function, line 59) `xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
  - `xp_free` (function, line 66) `void xp_free(uint8_t *buf, size_t len)`
- Depends on: `include/disk_store.h`, `include/ext_persist.h`

## src/fb_cmdline.c
- Layer: utility
- Language: c
- Symbols:
  - `dup_n` (function, line 10) `static char *dup_n(const char *s, size_t n)`
  - `fbc_history_init` (function, line 19) `void fbc_history_init(fbc_history *h)`
  - `fbc_history_free` (function, line 23) `void fbc_history_free(fbc_history *h)`
  - `fbc_history_push` (function, line 32) `int fbc_history_push(fbc_history *h, const char *text, size_t len)`
  - `fbc_history_prev` (function, line 53) `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)`
  - `fbc_history_next` (function, line 63) `const char *fbc_history_next(fbc_history *h)`
  - `path_char` (function, line 70) `static int path_char(char c)`
  - `fbc_complete_split` (function, line 74) `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)`
  - `fbc_names_expr` (function, line 95) `size_t fbc_names_expr(const char *base, char *out, size_t cap)`
  - `fbc_complete_pick` (function, line 118) `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,
                    ...`
  - `fbc_filter_passes` (function, line 159) `int fbc_filter_passes(int filter, int level)`
  - `fbc_filter_next` (function, line 168) `int fbc_filter_next(int filter)`
  - `fbc_filter_label` (function, line 173) `const char *fbc_filter_label(int filter)`
- Depends on: `include/fb_cmdline.h`, `include/fb_panes.h`, `include/freebug.h`

## src/fb_panes.c
- Layer: utility
- Language: c
- Symbols:
  - `tab_ok` (function, line 110) `static int tab_ok(int tab)`
  - `fbp_tab_label` (function, line 112) `const char *fbp_tab_label(int tab)`
  - `ieq` (function, line 114) `static int ieq(const char *a, const char *b)`
  - `fbp_tab_from_name` (function, line 123) `int fbp_tab_from_name(const char *name)`
  - `fbp_tab_wrap` (function, line 130) `int fbp_tab_wrap(int tab, int dir)`
  - `fbp_tab_span` (function, line 136) `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
  - `fbp_tab_at` (function, line 145) `int fbp_tab_at(double px, double cell_w, double pad_cells)`
  - `fbp_is_pane` (function, line 155) `int fbp_is_pane(int tab)`
  - `fbp_js_quote` (function, line 157) `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
  - `fbp_expr` (function, line 186) `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`
- Depends on: `include/fb_panes.h`

## src/find_text.c
- Doc: find_text (ft_) -- find in page over the rendered text. spec/find_text.md.
- Layer: utility
- Language: c
- Symbols:
  - `ft_fold` (function, line 13) `uint32_t ft_fold(uint32_t cp)`
  - `is_ws` (function, line 33) `static int is_ws(uint32_t cp)`
  - `decode` (function, line 40) `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)`
  - `ft_compile` (function, line 59) `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)`
  - `piece_len` (function, line 78) `static size_t piece_len(const ft_piece *p)`
  - `settle` (function, line 81) `static int settle(const ft_piece *p, size_t n, ft_pos *pos)`
  - `peek` (function, line 92) `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)`
  - `match_at` (function, line 100) `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,
        ...`
  - `ft_search` (function, line 127) `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,
             ...`
  - `ft_spans` (function, line 158) `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,
                f...`
  - `ft_step` (function, line 180) `long ft_step(long cur, size_t n, int dir)`
  - `FT_INVALID` (macro, line 4) `#define FT_INVALID`
- Depends on: `include/find_text.h`

## src/flex_layout.c
- Doc: nn: model (9.7): grow distributes positive free space by grow factor and shrink distributes...
- Layer: presentation
- Language: c
- Symbols:
  - `nn` (function, line 20) `static double nn(double v)`
  - `fx_hypothetical` (function, line 24) `double fx_hypothetical(double basis, double min, double max)`
  - `resolve_flexible` (function, line 32) `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)`
  - `fx_flex_line` (function, line 88) `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
  - `fx_grid_columns` (function, line 137) `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
  - `fx_grid_column_count` (function, line 142) `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
  - `fx_autofill_count` (function, line 150) `size_t fx_autofill_count(double avail, double gap, double minw)`
  - `fx_grid_columns_weighted` (function, line 160) `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
  - `fx_grid_columns_minmax` (function, line 194) `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
  - `fx_grid_place_span` (function, line 264) `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
  - `fx_grid_area_hash` (function, line 406) `unsigned fx_grid_area_hash(const char *name)`
  - `area_token_is_null_cell` (function, line 430) `static int area_token_is_null_cell(const char *tok, size_t len)`
  - `fx_grid_areas_parse` (function, line 436) `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
  - `fx_grid_area_rect` (function, line 511) `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
  - `float_pack_impl` (function, line 553) `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...`
  - `fx_float_insets` (function, line 598) `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
  - `fx_float_pack` (function, line 638) `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
  - `fx_float_pack_wrap` (function, line 643) `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
  - `fx_float_pack_mq` (function, line 660) `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
  - `fx_grid_cell` (function, line 692) `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
  - `fx_auto_margins` (function, line 704) `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...`
  - `fx_auto_min_size` (function, line 727) `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
  - `fx_multicol_used` (function, line 744) `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
  - `fx_multicol_balance` (function, line 781) `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
  - `fx_justify_name` (function, line 812) `const char *fx_justify_name(fx_justify j)`
  - `fx_column_place` (function, line 824) `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
  - `fx_column_place_m` (function, line 831) `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
  - `fx_cross_offset` (function, line 892) `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
  - `gl_ws` (function, line 904) `static int gl_ws(char c)`
  - `gl_lower` (function, line 908) `static int gl_lower(char c)`
  - `gl_kw` (function, line 911) `static int gl_kw(const char *p, const char *end, const char *kw)`
  - `gl_int` (function, line 921) `static int gl_int(const char *p, const char *end, long cap, long *out)`
  - `gl_side_range` (function, line 936) `static int gl_side_range(const char *p, const char *end, int *out)`
  - `fx_grid_line_side` (function, line 959) `int fx_grid_line_side(const char *s, int *out)`
  - `fx_grid_line_parse` (function, line 967) `int fx_grid_line_parse(const char *v, int *start, int *end)`
  - `gl_is_span` (function, line 984) `static int gl_is_span(int v)`
  - `gl_is_line` (function, line 985) `static int gl_is_line(int v)`
  - `fx_grid_line_resolve` (function, line 987) `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
  - `fx_col_free_split` (function, line 1029) `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
  - `FX_MAX_ITEMS` (function, line 5) `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...`
  - `FX_EPS` (macro, line 17) `#define FX_EPS`
- Depends on: `include/flex_layout.h`

## src/fmp4.c
- Doc: span: } if (is(&b, "tkhd")) tkhd(t, &b, w, h); else if (is(&b, "mdhd")) mdhd(t, &b); else if...
- Layer: utility
- Language: c
- Symbols:
  - `box` (struct, line 25)
  - `walk` (struct, line 57)
  - `span` (struct, line 149)
  - `boxes` (type_alias, line 56) `typedef struct walk { int boxes;`
  - `hi` (type_alias, line 149) `typedef struct span { int64_t dts, lo, hi;`
  - `be32` (function, line 19) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 22) `static uint64_t be64(const uint8_t *p)`
  - `flags24` (function, line 23) `static uint32_t flags24(const uint8_t *p)`
  - `box_at` (function, line 29) `static int box_at(const uint8_t *p, size_t n, box *b)`
  - `is` (function, line 46) `static int is(const box *b, const char *t)`
  - `to_us` (function, line 49) `static int to_us(int64_t v, uint32_t timescale, int64_t *out)`
  - `mvhd` (function, line 59) `static void mvhd(walk *wk, const box *b)`
  - `mehd` (function, line 69) `static void mehd(walk *wk, const box *b)`
  - `tkhd` (function, line 77) `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)`
  - `mdhd` (function, line 85) `static void mdhd(f4_track *t, const box *b)`
  - `elst` (function, line 92) `static void elst(f4_track *t, const box *b)`
  - `track_by_id` (function, line 102) `static f4_track *track_by_id(f4_init *in, uint32_t id)`
  - `moov_walk` (function, line 108) `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...`
  - `add_ok` (function, line 151) `static int add_ok(int64_t a, int64_t b, int64_t *out)`
  - `trun` (function, line 157) `static int trun(span *s, const box *b, uint32_t dflt)`
  - `traf` (function, line 194) `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)`
  - `media` (function, line 231) `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)`
  - `f4_next` (function, line 244) `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)`
  - `US_PER_S` (macro, line 8) `#define US_PER_S`
  - `TRUN_DATA_OFFSET` (macro, line 9) `#define TRUN_DATA_OFFSET`
  - `TRUN_FIRST_FLAGS` (macro, line 10) `#define TRUN_FIRST_FLAGS`
  - `TRUN_DURATION` (macro, line 11) `#define TRUN_DURATION`
  - `TRUN_SIZE` (macro, line 12) `#define TRUN_SIZE`
  - `TRUN_FLAGS` (macro, line 13) `#define TRUN_FLAGS`
  - `TRUN_CTS` (macro, line 14) `#define TRUN_CTS`
  - `TFHD_BASE_OFFSET` (macro, line 15) `#define TFHD_BASE_OFFSET`
  - `TFHD_DESC_INDEX` (macro, line 16) `#define TFHD_DESC_INDEX`
  - `TFHD_DURATION` (macro, line 17) `#define TFHD_DURATION`
- Depends on: `include/fmp4.h`

## src/form.c
- Doc: put_char: No I/O, no global state.
- Layer: utility
- Language: c
- Symbols:
  - `put_char` (function, line 17) `static int put_char(char *out, size_t outsz, size_t *pos, char c)`
  - `enc_component` (function, line 25) `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)`
  - `fm_encode` (function, line 43) `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
  - `copy_fit` (function, line 66) `static int copy_fit(char *dst, size_t dstsz, const char *src)`
  - `clean_action` (function, line 75) `static int clean_action(const char *action, char *out, size_t outsz)`
  - `strip_query` (function, line 93) `static void strip_query(char *url)`
  - `resolve_target` (function, line 101) `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...`
  - `fm_build` (function, line 120) `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`
- Depends on: `include/form.h`

## src/frame_broker.c
- Layer: utility
- Language: c
- Symbols:
  - `lc` (function, line 9) `static char lc(char c)`
  - `host_char_ok` (function, line 11) `static int host_char_ok(char c)`
  - `fbk_origin_of` (function, line 15) `int fbk_origin_of(const char *url, char *out, size_t cap)`
  - `fbk_init` (function, line 54) `int fbk_init(fbk_table *t, const char *top_url)`
  - `live` (function, line 63) `static int live(const fbk_table *t, int id)`
  - `fbk_add` (function, line 67) `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)`
  - `fbk_set_url` (function, line 87) `int fbk_set_url(fbk_table *t, int id, const char *url)`
  - `fbk_remove` (function, line 92) `void fbk_remove(fbk_table *t, int id)`
  - `fbk_serial` (function, line 104) `int fbk_serial(const fbk_table *t, int id)`
  - `fbk_origin` (function, line 108) `const char *fbk_origin(const fbk_table *t, int id)`
  - `fbk_target_admits` (function, line 112) `int fbk_target_admits(const char *target, const char *snd, const char *recv)`
  - `fbk_route` (function, line 122) `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,
                     ...`
- Depends on: `include/frame_broker.h`

## src/frame_clock.c
- Layer: utility
- Language: c
- Symbols:
  - `fc_set_active` (function, line 16) `void fc_set_active(fc_clock *c, int active)`
  - `fc_needs_tick` (function, line 21) `int fc_needs_tick(const fc_clock *c)`
  - `fc_interval_ms` (function, line 26) `int fc_interval_ms(const fc_clock *c)`
  - `FC_DEFAULT_INTERVAL_MS` (macro, line 8) `#define FC_DEFAULT_INTERVAL_MS`
- Depends on: `include/frame_clock.h`

## src/frame_host.c
- Doc: fh_job: One frame load: fetch + confined worker + its first load.
- Layer: utility
- Language: c
- Symbols:
  - `fh_job` (struct, line 24)
  - `fh_slot` (struct, line 45)
  - `fh_host` (struct, line 65)
  - `mu` (type_alias, line 24) `typedef struct fh_job { pthread_mutex_t mu;`
  - `frame_result` (function, line 107) `static void frame_result(fh_host *h, int id, tab_page *pg)`
  - `settle_frame` (function, line 124) `static void settle_frame(fh_host *h, int id)`
  - `fh_new` (function, line 135) `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
  - `fh_set_extensions` (function, line 148) `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
  - `fh_set_media_decoder` (function, line 152) `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
  - `fh_set_media_engine` (function, line 156) `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
  - `slot_close_engine` (function, line 163) `static void slot_close_engine(fh_host *h, fh_slot *sl)`
  - `slot_release_view` (function, line 168) `static void slot_release_view(fh_slot *sl)`
  - `job_destroy` (function, line 182) `static void job_destroy(fh_job *j)`
  - `job_run` (function, line 195) `static void job_run(fh_job *j)`
  - `job_main` (function, line 234) `static void *job_main(void *arg)`
  - `job_abandon` (function, line 246) `static void job_abandon(fh_job *j)`
  - `reap` (function, line 258) `static void reap(fh_host *h)`
  - `fh_free` (function, line 278) `void fh_free(fh_host *h)`
  - `fh_count` (function, line 294) `int fh_count(const fh_host *h)`
  - `integrate` (function, line 317) `static void integrate(fh_host *h, fh_job *j)`
  - `frame_names` (function, line 352) `static char *frame_names(const fh_host *h, int id)`
  - `names_changed` (function, line 379) `static void names_changed(fh_host *h)`
  - `sync_names` (function, line 383) `static void sync_names(fh_host *h, int id)`
  - `collect_jobs` (function, line 433) `static int collect_jobs(fh_host *h)`
  - `fh_set_async` (function, line 449) `void fh_set_async(fh_host *h, int on)`
  - `find_child` (function, line 453) `static int find_child(const fh_host *h, int parent, int token)`
  - `token_seen_by` (function, line 461) `static int token_seen_by(const fh_host *h, int dest, int from)`
  - `uid_of` (function, line 467) `static uint32_t uid_of(const fh_host *h, int id)`
  - `post_op` (function, line 488) `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
  - `apply_ops` (function, line 546) `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
  - `fh_apply_top` (function, line 577) `void fh_apply_top(fh_host *h, const tab_page *page)`
  - `tick_frame` (function, line 585) `static int tick_frame(fh_host *h, int i, int elapsed_ms)`
  - `fh_set_geometry` (function, line 620) `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
  - `fh_tick` (function, line 643) `int fh_tick(fh_host *h, int elapsed_ms)`
  - `fh_generation` (function, line 663) `unsigned fh_generation(const fh_host *h)`
  - `fh_console` (function, line 665) `const fb_buffer *fh_console(const fh_host *h)`
  - `fh_frame_view` (function, line 667) `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
  - `fh_engine_at` (function, line 681) `void *fh_engine_at(const fh_host *h, int i)`
  - `fh_frame_engine` (function, line 685) `void *fh_frame_engine(const fh_host *h, const char *url)`
  - `fh_frame_video` (function, line 693) `const char *fh_frame_video(const fh_host *h, const char *url)`
  - `fh_set_window_hooks` (function, line 705) `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
  - `slot_of_uid` (function, line 712) `static int slot_of_uid(const fh_host *h, uint32_t uid)`
  - `fh_frame_uid` (function, line 719) `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
  - `fh_window_url` (function, line 727) `const char *fh_window_url(const fh_host *h, uint32_t uid)`
  - `fh_window_click` (function, line 732) `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
  - `fh_window_click_at` (function, line 736) `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
  - `fh_window_mouse` (function, line 749) `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
  - `fh_window_key` (function, line 763) `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
  - `fh_set_port_hook` (function, line 778) `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
  - `fh_window_event` (function, line 785) `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`
  - `thread` (function, line 22) `* thread (fh_set_async);`
  - `deliver_to` (function, line 301) `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `FH_SERIAL_BASE` (macro, line 88) `#define FH_SERIAL_BASE`
- Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`, `include/req_meta.h`, `include/video_scan.h`, `include/webext_store.h`

## src/freebug.c
- Layer: utility
- Language: c
- Symbols:
  - `fb_buffer_init` (function, line 15) `void fb_buffer_init(fb_buffer *b)`
  - `fb_buffer_push` (function, line 19) `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)`
  - `fb_buffer_push_loc` (function, line 23) `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,
                   ...`
  - `fb_buffer_reset` (function, line 78) `void fb_buffer_reset(fb_buffer *b)`
  - `fb_buffer_free` (function, line 91) `void fb_buffer_free(fb_buffer *b)`
  - `fb_buffer_count` (function, line 101) `size_t fb_buffer_count(const fb_buffer *b)`
  - `fb_buffer_at` (function, line 105) `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)`
  - `fb_level_name` (function, line 110) `const char *fb_level_name(int level)`
  - `whole` (function, line 5) `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);`
- Depends on: `include/freebug.h`


Next: [KB_src_p6.md](KB_src_p6.md)
