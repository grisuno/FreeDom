# Subsystem: src (page 8 of 22)
Previous: [KB_src_p7.md](KB_src_p7.md)

## src/ext_menu.c
- Doc: ext_menu (xu_) -- contextMenus items of an extension. spec/ext_menu.md.
- Layer: utility
- Language: c
- Symbols:
  - `xu_list` (struct, line 10)
  - `xu_item` (struct, line 12)
  - `xu_menu` (struct, line 21)
  - `walk` (struct, line 297)
  - `dup_n` (function, line 32) `static char *dup_n(const char *s, size_t n)`
  - `list_free` (function, line 39) `static void list_free(xu_list *l)`
  - `item_free` (function, line 45) `static void item_free(xu_item *t)`
  - `xu_new` (function, line 54) `xu_menu *xu_new(void)`
  - `xu_clear` (function, line 56) `void xu_clear(xu_menu *m)`
  - `xu_free` (function, line 62) `void xu_free(xu_menu *m)`
  - `find` (function, line 69) `static size_t find(const xu_menu *m, const char *id)`
  - `id_of` (function, line 76) `static char *id_of(const jsl_doc *d, int node)`
  - `patterns` (function, line 86) `static int patterns(const jsl_doc *d, int node, xu_list *out)`
  - `given` (function, line 101) `static int given(const jsl_doc *d, int node)`
  - `truth` (function, line 105) `static int truth(const jsl_doc *d, int node, int *out)`
  - `fill` (function, line 114) `static const char *fill(const xu_menu *m, xu_item *t, const jsl_doc *d, int props)`
  - `same_parent` (function, line 168) `static int same_parent(const xu_item *a, const xu_item *b)`
  - `uncheck_group` (function, line 174) `static void uncheck_group(xu_menu *m, size_t at)`
  - `xu_create` (function, line 183) `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why)`
  - `copy_list` (function, line 202) `static int copy_list(const xu_list *a, xu_list *b)`
  - `xu_update` (function, line 210) `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why)`
  - `xu_remove` (function, line 231) `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why)`
  - `any_match` (function, line 258) `static int any_match(const xu_list *l, const char *url)`
  - `shows` (function, line 265) `static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth)`
  - `label_of` (function, line 279) `static void label_of(const char *title, const char *sel, char *out, size_t cap)`
  - `add_level` (function, line 299) `static void add_level(walk *w, const char *parent, unsigned depth)`
  - `xu_rows` (function, line 323) `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap)`
  - `put_text` (function, line 330) `static void put_text(xb *b, const char *key, const char *s)`
  - `is_group` (function, line 338) `static int is_group(const xu_menu *m, const xu_item *t, const xu_ctx *c)`
  - `xu_click` (function, line 346) `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c)`
  - `put_list` (function, line 376) `static void put_list(xb *b, const char *key, const xu_list *l)`
  - `depth_of` (function, line 388) `static size_t depth_of(const xu_menu *m, const xu_item *t)`
  - `dump_item` (function, line 394) `static void dump_item(xb *b, const xu_item *t)`
  - `xu_dump` (function, line 416) `char *xu_dump(const xu_menu *m)`
  - `xu_restore` (function, line 428) `xu_menu *xu_restore(const char *json, size_t len)`
- Depends on: `include/ext_buf.h`, `include/ext_menu.h`, `include/webext.h`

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

## src/ext_pin.c
- Doc: ext_pin -- see include/ext_pin.h and spec/ext_install.md.
- Layer: utility
- Language: c
- Symbols:
  - `part` (function, line 8) `static size_t part(const char **p, const char **digits)`
  - `xpn_version_cmp` (function, line 20) `int xpn_version_cmp(const char *a, const char *b)`
  - `token` (function, line 33) `static size_t token(const char **p, const char **t)`
  - `asks_more` (function, line 42) `static int asks_more(const char *had, const char *next)`
  - `xpn_judge` (function, line 53) `unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, co...`
  - `put` (function, line 65) `static void put(char *out, size_t *n, const char *s)`
  - `xpn_say` (function, line 73) `size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX])`
  - `index_of` (function, line 93) `static size_t index_of(const xpn_list *l, const char *id)`
  - `xpn_find` (function, line 99) `const xpn_rec *xpn_find(const xpn_list *l, const char *id)`
  - `xpn_drop` (function, line 105) `void xpn_drop(xpn_list *l, const char *id)`
  - `plain` (function, line 113) `static int plain(const char *s, size_t cap)`
  - `is_hex` (function, line 120) `static int is_hex(const char *s)`
  - `storable` (function, line 126) `static int storable(const xpn_rec *r)`
  - `xpn_put` (function, line 131) `int xpn_put(xpn_list *l, const xpn_rec *r)`
  - `xpn_write` (function, line 142) `size_t xpn_write(const xpn_list *l, char *out, size_t cap)`
  - `field` (function, line 155) `static int field(const char **p, const char *end, char stop, char *out, size_t cap)`
  - `xpn_read` (function, line 164) `int xpn_read(const char *s, size_t n, xpn_list *l)`
