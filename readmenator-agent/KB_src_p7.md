# Subsystem: src (page 7 of 18)
Previous: [KB_src_p6.md](KB_src_p6.md)

## src/ext_msg.c
- Doc: tab_prefix: } static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key) { for (size_t...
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
  - `xm_gone` (function, line 107) `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)`
  - `xm_bg_gone` (function, line 112) `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)`
  - `xm_ports_live` (function, line 116) `size_t xm_ports_live(const xm_router *x)`
  - `port_of_window` (function, line 123) `static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local)`
  - `port_of_bg` (function, line 129) `static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key)`
  - `free_port` (function, line 135) `static xm_port *free_port(xm_router *x)`
  - `tab_prefix` (function, line 141) `static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest)`
  - `xm_live` (function, line 150) `size_t xm_live(const xm_router *x)`
  - `deliver` (function, line 159) `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n,
...`
  - `json_str` (function, line 178) `static size_t json_str(const char *s, char *out, size_t cap)`
  - `sender_json` (function, line 199) `static size_t sender_json(const xm_sender *s, char *out, size_t cap)`
  - `xm_from_window` (function, line 212) `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
   ...`
  - `xm_from_bg` (function, line 255) `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)`
  - `xm_notice` (function, line 297) `int xm_notice(const xm_req *q, xm_delivery *out)`
  - `xm_delivery_free` (function, line 306) `void xm_delivery_free(xm_delivery *d)`
  - `XM_URL_JSON` (macro, line 196) `#define XM_URL_JSON`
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

## src/flat_tree.c
- Doc: move_node: return (n == NULL || n == root) ?
- Layer: utility
- Language: c
- Symbols:
  - `ft_move` (struct, line 9)
  - `ft_moves` (struct, line 13)
  - `walk_next` (function, line 20) `static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend)`
  - `grow` (function, line 26) `static int grow(void **p, size_t *cap, size_t need, size_t item)`
  - `move_node` (function, line 37) `static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to)`
  - `is_slot` (function, line 45) `static int is_slot(const lxb_dom_node_t *n)`
  - `attr_of` (function, line 49) `static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len)`
  - `slot_named` (function, line 60) `static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl)`
  - `collect_slots` (function, line 69) `static int collect_slots(ft_moves *r, lxb_dom_node_t *host)`
  - `project_host` (function, line 84) `static int project_host(ft_moves *r, lxb_dom_node_t *host)`
  - `ft_project` (function, line 109) `ft_moves *ft_project(lxb_dom_node_t *root)`
  - `ft_restore` (function, line 124) `void ft_restore(ft_moves *r)`
- Depends on: `include/flat_tree.h`

## src/flex_layout.c
- Doc: nn: model (9.7): grow distributes positive free space by grow factor and shrink distributes...
- Layer: presentation
- Language: c
- Symbols:
  - `nn` (function, line 20) `static double nn(double v)`
  - `fx_hypothetical` (function, line 24) `double fx_hypothetical(double basis, double min, double max)`
  - `resolve_flexible` (function, line 33) `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)`
  - `fx_flex_line` (function, line 89) `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
  - `fx_grid_columns` (function, line 138) `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
  - `fx_grid_column_count` (function, line 143) `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
  - `fx_autofill_count` (function, line 154) `size_t fx_autofill_count(double avail, double gap, double minw)`
  - `fx_grid_columns_weighted` (function, line 164) `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
  - `fx_grid_columns_minmax` (function, line 198) `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
  - `fx_grid_place_span` (function, line 268) `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
  - `fx_grid_area_hash` (function, line 410) `unsigned fx_grid_area_hash(const char *name)`
  - `area_token_is_null_cell` (function, line 434) `static int area_token_is_null_cell(const char *tok, size_t len)`
  - `fx_grid_areas_parse` (function, line 440) `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
  - `fx_grid_area_rect` (function, line 515) `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
  - `float_pack_impl` (function, line 557) `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...`
  - `fx_float_insets` (function, line 602) `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
  - `fx_float_pack` (function, line 642) `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
  - `fx_float_pack_wrap` (function, line 647) `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
  - `fx_float_pack_mq` (function, line 664) `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
  - `fx_grid_cell` (function, line 696) `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
  - `fx_auto_margins` (function, line 708) `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...`
  - `fx_auto_min_size` (function, line 731) `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
  - `fx_multicol_used` (function, line 748) `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
  - `fx_multicol_balance` (function, line 785) `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
  - `fx_justify_name` (function, line 816) `const char *fx_justify_name(fx_justify j)`
  - `fx_column_place` (function, line 829) `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
  - `fx_column_place_m` (function, line 836) `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
  - `fx_cross_offset` (function, line 897) `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
  - `gl_ws` (function, line 909) `static int gl_ws(char c)`
  - `gl_lower` (function, line 913) `static int gl_lower(char c)`
  - `gl_kw` (function, line 916) `static int gl_kw(const char *p, const char *end, const char *kw)`
  - `gl_int` (function, line 926) `static int gl_int(const char *p, const char *end, long cap, long *out)`
  - `gl_side_range` (function, line 941) `static int gl_side_range(const char *p, const char *end, int *out)`
  - `fx_grid_line_side` (function, line 964) `int fx_grid_line_side(const char *s, int *out)`
  - `fx_grid_line_parse` (function, line 972) `int fx_grid_line_parse(const char *v, int *start, int *end)`
  - `gl_is_span` (function, line 989) `static int gl_is_span(int v)`
  - `gl_is_line` (function, line 990) `static int gl_is_line(int v)`
  - `fx_grid_line_resolve` (function, line 992) `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
  - `fx_col_free_split` (function, line 1034) `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
  - `fx_abspos_static` (function, line 1064) `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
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
  - `fh_window_uids` (function, line 301) `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)`
  - `integrate` (function, line 325) `static void integrate(fh_host *h, fh_job *j)`
  - `frame_names` (function, line 360) `static char *frame_names(const fh_host *h, int id)`
  - `names_changed` (function, line 387) `static void names_changed(fh_host *h)`
  - `sync_names` (function, line 391) `static void sync_names(fh_host *h, int id)`
  - `collect_jobs` (function, line 441) `static int collect_jobs(fh_host *h)`
  - `fh_set_async` (function, line 457) `void fh_set_async(fh_host *h, int on)`
  - `find_child` (function, line 461) `static int find_child(const fh_host *h, int parent, int token)`
  - `token_seen_by` (function, line 469) `static int token_seen_by(const fh_host *h, int dest, int from)`
  - `uid_of` (function, line 475) `static uint32_t uid_of(const fh_host *h, int id)`
  - `post_op` (function, line 496) `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
  - `apply_ops` (function, line 554) `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
  - `fh_apply_top` (function, line 585) `void fh_apply_top(fh_host *h, const tab_page *page)`
  - `tick_frame` (function, line 593) `static int tick_frame(fh_host *h, int i, int elapsed_ms)`
  - `fh_set_geometry` (function, line 629) `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
  - `fh_tick` (function, line 652) `int fh_tick(fh_host *h, int elapsed_ms)`
  - `fh_generation` (function, line 672) `unsigned fh_generation(const fh_host *h)`
  - `fh_console` (function, line 674) `const fb_buffer *fh_console(const fh_host *h)`
  - `fh_frame_view` (function, line 676) `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
  - `fh_engine_at` (function, line 690) `void *fh_engine_at(const fh_host *h, int i)`
  - `fh_frame_engine` (function, line 694) `void *fh_frame_engine(const fh_host *h, const char *url)`
  - `fh_frame_video` (function, line 702) `const char *fh_frame_video(const fh_host *h, const char *url)`
  - `fh_set_window_hooks` (function, line 714) `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
  - `slot_of_uid` (function, line 721) `static int slot_of_uid(const fh_host *h, uint32_t uid)`
  - `fh_frame_uid` (function, line 728) `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
  - `fh_window_url` (function, line 736) `const char *fh_window_url(const fh_host *h, uint32_t uid)`
  - `fh_window_click` (function, line 741) `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
  - `fh_window_click_at` (function, line 745) `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
  - `fh_window_mouse` (function, line 758) `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
  - `fh_window_key` (function, line 772) `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
  - `fh_set_port_hook` (function, line 787) `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
  - `fh_window_event` (function, line 794) `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`
  - `thread` (function, line 22) `* thread (fh_set_async);`
  - `deliver_to` (function, line 309) `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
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

## src/freedom.c
- Doc: hl_frames: Frames of a trusted page, headless: the same frame_host the window drives, so the...
- Layer: utility
- Language: c
- Symbols:
  - `hl_frames` (struct, line 219)
  - `headless_hop` (struct, line 483)
  - `hl_font_stash` (struct, line 694)
  - `print_usage` (function, line 61) `static void print_usage(FILE *fp, const char *prog)`
  - `is_https_url` (function, line 91) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 95) `static int is_http_url(const char *s)`
  - `is_overlay_http` (function, line 100) `static int is_overlay_http(const char *s)`
  - `now_us` (function, line 156) `static uint64_t now_us(void)`
  - `timings_ensure_init` (function, line 162) `static void timings_ensure_init(void)`
  - `timings_enabled` (function, line 166) `static int timings_enabled(void)`
  - `timings_dump` (function, line 170) `static void timings_dump(void)`
  - `hl_frame_top_msg` (function, line 224) `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `user_impersonate_enabled` (function, line 245) `static int user_impersonate_enabled(void)`
  - `read_file` (function, line 252) `static char *read_file(const char *path, size_t *out_len)`
  - `headless_load_hosts` (function, line 270) `static void headless_load_hosts(void)`
  - `apply_identity` (function, line 291) `static void apply_identity(sf_config *cfg)`
  - `apply_as_gui` (function, line 296) `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
  - `is_blank_text` (function, line 334) `static int is_blank_text(const char *s)`
  - `print_doc` (function, line 347) `static void print_doc(const rd_doc *doc)`
  - `print_console` (function, line 436) `static void print_console(const fb_buffer *log)`
  - `print_dom` (function, line 453) `static void print_dom(const rd_doc *doc)`
  - `print_dom_css` (function, line 468) `static void print_dom_css(const rd_doc *doc)`
  - `headless_hop_ends` (function, line 485) `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...`
  - `headless_fetch_hop` (function, line 507) `static int headless_fetch_hop(void *ctx, const char *method, const char *url,
                   ...`
  - `headless_fetch` (function, line 622) `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...`
  - `foldback_cookies` (function, line 633) `static void foldback_cookies(const char *url, const char *jar)`
  - `print_css_drops` (function, line 657) `static void print_css_drops(const char *html, size_t len)`
  - `hl_font_stash_free` (function, line 702) `static void hl_font_stash_free(hl_font_stash *s)`
  - `hl_css_sink` (function, line 715) `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...`
  - `hl_font_fetch` (function, line 752) `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...`
  - `render_page` (function, line 788) `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
  - `first` (function, line 878) `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
  - `sf_reason` (function, line 1076) `static const char *sf_reason(sf_status ss)`
  - `fetch_and_render_one` (function, line 1098) `static int fetch_and_render_one(const char *url, char **out_nav)`
  - `elsewhere` (function, line 1193) `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
  - `parent` (function, line 1219) `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
  - `run_headless` (function, line 1261) `static int run_headless(const char *target)`
  - `video_fetch_with_fallback` (function, line 1298) `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...`
  - `run_dump_video` (function, line 1409) `static int run_dump_video(const char *url)`
  - `run_ext_backgrounds` (function, line 1430) `static int run_ext_backgrounds(long ms)`
  - `main` (function, line 1477) `int main(int argc, char **argv)`
  - `gets` (function, line 503) `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
  - `pool` (function, line 864) `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
  - `only` (function, line 950) `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
  - `BLOCKED` (function, line 1141) `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
  - `_DEFAULT_SOURCE` (macro, line 10) `#define _DEFAULT_SOURCE`
  - `EXIT_OK` (macro, line 57) `#define EXIT_OK`
  - `EXIT_ERROR` (macro, line 58) `#define EXIT_ERROR`
  - `EXIT_USAGE` (macro, line 59) `#define EXIT_USAGE`
  - `CSS_DROPS_REPORT_MAX` (macro, line 181) `#define CSS_DROPS_REPORT_MAX`
  - `HL_FONT_MAX_SHEETS` (macro, line 691) `#define HL_FONT_MAX_SHEETS`
  - `HL_FONT_MAX_BYTES` (macro, line 692) `#define HL_FONT_MAX_BYTES`
  - `HL_JS_NAV_MAX` (macro, line 1094) `#define HL_JS_NAV_MAX`
- Depends on: `include/dom_debug.h`, `include/download.h`, `include/ext_api.h`, `include/ext_host.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/gpu_proc.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`

## src/gl_wire.c
- Doc: blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id 1..MAX   z...
- Layer: utility
- Language: c
- Symbols:
  - `op_def` (struct, line 16)
  - `blob_kind` (enum, line 14)
  - `any_of` (function, line 105) `static int any_of(uint32_t v, const uint32_t *set, size_t n)`
  - `in_set` (function, line 112) `static int in_set(char k, uint32_t v)`
  - `arg_ok` (function, line 155) `static glw_status arg_ok(char k, uint32_t v)`
  - `rd32` (function, line 174) `static uint32_t rd32(const uint8_t *p)`
  - `wr32` (function, line 177) `static void wr32(uint8_t *p, uint32_t v)`
  - `glw_image_bytes` (function, line 181) `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)`
  - `glw_uniform_comps` (function, line 206) `uint32_t glw_uniform_comps(uint32_t kind)`
  - `glw_is_query` (function, line 211) `int glw_is_query(uint16_t op)`
  - `has_nul` (function, line 213) `static int has_nul(const uint8_t *b, uint32_t n)`
  - `blob_ok` (function, line 219) `static glw_status blob_ok(const glw_cmd *c)`
  - `glw_next` (function, line 245) `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)`
  - `glw_read_hdr` (function, line 280) `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)`
  - `glw_write_hdr` (function, line 291) `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)`
  - `glw_check` (function, line 295) `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)`
  - `grow` (function, line 311) `static int grow(uint8_t **buf, size_t *cap, size_t need)`
  - `glw_append` (function, line 322) `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                     ...`
  - `glw_reply_next` (function, line 343) `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)`
  - `glw_reply_append` (function, line 359) `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...`
  - `feedback` (function, line 115) `* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);`
  - `ANY` (macro, line 109) `#define ANY(v, ...)`
- Depends on: `include/gl_wire.h`

## src/gpu_exec.c
- Doc: canvas_storage: } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if...
- Layer: utility
- Language: c
- Symbols:
  - `ulocation` (struct, line 29)
  - `gctx` (struct, line 31)
  - `gpu_exec` (struct, line 44)
  - `loc` (type_alias, line 28) `typedef struct ulocation { GLint loc;`
  - `live` (type_alias, line 30) `typedef struct gctx { int live;`
  - `has_ext` (function, line 49) `static int has_ext(const char *list, const char *name)`
  - `gpu_exec_open` (function, line 57) `gpu_exec *gpu_exec_open(void)`
  - `ctx_free` (function, line 76) `static void ctx_free(gpu_exec *x, gctx *c)`
  - `gpu_exec_close` (function, line 88) `void gpu_exec_close(gpu_exec *x)`
  - `canvas_storage` (function, line 96) `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)`
  - `ctx_get` (function, line 123) `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)`
  - `raise_err` (function, line 154) `static void raise_err(gctx *c, GLenum e)`
  - `obj` (function, line 157) `static GLuint obj(gctx *c, int k, uint32_t id)`
  - `fbits` (function, line 163) `static float fbits(uint32_t v)`
  - `reply` (function, line 165) `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...`
  - `attribs_backed` (function, line 182) `static int attribs_backed(gctx *c)`
  - `elements_backed` (function, line 193) `static int elements_backed(gctx *c)`
  - `do_uniform` (function, line 200) `static void do_uniform(gctx *c, const glw_cmd *m)`
  - `name_of` (function, line 233) `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])`
  - `read_rgba` (function, line 239) `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)`
  - `present` (function, line 252) `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)`
  - `fbo_target_bind` (function, line 275) `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)`
  - `take_error` (function, line 286) `static GLenum take_error(gctx *c)`
  - `gpu_exec_run` (function, line 293) `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)`
  - `process` (function, line 3) `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...`
  - `_POSIX_C_SOURCE` (macro, line 15) `#define _POSIX_C_SOURCE`
  - `CREATE` (macro, line 308) `#define CREATE(KIND, GEN)`
  - `DELETE` (macro, line 310) `#define DELETE(KIND, DEL)`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`


Next: [KB_src_p8.md](KB_src_p8.md)
