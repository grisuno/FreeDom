# Subsystem: gui (page 3 of 7)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_iscroll.c
- Doc: scroller: if (d == NULL) return 0; if (d->overflow_y == CSS_OF_AUTO || d->overflow_y ==...
- Layer: utility
- Language: c
- Symbols:
  - `scroller` (struct, line 29)
  - `apply_ctx` (struct, line 31)
  - `held_thumb` (struct, line 305)
  - `bottom` (type_alias, line 29) `typedef struct scroller { double move, top, bottom;`
  - `iscroll_container` (function, line 14) `int iscroll_container(const pv_box_def *d)`
  - `iscroll_out_of_view` (function, line 20) `int iscroll_out_of_view(const rc_view *v, double top, double h)`
  - `iscroll_misses` (function, line 24) `int iscroll_misses(const rc_view *v, double y)`
  - `carried` (function, line 39) `static double carried(const apply_ctx *a, int bid, int self, rc_view *view)`
  - `page_layout_at` (function, line 57) `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy)`
  - `page_layout_count` (function, line 67) `size_t page_layout_count(const rc_layout *L)`
  - `gather` (function, line 70) `static int gather(const browser_window *w, rc_layout *L, apply_ctx *a, int *any)`
  - `shift` (function, line 91) `static void shift(const apply_ctx *a, rc_layout *L)`
  - `view_in` (function, line 108) `static void view_in(rc_view *v, const apply_ctx *a, int bid, int self, double dy)`
  - `limit_views` (function, line 115) `static void limit_views(const apply_ctx *a, rc_layout *L)`
  - `iscroll_apply` (function, line 143) `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh)`
  - `iscroll_views` (function, line 154) `void iscroll_views(const browser_window *w, rc_layout *L)`
  - `scroller_box` (function, line 164) `static const rc_box *scroller_box(rc_layout *L, int bid, double *dy)`
  - `scroller_around` (function, line 175) `static const rc_box *scroller_around(const browser_window *w, rc_layout *L, int bid, double delta...`
  - `iscroll_by` (function, line 189) `int iscroll_by(browser_window *w, double px, double py, double delta, int animate)`
  - `iscroll_move` (function, line 206) `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta)`
  - `iscroll_step` (function, line 214) `void iscroll_step(browser_window *w)`
  - `iscroll_page` (function, line 219) `void iscroll_page(browser_window *w)`
  - `iscroll_settle` (function, line 226) `void iscroll_settle(browser_window *w, const rc_layout *L)`
  - `iscroll_request` (function, line 244) `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n)`
  - `names` (function, line 255) `static int names(const dom_node_id *h, size_t n, dom_node_id node)`
  - `box_of_nodes` (function, line 261) `static int box_of_nodes(const browser_window *w, rc_layout *L, const dom_node_id *h, size_t n)`
  - `iscroll_reveal` (function, line 274) `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,
     ...`
  - `thumb_rect` (function, line 296) `static int thumb_rect(const rc_box *bx, double left, double origin, double *x, double *y, double *h)`
  - `thumb_now` (function, line 308) `static int thumb_now(browser_window *w, held_thumb *t)`
  - `iscroll_press` (function, line 323) `int iscroll_press(browser_window *w)`
  - `iscroll_drag_to` (function, line 333) `void iscroll_drag_to(browser_window *w)`
  - `iscroll_paint_thumb` (function, line 343) `void iscroll_paint_thumb(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_items.c
- Doc: run_is_content: Whether a run is real content, as opposed to the empty or whitespace-only...
- Layer: utility
- Language: c
- Symbols:
  - `run_is_content` (function, line 38) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 48) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 101) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 122) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 130) `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 141) `double box_edge_px(int wpx)`
  - `rc_box_copy_decoration` (function, line 161) `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 244) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_outer` (function, line 267) `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...`
  - `block_space_px` (function, line 302) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 319) `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...`
  - `item_sides_at_level_raw` (function, line 338) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 390) `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 412) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 469) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `sized_atom_outer_w` (function, line 512) `static double sized_atom_outer_w(const pv_box_def *d)`
  - `empty_atom_outer_w` (function, line 525) `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
  - `sized_block_content_w` (function, line 536) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `box_declared_content_w` (function, line 545) `double box_declared_content_w(const pv_box_def *d)`
  - `inside` (function, line 565) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `blank_row` (function, line 582) `static int blank_row(const rc_layout *M, const rc_row *r)`
  - `atom_is_one_line` (function, line 594) `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)`
  - `inline_chain` (function, line 607) `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,
 ...`
  - `chain_has` (function, line 626) `static int chain_has(const int *chain, int n, int id)`
  - `inline_side_w` (function, line 632) `static double inline_side_w(const pv_box_def *d, int right)`
  - `measure_root` (function, line 639) `static int measure_root(const rd_doc *doc, size_t k, int root)`
  - `measure_flow` (function, line 647) `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_runs_w` (function, line 653) `static double measure_runs_w(cairo_t *cr, const browser_window *w,
                              ...`
  - `item_inner_inset` (function, line 778) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms)`
  - `measure_inner_w` (function, line 801) `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...`
  - `measure_cell_w` (function, line 810) `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...`
  - `lines_at` (function, line 819) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 832) `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
  - `run_cap_in_box` (function, line 860) `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)`
  - `run_width_cap` (function, line 870) `double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 874) `double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 880) `double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 889) `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `item_least_w` (function, line 897) `double item_least_w(const item_sides *sd)`
  - `item_declared_basis` (function, line 902) `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
  - `cont_bound_box` (function, line 919) `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)`
  - `item_contribution` (function, line 934) `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `item_max_contribution` (function, line 982) `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `runs_flow` (function, line 990) `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)`
  - `nested_cont_basis` (function, line 1000) `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
  - `flex_item_basis` (function, line 1053) `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
  - `icon_atom_box` (function, line 1117) `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)`
  - `text_atom_continues_line` (function, line 1131) `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `item_at_level` (function, line 1158) `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `item_child_cont` (function, line 1173) `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)`
  - `child_cont_at_level` (function, line 1179) `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 1198) `int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 1212) `int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 1223) `int box_under(const rd_doc *doc, int child, int anc)`
  - `box_inside_item` (function, line 1234) `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
  - `cont_element_box` (function, line 1240) `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)`
  - `root_cont_in` (function, line 1253) `int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `alone` (function, line 286) `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
  - `container` (function, line 422) `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
  - `width` (function, line 721) `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
  - `text` (function, line 941) `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...`
  - `layout` (function, line 974) `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`

## gui/bui_keys.c
- Doc: mime_is_text: bui_keys — clipboard (wl_data_device), keyboard input through xkbcommon and the...
- Layer: utility
- Language: c
- Symbols:
  - `mime_is_text` (function, line 16) `static int mime_is_text(const char *mime)`
  - `data_offer_source_actions` (function, line 34) `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_offer_action` (function, line 37) `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_device_data_offer` (function, line 47) `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...`
  - `data_device_selection` (function, line 59) `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...`
  - `data_device_enter` (function, line 78) `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...`
  - `data_device_leave` (function, line 83) `static void data_device_leave(void *d, struct wl_data_device *dev)`
  - `data_device_motion` (function, line 84) `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
  - `data_device_drop` (function, line 88) `static void data_device_drop(void *d, struct wl_data_device *dev)`
  - `data_source_cancelled` (function, line 99) `static void data_source_cancelled(void *data, struct wl_data_source *src)`
  - `data_source_send` (function, line 105) `static void data_source_send(void *data, struct wl_data_source *src,
                            ...`
  - `data_source_target` (function, line 118) `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
  - `freebug_copy_console` (function, line 130) `void freebug_copy_console(browser_window *w)`
  - `insert_pasted_text` (function, line 206) `static void insert_pasted_text(browser_window *w, const char *text, size_t len)`
  - `clipboard_copy` (function, line 304) `void clipboard_copy(browser_window *w)`
  - `clipboard_set` (function, line 334) `void clipboard_set(browser_window *w, const char *text)`
  - `clipboard_from_page` (function, line 352) `void clipboard_from_page(browser_window *w, const tab_page *page)`
  - `clipboard_cut` (function, line 362) `void clipboard_cut(browser_window *w)`
  - `keyboard_keymap` (function, line 371) `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
  - `keyboard_enter` (function, line 392) `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
  - `keyboard_leave` (function, line 399) `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
  - `key_sym_to_js_key` (function, line 407) `const char *key_sym_to_js_key(xkb_keysym_t sym)`
  - `key_sym_to_keycode` (function, line 434) `int key_sym_to_keycode(xkb_keysym_t sym)`
  - `dispatch_js_event` (function, line 464) `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...`
  - `mouse_item` (function, line 481) `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...`
  - `dispatch_mouse_release` (function, line 505) `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)`
  - `fip_focus` (function, line 515) `static void fip_focus(browser_window *w)`
  - `fip_open_bar` (function, line 524) `void fip_open_bar(browser_window *w)`
  - `fip_close_bar` (function, line 535) `void fip_close_bar(browser_window *w)`
  - `fip_step` (function, line 546) `static void fip_step(browser_window *w, int dir)`
  - `fip_edited` (function, line 555) `static void fip_edited(browser_window *w)`
  - `fip_type` (function, line 561) `static void fip_type(browser_window *w, const char *s, size_t n)`
  - `fip_key` (function, line 572) `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...`
  - `fip_click` (function, line 605) `int fip_click(browser_window *w, double x, double y)`
  - `fip_hot_at` (function, line 620) `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
  - `page_key_default` (function, line 628) `void page_key_default(browser_window *w, xkb_keysym_t sym)`
  - `key_mark_sent` (function, line 672) `static void key_mark_sent(browser_window *w)`
  - `key_released` (function, line 676) `static void key_released(browser_window *w, uint32_t key)`
  - `dispatch_key` (function, line 701) `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...`
  - `focus_next_field` (function, line 715) `static void focus_next_field(browser_window *w, int dir)`
  - `handle_key_press` (function, line 733) `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...`
  - `key_is_repeatable` (function, line 1169) `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)`
  - `key_repeat_arm` (function, line 1185) `static void key_repeat_arm(browser_window *w, uint32_t key)`
  - `key_repeat_stop` (function, line 1198) `static void key_repeat_stop(browser_window *w)`
  - `key_repeat_fire` (function, line 1209) `void key_repeat_fire(browser_window *w)`
  - `keyboard_key` (function, line 1223) `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
  - `keyboard_modifiers` (function, line 1265) `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
  - `keyboard_repeat_info` (function, line 1274) `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
  - `control` (function, line 3) `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
  - `loop` (function, line 189) `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_layout.h
