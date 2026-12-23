# Subsystem: gui (page 3 of 8)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_hit.c
- Doc: hit_scroll: The scroll the last frame was painted at: w->scroll clamped to the page, exactly as...
- Layer: utility
- Language: c
- Symbols:
  - `pic_guard` (struct, line 222)
  - `hit_layout` (function, line 16) `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `hit_layout_done` (function, line 26) `void hit_layout_done(rc_layout *own, int owned)`
  - `hit_scroll` (function, line 32) `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)`
  - `hit_layout_rows` (function, line 41) `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,
   ...`
  - `row_picture_rect` (function, line 74) `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,
  ...`
  - `box_paints_surface` (function, line 86) `static int box_paints_surface(const pv_box_def *d)`
  - `surface_at` (function, line 91) `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...`
  - `paint_level` (function, line 106) `static long paint_level(const rd_doc *doc, int id, int other)`
  - `hit_layout_pictures` (function, line 123) `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...`
  - `hit_layout_content` (function, line 159) `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py,
...`
  - `sublayout_occludes` (function, line 169) `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy,
...`
  - `walk_frags` (function, line 191) `static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,
        ...`
  - `hit_text_frags` (function, line 250) `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
  - `hit_href` (function, line 257) `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
  - `link_at_point` (function, line 264) `const char *link_at_point(browser_window *w, double px, double py)`
  - `hit_image` (function, line 292) `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)`
  - `image_at_point` (function, line 298) `const rd_block *image_at_point(browser_window *w, double px, double py)`
  - `video_at_point` (function, line 335) `const char *video_at_point(browser_window *w, double px, double py,
                             ...`
  - `resolve_box_cursor` (function, line 384) `static int resolve_box_cursor(const rd_doc *doc, int block_id)`
  - `box_pointer_events_none` (function, line 398) `static int box_pointer_events_none(const rd_doc *doc, int block_id)`
  - `hit_cursor` (function, line 414) `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)`
  - `cursor_at_point` (function, line 419) `int cursor_at_point(browser_window *w, double px, double py)`
  - `node_at_point` (function, line 456) `dom_node_id node_at_point(browser_window *w, double px, double py)`
  - `Firefox` (function, line 464) `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
  - `hit_node` (function, line 483) `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
  - `frag_at_point` (function, line 492) `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
  - `rect_through` (function, line 526) `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)`
  - `box_rects` (function, line 542) `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...`
  - `box_node_at` (function, line 613) `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...`
  - `box_at_point` (function, line 619) `int box_at_point(browser_window *w, double px, double py)`
  - `doc_hit_at` (function, line 629) `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
   ...`
  - `frame_node_at` (function, line 648) `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
                 ...`
  - `frame_row_hit` (function, line 679) `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...`
  - `frame_box_above` (function, line 707) `static int frame_box_above(const rd_doc *doc, int fbox, int occ)`
  - `frame_target_at` (function, line 729) `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)`
  - `frames_after_input` (function, line 769) `void frames_after_input(browser_window *w)`
  - `frame_press` (function, line 776) `int frame_press(browser_window *w, double px, double py)`
  - `frame_capture_move` (function, line 803) `int frame_capture_move(browser_window *w, double px, double py)`
  - `frame_hover` (function, line 817) `void frame_hover(browser_window *w, double px, double py)`
  - `frame_capture_release` (function, line 845) `int frame_capture_release(browser_window *w, double px, double py)`
  - `SRQ_SMOOTH` (function, line 862) `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
  - `started` (function, line 914) `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
  - `scroll_to_fragment` (function, line 947) `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
  - `url_fragment` (function, line 953) `const char *url_fragment(const char *url)`
  - `scroll_to_url_fragment_inner` (function, line 972) `static void scroll_to_url_fragment_inner(browser_window *w)`
  - `frag_hold_check` (function, line 1010) `void frag_hold_check(browser_window *w)`
  - `navigate_fragment_ex` (function, line 1034) `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)`
  - `navigate_fragment` (function, line 1060) `void navigate_fragment(browser_window *w, const char *fragment)`
  - `scrolling` (function, line 3) `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
  - `box_rect_at` (function, line 219) `static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py, double origin, double...`
  - `box` (function, line 332) `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
  - `fragment` (function, line 410) `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_iscroll.c