- Depends on: `include/ext_pin.h`

## src/ext_prompt.c
- Doc: ext_prompt -- see include/ext_prompt.h and spec/ext_prompt.md.
- Layer: utility
- Language: c
- Symbols:
  - `build` (struct, line 111)
  - `put` (function, line 55) `static size_t put(char *out, size_t cap, const char *s, size_t n)`
  - `clean` (function, line 67) `static void clean(const char *s, char *out, size_t cap)`
  - `host_byte` (function, line 73) `static int host_byte(unsigned char c)`
  - `host_text` (function, line 78) `static size_t host_text(const char *p, size_t n, char *out, size_t cap)`
  - `xpr_permission_text` (function, line 98) `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)`
  - `line` (function, line 118) `static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent)`
  - `fit` (function, line 133) `static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w)`
  - `text` (function, line 151) `static int text(build *b, xpr_font f, const char *s, int bullet)`
  - `must` (function, line 173) `static int must(build *b, const char *s)`
  - `more_row` (function, line 182) `static int more_row(build *b, size_t n)`
  - `permissions` (function, line 189) `static int permissions(build *b, const char *perms, size_t left_out)`
  - `clampd` (function, line 240) `static double clampd(double v, double lo, double hi)`
  - `button` (function, line 245) `static void button(xpr_panel *o, xpr_act a, const char *label, int primary)`
  - `xpr_build` (function, line 249) `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,
        ...`
  - `inside` (function, line 323) `static int inside(chl_rect r, double x, double y)`
  - `xpr_hit` (function, line 327) `int xpr_hit(const xpr_panel *p, double x, double y)`
  - `xpr_armed` (function, line 334) `int xpr_armed(uint64_t shown_ms, uint64_t now_ms)`
  - `PAD` (macro, line 10) `#define PAD`
  - `MARGIN` (macro, line 11) `#define MARGIN`
  - `GAP` (macro, line 12) `#define GAP`
  - `TITLE_H` (macro, line 13) `#define TITLE_H`
  - `LINE_H` (macro, line 14) `#define LINE_H`
  - `ROW_GAP` (macro, line 15) `#define ROW_GAP`
  - `BULLET_W` (macro, line 16) `#define BULLET_W`
  - `BTN_H` (macro, line 17) `#define BTN_H`
  - `BTN_W` (macro, line 18) `#define BTN_W`
  - `BTN_GAP` (macro, line 19) `#define BTN_GAP`
  - `BAR_H` (macro, line 20) `#define BAR_H`
  - `MAX_SIZE` (macro, line 21) `#define MAX_SIZE`
  - `MAX_PERMS` (macro, line 22) `#define MAX_PERMS`
  - `SITE_DATA` (macro, line 52) `#define SITE_DATA`