- Doc: rc_view: on the baseline instead of glyphs, and text/len are unused.
- Layer: presentation
- Language: h
- Symbols:
  - `rc_frag` (struct, line 23)
  - `rc_view` (struct, line 98)
  - `rc_row` (struct, line 100)
  - `rc_box` (struct, line 131)
  - `rc_oof_sub` (struct, line 207)
  - `rc_table_ctx` (struct, line 211)
  - `rc_grow_item` (struct, line 222)
  - `rc_grow_cont` (struct, line 234)
  - `rc_layout` (struct, line 244)
  - `rc_oof_sub` (struct, line 313)
  - `rc_open_box` (struct, line 323)
  - `rc_ibox` (struct, line 386)
  - `rc_state` (struct, line 444)
  - `rc_ext` (struct, line 562)
  - `item_sides` (struct, line 604)
  - `rc_defer_col` (struct, line 669)
  - `rc_defer` (struct, line 676)
  - `bui_mask_ctx` (struct, line 726)
  - `screen_flow_ctx` (struct, line 739)
  - `png_flow_ctx` (struct, line 778)
  - `frag_hit` (struct, line 793)
  - `frame_tgt` (struct, line 802)
  - `freebug_window` (struct, line 831)
  - `rc_rowkind` (enum, line 95)
  - `font_size` (type_alias, line 22) `typedef struct rc_frag { double x, width, font_size;`
  - `on` (type_alias, line 98) `typedef struct rc_view { int on;`
  - `kind` (type_alias, line 99) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 131) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 211) `typedef struct rc_table_ctx { int cid;`
  - `noof` (type_alias, line 222) `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;`
  - `cont_id` (type_alias, line 234) `typedef struct rc_grow_cont { int cont_id;`
  - `block_id` (type_alias, line 323) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 443) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 562) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 604) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 669) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 676) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 792) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 802) `typedef struct frame_tgt { uint32_t uid;`
  - `smaller` (function, line 165) `* size when the content is smaller (height) or wider (min-width);`
  - `it` (function, line 628) `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`
  - `FREEDOM_BUI_LAYOUT_H` (macro, line 7) `#define FREEDOM_BUI_LAYOUT_H`
  - `RC_TABLE_SOLVED_N` (macro, line 219) `#define RC_TABLE_SOLVED_N`
  - `RC_IBOX_MAX` (macro, line 428) `#define RC_IBOX_MAX`
  - `RC_BOX_STACK_MAX` (macro, line 430) `#define RC_BOX_STACK_MAX`
  - `RC_FLOAT_MAX` (macro, line 434) `#define RC_FLOAT_MAX`
  - `RC_FLOAT_FIT_MIN` (macro, line 441) `#define RC_FLOAT_FIT_MIN`
  - `RC_FLOAT_STRUT` (macro, line 442) `#define RC_FLOAT_STRUT`
  - `RC_GLUE_TAIL_MAX` (macro, line 598) `#define RC_GLUE_TAIL_MAX`
  - `FLEX_MEASURE_W` (macro, line 614) `#define FLEX_MEASURE_W`
  - `FLEX_MIN_MEASURE_W` (macro, line 619) `#define FLEX_MIN_MEASURE_W`
  - `BALANCE_MAX_LINES` (macro, line 624) `#define BALANCE_MAX_LINES`
  - `RC_ATOM_SCAN` (macro, line 632) `#define RC_ATOM_SCAN`
  - `RC_COL_FREE_MAX` (macro, line 643) `#define RC_COL_FREE_MAX`
  - `RC_MAX_OUT_OF_FLOW` (macro, line 648) `#define RC_MAX_OUT_OF_FLOW`
  - `RC_OOF_PENDING` (macro, line 653) `#define RC_OOF_PENDING`
  - `RC_DEFER_COLS` (macro, line 667) `#define RC_DEFER_COLS`
  - `RC_DEFER_RANGES` (macro, line 668) `#define RC_DEFER_RANGES`
  - `RC_DEFER_BAND_RUNS` (macro, line 701) `#define RC_DEFER_BAND_RUNS`
  - `RC_IBOX_ALIGN_SLACK` (macro, line 707) `#define RC_IBOX_ALIGN_SLACK`
  - `BUI_CONIC_SLICES` (macro, line 709) `#define BUI_CONIC_SLICES`
  - `ROW_PAINT_ALL` (macro, line 711) `#define ROW_PAINT_ALL`
  - `ROW_PAINT_BAND` (macro, line 712) `#define ROW_PAINT_BAND`
  - `ROW_PAINT_CONTENT` (macro, line 713) `#define ROW_PAINT_CONTENT`
  - `OV_MAX_DEPTH` (macro, line 716) `#define OV_MAX_DEPTH`
  - `PDF_PAGE_W` (macro, line 754) `#define PDF_PAGE_W`
  - `PDF_PAGE_H` (macro, line 755) `#define PDF_PAGE_H`
  - `PDF_MARGIN` (macro, line 756) `#define PDF_MARGIN`
  - `PNG_PAGE_W` (macro, line 762) `#define PNG_PAGE_W`
  - `PNG_MARGIN` (macro, line 773) `#define PNG_MARGIN`
  - `PNG_MAX_H` (macro, line 774) `#define PNG_MAX_H`
  - `FRAME_BOX_MAX` (macro, line 787) `#define FRAME_BOX_MAX`
  - `BOX_HIT_MAX` (macro, line 798) `#define BOX_HIT_MAX`
  - `FBW_W` (macro, line 817) `#define FBW_W`
  - `FBW_H` (macro, line 818) `#define FBW_H`
  - `FBW_HEADER` (macro, line 819) `#define FBW_HEADER`
  - `FBW_TABBAR` (macro, line 820) `#define FBW_TABBAR`
  - `FBW_TOP` (macro, line 821) `#define FBW_TOP`
  - `FBW_TAB_PAD` (macro, line 822) `#define FBW_TAB_PAD`
  - `FBW_PAD` (macro, line 823) `#define FBW_PAD`
  - `FBW_LINE` (macro, line 824) `#define FBW_LINE`
  - `FBW_GUTTER` (macro, line 825) `#define FBW_GUTTER`
  - `FBW_MIN_SPLIT` (macro, line 826) `#define FBW_MIN_SPLIT`
  - `FBW_MAX_SPLIT` (macro, line 827) `#define FBW_MAX_SPLIT`
  - `FBW_COPY_BTN_W` (macro, line 828) `#define FBW_COPY_BTN_W`
  - `FBW_COPY_BTN_H` (macro, line 829) `#define FBW_COPY_BTN_H`
  - `TIMING_QUIET_MS` (macro, line 862) `#define TIMING_QUIET_MS`
  - `GUI_EVAL_DEFAULT_AFTER_MS` (macro, line 870) `#define GUI_EVAL_DEFAULT_AFTER_MS`