- Doc: scroller: if (d == NULL) return 0; if (d->overflow_y == CSS_OF_AUTO || d->overflow_y ==...
- Layer: utility
- Language: c
- Symbols:
  - `scroller` (struct, line 29)
  - `apply_ctx` (struct, line 31)
  - `held_thumb` (struct, line 350)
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
  - `box_anchor` (function, line 306) `static int box_anchor(rc_layout *L, const rc_box *bx)`
  - `thumb_on_screen` (function, line 318) `static int thumb_on_screen(browser_window *w, const rc_layout *L, int anchor, double left, double...`
  - `anything_scrolls` (function, line 340) `static int anything_scrolls(rc_layout *L)`
  - `thumb_now` (function, line 353) `static int thumb_now(browser_window *w, held_thumb *t)`
  - `iscroll_press` (function, line 371) `int iscroll_press(browser_window *w)`
  - `iscroll_drag_to` (function, line 381) `void iscroll_drag_to(browser_window *w)`
  - `iscroll_paint_thumb` (function, line 391) `void iscroll_paint_thumb(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_items.c
- Doc: run_is_content: Whether a run is real content, as opposed to the empty or whitespace-only...
- Layer: utility
- Language: c
- Symbols:
  - `run_is_content` (function, line 40) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 50) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 103) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 124) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 132) `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 143) `double box_edge_px(int wpx)`
  - `box_min_width` (function, line 159) `double box_min_width(const pv_box_def *d, double cb_w)`
  - `rc_box_copy_decoration` (function, line 170) `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 251) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_outer` (function, line 274) `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...`
  - `block_space_px` (function, line 309) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 326) `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...`
  - `item_sides_at_level_raw` (function, line 345) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 397) `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 419) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 476) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `sized_atom_outer_w` (function, line 523) `static double sized_atom_outer_w(const pv_box_def *d)`
  - `empty_atom_outer_w` (function, line 536) `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
  - `sized_block_content_w` (function, line 547) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `box_declared_content_w` (function, line 556) `double box_declared_content_w(const pv_box_def *d)`
  - `inside` (function, line 576) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `blank_row` (function, line 593) `static int blank_row(const rc_layout *M, const rc_row *r)`
  - `atom_is_one_line` (function, line 605) `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)`
  - `inline_chain` (function, line 618) `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,
 ...`
  - `chain_has` (function, line 637) `static int chain_has(const int *chain, int n, int id)`
  - `inline_side_w` (function, line 643) `static double inline_side_w(const pv_box_def *d, int right)`
  - `inline_floor_slack` (function, line 650) `static double inline_floor_slack(const pv_box_def *d, double used)`
  - `measure_root` (function, line 660) `static int measure_root(const rd_doc *doc, size_t k, int root)`
  - `measure_flow` (function, line 668) `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_runs_w` (function, line 674) `static double measure_runs_w(cairo_t *cr, const browser_window *w,
                              ...`
  - `item_inner_inset` (function, line 812) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms)`
  - `measure_inner_w` (function, line 835) `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...`
  - `measure_cell_w` (function, line 848) `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...`
  - `lines_at` (function, line 857) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 870) `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
  - `run_cap_in_box` (function, line 898) `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)`
  - `run_width_cap` (function, line 908) `double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 912) `double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 918) `double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 927) `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `item_least_w` (function, line 935) `double item_least_w(const item_sides *sd)`
  - `item_declared_basis` (function, line 940) `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
  - `cont_bound_box` (function, line 957) `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)`
  - `item_contribution` (function, line 972) `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `item_max_contribution` (function, line 1022) `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_run_floats` (function, line 1029) `static int item_run_floats(const rd_doc *doc, const rd_block *b)`
  - `runs_flow` (function, line 1037) `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)`
  - `nested_cont_basis` (function, line 1047) `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
  - `flex_item_basis` (function, line 1100) `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
  - `icon_atom_box` (function, line 1164) `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)`
  - `flows_as_text` (function, line 1179) `static int flows_as_text(const rd_block *b)`
  - `text_atom_continues_line` (function, line 1181) `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `atom_opens_line` (function, line 1208) `int atom_opens_line(const rd_doc *doc, size_t i)`
  - `item_at_level` (function, line 1224) `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `item_child_cont` (function, line 1239) `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)`
  - `child_cont_at_level` (function, line 1245) `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 1264) `int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 1278) `int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 1289) `int box_under(const rd_doc *doc, int child, int anc)`
  - `box_inside_item` (function, line 1300) `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
  - `cont_element_box` (function, line 1306) `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)`
  - `root_cont_in` (function, line 1319) `int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `alone` (function, line 293) `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
  - `container` (function, line 429) `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
  - `nothing` (function, line 487) `* element is compressible: it contributes nothing (CSS Sizing 3 5.2.2), * so a 100%-wide cover does not inflate its...`
  - `width` (function, line 751) `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
  - `text` (function, line 979) `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...`
  - `layout` (function, line 1014) `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)...`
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
  - `key_is_repeatable` (function, line 1172) `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)`
  - `key_repeat_arm` (function, line 1188) `static void key_repeat_arm(browser_window *w, uint32_t key)`
  - `key_repeat_stop` (function, line 1201) `static void key_repeat_stop(browser_window *w)`
  - `key_repeat_fire` (function, line 1212) `void key_repeat_fire(browser_window *w)`
  - `keyboard_key` (function, line 1226) `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
  - `keyboard_modifiers` (function, line 1268) `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
  - `keyboard_repeat_info` (function, line 1277) `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
  - `control` (function, line 3) `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
  - `loop` (function, line 189) `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_layout.h
- Doc: rc_view: on the baseline instead of glyphs, and text/len are unused.
- Layer: presentation
- Language: h
- Symbols:
  - `rc_frag` (struct, line 25)
  - `rc_view` (struct, line 100)
  - `rc_row` (struct, line 102)
  - `rc_box` (struct, line 134)
  - `rc_oof_sub` (struct, line 209)
  - `rc_table_ctx` (struct, line 213)
  - `rc_grow_item` (struct, line 224)
  - `rc_grow_cont` (struct, line 236)
  - `rc_layout` (struct, line 246)
  - `rc_oof_sub` (struct, line 326)
  - `rc_open_box` (struct, line 336)
  - `rc_ibox` (struct, line 399)
  - `rc_state` (struct, line 458)
  - `rc_ext` (struct, line 580)
  - `item_sides` (struct, line 623)
  - `rc_defer_col` (struct, line 688)
  - `rc_defer` (struct, line 695)
  - `bui_mask_ctx` (struct, line 745)
  - `screen_flow_ctx` (struct, line 758)
  - `png_flow_ctx` (struct, line 797)
  - `frag_hit` (struct, line 812)
  - `frame_tgt` (struct, line 821)
  - `freebug_window` (struct, line 850)
  - `rc_rowkind` (enum, line 97)
  - `font_size` (type_alias, line 24) `typedef struct rc_frag { double x, width, font_size;`
  - `on` (type_alias, line 100) `typedef struct rc_view { int on;`
  - `kind` (type_alias, line 101) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 134) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 213) `typedef struct rc_table_ctx { int cid;`
  - `noof` (type_alias, line 224) `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;`
  - `cont_id` (type_alias, line 236) `typedef struct rc_grow_cont { int cont_id;`
  - `block_id` (type_alias, line 336) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 457) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 580) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 623) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 688) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 695) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 811) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 821) `typedef struct frame_tgt { uint32_t uid;`
  - `rc_layout_reset` (function, line 321) `static inline void rc_layout_reset(rc_layout *L, int measure)`
  - `rc_state_reset` (function, line 576) `static inline void rc_state_reset(rc_state *s)`
  - `smaller` (function, line 168) `* size when the content is smaller (height) or wider (min-width);`
  - `it` (function, line 647) `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`
  - `FREEDOM_BUI_LAYOUT_H` (macro, line 7) `#define FREEDOM_BUI_LAYOUT_H`
  - `RC_TABLE_SOLVED_N` (macro, line 221) `#define RC_TABLE_SOLVED_N`
  - `RC_IBOX_MAX` (macro, line 442) `#define RC_IBOX_MAX`
  - `RC_BOX_STACK_MAX` (macro, line 444) `#define RC_BOX_STACK_MAX`
  - `RC_FLOAT_MAX` (macro, line 448) `#define RC_FLOAT_MAX`
  - `RC_FLOAT_FIT_MIN` (macro, line 455) `#define RC_FLOAT_FIT_MIN`
  - `RC_FLOAT_STRUT` (macro, line 456) `#define RC_FLOAT_STRUT`
  - `RC_GLUE_TAIL_MAX` (macro, line 617) `#define RC_GLUE_TAIL_MAX`
  - `FLEX_MEASURE_W` (macro, line 633) `#define FLEX_MEASURE_W`
  - `FLEX_MIN_MEASURE_W` (macro, line 638) `#define FLEX_MIN_MEASURE_W`
  - `BALANCE_MAX_LINES` (macro, line 643) `#define BALANCE_MAX_LINES`
  - `RC_ATOM_SCAN` (macro, line 651) `#define RC_ATOM_SCAN`
  - `RC_COL_FREE_MAX` (macro, line 662) `#define RC_COL_FREE_MAX`
  - `RC_MAX_OUT_OF_FLOW` (macro, line 667) `#define RC_MAX_OUT_OF_FLOW`
  - `RC_OOF_PENDING` (macro, line 672) `#define RC_OOF_PENDING`
  - `RC_DEFER_COLS` (macro, line 686) `#define RC_DEFER_COLS`
  - `RC_DEFER_RANGES` (macro, line 687) `#define RC_DEFER_RANGES`
  - `RC_DEFER_BAND_RUNS` (macro, line 720) `#define RC_DEFER_BAND_RUNS`
  - `RC_IBOX_ALIGN_SLACK` (macro, line 726) `#define RC_IBOX_ALIGN_SLACK`
  - `BUI_CONIC_SLICES` (macro, line 728) `#define BUI_CONIC_SLICES`
  - `ROW_PAINT_ALL` (macro, line 730) `#define ROW_PAINT_ALL`
  - `ROW_PAINT_BAND` (macro, line 731) `#define ROW_PAINT_BAND`
  - `ROW_PAINT_CONTENT` (macro, line 732) `#define ROW_PAINT_CONTENT`
  - `OV_MAX_DEPTH` (macro, line 735) `#define OV_MAX_DEPTH`
  - `PDF_PAGE_W` (macro, line 773) `#define PDF_PAGE_W`
  - `PDF_PAGE_H` (macro, line 774) `#define PDF_PAGE_H`
  - `PDF_MARGIN` (macro, line 775) `#define PDF_MARGIN`
  - `PNG_PAGE_W` (macro, line 781) `#define PNG_PAGE_W`
  - `PNG_MARGIN` (macro, line 792) `#define PNG_MARGIN`
  - `PNG_MAX_H` (macro, line 793) `#define PNG_MAX_H`
  - `FRAME_BOX_MAX` (macro, line 806) `#define FRAME_BOX_MAX`
  - `BOX_HIT_MAX` (macro, line 817) `#define BOX_HIT_MAX`
  - `FBW_W` (macro, line 836) `#define FBW_W`
  - `FBW_H` (macro, line 837) `#define FBW_H`
  - `FBW_HEADER` (macro, line 838) `#define FBW_HEADER`
  - `FBW_TABBAR` (macro, line 839) `#define FBW_TABBAR`
  - `FBW_TOP` (macro, line 840) `#define FBW_TOP`
  - `FBW_TAB_PAD` (macro, line 841) `#define FBW_TAB_PAD`
  - `FBW_PAD` (macro, line 842) `#define FBW_PAD`
  - `FBW_LINE` (macro, line 843) `#define FBW_LINE`
  - `FBW_GUTTER` (macro, line 844) `#define FBW_GUTTER`
  - `FBW_MIN_SPLIT` (macro, line 845) `#define FBW_MIN_SPLIT`
  - `FBW_MAX_SPLIT` (macro, line 846) `#define FBW_MAX_SPLIT`
  - `FBW_COPY_BTN_W` (macro, line 847) `#define FBW_COPY_BTN_W`
  - `FBW_COPY_BTN_H` (macro, line 848) `#define FBW_COPY_BTN_H`
  - `TIMING_QUIET_MS` (macro, line 881) `#define TIMING_QUIET_MS`
  - `GUI_EVAL_DEFAULT_AFTER_MS` (macro, line 889) `#define GUI_EVAL_DEFAULT_AFTER_MS`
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
  - `image_min_width` (function, line 588) `double image_min_width(const rd_doc *doc, const rd_block *blk)`
  - `image_display_size` (function, line 593) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 682) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 714) `void rebuild_inputs(browser_window *w)`
  - `select_opts_of` (function, line 741) `static const char *select_opts_of(const rd_block *b)`
  - `refresh_inputs` (function, line 746) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 783) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 791) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 798) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 811) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 819) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 836) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 837) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 839) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 898) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 904) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 928) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 937) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 938) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 948) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 980) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 981) `void net_ctx_unlock(browser_window *w)`
  - `net_host_refused` (function, line 983) `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
  - `gui_sub_own` (function, line 994) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 1009) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 1024) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `ext_net_prepare` (function, line 1039) `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1067) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_deliver` (function, line 1114) `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...`
  - `ext_net_perform` (function, line 1130) `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `ext_sub_redirected` (function, line 1158) `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...`
  - `gui_sub_perform` (function, line 1176) `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...`
  - `gui_sub_fetch` (function, line 1281) `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...`
  - `gui_subresource_fetch` (function, line 1316) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_ext_fetch` (function, line 1327) `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...`
  - `gui_net_ctx_free` (function, line 1339) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1346) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1361) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1368) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1421) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1434) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1454) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 440) `* and enable each proxy ("1" => the default port);`
  - `gui_image_prepare` (function, line 1276) `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
  - `hb_is_allowlisted` (function, line 1405) `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
  - `proceed` (function, line 1451) `* may proceed (cfg and pr->allowlisted are then set);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_INITIATOR` (macro, line 1035) `#define EXT_INITIATOR`
  - `SUB_REDIRECT` (macro, line 1154) `#define SUB_REDIRECT`
- Depends on: `gui/bui_shared.h`, `include/header_ops.h`

## gui/bui_mask_img.c
- Doc: bui_mask_img -- paints a mask-image: url() layer into a mask surface.
- Layer: utility
- Language: c
- Symbols:
  - `bui_paint_mask_image` (function, line 17) `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`
- Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
