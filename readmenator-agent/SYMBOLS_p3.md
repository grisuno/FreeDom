# Symbols (page 3 of 36)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `cursor_at_point` | function | `gui/bui_hit.c:419` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `doc_hit_at` | function | `gui/bui_hit.c:629` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,    ...` |
| `frag_at_point` | function | `gui/bui_hit.c:492` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:1010` | `void frag_hold_check(browser_window *w)` |
| `fragment` | function | `gui/bui_hit.c:410` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:707` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:803` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:845` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:817` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_node_at` | function | `gui/bui_hit.c:648` | `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,                  ...` |
| `frame_press` | function | `gui/bui_hit.c:776` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_row_hit` | function | `gui/bui_hit.c:679` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:729` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:769` | `void frames_after_input(browser_window *w)` |
| `hit_cursor` | function | `gui/bui_hit.c:414` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:257` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_image` | function | `gui/bui_hit.c:292` | `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:16` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_content` | function | `gui/bui_hit.c:159` | `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py, ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:26` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_pictures` | function | `gui/bui_hit.c:123` | `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...` |
| `hit_layout_rows` | function | `gui/bui_hit.c:41` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,    ...` |
| `hit_node` | function | `gui/bui_hit.c:483` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:32` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/bui_hit.c:250` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `image_at_point` | function | `gui/bui_hit.c:298` | `const rd_block *image_at_point(browser_window *w, double px, double py)` |
| `link_at_point` | function | `gui/bui_hit.c:264` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:1060` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:1034` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:456` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `paint_level` | function | `gui/bui_hit.c:106` | `static long paint_level(const rd_doc *doc, int id, int other)` |
| `pic_guard` | struct | `gui/bui_hit.c:222` | `` |
| `rect_through` | function | `gui/bui_hit.c:526` | `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:384` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `row_picture_rect` | function | `gui/bui_hit.c:74` | `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,   ...` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:947` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:972` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `started` | function | `gui/bui_hit.c:914` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `sublayout_occludes` | function | `gui/bui_hit.c:169` | `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy, ...` |
| `surface_at` | function | `gui/bui_hit.c:91` | `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...` |
| `url_fragment` | function | `gui/bui_hit.c:953` | `const char *url_fragment(const char *url)` |
| `video_at_point` | function | `gui/bui_hit.c:335` | `const char *video_at_point(browser_window *w, double px, double py,                              ...` |
| `walk_frags` | function | `gui/bui_hit.c:191` | `static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,         ...` |
| `_GNU_SOURCE` | macro | `gui/bui_iscroll.c:6` | `#define _GNU_SOURCE` |
| `anything_scrolls` | function | `gui/bui_iscroll.c:340` | `static int anything_scrolls(rc_layout *L)` |
| `apply_ctx` | struct | `gui/bui_iscroll.c:31` | `` |
| `bottom` | type_alias | `gui/bui_iscroll.c:29` | `typedef struct scroller { double move, top, bottom;` |
| `box_anchor` | function | `gui/bui_iscroll.c:306` | `static int box_anchor(rc_layout *L, const rc_box *bx)` |
| `box_of_nodes` | function | `gui/bui_iscroll.c:261` | `static int box_of_nodes(const browser_window *w, rc_layout *L, const dom_node_id *h, size_t n)` |
| `carried` | function | `gui/bui_iscroll.c:39` | `static double carried(const apply_ctx *a, int bid, int self, rc_view *view)` |
| `gather` | function | `gui/bui_iscroll.c:70` | `static int gather(const browser_window *w, rc_layout *L, apply_ctx *a, int *any)` |
| `held_thumb` | struct | `gui/bui_iscroll.c:350` | `` |
| `iscroll_apply` | function | `gui/bui_iscroll.c:143` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh)` |
| `iscroll_by` | function | `gui/bui_iscroll.c:189` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate)` |
| `iscroll_container` | function | `gui/bui_iscroll.c:14` | `int iscroll_container(const pv_box_def *d)` |
| `iscroll_drag_to` | function | `gui/bui_iscroll.c:381` | `void iscroll_drag_to(browser_window *w)` |
| `iscroll_misses` | function | `gui/bui_iscroll.c:24` | `int iscroll_misses(const rc_view *v, double y)` |
| `iscroll_move` | function | `gui/bui_iscroll.c:206` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta)` |
| `iscroll_out_of_view` | function | `gui/bui_iscroll.c:20` | `int iscroll_out_of_view(const rc_view *v, double top, double h)` |
| `iscroll_page` | function | `gui/bui_iscroll.c:219` | `void iscroll_page(browser_window *w)` |
| `iscroll_paint_thumb` | function | `gui/bui_iscroll.c:391` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w)` |
| `iscroll_press` | function | `gui/bui_iscroll.c:371` | `int iscroll_press(browser_window *w)` |
| `iscroll_request` | function | `gui/bui_iscroll.c:244` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n)` |
| `iscroll_reveal` | function | `gui/bui_iscroll.c:274` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,      ...` |
| `iscroll_settle` | function | `gui/bui_iscroll.c:226` | `void iscroll_settle(browser_window *w, const rc_layout *L)` |
| `iscroll_step` | function | `gui/bui_iscroll.c:214` | `void iscroll_step(browser_window *w)` |
| `iscroll_views` | function | `gui/bui_iscroll.c:154` | `void iscroll_views(const browser_window *w, rc_layout *L)` |
| `limit_views` | function | `gui/bui_iscroll.c:115` | `static void limit_views(const apply_ctx *a, rc_layout *L)` |
| `names` | function | `gui/bui_iscroll.c:255` | `static int names(const dom_node_id *h, size_t n, dom_node_id node)` |
| `page_layout_at` | function | `gui/bui_iscroll.c:57` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy)` |
| `page_layout_count` | function | `gui/bui_iscroll.c:67` | `size_t page_layout_count(const rc_layout *L)` |
| `scroller` | struct | `gui/bui_iscroll.c:29` | `` |
| `scroller_around` | function | `gui/bui_iscroll.c:175` | `static const rc_box *scroller_around(const browser_window *w, rc_layout *L, int bid, double delta...` |
| `scroller_box` | function | `gui/bui_iscroll.c:164` | `static const rc_box *scroller_box(rc_layout *L, int bid, double *dy)` |
| `shift` | function | `gui/bui_iscroll.c:91` | `static void shift(const apply_ctx *a, rc_layout *L)` |
| `thumb_now` | function | `gui/bui_iscroll.c:353` | `static int thumb_now(browser_window *w, held_thumb *t)` |
| `thumb_on_screen` | function | `gui/bui_iscroll.c:318` | `static int thumb_on_screen(browser_window *w, const rc_layout *L, int anchor, double left, double...` |
| `thumb_rect` | function | `gui/bui_iscroll.c:296` | `static int thumb_rect(const rc_box *bx, double left, double origin, double *x, double *y, double *h)` |
| `view_in` | function | `gui/bui_iscroll.c:108` | `static void view_in(rc_view *v, const apply_ctx *a, int bid, int self, double dy)` |
| `_GNU_SOURCE` | macro | `gui/bui_items.c:6` | `#define _GNU_SOURCE` |
| `alone` | function | `gui/bui_items.c:293` | `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...` |
| `atom_is_one_line` | function | `gui/bui_items.c:605` | `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)` |
| `atom_opens_line` | function | `gui/bui_items.c:1208` | `int atom_opens_line(const rd_doc *doc, size_t i)` |
| `balanced_wrap_width` | function | `gui/bui_items.c:870` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,             ...` |
| `blank_row` | function | `gui/bui_items.c:593` | `static int blank_row(const rc_layout *M, const rc_row *r)` |
| `block_space_px` | function | `gui/bui_items.c:309` | `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `box_declared_content_w` | function | `gui/bui_items.c:556` | `double box_declared_content_w(const pv_box_def *d)` |
| `box_edge_px` | function | `gui/bui_items.c:143` | `double box_edge_px(int wpx)` |
| `box_inside_item` | function | `gui/bui_items.c:1303` | `int box_inside_item(const rd_doc *doc, int bid, int cbox)` |
| `box_is_strict_descendant` | function | `gui/bui_items.c:251` | `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` |
| `box_min_width` | function | `gui/bui_items.c:159` | `double box_min_width(const pv_box_def *d, double cb_w)` |
| `box_under` | function | `gui/bui_items.c:1292` | `int box_under(const rd_doc *doc, int child, int anc)` |
| `chain_has` | function | `gui/bui_items.c:637` | `static int chain_has(const int *chain, int n, int id)` |
| `child_cont_at_level` | function | `gui/bui_items.c:1248` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `cont_bound_box` | function | `gui/bui_items.c:957` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)` |
| `cont_element_box` | function | `gui/bui_items.c:1309` | `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)` |
| `cont_gap_px` | function | `gui/bui_items.c:927` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `cont_in_view` | function | `gui/bui_items.c:1267` | `int cont_in_view(const rd_doc *doc, int cid)` |
| `container` | function | `gui/bui_items.c:429` | `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);` |
| `container_box_of` | function | `gui/bui_items.c:397` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)` |
| `def_declared_width` | function | `gui/bui_items.c:918` | `double def_declared_width(const pv_box_def *d, double avail_w)` |
| `def_width_cap` | function | `gui/bui_items.c:912` | `double def_width_cap(const pv_box_def *d, double avail_w)` |
| `empty_atom_outer_w` | function | `gui/bui_items.c:536` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` |
| `flex_item_basis` | function | `gui/bui_items.c:1100` | `double flex_item_basis(cairo_t *cr, const browser_window *w,                               const ...` |
| `flows_as_text` | function | `gui/bui_items.c:1179` | `static int flows_as_text(const rd_block *b)` |
| `icon_atom_box` | function | `gui/bui_items.c:1164` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` |
| `inline_chain` | function | `gui/bui_items.c:618` | `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,  ...` |
| `inline_floor_slack` | function | `gui/bui_items.c:650` | `static double inline_floor_slack(const pv_box_def *d, double used)` |
| `inline_side_w` | function | `gui/bui_items.c:643` | `static double inline_side_w(const pv_box_def *d, int right)` |
| `inside` | function | `gui/bui_items.c:576` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `item_at_level` | function | `gui/bui_items.c:1224` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_child_cont` | function | `gui/bui_items.c:1239` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)` |
| `item_contribution` | function | `gui/bui_items.c:972` | `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `item_declared_basis` | function | `gui/bui_items.c:940` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd,                              ...` |
| `item_inner_inset` | function | `gui/bui_items.c:812` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms)` |
| `item_least_w` | function | `gui/bui_items.c:935` | `double item_least_w(const item_sides *sd)` |
| `item_max_contribution` | function | `gui/bui_items.c:1022` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `item_root_box` | function | `gui/bui_items.c:124` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/bui_items.c:50` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_run_floats` | function | `gui/bui_items.c:1029` | `static int item_run_floats(const rd_doc *doc, const rd_block *b)` |
| `item_sides_at_level` | function | `gui/bui_items.c:326` | `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,         ...` |
| `item_sides_at_level_raw` | function | `gui/bui_items.c:345` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `itself` | function | `gui/bui_items.c:132` | `* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)` |
| `layout` | function | `gui/bui_items.c:1014` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)...` |
| `lines_at` | function | `gui/bui_items.c:857` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `measure_cell_w` | function | `gui/bui_items.c:848` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` |
| `measure_flow` | function | `gui/bui_items.c:668` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `measure_inner_w` | function | `gui/bui_items.c:835` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...` |
| `measure_root` | function | `gui/bui_items.c:660` | `static int measure_root(const rd_doc *doc, size_t k, int root)` |
| `measure_runs_w` | function | `gui/bui_items.c:674` | `static double measure_runs_w(cairo_t *cr, const browser_window *w,                               ...` |
| `nested_cont_basis` | function | `gui/bui_items.c:1047` | `double nested_cont_basis(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_wrap_outer` | function | `gui/bui_items.c:274` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                         ...` |
| `nothing` | function | `gui/bui_items.c:487` | `* element is compressible: it contributes nothing (CSS Sizing 3 5.2.2), * so a 100%-wide cover does not inflate its...` |
| `rc_box_copy_decoration` | function | `gui/bui_items.c:170` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `root_cont_in` | function | `gui/bui_items.c:1322` | `int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/bui_items.c:1281` | `int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/bui_items.c:476` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `run_cap_in_box` | function | `gui/bui_items.c:898` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)` |
| `run_is_content` | function | `gui/bui_items.c:40` | `static int run_is_content(const rd_block *bk)` |
| `run_width_cap` | function | `gui/bui_items.c:908` | `double run_width_cap(const rd_block *b, double avail_w)` |
| `runs_flow` | function | `gui/bui_items.c:1037` | `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)` |
| `sized_atom_outer_w` | function | `gui/bui_items.c:523` | `static double sized_atom_outer_w(const pv_box_def *d)` |
| `sized_block_content_w` | function | `gui/bui_items.c:547` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `table` | function | `gui/bui_items.c:419` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `text` | function | `gui/bui_items.c:979` | `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...` |
| `text_atom_continues_line` | function | `gui/bui_items.c:1181` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `them` | function | `gui/bui_items.c:103` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `width` | function | `gui/bui_items.c:751` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `_GNU_SOURCE` | macro | `gui/bui_keys.c:6` | `#define _GNU_SOURCE` |
| `clipboard_copy` | function | `gui/bui_keys.c:304` | `void clipboard_copy(browser_window *w)` |
| `clipboard_cut` | function | `gui/bui_keys.c:362` | `void clipboard_cut(browser_window *w)` |
| `clipboard_from_page` | function | `gui/bui_keys.c:352` | `void clipboard_from_page(browser_window *w, const tab_page *page)` |
| `clipboard_set` | function | `gui/bui_keys.c:334` | `void clipboard_set(browser_window *w, const char *text)` |
| `control` | function | `gui/bui_keys.c:3` | `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...` |
| `data_device_data_offer` | function | `gui/bui_keys.c:47` | `static void data_device_data_offer(void *data, struct wl_data_device *dev,                       ...` |
| `data_device_drop` | function | `gui/bui_keys.c:88` | `static void data_device_drop(void *d, struct wl_data_device *dev)` |
| `data_device_enter` | function | `gui/bui_keys.c:78` | `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,              ...` |
| `data_device_leave` | function | `gui/bui_keys.c:83` | `static void data_device_leave(void *d, struct wl_data_device *dev)` |
| `data_device_motion` | function | `gui/bui_keys.c:84` | `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,                  ...` |
| `data_device_selection` | function | `gui/bui_keys.c:59` | `static void data_device_selection(void *data, struct wl_data_device *dev,                        ...` |
| `data_offer_action` | function | `gui/bui_keys.c:37` | `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_offer_source_actions` | function | `gui/bui_keys.c:34` | `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_source_cancelled` | function | `gui/bui_keys.c:99` | `static void data_source_cancelled(void *data, struct wl_data_source *src)` |
| `data_source_send` | function | `gui/bui_keys.c:105` | `static void data_source_send(void *data, struct wl_data_source *src,                             ...` |
| `data_source_target` | function | `gui/bui_keys.c:118` | `static void data_source_target(void *d, struct wl_data_source *s, const char *m)` |
| `dispatch_js_event` | function | `gui/bui_keys.c:464` | `void dispatch_js_event(browser_window *w, dom_node_id node_id,                               cons...` |
| `dispatch_key` | function | `gui/bui_keys.c:701` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...` |
| `dispatch_mouse_release` | function | `gui/bui_keys.c:505` | `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)` |
| `fip_click` | function | `gui/bui_keys.c:605` | `int fip_click(browser_window *w, double x, double y)` |
| `fip_close_bar` | function | `gui/bui_keys.c:535` | `void fip_close_bar(browser_window *w)` |
| `fip_edited` | function | `gui/bui_keys.c:555` | `static void fip_edited(browser_window *w)` |
| `fip_focus` | function | `gui/bui_keys.c:515` | `static void fip_focus(browser_window *w)` |
| `fip_hot_at` | function | `gui/bui_keys.c:620` | `chl_find_part fip_hot_at(const browser_window *w, double x, double y)` |
| `fip_key` | function | `gui/bui_keys.c:572` | `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,       ...` |
| `fip_open_bar` | function | `gui/bui_keys.c:524` | `void fip_open_bar(browser_window *w)` |
| `fip_step` | function | `gui/bui_keys.c:546` | `static void fip_step(browser_window *w, int dir)` |
| `fip_type` | function | `gui/bui_keys.c:561` | `static void fip_type(browser_window *w, const char *s, size_t n)` |
| `focus_next_field` | function | `gui/bui_keys.c:715` | `static void focus_next_field(browser_window *w, int dir)` |
| `freebug_copy_console` | function | `gui/bui_keys.c:130` | `void freebug_copy_console(browser_window *w)` |
| `handle_key_press` | function | `gui/bui_keys.c:733` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `insert_pasted_text` | function | `gui/bui_keys.c:206` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `key_is_repeatable` | function | `gui/bui_keys.c:1175` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_mark_sent` | function | `gui/bui_keys.c:672` | `static void key_mark_sent(browser_window *w)` |
| `key_released` | function | `gui/bui_keys.c:676` | `static void key_released(browser_window *w, uint32_t key)` |
| `key_repeat_arm` | function | `gui/bui_keys.c:1191` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/bui_keys.c:1215` | `void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/bui_keys.c:1204` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/bui_keys.c:407` | `const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/bui_keys.c:434` | `int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/bui_keys.c:392` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/bui_keys.c:1229` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/bui_keys.c:371` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/bui_keys.c:399` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/bui_keys.c:1271` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/bui_keys.c:1280` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `loop` | function | `gui/bui_keys.c:189` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `mime_is_text` | function | `gui/bui_keys.c:16` | `static int mime_is_text(const char *mime)` |
| `mouse_item` | function | `gui/bui_keys.c:481` | `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...` |
| `page_key_default` | function | `gui/bui_keys.c:628` | `void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `BALANCE_MAX_LINES` | macro | `gui/bui_layout.h:643` | `#define BALANCE_MAX_LINES` |
| `BOX_HIT_MAX` | macro | `gui/bui_layout.h:817` | `#define BOX_HIT_MAX` |
| `BUI_CONIC_SLICES` | macro | `gui/bui_layout.h:728` | `#define BUI_CONIC_SLICES` |
| `FBW_COPY_BTN_H` | macro | `gui/bui_layout.h:848` | `#define FBW_COPY_BTN_H` |
| `FBW_COPY_BTN_W` | macro | `gui/bui_layout.h:847` | `#define FBW_COPY_BTN_W` |
| `FBW_GUTTER` | macro | `gui/bui_layout.h:844` | `#define FBW_GUTTER` |
| `FBW_H` | macro | `gui/bui_layout.h:837` | `#define FBW_H` |
| `FBW_HEADER` | macro | `gui/bui_layout.h:838` | `#define FBW_HEADER` |
| `FBW_LINE` | macro | `gui/bui_layout.h:843` | `#define FBW_LINE` |
| `FBW_MAX_SPLIT` | macro | `gui/bui_layout.h:846` | `#define FBW_MAX_SPLIT` |
| `FBW_MIN_SPLIT` | macro | `gui/bui_layout.h:845` | `#define FBW_MIN_SPLIT` |
| `FBW_PAD` | macro | `gui/bui_layout.h:842` | `#define FBW_PAD` |
| `FBW_TABBAR` | macro | `gui/bui_layout.h:839` | `#define FBW_TABBAR` |
| `FBW_TAB_PAD` | macro | `gui/bui_layout.h:841` | `#define FBW_TAB_PAD` |
| `FBW_TOP` | macro | `gui/bui_layout.h:840` | `#define FBW_TOP` |
| `FBW_W` | macro | `gui/bui_layout.h:836` | `#define FBW_W` |
| `FLEX_MEASURE_W` | macro | `gui/bui_layout.h:633` | `#define FLEX_MEASURE_W` |
| `FLEX_MIN_MEASURE_W` | macro | `gui/bui_layout.h:638` | `#define FLEX_MIN_MEASURE_W` |
| `FRAME_BOX_MAX` | macro | `gui/bui_layout.h:806` | `#define FRAME_BOX_MAX` |
| `FREEDOM_BUI_LAYOUT_H` | macro | `gui/bui_layout.h:7` | `#define FREEDOM_BUI_LAYOUT_H` |
| `GUI_EVAL_DEFAULT_AFTER_MS` | macro | `gui/bui_layout.h:889` | `#define GUI_EVAL_DEFAULT_AFTER_MS` |
| `OV_MAX_DEPTH` | macro | `gui/bui_layout.h:735` | `#define OV_MAX_DEPTH` |
| `PDF_MARGIN` | macro | `gui/bui_layout.h:775` | `#define PDF_MARGIN` |
| `PDF_PAGE_H` | macro | `gui/bui_layout.h:774` | `#define PDF_PAGE_H` |
| `PDF_PAGE_W` | macro | `gui/bui_layout.h:773` | `#define PDF_PAGE_W` |
| `PNG_MARGIN` | macro | `gui/bui_layout.h:792` | `#define PNG_MARGIN` |
| `PNG_MAX_H` | macro | `gui/bui_layout.h:793` | `#define PNG_MAX_H` |
| `PNG_PAGE_W` | macro | `gui/bui_layout.h:781` | `#define PNG_PAGE_W` |
| `RC_ATOM_SCAN` | macro | `gui/bui_layout.h:651` | `#define RC_ATOM_SCAN` |
| `RC_BOX_STACK_MAX` | macro | `gui/bui_layout.h:444` | `#define RC_BOX_STACK_MAX` |
| `RC_COL_FREE_MAX` | macro | `gui/bui_layout.h:662` | `#define RC_COL_FREE_MAX` |
| `RC_DEFER_BAND_RUNS` | macro | `gui/bui_layout.h:720` | `#define RC_DEFER_BAND_RUNS` |
| `RC_DEFER_COLS` | macro | `gui/bui_layout.h:686` | `#define RC_DEFER_COLS` |
| `RC_DEFER_RANGES` | macro | `gui/bui_layout.h:687` | `#define RC_DEFER_RANGES` |
| `RC_FLOAT_FIT_MIN` | macro | `gui/bui_layout.h:455` | `#define RC_FLOAT_FIT_MIN` |
| `RC_FLOAT_MAX` | macro | `gui/bui_layout.h:448` | `#define RC_FLOAT_MAX` |
| `RC_FLOAT_STRUT` | macro | `gui/bui_layout.h:456` | `#define RC_FLOAT_STRUT` |
| `RC_GLUE_TAIL_MAX` | macro | `gui/bui_layout.h:617` | `#define RC_GLUE_TAIL_MAX` |
| `RC_IBOX_ALIGN_SLACK` | macro | `gui/bui_layout.h:726` | `#define RC_IBOX_ALIGN_SLACK` |
| `RC_IBOX_MAX` | macro | `gui/bui_layout.h:442` | `#define RC_IBOX_MAX` |
| `RC_MAX_OUT_OF_FLOW` | macro | `gui/bui_layout.h:667` | `#define RC_MAX_OUT_OF_FLOW` |
| `RC_OOF_PENDING` | macro | `gui/bui_layout.h:672` | `#define RC_OOF_PENDING` |
| `RC_TABLE_SOLVED_N` | macro | `gui/bui_layout.h:221` | `#define RC_TABLE_SOLVED_N` |
| `ROW_PAINT_ALL` | macro | `gui/bui_layout.h:730` | `#define ROW_PAINT_ALL` |
| `ROW_PAINT_BAND` | macro | `gui/bui_layout.h:731` | `#define ROW_PAINT_BAND` |
| `ROW_PAINT_CONTENT` | macro | `gui/bui_layout.h:732` | `#define ROW_PAINT_CONTENT` |
| `TIMING_QUIET_MS` | macro | `gui/bui_layout.h:881` | `#define TIMING_QUIET_MS` |
| `block_id` | type_alias | `gui/bui_layout.h:336` | `typedef struct rc_open_box { int block_id;` |
| `bui_mask_ctx` | struct | `gui/bui_layout.h:745` | `` |
| `cid` | type_alias | `gui/bui_layout.h:213` | `typedef struct rc_table_ctx { int cid;` |
| `col` | type_alias | `gui/bui_layout.h:695` | `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];` |
| `col_founder_box` | type_alias | `gui/bui_layout.h:457` | `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...` |
| `cont_id` | type_alias | `gui/bui_layout.h:236` | `typedef struct rc_grow_cont { int cont_id;` |
| `family` | type_alias | `gui/bui_layout.h:580` | `typedef struct rc_ext { int family;` |
| `font_size` | type_alias | `gui/bui_layout.h:24` | `typedef struct rc_frag { double x, width, font_size;` |
| `frag_hit` | struct | `gui/bui_layout.h:812` | `` |
| `frame_tgt` | struct | `gui/bui_layout.h:821` | `` |
| `freebug_window` | struct | `gui/bui_layout.h:850` | `` |
| `h` | type_alias | `gui/bui_layout.h:134` | `typedef struct rc_box { double x, top, w, h;` |
| `it` | function | `gui/bui_layout.h:647` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_sides` | struct | `gui/bui_layout.h:623` | `` |
| `key` | type_alias | `gui/bui_layout.h:688` | `typedef struct rc_defer_col { int key;` |
| `kind` | type_alias | `gui/bui_layout.h:101` | `typedef struct rc_row { rc_rowkind kind;` |
| `mr` | type_alias | `gui/bui_layout.h:623` | `typedef struct item_sides { double ml, mr;` |
| `node` | type_alias | `gui/bui_layout.h:811` | `typedef struct frag_hit { dom_node_id node;` |
| `noof` | type_alias | `gui/bui_layout.h:224` | `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;` |
| `on` | type_alias | `gui/bui_layout.h:100` | `typedef struct rc_view { int on;` |
| `png_flow_ctx` | struct | `gui/bui_layout.h:797` | `` |
| `rc_box` | struct | `gui/bui_layout.h:134` | `` |
| `rc_defer` | struct | `gui/bui_layout.h:695` | `` |
| `rc_defer_col` | struct | `gui/bui_layout.h:688` | `` |
| `rc_ext` | struct | `gui/bui_layout.h:580` | `` |
| `rc_frag` | struct | `gui/bui_layout.h:25` | `` |
| `rc_grow_cont` | struct | `gui/bui_layout.h:236` | `` |
| `rc_grow_item` | struct | `gui/bui_layout.h:224` | `` |
| `rc_ibox` | struct | `gui/bui_layout.h:399` | `` |
| `rc_layout` | struct | `gui/bui_layout.h:246` | `` |
| `rc_layout_reset` | function | `gui/bui_layout.h:321` | `static inline void rc_layout_reset(rc_layout *L, int measure)` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:209` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:326` | `` |
| `rc_open_box` | struct | `gui/bui_layout.h:336` | `` |
| `rc_row` | struct | `gui/bui_layout.h:102` | `` |
| `rc_rowkind` | enum | `gui/bui_layout.h:97` | `` |
| `rc_state` | struct | `gui/bui_layout.h:458` | `` |
| `rc_state_reset` | function | `gui/bui_layout.h:576` | `static inline void rc_state_reset(rc_state *s)` |
| `rc_table_ctx` | struct | `gui/bui_layout.h:213` | `` |
| `rc_view` | struct | `gui/bui_layout.h:100` | `` |
| `screen_flow_ctx` | struct | `gui/bui_layout.h:758` | `` |
| `smaller` | function | `gui/bui_layout.h:168` | `* size when the content is smaller (height) or wider (min-width);` |
| `uid` | type_alias | `gui/bui_layout.h:821` | `typedef struct frame_tgt { uint32_t uid;` |
| `EXT_INITIATOR` | macro | `gui/bui_load.c:1039` | `#define EXT_INITIATOR` |
| `SUB_REDIRECT` | macro | `gui/bui_load.c:1158` | `#define SUB_REDIRECT` |
| `_GNU_SOURCE` | macro | `gui/bui_load.c:6` | `#define _GNU_SOURCE` |
| `aa_note` | function | `gui/bui_load.c:952` | `static void aa_note(browser_window *w, const char *abs, const char *host)` |
| `add_current_host_to_list` | function | `gui/bui_load.c:271` | `int add_current_host_to_list(browser_window *w, int sel)` |
| `apply_operator_override` | function | `gui/bui_load.c:942` | `void apply_operator_override(sf_config *cfg)` |
| `bookmark_star_state` | function | `gui/bui_load.c:398` | `int bookmark_star_state(const browser_window *w)` |
| `bookmark_toggle_current` | function | `gui/bui_load.c:405` | `void bookmark_toggle_current(browser_window *w)` |
| `build_file_origin` | function | `gui/bui_load.c:53` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` |
| `build_host_filter` | function | `gui/bui_load.c:67` | `hb_set *build_host_filter(void)` |
| `build_impersonate_optin` | function | `gui/bui_load.c:86` | `int build_impersonate_optin(void)` |
| `build_js_filter` | function | `gui/bui_load.c:83` | `hb_set *build_js_filter(void)` |
| `clear_doc` | function | `gui/bui_load.c:801` | `void clear_doc(browser_window *w)` |
| `ext_net_perform` | function | `gui/bui_load.c:1134` | `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `ext_net_prepare` | function | `gui/bui_load.c:1043` | `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_page_prepare` | function | `gui/bui_load.c:1028` | `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_sub_redirected` | function | `gui/bui_load.c:1162` | `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,    ...` |
| `fetch_follow_navigable` | function | `gui/bui_load.c:902` | `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,                                ...` |
| `fetch_post_navigable` | function | `gui/bui_load.c:908` | `sf_status fetch_post_navigable(const char *url, sf_config *cfg,                                  ...` |
| `find_bg_image` | function | `gui/bui_load.c:561` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` |
| `find_input_state` | function | `gui/bui_load.c:785` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` |
| `frame_auto_height` | function | `gui/bui_load.c:582` | `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` |
| `free_images` | function | `gui/bui_load.c:522` | `void free_images(browser_window *w)` |
| `free_inputs` | function | `gui/bui_load.c:514` | `static void free_inputs(browser_window *w)` |
| `freedom_write_dir` | function | `gui/bui_load.c:95` | `int freedom_write_dir(char *out, size_t cap)` |
| `gui_async_fetch` | function | `gui/bui_load.c:1372` | `int gui_async_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_ext_fetch` | function | `gui/bui_load.c:1331` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...` |
| `gui_image_fetch` | function | `gui/bui_load.c:1425` | `int gui_image_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch_bg` | function | `gui/bui_load.c:1438` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                          ...` |
| `gui_image_prepare` | function | `gui/bui_load.c:1280` | `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);` |
| `gui_net_ctx_free` | function | `gui/bui_load.c:1343` | `void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/bui_load.c:1350` | `gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/bui_load.c:1365` | `void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_sub_deliver` | function | `gui/bui_load.c:1118` | `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...` |
| `gui_sub_fetch` | function | `gui/bui_load.c:1285` | `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...` |
| `gui_sub_from` | function | `gui/bui_load.c:1013` | `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` |
| `gui_sub_own` | function | `gui/bui_load.c:998` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/bui_load.c:1180` | `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...` |
| `gui_sub_prepare` | function | `gui/bui_load.c:1071` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/bui_load.c:1320` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url,                       ...` |
| `hb_is_allowlisted` | function | `gui/bui_load.c:1409` | `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);` |
| `host_from_url` | function | `gui/bui_load.c:468` | `int host_from_url(const char *url, char *out, size_t outsz)` |
| `host_list_edit` | function | `gui/bui_load.c:216` | `int host_list_edit(browser_window *w, int sel, const char *host, int add)` |
| `image_display_size` | function | `gui/bui_load.c:594` | `int image_display_size(const browser_window *w, const rd_block *blk,                             ...` |
| `image_min_width` | function | `gui/bui_load.c:589` | `double image_min_width(const rd_doc *doc, const rd_block *blk)` |
| `img_css_h` | function | `gui/bui_load.c:841` | `uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/bui_load.c:840` | `uint32_t img_css_w(const tab_image *img)` |
| `init_net_config` | function | `gui/bui_load.c:443` | `void init_net_config(browser_window *w)` |
| `input_is_editable` | function | `gui/bui_load.c:508` | `int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/bui_load.c:501` | `static int input_is_interactive(int input_type)` |
| `is_http_url` | function | `gui/bui_load.c:457` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/bui_load.c:453` | `int is_https_url(const char *s)` |
| `list_append_host` | function | `gui/bui_load.c:117` | `static int list_append_host(const char *filename, const char *host)` |
| `list_replace` | function | `gui/bui_load.c:162` | `static int list_replace(const char *path, const char *txt)` |
| `list_text` | function | `gui/bui_load.c:148` | `static char *list_text(const char *path)` |
| `load_favorites` | function | `gui/bui_load.c:304` | `void load_favorites(browser_window *w)` |
| `load_requests_reset` | function | `gui/bui_load.c:815` | `void load_requests_reset(browser_window *w)` |
| `net_ctx_lock` | function | `gui/bui_load.c:984` | `void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/bui_load.c:985` | `void net_ctx_unlock(browser_window *w)` |
| `net_host_refused` | function | `gui/bui_load.c:987` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)` |
| `omni_refresh` | function | `gui/bui_load.c:341` | `void omni_refresh(browser_window *w)` |
| `page_host_allowlisted` | function | `gui/bui_load.c:932` | `int page_host_allowlisted(const browser_window *w)` |
| `placeholder_display_size` | function | `gui/bui_load.c:683` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,               ...` |
| `prepare_fetch` | function | `gui/bui_load.c:1458` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                          fe...` |
| `proceed` | function | `gui/bui_load.c:1455` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `profile_sync` | function | `gui/bui_load.c:372` | `void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/bui_load.c:440` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/bui_load.c:429` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `rebuild_inputs` | function | `gui/bui_load.c:715` | `void rebuild_inputs(browser_window *w)` |
| `refresh_inputs` | function | `gui/bui_load.c:747` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `reload_host_list` | function | `gui/bui_load.c:184` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/bui_load.c:389` | `void remember_visit(browser_window *w, const char *url)` |
| `rewrite_list` | function | `gui/bui_load.c:197` | `static int rewrite_list(const char *file, const char *host, he_edit op)` |
| `select_opts_of` | function | `gui/bui_load.c:742` | `static const char *select_opts_of(const rd_block *b)` |
| `set_cache` | function | `gui/bui_load.c:823` | `void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_doc` | function | `gui/bui_load.c:793` | `void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/bui_load.c:574` | `void set_packed_rgba(cairo_t *cr, int col)` |
| `surface_from_pixels` | function | `gui/bui_load.c:843` | `cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `toggle_fullscreen` | function | `gui/bui_load.c:486` | `void toggle_fullscreen(browser_window *w)` |
| `ui_set_operator_insecure` | function | `gui/bui_load.c:941` | `void ui_set_operator_insecure(int on)` |
| `bui_paint_mask_image` | function | `gui/bui_mask_img.c:17` | `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,                 ...` |
| `_GNU_SOURCE` | macro | `gui/bui_media.c:6` | `#define _GNU_SOURCE` |
| `bar` | function | `gui/bui_media.c:3` | `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...` |
| `blit_video_frame` | function | `gui/bui_media.c:536` | `int blit_video_frame(cairo_t *cr, browser_window *w,                             double x, double...` |
| `blocking` | function | `gui/bui_media.c:374` | `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);` |
| `hb_is_allowlisted` | function | `gui/bui_media.c:236` | `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);` |
| `paint_video_row` | function | `gui/bui_media.c:564` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `row_line_slack` | function | `gui/bui_media.c:636` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `v_read` | function | `gui/bui_media.c:34` | `static int v_read(int fd, void *buf, size_t n)` |
| `video_draw_rect` | function | `gui/bui_media.c:497` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/bui_media.c:244` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/bui_media.c:11` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/bui_media.c:265` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/bui_media.c:250` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_up` | function | `gui/bui_media.c:351` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/bui_media.c:275` | `int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/bui_media.c:398` | `double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/bui_media.c:390` | `void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/bui_media.c:90` | `void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/bui_media.c:420` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/bui_media.c:405` | `void video_toggle_pause(browser_window *w)` |
| `BUI_MENU_CHECK_W` | macro | `gui/bui_menu.c:14` | `#define BUI_MENU_CHECK_W` |
| `BUI_MENU_DIM` | macro | `gui/bui_menu.c:18` | `#define BUI_MENU_DIM` |
| `BUI_MENU_GLYPH` | macro | `gui/bui_menu.c:19` | `#define BUI_MENU_GLYPH` |
| `BUI_MENU_RADIUS` | macro | `gui/bui_menu.c:12` | `#define BUI_MENU_RADIUS` |
| `BUI_MENU_ROW_RADIUS` | macro | `gui/bui_menu.c:13` | `#define BUI_MENU_ROW_RADIUS` |
| `BUI_MENU_SHADOW` | macro | `gui/bui_menu.c:16` | `#define BUI_MENU_SHADOW` |
| `BUI_MENU_SHADOW_A` | macro | `gui/bui_menu.c:17` | `#define BUI_MENU_SHADOW_A` |
| `BUI_MENU_TEXT_PAD` | macro | `gui/bui_menu.c:15` | `#define BUI_MENU_TEXT_PAD` |
| `bui_paint_menu` | function | `gui/bui_menu.c:79` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)` |
| `paint_zoom_row` | function | `gui/bui_menu.c:43` | `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...` |
| `text_baseline` | function | `gui/bui_menu.c:31` | `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)` |
| `zoom_button` | function | `gui/bui_menu.c:37` | `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)` |
| `box_edges_x` | function | `gui/bui_minsize.c:6` | `static double box_edges_x(const pv_box_def *d)` |
| `box_min_content_w` | function | `gui/bui_minsize.c:143` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,               ...` |
| `cont_min_content_w` | function | `gui/bui_minsize.c:98` | `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `flex_item_min_main` | function | `gui/bui_minsize.c:161` | `double flex_item_min_main(cairo_t *cr, const browser_window *w,                                  ...` |
| `float_under` | function | `gui/bui_minsize.c:299` | `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)` |
| `flow_min_content_w` | function | `gui/bui_minsize.c:32` | `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `grid_flow_columns` | function | `gui/bui_minsize.c:216` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)` |
| `grid_intrinsic_w` | function | `gui/bui_minsize.c:274` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...` |
| `grid_item_cell` | function | `gui/bui_minsize.c:202` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)` |
| `grid_solve_columns` | function | `gui/bui_minsize.c:237` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...` |
| `grid_template` | function | `gui/bui_minsize.c:228` | `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` |
| `item_min_content_w` | function | `gui/bui_minsize.c:123` | `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `item_min_contribution` | function | `gui/bui_minsize.c:77` | `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `measure_float_lines_w` | function | `gui/bui_minsize.c:309` | `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...` |
| `run_compressible` | function | `gui/bui_minsize.c:27` | `static int run_compressible(const rd_block *bk)` |
| `sized_box_below` | function | `gui/bui_minsize.c:13` | `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` |
| `_GNU_SOURCE` | macro | `gui/bui_motion.c:6` | `#define _GNU_SOURCE` |
| `motion_background` | function | `gui/bui_motion.c:34` | `void motion_background(const pv_box_def *def, rc_box *bx)` |
| `motion_document` | function | `gui/bui_motion.c:10` | `void motion_document(browser_window *w)` |
| `motion_forget` | function | `gui/bui_motion.c:21` | `void motion_forget(browser_window *w)` |
| `motion_frame` | function | `gui/bui_motion.c:27` | `int motion_frame(browser_window *w)` |
| `MSE_MIN_GAP_MS` | macro | `gui/bui_mse.c:12` | `#define MSE_MIN_GAP_MS` |
| `MSE_PAINT_SHARE` | macro | `gui/bui_mse.c:11` | `#define MSE_PAINT_SHARE` |
| `_GNU_SOURCE` | macro | `gui/bui_mse.c:5` | `#define _GNU_SOURCE` |
| `mse_answer` | function | `gui/bui_mse.c:14` | `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)` |
| `mse_close_frame` | function | `gui/bui_mse.c:27` | `void mse_close_frame(void *engine)` |
| `mse_for_frame` | function | `gui/bui_mse.c:26` | `void *mse_for_frame(tab *t)` |
| `mse_for_tab` | function | `gui/bui_mse.c:19` | `msp_hub *mse_for_tab(tab *t)` |
| `mse_gap` | function | `gui/bui_mse.c:62` | `static uint64_t mse_gap(const browser_window *w)` |
| `mse_release` | function | `gui/bui_mse.c:15` | `static void mse_release(void *ctx)` |
| `mse_step` | function | `gui/bui_mse.c:79` | `void mse_step(browser_window *w)` |
| `mse_timeout` | function | `gui/bui_mse.c:68` | `int mse_timeout(browser_window *w, uint64_t now)` |
| `paint_mse_frame` | function | `gui/bui_mse.c:33` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,                     doub...` |
| `video_display_size` | function | `gui/bui_mse.c:97` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,              ...` |
| `video_row_rect` | function | `gui/bui_mse.c:119` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,        ...` |
| `GET` | function | `gui/bui_nav.c:1107` | `* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...` |
| `WIN_WAIT_MS` | macro | `gui/bui_nav.c:690` | `#define WIN_WAIT_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_nav.c:6` | `#define _GNU_SOURCE` |
| `apply_click_result` | function | `gui/bui_nav.c:766` | `int apply_click_result(browser_window *w, tab_page *page)` |
| `apply_history_ops` | function | `gui/bui_nav.c:240` | `void apply_history_ops(browser_window *w, const tab_page *page)` |
| `control_of_node` | function | `gui/bui_nav.c:845` | `static const rd_block *control_of_node(const browser_window *w, int node, int type)` |
| `do_load_as` | function | `gui/bui_nav.c:31` | `void do_load_as(browser_window *w, const char *url, nav_cause why)` |
| `focus_follow_page` | function | `gui/bui_nav.c:750` | `void focus_follow_page(browser_window *w, dom_node_id node)` |
| `follow_link` | function | `gui/bui_nav.c:49` | `static void follow_link(browser_window *w, const char *href)` |
| `form_has_password` | function | `gui/bui_nav.c:853` | `static int form_has_password(const browser_window *w, int node)` |
| `frame_owner_tab` | function | `gui/bui_nav.c:386` | `static int frame_owner_tab(const browser_window *w, uint32_t uid)` |
| `frames_apply` | function | `gui/bui_nav.c:174` | `static void frames_apply(browser_window *w, const tab_page *page)` |
| `frames_drain` | function | `gui/bui_nav.c:160` | `void frames_drain(browser_window *w)` |
| `gesture` | function | `gui/bui_nav.c:542` | `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);` |
| `gui_frame_top_msg` | function | `gui/bui_nav.c:147` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/bui_nav.c:424` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/bui_nav.c:432` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_navigate` | function | `gui/bui_nav.c:311` | `browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_port_hook` | function | `gui/bui_nav.c:459` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_ws_emit` | function | `gui/bui_nav.c:116` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `has_live_popup` | function | `gui/bui_nav.c:664` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `history_step` | function | `gui/bui_nav.c:252` | `void history_step(browser_window *w, int steps)` |
| `input_at_point` | function | `gui/bui_nav.c:1078` | `const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_default` | function | `gui/bui_nav.c:883` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_post` | function | `gui/bui_nav.c:873` | `void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/bui_nav.c:863` | `void input_pump(browser_window *w)` |
| `key_wait_step` | function | `gui/bui_nav.c:926` | `int key_wait_step(browser_window *w, uint64_t now)` |
| `load` | function | `gui/bui_nav.c:58` | `* without a load (spec/anchor.md);` |
| `more` | function | `gui/bui_nav.c:703` | `* more (a reply, a close);` |
| `on_tab_async` | function | `gui/bui_nav.c:942` | `void on_tab_async(browser_window *w)` |
| `open_link_background` | function | `gui/bui_nav.c:86` | `void open_link_background(browser_window *w, const char *href)` |
| `page_render_caps` | function | `gui/bui_nav.c:319` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `popup_open` | function | `gui/bui_nav.c:358` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:294` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:109` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:982` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:210` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:478` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:325` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_new_from_page` | function | `gui/bui_nav.c:38` | `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` |
| `tab_top_url` | function | `gui/bui_nav.c:335` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `vcl_layout` | function | `gui/bui_nav.c:1000` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_act_waits` | function | `gui/bui_nav.c:695` | `static int win_act_waits(browser_window *w, size_t i, int filling)` |
| `win_apply_ops` | function | `gui/bui_nav.c:394` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:509` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:673` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:704` | `int win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:341` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,                    ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:493` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:374` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:199` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `OUTER` | function | `gui/bui_oof.c:779` | `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:1081` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