- Depends on: `gui/bui_window.h`
- Imported by: `gui/bui_shared.h`

## gui/bui_load.c
- Doc: build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or...
- Layer: utility
- Language: c
- Symbols:
  - `build_file_origin` (function, line 53) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 67) `hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 83) `hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 86) `int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 95) `int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 117) `static int list_append_host(const char *filename, const char *host)`
  - `list_text` (function, line 148) `static char *list_text(const char *path)`
  - `list_replace` (function, line 162) `static int list_replace(const char *path, const char *txt)`
  - `reload_host_list` (function, line 184) `static void reload_host_list(browser_window *w, int sel)`
  - `rewrite_list` (function, line 197) `static int rewrite_list(const char *file, const char *host, he_edit op)`
  - `host_list_edit` (function, line 216) `int host_list_edit(browser_window *w, int sel, const char *host, int add)`
  - `add_current_host_to_list` (function, line 271) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 304) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 341) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 372) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 389) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 398) `int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 405) `void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 429) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 443) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 453) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 457) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 468) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 486) `void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 501) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 507) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 513) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 521) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 560) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `set_packed_rgba` (function, line 573) `void set_packed_rgba(cairo_t *cr, int col)`
  - `frame_auto_height` (function, line 581) `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...`
  - `image_display_size` (function, line 588) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 669) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 701) `void rebuild_inputs(browser_window *w)`
  - `select_opts_of` (function, line 728) `static const char *select_opts_of(const rd_block *b)`
  - `refresh_inputs` (function, line 733) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 770) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 778) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 785) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 798) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 806) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 823) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 824) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 826) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 885) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 891) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 915) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 924) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 925) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 935) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 967) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 968) `void net_ctx_unlock(browser_window *w)`
  - `net_host_refused` (function, line 970) `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
  - `gui_sub_own` (function, line 981) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 996) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 1011) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `ext_net_prepare` (function, line 1026) `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1048) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_deliver` (function, line 1095) `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...`
  - `ext_net_perform` (function, line 1111) `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `ext_sub_redirected` (function, line 1134) `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...`
  - `gui_sub_perform` (function, line 1152) `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...`
  - `gui_sub_fetch` (function, line 1257) `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...`
  - `gui_subresource_fetch` (function, line 1292) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_ext_fetch` (function, line 1303) `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...`
  - `gui_net_ctx_free` (function, line 1315) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1322) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1337) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1344) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1397) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1410) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1430) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 440) `* and enable each proxy ("1" => the default port);`
  - `gui_image_prepare` (function, line 1252) `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
  - `hb_is_allowlisted` (function, line 1381) `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
  - `proceed` (function, line 1427) `* may proceed (cfg and pr->allowlisted are then set);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_INITIATOR` (macro, line 1022) `#define EXT_INITIATOR`
  - `SUB_REDIRECT` (macro, line 1130) `#define SUB_REDIRECT`