- Depends on: `include/ext_prompt.h`, `include/utf8_step.h`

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
- Doc: read_int: size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap) { if...
- Layer: utility
- Language: c
- Symbols:
  - `tab_ok` (function, line 124) `static int tab_ok(int tab)`
  - `fbp_tab_label` (function, line 126) `const char *fbp_tab_label(int tab)`
  - `ieq` (function, line 128) `static int ieq(const char *a, const char *b)`
  - `fbp_tab_from_name` (function, line 137) `int fbp_tab_from_name(const char *name)`
  - `fbp_tab_wrap` (function, line 144) `int fbp_tab_wrap(int tab, int dir)`
  - `fbp_tab_span` (function, line 150) `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
  - `fbp_tab_at` (function, line 159) `int fbp_tab_at(double px, double cell_w, double pad_cells)`
  - `fbp_is_pane` (function, line 169) `int fbp_is_pane(int tab)`
  - `quote` (function, line 171) `static size_t quote(const char *s, size_t n, size_t max, char *out, size_t cap)`
  - `fbp_js_quote` (function, line 200) `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
  - `fbp_css_line` (function, line 204) `fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len)`
  - `fbp_css_edit_expr` (function, line 223) `size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap)`
  - `fbp_expr` (function, line 234) `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`
  - `fbp_pick_expr` (function, line 255) `size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap)`
  - `read_int` (function, line 269) `static int read_int(const char **s, long max, int neg_ok, char end, long *out)`
  - `fbp_pick_reply` (function, line 285) `int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap)`
  - `pane_line` (function, line 305) `static const char *pane_line(const char *pane, long line, size_t *n)`
  - `digits` (function, line 317) `static int digits(const char *p, size_t n, size_t *i)`
  - `fbp_src_line` (function, line 326) `int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len)`
  - `fbp_src_code` (function, line 352) `long fbp_src_code(const char *pane, long line)`
  - `fbp_src_pick` (function, line 361) `int fbp_src_pick(const char *pane, long line)`
- Depends on: `include/fb_panes.h`

## src/file_grant.c
- Doc: file_grant -- see include/file_grant.h and spec/js_blob.md.
- Layer: utility
- Language: c
- Symbols:
  - `fg_file` (struct, line 19)
  - `fg_set` (struct, line 28)
  - `token` (type_alias, line 18) `typedef struct fg_file { char token[FG_TOKEN_HEX + 1];`
  - `fg_new` (function, line 34) `fg_set *fg_new(void)`
  - `clear_locked` (function, line 40) `static void clear_locked(fg_set *s)`
  - `fg_clear` (function, line 47) `void fg_clear(fg_set *s)`
  - `fg_free` (function, line 54) `void fg_free(fg_set *s)`
  - `new_token` (function, line 61) `static int new_token(char out[FG_TOKEN_HEX + 1])`
  - `push` (function, line 76) `static int push(fg_set *s, const fg_file *f)`
  - `fg_add` (function, line 89) `size_t fg_add(fg_set *s, const char *path, char *out, size_t cap)`
  - `number` (function, line 110) `static int number(const char **p, char end, uint64_t *v)`
  - `fg_read` (function, line 124) `int fg_read(fg_set *s, const char *url, char **out, size_t *len)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/file_grant.h`, `include/file_picker.h`

## src/file_picker.c
- Layer: utility
- Language: c
- Symbols:
  - `fpk_mime` (function, line 36) `const char *fpk_mime(const char *name)`
  - `blank` (function, line 61) `static int blank(char c)`
  - `token_ok` (function, line 63) `static int token_ok(const char *t, size_t n, const char *name)`
  - `fpk_accepts` (function, line 75) `int fpk_accepts(const char *accept, const char *name)`
  - `digit` (function, line 91) `static int digit(char c)`
  - `low` (function, line 92) `static int low(char c)`
  - `natural` (function, line 94) `static int natural(const char *a, const char *b)`
  - `fpk_cmp` (function, line 114) `int fpk_cmp(const fpk_entry *a, const fpk_entry *b)`
  - `fpk_join` (function, line 120) `int fpk_join(const char *dir, const char *name, char *out, size_t cap)`
  - `fpk_parent` (function, line 132) `int fpk_parent(const char *path, char *out, size_t cap)`
  - `fpk_label` (function, line 146) `size_t fpk_label(const char *name, char *out, size_t cap)`
  - `fpk_size_text` (function, line 167) `void fpk_size_text(uint64_t bytes, char *out, size_t cap)`
  - `fpk_build` (function, line 179) `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l)`
  - `in_rect` (function, line 205) `static int in_rect(const chl_rect *r, double x, double y)`
  - `fpk_hit` (function, line 209) `fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index)`
  - `fpk_scroll` (function, line 229) `size_t fpk_scroll(const fpk_layout *l, size_t first, long row)`
  - `fpk_type` (function, line 240) `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len)`
  - `PANEL_W` (macro, line 13) `#define PANEL_W`
  - `PANEL_H` (macro, line 14) `#define PANEL_H`
  - `MARGIN` (macro, line 15) `#define MARGIN`
  - `PAD` (macro, line 16) `#define PAD`
  - `TITLE_H` (macro, line 17) `#define TITLE_H`
  - `PATH_H` (macro, line 18) `#define PATH_H`
  - `PLACES_W` (macro, line 19) `#define PLACES_W`
  - `GAP` (macro, line 20) `#define GAP`
  - `FOOT_H` (macro, line 21) `#define FOOT_H`
  - `BTN_W` (macro, line 22) `#define BTN_W`
  - `BTN_H` (macro, line 23) `#define BTN_H`
  - `MIN_W` (macro, line 24) `#define MIN_W`
  - `MIN_ROWS` (macro, line 25) `#define MIN_ROWS`
- Depends on: `include/file_picker.h`, `include/utf8_step.h`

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
  - `gl_hash` (function, line 945) `static unsigned gl_hash(unsigned h, const char *p, const char *end)`
  - `gl_ident` (function, line 955) `static int gl_ident(const char *p, const char *end)`
  - `gl_side_range` (function, line 971) `static int gl_side_range(const char *p, const char *end, int *out)`
  - `fx_grid_line_side` (function, line 998) `int fx_grid_line_side(const char *s, int *out)`
  - `fx_grid_line_parse` (function, line 1006) `int fx_grid_line_parse(const char *v, int *start, int *end)`
  - `gl_is_span` (function, line 1024) `static int gl_is_span(int v)`
  - `gl_is_line` (function, line 1025) `static int gl_is_line(int v)`
  - `names_walk` (function, line 1028) `static int names_walk(const char *p, const char *end, int depth, int *line, fx_line_names *o)`
  - `fx_line_names_parse` (function, line 1077) `void fx_line_names_parse(const char *tracks, fx_line_names *out)`
  - `names_find` (function, line 1085) `static int names_find(const fx_line_names *l, unsigned h)`
  - `gl_suffix` (function, line 1091) `static unsigned gl_suffix(unsigned h, int is_end)`
  - `fx_grid_area_side` (function, line 1096) `void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end)`
  - `area_line` (function, line 1106) `static int area_line(const fx_area_map *m, int col, unsigned h, int is_end, int implied)`
  - `name_line` (function, line 1126) `static int name_line(const fx_line_names *l, const fx_area_map *m, int col, int ntracks,
        ...`
  - `fx_grid_names_resolve` (function, line 1140) `void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col,
       ...`
  - `fx_grid_line_resolve` (function, line 1147) `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
  - `fx_col_free_split` (function, line 1189) `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
  - `fx_abspos_static` (function, line 1219) `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
              ...`
  - `FX_MAX_ITEMS` (function, line 5) `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...`
  - `FX_EPS` (macro, line 17) `#define FX_EPS`
  - `GL_FNV_SEED` (macro, line 940) `#define GL_FNV_SEED`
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
- Doc: put_char: (application/x-www-form-urlencoded) and resolved through the canonical url module...
- Layer: utility
- Language: c
- Symbols:
  - `mp_buf` (struct, line 198)
  - `put_char` (function, line 19) `static int put_char(char *out, size_t outsz, size_t *pos, char c)`
  - `enc_component` (function, line 27) `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)`
  - `fm_encode` (function, line 45) `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
  - `copy_fit` (function, line 68) `static int copy_fit(char *dst, size_t dstsz, const char *src)`
  - `clean_action` (function, line 77) `static int clean_action(const char *action, char *out, size_t outsz)`
  - `strip_query` (function, line 95) `static void strip_query(char *url)`
  - `resolve_target` (function, line 103) `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...`
  - `fm_build` (function, line 122) `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`
  - `mp_put` (function, line 200) `static void mp_put(mp_buf *b, const char *s, size_t n)`
  - `mp_str` (function, line 215) `static void mp_str(mp_buf *b, const char *s)`
  - `mp_text` (function, line 218) `static void mp_text(mp_buf *b, const char *s, int quoted)`
  - `boundary_len` (function, line 231) `static int boundary_len(const char *s, size_t n)`
  - `mp_type` (function, line 238) `static const char *mp_type(const char *t)`
  - `fm_multipart` (function, line 244) `fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *...`
  - `fm_multipart_type` (function, line 280) `fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)`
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


Next: [KB_src_p9.md](KB_src_p9.md)
