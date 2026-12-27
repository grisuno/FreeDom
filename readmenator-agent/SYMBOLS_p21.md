# Symbols (page 21 of 42)
Previous: [SYMBOLS_p20.md](SYMBOLS_p20.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `host_byte` | function | `src/ext_prompt.c:73` | `static int host_byte(unsigned char c)` |
| `host_text` | function | `src/ext_prompt.c:78` | `static size_t host_text(const char *p, size_t n, char *out, size_t cap)` |
| `inside` | function | `src/ext_prompt.c:323` | `static int inside(chl_rect r, double x, double y)` |
| `line` | function | `src/ext_prompt.c:118` | `static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent)` |
| `more_row` | function | `src/ext_prompt.c:182` | `static int more_row(build *b, size_t n)` |
| `must` | function | `src/ext_prompt.c:173` | `static int must(build *b, const char *s)` |
| `permissions` | function | `src/ext_prompt.c:189` | `static int permissions(build *b, const char *perms, size_t left_out)` |
| `put` | function | `src/ext_prompt.c:55` | `static size_t put(char *out, size_t cap, const char *s, size_t n)` |
| `text` | function | `src/ext_prompt.c:151` | `static int text(build *b, xpr_font f, const char *s, int bullet)` |
| `xpr_armed` | function | `src/ext_prompt.c:334` | `int xpr_armed(uint64_t shown_ms, uint64_t now_ms)` |
| `xpr_build` | function | `src/ext_prompt.c:249` | `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,         ...` |
| `xpr_hit` | function | `src/ext_prompt.c:327` | `int xpr_hit(const xpr_panel *p, double x, double y)` |
| `xpr_permission_text` | function | `src/ext_prompt.c:98` | `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)` |
| `dup_n` | function | `src/fb_cmdline.c:10` | `static char *dup_n(const char *s, size_t n)` |
| `fbc_complete_pick` | function | `src/fb_cmdline.c:118` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,                     ...` |
| `fbc_complete_split` | function | `src/fb_cmdline.c:74` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)` |
| `fbc_filter_label` | function | `src/fb_cmdline.c:173` | `const char *fbc_filter_label(int filter)` |
| `fbc_filter_next` | function | `src/fb_cmdline.c:168` | `int fbc_filter_next(int filter)` |
| `fbc_filter_passes` | function | `src/fb_cmdline.c:159` | `int fbc_filter_passes(int filter, int level)` |
| `fbc_history_free` | function | `src/fb_cmdline.c:23` | `void fbc_history_free(fbc_history *h)` |
| `fbc_history_init` | function | `src/fb_cmdline.c:19` | `void fbc_history_init(fbc_history *h)` |
| `fbc_history_next` | function | `src/fb_cmdline.c:63` | `const char *fbc_history_next(fbc_history *h)` |
| `fbc_history_prev` | function | `src/fb_cmdline.c:53` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)` |
| `fbc_history_push` | function | `src/fb_cmdline.c:32` | `int fbc_history_push(fbc_history *h, const char *text, size_t len)` |
| `fbc_names_expr` | function | `src/fb_cmdline.c:95` | `size_t fbc_names_expr(const char *base, char *out, size_t cap)` |
| `path_char` | function | `src/fb_cmdline.c:70` | `static int path_char(char c)` |
| `digits` | function | `src/fb_panes.c:317` | `static int digits(const char *p, size_t n, size_t *i)` |
| `fbp_css_edit_expr` | function | `src/fb_panes.c:223` | `size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap)` |
| `fbp_css_line` | function | `src/fb_panes.c:204` | `fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len)` |
| `fbp_expr` | function | `src/fb_panes.c:234` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)` |
| `fbp_is_pane` | function | `src/fb_panes.c:169` | `int fbp_is_pane(int tab)` |
| `fbp_js_quote` | function | `src/fb_panes.c:200` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)` |
| `fbp_pick_expr` | function | `src/fb_panes.c:255` | `size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap)` |
| `fbp_pick_reply` | function | `src/fb_panes.c:285` | `int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap)` |
| `fbp_src_code` | function | `src/fb_panes.c:352` | `long fbp_src_code(const char *pane, long line)` |
| `fbp_src_line` | function | `src/fb_panes.c:326` | `int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len)` |
| `fbp_src_pick` | function | `src/fb_panes.c:361` | `int fbp_src_pick(const char *pane, long line)` |
| `fbp_tab_at` | function | `src/fb_panes.c:159` | `int fbp_tab_at(double px, double cell_w, double pad_cells)` |
| `fbp_tab_from_name` | function | `src/fb_panes.c:137` | `int fbp_tab_from_name(const char *name)` |
| `fbp_tab_label` | function | `src/fb_panes.c:126` | `const char *fbp_tab_label(int tab)` |
| `fbp_tab_span` | function | `src/fb_panes.c:150` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)` |
| `fbp_tab_wrap` | function | `src/fb_panes.c:144` | `int fbp_tab_wrap(int tab, int dir)` |
| `ieq` | function | `src/fb_panes.c:128` | `static int ieq(const char *a, const char *b)` |
| `pane_line` | function | `src/fb_panes.c:305` | `static const char *pane_line(const char *pane, long line, size_t *n)` |
| `quote` | function | `src/fb_panes.c:171` | `static size_t quote(const char *s, size_t n, size_t max, char *out, size_t cap)` |
| `read_int` | function | `src/fb_panes.c:269` | `static int read_int(const char **s, long max, int neg_ok, char end, long *out)` |
| `tab_ok` | function | `src/fb_panes.c:124` | `static int tab_ok(int tab)` |
| `_GNU_SOURCE` | macro | `src/file_grant.c:2` | `#define _GNU_SOURCE` |
| `clear_locked` | function | `src/file_grant.c:40` | `static void clear_locked(fg_set *s)` |
| `fg_add` | function | `src/file_grant.c:89` | `size_t fg_add(fg_set *s, const char *path, char *out, size_t cap)` |
| `fg_clear` | function | `src/file_grant.c:47` | `void fg_clear(fg_set *s)` |
| `fg_file` | struct | `src/file_grant.c:19` | `` |
| `fg_free` | function | `src/file_grant.c:54` | `void fg_free(fg_set *s)` |
| `fg_new` | function | `src/file_grant.c:34` | `fg_set *fg_new(void)` |
| `fg_read` | function | `src/file_grant.c:124` | `int fg_read(fg_set *s, const char *url, char **out, size_t *len)` |
| `fg_set` | struct | `src/file_grant.c:28` | `` |
| `new_token` | function | `src/file_grant.c:61` | `static int new_token(char out[FG_TOKEN_HEX + 1])` |
| `number` | function | `src/file_grant.c:110` | `static int number(const char **p, char end, uint64_t *v)` |
| `push` | function | `src/file_grant.c:76` | `static int push(fg_set *s, const fg_file *f)` |
| `token` | type_alias | `src/file_grant.c:18` | `typedef struct fg_file { char token[FG_TOKEN_HEX + 1];` |
| `BTN_H` | macro | `src/file_picker.c:23` | `#define BTN_H` |
| `BTN_W` | macro | `src/file_picker.c:22` | `#define BTN_W` |
| `FOOT_H` | macro | `src/file_picker.c:21` | `#define FOOT_H` |
| `GAP` | macro | `src/file_picker.c:20` | `#define GAP` |
| `MARGIN` | macro | `src/file_picker.c:15` | `#define MARGIN` |
| `MIN_ROWS` | macro | `src/file_picker.c:25` | `#define MIN_ROWS` |
| `MIN_W` | macro | `src/file_picker.c:24` | `#define MIN_W` |
| `PAD` | macro | `src/file_picker.c:16` | `#define PAD` |
| `PANEL_H` | macro | `src/file_picker.c:14` | `#define PANEL_H` |
| `PANEL_W` | macro | `src/file_picker.c:13` | `#define PANEL_W` |
| `PATH_H` | macro | `src/file_picker.c:18` | `#define PATH_H` |
| `PLACES_W` | macro | `src/file_picker.c:19` | `#define PLACES_W` |
| `TITLE_H` | macro | `src/file_picker.c:17` | `#define TITLE_H` |
| `blank` | function | `src/file_picker.c:61` | `static int blank(char c)` |
| `digit` | function | `src/file_picker.c:91` | `static int digit(char c)` |
| `fpk_accepts` | function | `src/file_picker.c:75` | `int fpk_accepts(const char *accept, const char *name)` |
| `fpk_build` | function | `src/file_picker.c:179` | `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l)` |
| `fpk_cmp` | function | `src/file_picker.c:114` | `int fpk_cmp(const fpk_entry *a, const fpk_entry *b)` |
| `fpk_hit` | function | `src/file_picker.c:209` | `fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index)` |
| `fpk_join` | function | `src/file_picker.c:120` | `int fpk_join(const char *dir, const char *name, char *out, size_t cap)` |
| `fpk_label` | function | `src/file_picker.c:146` | `size_t fpk_label(const char *name, char *out, size_t cap)` |
| `fpk_mime` | function | `src/file_picker.c:36` | `const char *fpk_mime(const char *name)` |
| `fpk_parent` | function | `src/file_picker.c:132` | `int fpk_parent(const char *path, char *out, size_t cap)` |
| `fpk_scroll` | function | `src/file_picker.c:229` | `size_t fpk_scroll(const fpk_layout *l, size_t first, long row)` |
| `fpk_size_text` | function | `src/file_picker.c:167` | `void fpk_size_text(uint64_t bytes, char *out, size_t cap)` |
| `fpk_type` | function | `src/file_picker.c:240` | `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len)` |
| `in_rect` | function | `src/file_picker.c:205` | `static int in_rect(const chl_rect *r, double x, double y)` |
| `low` | function | `src/file_picker.c:92` | `static int low(char c)` |
| `natural` | function | `src/file_picker.c:94` | `static int natural(const char *a, const char *b)` |
| `token_ok` | function | `src/file_picker.c:63` | `static int token_ok(const char *t, size_t n, const char *name)` |
| `FT_INVALID` | macro | `src/find_text.c:4` | `#define FT_INVALID` |
| `decode` | function | `src/find_text.c:40` | `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `ft_compile` | function | `src/find_text.c:59` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)` |
| `ft_fold` | function | `src/find_text.c:13` | `uint32_t ft_fold(uint32_t cp)` |
| `ft_search` | function | `src/find_text.c:127` | `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,              ...` |
| `ft_spans` | function | `src/find_text.c:158` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,                 f...` |
| `ft_step` | function | `src/find_text.c:180` | `long ft_step(long cur, size_t n, int dir)` |
| `is_ws` | function | `src/find_text.c:33` | `static int is_ws(uint32_t cp)` |
| `match_at` | function | `src/find_text.c:100` | `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,         ...` |
| `peek` | function | `src/find_text.c:92` | `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` |
| `piece_len` | function | `src/find_text.c:78` | `static size_t piece_len(const ft_piece *p)` |
| `settle` | function | `src/find_text.c:81` | `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` |
| `attr_of` | function | `src/flat_tree.c:49` | `static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len)` |
| `collect_slots` | function | `src/flat_tree.c:69` | `static int collect_slots(ft_moves *r, lxb_dom_node_t *host)` |
| `ft_move` | struct | `src/flat_tree.c:9` | `` |
| `ft_moves` | struct | `src/flat_tree.c:13` | `` |
| `ft_project` | function | `src/flat_tree.c:109` | `ft_moves *ft_project(lxb_dom_node_t *root)` |
| `ft_restore` | function | `src/flat_tree.c:124` | `void ft_restore(ft_moves *r)` |
| `grow` | function | `src/flat_tree.c:26` | `static int grow(void **p, size_t *cap, size_t need, size_t item)` |
| `is_slot` | function | `src/flat_tree.c:45` | `static int is_slot(const lxb_dom_node_t *n)` |
| `move_node` | function | `src/flat_tree.c:37` | `static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to)` |
| `project_host` | function | `src/flat_tree.c:84` | `static int project_host(ft_moves *r, lxb_dom_node_t *host)` |
| `slot_named` | function | `src/flat_tree.c:60` | `static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl)` |
| `walk_next` | function | `src/flat_tree.c:20` | `static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend)` |
| `FX_EPS` | macro | `src/flex_layout.c:17` | `#define FX_EPS` |
| `FX_MAX_ITEMS` | function | `src/flex_layout.c:5` | `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...` |
| `GL_FNV_SEED` | macro | `src/flex_layout.c:940` | `#define GL_FNV_SEED` |
| `area_line` | function | `src/flex_layout.c:1106` | `static int area_line(const fx_area_map *m, int col, unsigned h, int is_end, int implied)` |
| `area_token_is_null_cell` | function | `src/flex_layout.c:434` | `static int area_token_is_null_cell(const char *tok, size_t len)` |
| `float_pack_impl` | function | `src/flex_layout.c:557` | `static fx_status float_pack_impl(const double *width, const int *side, size_t n,                 ...` |
| `fx_abspos_static` | function | `src/flex_layout.c:1219` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,               ...` |
| `fx_auto_margins` | function | `src/flex_layout.c:708` | `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,                 ...` |
| `fx_auto_min_size` | function | `src/flex_layout.c:731` | `double fx_auto_min_size(double min_content, double basis, double author_min,                     ...` |
| `fx_autofill_count` | function | `src/flex_layout.c:154` | `size_t fx_autofill_count(double avail, double gap, double minw)` |
| `fx_col_free_split` | function | `src/flex_layout.c:1189` | `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,         ...` |
| `fx_column_place` | function | `src/flex_layout.c:829` | `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,             ...` |
| `fx_column_place_m` | function | `src/flex_layout.c:836` | `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,               ...` |
| `fx_cross_offset` | function | `src/flex_layout.c:897` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)` |
| `fx_flex_line` | function | `src/flex_layout.c:89` | `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,                 ...` |
| `fx_float_insets` | function | `src/flex_layout.c:602` | `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,                  ...` |
| `fx_float_pack` | function | `src/flex_layout.c:642` | `fx_status fx_float_pack(const double *width, const int *side, size_t n,                         d...` |
| `fx_float_pack_mq` | function | `src/flex_layout.c:664` | `fx_status fx_float_pack_mq(const double *width, const int *side,                            const...` |
| `fx_float_pack_wrap` | function | `src/flex_layout.c:647` | `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,                     ...` |
| `fx_grid_area_hash` | function | `src/flex_layout.c:410` | `unsigned fx_grid_area_hash(const char *name)` |
| `fx_grid_area_rect` | function | `src/flex_layout.c:515` | `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,                             int ...` |
| `fx_grid_area_side` | function | `src/flex_layout.c:1096` | `void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end)` |
| `fx_grid_areas_parse` | function | `src/flex_layout.c:440` | `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)` |
| `fx_grid_cell` | function | `src/flex_layout.c:696` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)` |
| `fx_grid_column_count` | function | `src/flex_layout.c:143` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items)` |
| `fx_grid_columns` | function | `src/flex_layout.c:138` | `fx_status fx_grid_columns(double avail, size_t ncols, double gap,                           doubl...` |
| `fx_grid_columns_minmax` | function | `src/flex_layout.c:198` | `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,                         ...` |
| `fx_grid_columns_weighted` | function | `src/flex_layout.c:164` | `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,                       ...` |
| `fx_grid_line_parse` | function | `src/flex_layout.c:1006` | `int fx_grid_line_parse(const char *v, int *start, int *end)` |
| `fx_grid_line_resolve` | function | `src/flex_layout.c:1147` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)` |
| `fx_grid_line_side` | function | `src/flex_layout.c:998` | `int fx_grid_line_side(const char *s, int *out)` |
| `fx_grid_names_resolve` | function | `src/flex_layout.c:1140` | `void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col,        ...` |
| `fx_grid_place_span` | function | `src/flex_layout.c:268` | `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,                       ...` |
| `fx_hypothetical` | function | `src/flex_layout.c:24` | `double fx_hypothetical(double basis, double min, double max)` |
| `fx_justify_name` | function | `src/flex_layout.c:816` | `const char *fx_justify_name(fx_justify j)` |
| `fx_line_names_parse` | function | `src/flex_layout.c:1077` | `void fx_line_names_parse(const char *tracks, fx_line_names *out)` |
| `fx_multicol_balance` | function | `src/flex_layout.c:785` | `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,                         ...` |
| `fx_multicol_used` | function | `src/flex_layout.c:748` | `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,                ...` |
| `gl_hash` | function | `src/flex_layout.c:945` | `static unsigned gl_hash(unsigned h, const char *p, const char *end)` |
| `gl_ident` | function | `src/flex_layout.c:955` | `static int gl_ident(const char *p, const char *end)` |
| `gl_int` | function | `src/flex_layout.c:926` | `static int gl_int(const char *p, const char *end, long cap, long *out)` |
| `gl_is_line` | function | `src/flex_layout.c:1025` | `static int gl_is_line(int v)` |
| `gl_is_span` | function | `src/flex_layout.c:1024` | `static int gl_is_span(int v)` |
| `gl_kw` | function | `src/flex_layout.c:916` | `static int gl_kw(const char *p, const char *end, const char *kw)` |
| `gl_lower` | function | `src/flex_layout.c:913` | `static int gl_lower(char c)` |
| `gl_side_range` | function | `src/flex_layout.c:971` | `static int gl_side_range(const char *p, const char *end, int *out)` |
| `gl_suffix` | function | `src/flex_layout.c:1091` | `static unsigned gl_suffix(unsigned h, int is_end)` |
| `gl_ws` | function | `src/flex_layout.c:909` | `static int gl_ws(char c)` |
| `name_line` | function | `src/flex_layout.c:1126` | `static int name_line(const fx_line_names *l, const fx_area_map *m, int col, int ntracks,         ...` |
| `names_find` | function | `src/flex_layout.c:1085` | `static int names_find(const fx_line_names *l, unsigned h)` |
| `names_walk` | function | `src/flex_layout.c:1028` | `static int names_walk(const char *p, const char *end, int depth, int *line, fx_line_names *o)` |
| `nn` | function | `src/flex_layout.c:20` | `static double nn(double v)` |
| `resolve_flexible` | function | `src/flex_layout.c:33` | `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)` |
| `TFHD_BASE_OFFSET` | macro | `src/fmp4.c:15` | `#define TFHD_BASE_OFFSET` |
| `TFHD_DESC_INDEX` | macro | `src/fmp4.c:16` | `#define TFHD_DESC_INDEX` |
| `TFHD_DURATION` | macro | `src/fmp4.c:17` | `#define TFHD_DURATION` |
| `TRUN_CTS` | macro | `src/fmp4.c:14` | `#define TRUN_CTS` |
| `TRUN_DATA_OFFSET` | macro | `src/fmp4.c:9` | `#define TRUN_DATA_OFFSET` |
| `TRUN_DURATION` | macro | `src/fmp4.c:11` | `#define TRUN_DURATION` |
| `TRUN_FIRST_FLAGS` | macro | `src/fmp4.c:10` | `#define TRUN_FIRST_FLAGS` |
| `TRUN_FLAGS` | macro | `src/fmp4.c:13` | `#define TRUN_FLAGS` |
| `TRUN_SIZE` | macro | `src/fmp4.c:12` | `#define TRUN_SIZE` |
| `US_PER_S` | macro | `src/fmp4.c:8` | `#define US_PER_S` |
| `add_ok` | function | `src/fmp4.c:151` | `static int add_ok(int64_t a, int64_t b, int64_t *out)` |
| `be32` | function | `src/fmp4.c:19` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/fmp4.c:22` | `static uint64_t be64(const uint8_t *p)` |
| `box` | struct | `src/fmp4.c:25` | `` |
| `box_at` | function | `src/fmp4.c:29` | `static int box_at(const uint8_t *p, size_t n, box *b)` |
| `boxes` | type_alias | `src/fmp4.c:56` | `typedef struct walk { int boxes;` |
| `elst` | function | `src/fmp4.c:92` | `static void elst(f4_track *t, const box *b)` |
| `f4_next` | function | `src/fmp4.c:244` | `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)` |
| `flags24` | function | `src/fmp4.c:23` | `static uint32_t flags24(const uint8_t *p)` |
| `hi` | type_alias | `src/fmp4.c:149` | `typedef struct span { int64_t dts, lo, hi;` |
| `is` | function | `src/fmp4.c:46` | `static int is(const box *b, const char *t)` |
| `mdhd` | function | `src/fmp4.c:85` | `static void mdhd(f4_track *t, const box *b)` |
| `media` | function | `src/fmp4.c:231` | `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)` |
| `mehd` | function | `src/fmp4.c:69` | `static void mehd(walk *wk, const box *b)` |
| `moov_walk` | function | `src/fmp4.c:108` | `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...` |
| `mvhd` | function | `src/fmp4.c:59` | `static void mvhd(walk *wk, const box *b)` |
| `span` | struct | `src/fmp4.c:149` | `` |
| `tkhd` | function | `src/fmp4.c:77` | `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)` |
| `to_us` | function | `src/fmp4.c:49` | `static int to_us(int64_t v, uint32_t timescale, int64_t *out)` |
| `track_by_id` | function | `src/fmp4.c:102` | `static f4_track *track_by_id(f4_init *in, uint32_t id)` |
| `traf` | function | `src/fmp4.c:194` | `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)` |
| `trun` | function | `src/fmp4.c:157` | `static int trun(span *s, const box *b, uint32_t dflt)` |
| `walk` | struct | `src/fmp4.c:57` | `` |
| `boundary_len` | function | `src/form.c:231` | `static int boundary_len(const char *s, size_t n)` |
| `clean_action` | function | `src/form.c:77` | `static int clean_action(const char *action, char *out, size_t outsz)` |
| `copy_fit` | function | `src/form.c:68` | `static int copy_fit(char *dst, size_t dstsz, const char *src)` |
| `enc_component` | function | `src/form.c:27` | `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` |
| `fm_build` | function | `src/form.c:122` | `fm_status fm_build(const char *base, const char *action, fm_method method,                    con...` |
| `fm_encode` | function | `src/form.c:45` | `fm_status fm_encode(const fm_field *fields, size_t n,                     char *out, size_t outsz...` |
| `fm_multipart` | function | `src/form.c:244` | `fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *...` |
| `fm_multipart_type` | function | `src/form.c:280` | `fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)` |
| `mp_buf` | struct | `src/form.c:198` | `` |
| `mp_put` | function | `src/form.c:200` | `static void mp_put(mp_buf *b, const char *s, size_t n)` |
| `mp_str` | function | `src/form.c:215` | `static void mp_str(mp_buf *b, const char *s)` |
| `mp_text` | function | `src/form.c:218` | `static void mp_text(mp_buf *b, const char *s, int quoted)` |
| `mp_type` | function | `src/form.c:238` | `static const char *mp_type(const char *t)` |
| `put_char` | function | `src/form.c:19` | `static int put_char(char *out, size_t outsz, size_t *pos, char c)` |
| `resolve_target` | function | `src/form.c:103` | `static fm_block_reason resolve_target(const char *base, const char *act,                         ...` |
| `strip_query` | function | `src/form.c:95` | `static void strip_query(char *url)` |
| `fbk_add` | function | `src/frame_broker.c:67` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)` |
| `fbk_init` | function | `src/frame_broker.c:54` | `int fbk_init(fbk_table *t, const char *top_url)` |
| `fbk_origin` | function | `src/frame_broker.c:108` | `const char *fbk_origin(const fbk_table *t, int id)` |
| `fbk_origin_of` | function | `src/frame_broker.c:15` | `int fbk_origin_of(const char *url, char *out, size_t cap)` |
| `fbk_remove` | function | `src/frame_broker.c:92` | `void fbk_remove(fbk_table *t, int id)` |
| `fbk_route` | function | `src/frame_broker.c:122` | `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,                      ...` |
| `fbk_serial` | function | `src/frame_broker.c:104` | `int fbk_serial(const fbk_table *t, int id)` |
| `fbk_set_url` | function | `src/frame_broker.c:87` | `int fbk_set_url(fbk_table *t, int id, const char *url)` |
| `fbk_target_admits` | function | `src/frame_broker.c:112` | `int fbk_target_admits(const char *target, const char *snd, const char *recv)` |
| `host_char_ok` | function | `src/frame_broker.c:11` | `static int host_char_ok(char c)` |
| `lc` | function | `src/frame_broker.c:9` | `static char lc(char c)` |
| `live` | function | `src/frame_broker.c:63` | `static int live(const fbk_table *t, int id)` |
| `FC_DEFAULT_INTERVAL_MS` | macro | `src/frame_clock.c:8` | `#define FC_DEFAULT_INTERVAL_MS` |
| `fc_interval_ms` | function | `src/frame_clock.c:26` | `int fc_interval_ms(const fc_clock *c)` |
| `fc_needs_tick` | function | `src/frame_clock.c:21` | `int fc_needs_tick(const fc_clock *c)` |
| `fc_set_active` | function | `src/frame_clock.c:16` | `void fc_set_active(fc_clock *c, int active)` |
| `FH_MAX_NAVS` | macro | `src/frame_host.c:128` | `#define FH_MAX_NAVS` |
| `FH_SERIAL_BASE` | macro | `src/frame_host.c:124` | `#define FH_SERIAL_BASE` |
| `FH_SRCDOC` | macro | `src/frame_host.c:126` | `#define FH_SRCDOC` |
| `_POSIX_C_SOURCE` | macro | `src/frame_host.c:1` | `#define _POSIX_C_SOURCE` |
| `apply_ops` | function | `src/frame_host.c:859` | `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)` |
| `collect_jobs` | function | `src/frame_host.c:752` | `static int collect_jobs(fh_host *h)` |
| `deliver_to` | function | `src/frame_host.c:495` | `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);` |
| `embed_ok` | function | `src/frame_host.c:297` | `static int embed_ok(const fh_job *j, const char *hdrs, const char *csp)` |
| `fh_apply_top` | function | `src/frame_host.c:911` | `void fh_apply_top(fh_host *h, const tab_page *page)` |
| `fh_console` | function | `src/frame_host.c:1012` | `const fb_buffer *fh_console(const fh_host *h)` |
| `fh_count` | function | `src/frame_host.c:480` | `int fh_count(const fh_host *h)` |
| `fh_doc` | struct | `src/frame_host.c:321` | `` |
| `fh_engine_at` | function | `src/frame_host.c:1022` | `void *fh_engine_at(const fh_host *h, int i)` |
| `fh_frame_csp` | function | `src/frame_host.c:1031` | `const char *fh_frame_csp(const fh_host *h, const char *url)` |
| `fh_frame_engine` | function | `src/frame_host.c:1026` | `void *fh_frame_engine(const fh_host *h, const char *url)` |
| `fh_frame_uid` | function | `src/frame_host.c:1057` | `uint32_t fh_frame_uid(const fh_host *h, const char *url)` |
| `fh_frame_video` | function | `src/frame_host.c:1036` | `const char *fh_frame_video(const fh_host *h, const char *url)` |
| `fh_frame_view` | function | `src/frame_host.c:1014` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)` |
| `fh_free` | function | `src/frame_host.c:463` | `void fh_free(fh_host *h)` |
| `fh_generation` | function | `src/frame_host.c:1010` | `unsigned fh_generation(const fh_host *h)` |
| `fh_host` | struct | `src/frame_host.c:95` | `` |
| `fh_job` | struct | `src/frame_host.c:31` | `` |
| `fh_name_url` | function | `src/frame_host.c:634` | `const char *fh_name_url(const char *name)` |
| `fh_new` | function | `src/frame_host.c:203` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,                 fh_top_...` |
| `fh_set_async` | function | `src/frame_host.c:768` | `void fh_set_async(fh_host *h, int on)` |
| `fh_set_cookie_jar` | function | `src/frame_host.c:232` | `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)` |
| `fh_set_extensions` | function | `src/frame_host.c:228` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s)` |
| `fh_set_geometry` | function | `src/frame_host.c:955` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)` |
| `fh_set_layout` | function | `src/frame_host.c:234` | `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx)` |
| `fh_set_media_decoder` | function | `src/frame_host.c:244` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm)` |
| `fh_set_media_engine` | function | `src/frame_host.c:250` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)` |
| `fh_set_policy` | function | `src/frame_host.c:217` | `int fh_set_policy(fh_host *h, const char *csp, int rpolicy)` |
| `fh_set_port_hook` | function | `src/frame_host.c:1118` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)` |
| `fh_set_text` | function | `src/frame_host.c:240` | `void fh_set_text(fh_host *h, tab_text_fn fn)` |
| `fh_set_window_hooks` | function | `src/frame_host.c:1043` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)` |
| `fh_slot` | struct | `src/frame_host.c:67` | `` |
| `fh_tick` | function | `src/frame_host.c:989` | `int fh_tick(fh_host *h, int elapsed_ms)` |
| `fh_window_busy` | function | `src/frame_host.c:1125` | `int fh_window_busy(fh_host *h, uint32_t uid)` |
| `fh_window_click` | function | `src/frame_host.c:1072` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)` |
| `fh_window_click_at` | function | `src/frame_host.c:1076` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)` |
| `fh_window_event` | function | `src/frame_host.c:1130` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)` |
| `fh_window_key` | function | `src/frame_host.c:1103` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)` |
| `fh_window_mouse` | function | `src/frame_host.c:1089` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,               ...` |
| `fh_window_tab` | function | `src/frame_host.c:1067` | `tab *fh_window_tab(const fh_host *h, uint32_t uid)` |
| `fh_window_uids` | function | `src/frame_host.c:487` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)` |
| `fh_window_url` | function | `src/frame_host.c:1062` | `const char *fh_window_url(const fh_host *h, uint32_t uid)` |
| `find_child` | function | `src/frame_host.c:628` | `static int find_child(const fh_host *h, int parent, int token)` |
| `frame_apart` | function | `src/frame_host.c:677` | `static int frame_apart(const fh_host *h, int id)` |
| `frame_leaves` | function | `src/frame_host.c:510` | `static void frame_leaves(fh_host *h, int id)` |
| `frame_name` | function | `src/frame_host.c:662` | `static char *frame_name(const fh_host *h, int id, const char *url)` |
| `frame_names` | function | `src/frame_host.c:576` | `static char *frame_names(const fh_host *h, int id)` |
| `frame_origin_url` | function | `src/frame_host.c:523` | `static const char *frame_origin_url(unsigned keeps, const char *url)` |
| `frame_result` | function | `src/frame_host.c:173` | `static void frame_result(fh_host *h, int id, tab_page *pg)` |
| `frame_wants` | function | `src/frame_host.c:133` | `static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl)` |
| `integrate` | function | `src/frame_host.c:529` | `static void integrate(fh_host *h, fh_job *j)` |
| `job_abandon` | function | `src/frame_host.c:431` | `static void job_abandon(fh_job *j)` |
| `job_destroy` | function | `src/frame_host.c:279` | `static void job_destroy(fh_job *j)` |
| `job_fetch` | function | `src/frame_host.c:342` | `static int job_fetch(fh_job *j, fh_doc *d)` |
| `job_layout` | function | `src/frame_host.c:306` | `static int job_layout(void *ctx, const pv_view *view, jg_table *out)` |
| `job_main` | function | `src/frame_host.c:419` | `static void *job_main(void *arg)` |
| `job_run` | function | `src/frame_host.c:378` | `static void job_run(fh_job *j)` |
| `job_viewport` | function | `src/frame_host.c:312` | `static void job_viewport(fh_job *j)` |
| `job_written` | function | `src/frame_host.c:329` | `static int job_written(fh_job *j, fh_doc *d)` |
| `load_frame` | function | `src/frame_host.c:686` | `static void load_frame(fh_host *h, int id, const char *url, const char *body, const char *doc, co...` |
| `mu` | type_alias | `src/frame_host.c:31` | `typedef struct fh_job { pthread_mutex_t mu;` |
| `names_changed` | function | `src/frame_host.c:603` | `static void names_changed(fh_host *h)` |
| `post_op` | function | `src/frame_host.c:801` | `static void post_op(fh_host *h, int from, const tab_ws_op *op)` |
| `reap` | function | `src/frame_host.c:443` | `static void reap(fh_host *h)` |
| `sandbox_page` | function | `src/frame_host.c:167` | `static void sandbox_page(unsigned keeps, tab_page *pg)` |
| `settle_frame` | function | `src/frame_host.c:192` | `static void settle_frame(fh_host *h, int id)` |
| `slot_close_engine` | function | `src/frame_host.c:257` | `static void slot_close_engine(fh_host *h, fh_slot *sl)` |
| `slot_named` | function | `src/frame_host.c:641` | `static int slot_named(const fh_host *h, const char *name)` |
| `slot_of_uid` | function | `src/frame_host.c:1050` | `static int slot_of_uid(const fh_host *h, uint32_t uid)` |
| `slot_release_view` | function | `src/frame_host.c:262` | `static void slot_release_view(fh_slot *sl)` |
| `start_nav` | function | `src/frame_host.c:977` | `static int start_nav(fh_host *h, int i)` |
| `sync_names` | function | `src/frame_host.c:607` | `static void sync_names(fh_host *h, int id)` |
| `thread` | function | `src/frame_host.c:29` | `* thread (fh_set_async);` |
| `tick_frame` | function | `src/frame_host.c:919` | `static int tick_frame(fh_host *h, int i, int elapsed_ms)` |
| `token_seen_by` | function | `src/frame_host.c:774` | `static int token_seen_by(const fh_host *h, int dest, int from)` |
| `uid_of` | function | `src/frame_host.c:780` | `static uint32_t uid_of(const fh_host *h, int id)` |
| `frp_embed_ok` | function | `src/frame_policy.c:47` | `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestor...` |
| `frp_sandbox` | function | `src/frame_policy.c:55` | `unsigned frp_sandbox(const char *tokens, size_t n)` |
| `frp_sandbox_csp` | function | `src/frame_policy.c:70` | `unsigned frp_sandbox_csp(const char *csp)` |
| `same_text` | function | `src/frame_policy.c:15` | `static int same_text(span a, span b)` |
| `trim` | function | `src/frame_policy.c:9` | `static span trim(span s)` |
| `xfo_ok` | function | `src/frame_policy.c:23` | `static int xfo_ok(const char *hdrs, const char *self, const char *const *up, size_t n)` |
| `fb_buffer_at` | function | `src/freebug.c:105` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)` |
| `fb_buffer_count` | function | `src/freebug.c:101` | `size_t fb_buffer_count(const fb_buffer *b)` |
| `fb_buffer_free` | function | `src/freebug.c:91` | `void fb_buffer_free(fb_buffer *b)` |
| `fb_buffer_init` | function | `src/freebug.c:15` | `void fb_buffer_init(fb_buffer *b)` |
| `fb_buffer_push` | function | `src/freebug.c:19` | `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)` |
| `fb_buffer_push_loc` | function | `src/freebug.c:23` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,                    ...` |
| `fb_buffer_reset` | function | `src/freebug.c:78` | `void fb_buffer_reset(fb_buffer *b)` |
| `fb_level_name` | function | `src/freebug.c:110` | `const char *fb_level_name(int level)` |
| `whole` | function | `src/freebug.c:5` | `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);` |
| `BLOCKED` | function | `src/freedom.c:1172` | `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);` |
| `CSS_DROPS_REPORT_MAX` | macro | `src/freedom.c:186` | `#define CSS_DROPS_REPORT_MAX` |
| `EXIT_ERROR` | macro | `src/freedom.c:63` | `#define EXIT_ERROR` |
| `EXIT_OK` | macro | `src/freedom.c:62` | `#define EXIT_OK` |
| `EXIT_USAGE` | macro | `src/freedom.c:64` | `#define EXIT_USAGE` |
| `HL_FONT_MAX_BYTES` | macro | `src/freedom.c:693` | `#define HL_FONT_MAX_BYTES` |
| `HL_FONT_MAX_SHEETS` | macro | `src/freedom.c:692` | `#define HL_FONT_MAX_SHEETS` |
| `HL_JS_NAV_MAX` | macro | `src/freedom.c:1125` | `#define HL_JS_NAV_MAX` |
| `_DEFAULT_SOURCE` | macro | `src/freedom.c:10` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/freedom.c:9` | `#define _POSIX_C_SOURCE` |
| `apply_as_gui` | function | `src/freedom.c:304` | `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)` |
| `apply_identity` | function | `src/freedom.c:299` | `static void apply_identity(sf_config *cfg)` |
| `elsewhere` | function | `src/freedom.c:1229` | `* page whose script immediately forwards elsewhere (e.g. a search engine's  * JS-capability inter...` |
| `fetch_and_render_one` | function | `src/freedom.c:1129` | `static int fetch_and_render_one(const char *url, char **out_nav)` |
| `first` | function | `src/freedom.c:905` | `* always cleared first (fetch_and_render may paint several pages per      * process). A NULL top_...` |
| `gets` | function | `src/freedom.c:512` | `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...` |
| `headless_fetch` | function | `src/freedom.c:640` | `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...` |
| `headless_fetch_hop` | function | `src/freedom.c:516` | `static int headless_fetch_hop(void *ctx, const char *method, const char *url,                    ...` |
| `headless_hop` | struct | `src/freedom.c:491` | `` |
| `headless_hop_ends` | function | `src/freedom.c:493` | `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...` |
| `headless_load_hosts` | function | `src/freedom.c:277` | `static void headless_load_hosts(void)` |
| `hl_css_sink` | function | `src/freedom.c:717` | `static void hl_css_sink(void *vctx, const char *url,                         const char *body, si...` |
| `hl_font_fetch` | function | `src/freedom.c:756` | `static int hl_font_fetch(void *vctx, const char *url,                          int *out_status, c...` |
| `hl_font_stash` | struct | `src/freedom.c:695` | `` |
| `hl_font_stash_free` | function | `src/freedom.c:704` | `static void hl_font_stash_free(hl_font_stash *s)` |
| `hl_frame_top_msg` | function | `src/freedom.c:231` | `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `hl_frames` | struct | `src/freedom.c:226` | `` |
| `hl_layout` | struct | `src/freedom.c:765` | `` |
| `hl_measure` | function | `src/freedom.c:768` | `static int hl_measure(void *ctx, const pv_view *view, jg_table *out)` |
| `is_blank_text` | function | `src/freedom.c:342` | `static int is_blank_text(const char *s)` |
| `is_http_url` | function | `src/freedom.c:100` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `src/freedom.c:96` | `static int is_https_url(const char *s)` |
| `is_overlay_http` | function | `src/freedom.c:105` | `static int is_overlay_http(const char *s)` |
| `main` | function | `src/freedom.c:1502` | `int main(int argc, char **argv)` |
| `now_us` | function | `src/freedom.c:161` | `static uint64_t now_us(void)` |
| `only` | function | `src/freedom.c:972` | `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...` |
| `parent` | function | `src/freedom.c:1255` | `* gated by the parent (ln_resolve: a local target stays under the document's  * directory, a remo...` |
| `pool` | function | `src/freedom.c:891` | `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...` |
| `print_console` | function | `src/freedom.c:444` | `static void print_console(const fb_buffer *log)` |
| `print_css_drops` | function | `src/freedom.c:658` | `static void print_css_drops(const char *html, size_t len)` |
| `print_doc` | function | `src/freedom.c:355` | `static void print_doc(const rd_doc *doc)` |
| `print_dom` | function | `src/freedom.c:461` | `static void print_dom(const rd_doc *doc)` |
| `print_dom_css` | function | `src/freedom.c:476` | `static void print_dom_css(const rd_doc *doc)` |
| `print_usage` | function | `src/freedom.c:66` | `static void print_usage(FILE *fp, const char *prog)` |
| `read_file` | function | `src/freedom.c:259` | `static char *read_file(const char *path, size_t *out_len)` |
| `render_page` | function | `src/freedom.c:803` | `static int render_page(const char *html, size_t len, const char *top_url,                        ...` |
| `run_dump_video` | function | `src/freedom.c:1434` | `static int run_dump_video(const char *url)` |
| `run_ext_backgrounds` | function | `src/freedom.c:1455` | `static int run_ext_backgrounds(long ms)` |
| `run_headless` | function | `src/freedom.c:1298` | `static int run_headless(const char *target)` |
| `sf_reason` | function | `src/freedom.c:1103` | `static const char *sf_reason(sf_status ss)` |
| `timings_dump` | function | `src/freedom.c:175` | `static void timings_dump(void)` |
| `timings_enabled` | function | `src/freedom.c:171` | `static int timings_enabled(void)` |
| `timings_ensure_init` | function | `src/freedom.c:167` | `static void timings_ensure_init(void)` |
| `user_impersonate_enabled` | function | `src/freedom.c:252` | `static int user_impersonate_enabled(void)` |
| `video_fetch_with_fallback` | function | `src/freedom.c:1335` | `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,                      ...` |
| `wc` | type_alias | `src/freedom.c:764` | `typedef struct hl_layout { wc_caps wc;` |
| `ANY` | macro | `src/gl_wire.c:158` | `#define ANY(v, ...)` |
| `any_of` | function | `src/gl_wire.c:154` | `static int any_of(uint32_t v, const uint32_t *set, size_t n)` |
| `arg_ok` | function | `src/gl_wire.c:243` | `static glw_status arg_ok(char k, uint32_t v)` |
| `blob_kind` | enum | `src/gl_wire.c:16` | `` |
| `blob_ok` | function | `src/gl_wire.c:335` | `static glw_status blob_ok(const glw_cmd *c)` |
| `glw_append` | function | `src/gl_wire.c:447` | `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,                      ...` |
| `glw_check` | function | `src/gl_wire.c:420` | `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)` |
| `glw_image_bytes` | function | `src/gl_wire.c:275` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)` |
| `glw_is_query` | function | `src/gl_wire.c:315` | `int glw_is_query(uint16_t op)` |
| `glw_next` | function | `src/gl_wire.c:369` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)` |
| `glw_read_hdr` | function | `src/gl_wire.c:405` | `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)` |
| `glw_reply_append` | function | `src/gl_wire.c:484` | `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...` |
| `glw_reply_next` | function | `src/gl_wire.c:468` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)` |
| `glw_sized_format` | function | `src/gl_wire.c:181` | `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type)` |
| `glw_uniform_comps` | function | `src/gl_wire.c:310` | `uint32_t glw_uniform_comps(uint32_t kind)` |
| `glw_volume_bytes` | function | `src/gl_wire.c:303` | `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type)` |
| `glw_write_hdr` | function | `src/gl_wire.c:416` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)` |
| `grow` | function | `src/gl_wire.c:436` | `static int grow(uint8_t **buf, size_t *cap, size_t need)` |
| `has_nul` | function | `src/gl_wire.c:317` | `static int has_nul(const uint8_t *b, uint32_t n)` |
| `in_set` | function | `src/gl_wire.c:191` | `static int in_set(char k, uint32_t v)` |
| `names_ok` | function | `src/gl_wire.c:323` | `static int names_ok(const uint8_t *b, uint32_t n, uint32_t count)` |
| `op_def` | struct | `src/gl_wire.c:18` | `` |
| `rd32` | function | `src/gl_wire.c:268` | `static uint32_t rd32(const uint8_t *p)` |
| `wr32` | function | `src/gl_wire.c:271` | `static void wr32(uint8_t *p, uint32_t v)` |
| `CREATE` | macro | `src/gpu_exec.c:553` | `#define CREATE(KIND, GEN)` |
| `DELETE` | macro | `src/gpu_exec.c:555` | `#define DELETE(KIND, DEL)` |
| `TFB_BUFFERS` | macro | `src/gpu_exec.c:33` | `#define TFB_BUFFERS` |
| `_POSIX_C_SOURCE` | macro | `src/gpu_exec.c:19` | `#define _POSIX_C_SOURCE` |
| `attribs_backed` | function | `src/gpu_exec.c:243` | `static int attribs_backed(gctx *c)` |
| `blocks_backed` | function | `src/gpu_exec.c:262` | `static int blocks_backed(gctx *c)` |
| `bound_buffer` | function | `src/gpu_exec.c:275` | `static GLuint bound_buffer(GLenum target)` |
| `bound_texture` | function | `src/gpu_exec.c:346` | `static uint32_t bound_texture(const gctx *c, GLenum target)` |
| `canvas_storage` | function | `src/gpu_exec.c:156` | `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)` |
| `captured` | function | `src/gpu_exec.c:286` | `static int captured(const gctx *c, GLuint buf)` |
| `clip_axis` | function | `src/gpu_exec.c:411` | `static int clip_axis(int32_t *src, uint32_t *dst, uint32_t *len, uint32_t side)` |
| `copy_tex` | function | `src/gpu_exec.c:421` | `static void copy_tex(gctx *c, GLenum target, uint32_t level, uint32_t dx, uint32_t dy, uint32_t d...` |
| `ctx_free` | function | `src/gpu_exec.c:84` | `static void ctx_free(gpu_exec *x, gctx *c)` |
| `ctx_get` | function | `src/gpu_exec.c:181` | `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)` |
| `do_uniform` | function | `src/gpu_exec.c:439` | `static void do_uniform(gctx *c, const glw_cmd *m)` |
| `drawable` | function | `src/gpu_exec.c:320` | `static int drawable(gctx *c)` |
| `elements_backed` | function | `src/gpu_exec.c:254` | `static int elements_backed(gctx *c)` |
| `fbits` | function | `src/gpu_exec.c:224` | `static float fbits(uint32_t v)` |
| `fbo_target_bind` | function | `src/gpu_exec.c:520` | `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)` |
| `feedback_apart` | function | `src/gpu_exec.c:299` | `static int feedback_apart(gctx *c)` |
| `gctx` | struct | `src/gpu_exec.c:37` | `` |
| `gpu_exec` | struct | `src/gpu_exec.c:52` | `` |
| `gpu_exec_close` | function | `src/gpu_exec.c:96` | `void gpu_exec_close(gpu_exec *x)` |
| `gpu_exec_open` | function | `src/gpu_exec.c:65` | `gpu_exec *gpu_exec_open(void)` |
| `gpu_exec_run` | function | `src/gpu_exec.c:538` | `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)` |
| `has_ext` | function | `src/gpu_exec.c:57` | `static int has_ext(const char *list, const char *name)` |
| `integer_format` | function | `src/gpu_exec.c:129` | `static int integer_format(GLenum f)` |
| `live` | type_alias | `src/gpu_exec.c:36` | `typedef struct gctx { int live;` |
| `loc` | type_alias | `src/gpu_exec.c:34` | `typedef struct ulocation { GLint loc;` |
| `mip` | function | `src/gpu_exec.c:359` | `static uint32_t mip(uint32_t side, uint32_t level)` |
| `name_of` | function | `src/gpu_exec.c:478` | `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])` |
| `note_size` | function | `src/gpu_exec.c:354` | `static void note_size(gctx *c, GLenum target, uint32_t level, uint32_t w, uint32_t h)` |
| `obj` | function | `src/gpu_exec.c:218` | `static GLuint obj(gctx *c, int k, uint32_t id)` |
| `present` | function | `src/gpu_exec.c:497` | `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)` |
| `process` | function | `src/gpu_exec.c:3` | `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...` |
| `raise_err` | function | `src/gpu_exec.c:215` | `static void raise_err(gctx *c, GLenum e)` |
| `read_buffer` | function | `src/gpu_exec.c:331` | `static uint8_t *read_buffer(gctx *c, GLenum target, uint32_t off, uint32_t size)` |
| `read_rgba` | function | `src/gpu_exec.c:484` | `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)` |
| `read_size` | function | `src/gpu_exec.c:381` | `static int read_size(const gctx *c, uint32_t *w, uint32_t *h)` |
| `reply` | function | `src/gpu_exec.c:226` | `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...` |
| `set_varyings` | function | `src/gpu_exec.c:323` | `static void set_varyings(GLuint p, const glw_cmd *m)` |
| `take_error` | function | `src/gpu_exec.c:531` | `static GLenum take_error(gctx *c)` |
| `ulocation` | struct | `src/gpu_exec.c:35` | `` |
| `upload_pair` | function | `src/gpu_exec.c:432` | `static int upload_pair(uint32_t ifmt, uint32_t *f, uint32_t *t)` |
| `zero_attached` | function | `src/gpu_exec.c:104` | `static void zero_attached(GLbitfield mask, int integer)` |
| `zero_renderbuffer` | function | `src/gpu_exec.c:134` | `static void zero_renderbuffer(GLenum f)` |
| `zero_storage` | function | `src/gpu_exec.c:362` | `static void zero_storage(gctx *c, GLenum target, uint32_t levels, uint32_t ifmt, uint32_t w, uint...` |
| `_GNU_SOURCE` | macro | `src/gpu_proc.c:6` | `#define _GNU_SOURCE` |
| `confine` | function | `src/gpu_proc.c:52` | `static int confine(void)` |
| `denylist` | function | `src/gpu_proc.c:55` | `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();` |
| `gpu_client` | struct | `src/gpu_proc.c:108` | `` |
| `gpu_client_exec` | function | `src/gpu_proc.c:199` | `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,                     ...` |
| `gpu_client_free` | function | `src/gpu_proc.c:140` | `void gpu_client_free(gpu_client *g)` |
| `gpu_client_new` | function | `src/gpu_proc.c:115` | `gpu_client *gpu_client_new(const char *exe)` |
| `gpu_client_reset` | function | `src/gpu_proc.c:128` | `void gpu_client_reset(gpu_client *g)` |
| `gpu_proc_main` | function | `src/gpu_proc.c:75` | `void gpu_proc_main(int in_fd, int out_fd)` |
| `now_ms` | function | `src/gpu_proc.c:174` | `static int64_t now_ms(void)` |
| `rd_all` | function | `src/gpu_proc.c:35` | `static int rd_all(int fd, void *b, size_t n)` |
| `rd_deadline` | function | `src/gpu_proc.c:181` | `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)` |
| `spawn` | function | `src/gpu_proc.c:147` | `static int spawn(gpu_client *g)` |
| `wr_all` | function | `src/gpu_proc.c:24` | `static int wr_all(int fd, const void *b, size_t n)` |
| `GTK_EPS` | macro | `src/grid_tracks.c:6` | `#define GTK_EPS` |
| `GTK_INF` | macro | `src/grid_tracks.c:5` | `#define GTK_INF` |
| `fr_size` | function | `src/grid_tracks.c:113` | `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)` |
| `grow_to_limits` | function | `src/grid_tracks.c:131` | `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)` |
| `gtk_columns` | function | `src/grid_tracks.c:147` | `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,                    cons...` |
| `gtk_needs` | function | `src/grid_tracks.c:57` | `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...` |
| `gtk_track` | struct | `src/grid_tracks.c:10` | `` |
| `hi` | type_alias | `src/grid_tracks.c:9` | `typedef struct gtk_track { size_kind lo, hi;` |
| `min_ask` | function | `src/grid_tracks.c:66` | `static double min_ask(const gtk_item *it, size_kind lo)` |
| `size_kind` | enum | `src/grid_tracks.c:8` | `` |
| `span_of` | function | `src/grid_tracks.c:72` | `static size_t span_of(const gtk_item *it, size_t ncols)` |
| `spanning_item` | function | `src/grid_tracks.c:80` | `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,         ...` |
| `track_of` | function | `src/grid_tracks.c:15` | `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,        ...` |
| `track_reads` | function | `src/grid_tracks.c:49` | `static unsigned track_reads(gtk_mode mode, gtk_track t)` |
| `gi_build` | function | `src/group_index.c:10` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)` |
| `key_ok` | function | `src/group_index.c:6` | `static int key_ok(int k, size_t nkeys)` |
| `IN` | macro | `src/header_ops.c:20` | `#define IN(l, name, len)` |
| `ho_add` | function | `src/header_ops.c:44` | `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,          ...` |
| `ho_allowed` | function | `src/header_ops.c:32` | `int ho_allowed(ho_side side, char op, const char *name, size_t len)` |
| `ho_apply` | function | `src/header_ops.c:118` | `char *ho_apply(const char *lines, const char *block)` |
| `ho_cors_admits` | function | `src/header_ops.c:175` | `int ho_cors_admits(const char *lines, const char *origin)` |
| `ho_merge` | function | `src/header_ops.c:89` | `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)` |
| `ho_next` | function | `src/header_ops.c:67` | `int ho_next(const char **p, ho_op *out)` |
| `ho_removes` | function | `src/header_ops.c:83` | `int ho_removes(const char *block, const char *name)` |
| `ho_value` | function | `src/header_ops.c:158` | `long ho_value(const char *lines, const char *name, char *out, size_t cap)` |

Next: [SYMBOLS_p22.md](SYMBOLS_p22.md)