- Depends on: `gui/bui_shared.h`, `include/header_ops.h`

## gui/bui_mask_img.c
- Doc: bui_mask_img -- paints a mask-image: url() layer into a mask surface.
- Layer: utility
- Language: c
- Symbols:
  - `bui_paint_mask_image` (function, line 17) `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`
- Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`

## gui/bui_media.c
- Doc: v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- Layer: utility
- Language: c
- Symbols:
  - `v_read` (function, line 34) `static int v_read(int fd, void *buf, size_t n)`
  - `video_stop` (function, line 90) `void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 244) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 250) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 265) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 275) `int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 351) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 390) `void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 398) `double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 405) `void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 420) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 497) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 536) `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
  - `paint_video_row` (function, line 564) `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `row_line_slack` (function, line 636) `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `bar` (function, line 3) `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
  - `video_feeder_thread` (function, line 11) `static void *video_feeder_thread(void *arg);`
  - `hb_is_allowlisted` (function, line 236) `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
  - `blocking` (function, line 374) `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_menu.c
- Layer: utility
- Language: c
- Symbols:
  - `text_baseline` (function, line 31) `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
  - `zoom_button` (function, line 37) `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
  - `paint_zoom_row` (function, line 43) `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
  - `bui_paint_menu` (function, line 79) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`
  - `BUI_MENU_RADIUS` (macro, line 12) `#define BUI_MENU_RADIUS`
  - `BUI_MENU_ROW_RADIUS` (macro, line 13) `#define BUI_MENU_ROW_RADIUS`
  - `BUI_MENU_CHECK_W` (macro, line 14) `#define BUI_MENU_CHECK_W`
  - `BUI_MENU_TEXT_PAD` (macro, line 15) `#define BUI_MENU_TEXT_PAD`
  - `BUI_MENU_SHADOW` (macro, line 16) `#define BUI_MENU_SHADOW`
  - `BUI_MENU_SHADOW_A` (macro, line 17) `#define BUI_MENU_SHADOW_A`
  - `BUI_MENU_DIM` (macro, line 18) `#define BUI_MENU_DIM`
  - `BUI_MENU_GLYPH` (macro, line 19) `#define BUI_MENU_GLYPH`
- Depends on: `gui/browser_ui_internal.h`

## gui/bui_minsize.c
- Doc: Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5...
- Layer: utility
- Language: c
- Symbols:
  - `box_edges_x` (function, line 6) `static double box_edges_x(const pv_box_def *d)`
  - `sized_box_below` (function, line 13) `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)`
  - `run_compressible` (function, line 27) `static int run_compressible(const rd_block *bk)`
  - `flow_min_content_w` (function, line 32) `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_contribution` (function, line 75) `static double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
   ...`
  - `cont_min_content_w` (function, line 96) `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_content_w` (function, line 121) `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `flex_item_min_main` (function, line 147) `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...`
  - `grid_item_cell` (function, line 176) `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
  - `grid_flow_columns` (function, line 190) `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
  - `grid_template` (function, line 202) `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)`
  - `grid_solve_columns` (function, line 211) `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
  - `grid_intrinsic_w` (function, line 248) `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
