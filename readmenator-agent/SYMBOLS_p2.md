# Symbols (page 2 of 23)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `fbw_level_rgb` | function | `gui/bui_freebug.c:47` | `static void fbw_level_rgb(int level, double *r, double *g, double *b)` |
| `fbw_paint_pane` | function | `gui/bui_freebug.c:143` | `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` |
| `fbw_paint_tabs` | function | `gui/bui_freebug.c:110` | `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` |
| `fbw_split_y` | function | `gui/bui_freebug.c:11` | `static double fbw_split_y(const freebug_window *fb)` |
| `fbw_text_lines` | function | `gui/bui_freebug.c:92` | `static size_t fbw_text_lines(const char *t)` |
| `fbw_toplevel_close` | function | `gui/bui_freebug.c:432` | `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)` |
| `fbw_toplevel_configure` | function | `gui/bui_freebug.c:423` | `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,                           ...` |
| `fbw_xdg_surface_configure` | function | `gui/bui_freebug.c:415` | `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `freebug_complete` | function | `gui/bui_freebug.c:647` | `static void freebug_complete(browser_window *w)` |
| `freebug_destroy` | function | `gui/bui_freebug.c:477` | `void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/bui_freebug.c:20` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/bui_freebug.c:596` | `static void freebug_eval(browser_window *w)` |
| `freebug_handle_key` | function | `gui/bui_freebug.c:677` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                                const...` |
| `freebug_hide` | function | `gui/bui_freebug.c:399` | `static void freebug_hide(browser_window *w)` |
| `freebug_is_open` | function | `gui/bui_freebug.c:490` | `int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/bui_freebug.c:486` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/bui_freebug.c:174` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/bui_freebug.c:534` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/bui_freebug.c:589` | `void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/bui_freebug.c:781` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/bui_freebug.c:730` | `void freebug_pointer_button(browser_window *w, uint32_t serial,                                  ...` |
| `freebug_pointer_motion` | function | `gui/bui_freebug.c:759` | `void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/bui_freebug.c:395` | `void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/bui_freebug.c:386` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/bui_freebug.c:497` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/bui_freebug.c:639` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/bui_freebug.c:571` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/bui_freebug.c:442` | `void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/bui_freebug.c:472` | `void freebug_toggle(browser_window *w)` |
| `sees` | function | `gui/bui_freebug.c:504` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `Firefox` | function | `gui/bui_hit.c:280` | `* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...` |
| `SRQ_SMOOTH` | function | `gui/bui_hit.c:594` | `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when  * the...` |
| `_GNU_SOURCE` | macro | `gui/bui_hit.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_hit.c:149` | `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...` |
| `box_node_at` | function | `gui/bui_hit.c:11` | `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...` |
| `box_pointer_events_none` | function | `gui/bui_hit.c:214` | `static int box_pointer_events_none(const rd_doc *doc, int block_id)` |
| `box_rects` | function | `gui/bui_hit.c:341` | `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left, ...` |
| `cursor_at_point` | function | `gui/bui_hit.c:235` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `frag_at_point` | function | `gui/bui_hit.c:308` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:740` | `void frag_hold_check(browser_window *w)` |
| `fragment` | function | `gui/bui_hit.c:226` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:443` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:536` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:578` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:550` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_node_at` | function | `gui/bui_hit.c:379` | `static dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,           ...` |
| `frame_press` | function | `gui/bui_hit.c:510` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_row_hit` | function | `gui/bui_hit.c:413` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:465` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:503` | `void frames_after_input(browser_window *w)` |
| `hit_cursor` | function | `gui/bui_hit.c:230` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:99` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:16` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:26` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_rows` | function | `gui/bui_hit.c:39` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,    ...` |
| `hit_node` | function | `gui/bui_hit.c:299` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:32` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/bui_hit.c:78` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `link_at_point` | function | `gui/bui_hit.c:106` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:790` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:764` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:272` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:200` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:677` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:702` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `started` | function | `gui/bui_hit.c:644` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `url_fragment` | function | `gui/bui_hit.c:683` | `const char *url_fragment(const char *url)` |
| `video_at_point` | function | `gui/bui_hit.c:152` | `const char *video_at_point(browser_window *w, double px, double py,                              ...` |
| `_GNU_SOURCE` | macro | `gui/bui_items.c:6` | `#define _GNU_SOURCE` |
| `alone` | function | `gui/bui_items.c:284` | `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...` |
| `balanced_wrap_width` | function | `gui/bui_items.c:684` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,             ...` |
| `block_space_px` | function | `gui/bui_items.c:300` | `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `box_edge_px` | function | `gui/bui_items.c:140` | `double box_edge_px(int wpx)` |
| `box_is_strict_descendant` | function | `gui/bui_items.c:242` | `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` |
| `box_under` | function | `gui/bui_items.c:1064` | `int box_under(const rd_doc *doc, int child, int anc)` |
| `child_cont_at_level` | function | `gui/bui_items.c:1020` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `cont_gap_px` | function | `gui/bui_items.c:785` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `cont_in_view` | function | `gui/bui_items.c:1039` | `int cont_in_view(const rd_doc *doc, int cid)` |
| `container` | function | `gui/bui_items.c:420` | `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);` |
| `container_box_of` | function | `gui/bui_items.c:388` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)` |
| `def_declared_width` | function | `gui/bui_items.c:776` | `double def_declared_width(const pv_box_def *d, double avail_w)` |
| `def_width_cap` | function | `gui/bui_items.c:770` | `double def_width_cap(const pv_box_def *d, double avail_w)` |
| `empty_atom_outer_w` | function | `gui/bui_items.c:501` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` |
| `flex_item_basis` | function | `gui/bui_items.c:888` | `double flex_item_basis(cairo_t *cr, const browser_window *w,                               const ...` |
| `flex_item_min_main` | function | `gui/bui_items.c:939` | `double flex_item_min_main(cairo_t *cr, const browser_window *w,                                  ...` |
| `inside` | function | `gui/bui_items.c:542` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `item_at_level` | function | `gui/bui_items.c:1005` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_declared_basis` | function | `gui/bui_items.c:792` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd,                              ...` |
| `item_inner_inset` | function | `gui/bui_items.c:736` | `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `item_inner_inset_ex` | function | `gui/bui_items.c:705` | `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,             ...` |
| `item_root_box` | function | `gui/bui_items.c:121` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/bui_items.c:47` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_sides_at_level` | function | `gui/bui_items.c:317` | `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,         ...` |
| `item_sides_at_level_raw` | function | `gui/bui_items.c:336` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `itself` | function | `gui/bui_items.c:129` | `* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)` |
| `layout` | function | `gui/bui_items.c:874` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `lines_at` | function | `gui/bui_items.c:671` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `measure_item_content_w` | function | `gui/bui_items.c:746` | `double measure_item_content_w(cairo_t *cr, const browser_window *w,                              ...` |
| `measure_item_w_at` | function | `gui/bui_items.c:663` | `double measure_item_w_at(cairo_t *cr, const browser_window *w,                                 co...` |
| `measure_item_w_ex` | function | `gui/bui_items.c:561` | `double measure_item_w_ex(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_cont_basis` | function | `gui/bui_items.c:806` | `double nested_cont_basis(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_wrap_outer` | function | `gui/bui_items.c:265` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                         ...` |
| `rc_box_copy_decoration` | function | `gui/bui_items.c:160` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `root_cont_in` | function | `gui/bui_items.c:1081` | `int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/bui_items.c:1053` | `int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/bui_items.c:465` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `run_is_content` | function | `gui/bui_items.c:37` | `static int run_is_content(const rd_block *bk)` |
| `run_width_cap` | function | `gui/bui_items.c:766` | `double run_width_cap(const rd_block *b, double avail_w)` |
| `sized_block_content_w` | function | `gui/bui_items.c:520` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `table` | function | `gui/bui_items.c:410` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `text_atom_continues_line` | function | `gui/bui_items.c:980` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `them` | function | `gui/bui_items.c:100` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `width` | function | `gui/bui_items.c:619` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `_GNU_SOURCE` | macro | `gui/bui_keys.c:6` | `#define _GNU_SOURCE` |
| `clipboard_copy` | function | `gui/bui_keys.c:262` | `static void clipboard_copy(browser_window *w)` |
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
| `dispatch_js_event` | function | `gui/bui_keys.c:393` | `void dispatch_js_event(browser_window *w, dom_node_id node_id,                               cons...` |
| `dispatch_mouse_event` | function | `gui/bui_keys.c:411` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id,                                ...` |
| `fip_click` | function | `gui/bui_keys.c:518` | `int fip_click(browser_window *w, double x, double y)` |
| `fip_close_bar` | function | `gui/bui_keys.c:448` | `void fip_close_bar(browser_window *w)` |
| `fip_edited` | function | `gui/bui_keys.c:468` | `static void fip_edited(browser_window *w)` |
| `fip_focus` | function | `gui/bui_keys.c:428` | `static void fip_focus(browser_window *w)` |
| `fip_hot_at` | function | `gui/bui_keys.c:533` | `chl_find_part fip_hot_at(const browser_window *w, double x, double y)` |
| `fip_key` | function | `gui/bui_keys.c:485` | `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,       ...` |
| `fip_open_bar` | function | `gui/bui_keys.c:437` | `void fip_open_bar(browser_window *w)` |
| `fip_step` | function | `gui/bui_keys.c:459` | `static void fip_step(browser_window *w, int dir)` |
| `fip_type` | function | `gui/bui_keys.c:474` | `static void fip_type(browser_window *w, const char *s, size_t n)` |
| `freebug_copy_console` | function | `gui/bui_keys.c:130` | `void freebug_copy_console(browser_window *w)` |
| `handle_key_press` | function | `gui/bui_keys.c:586` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `insert_pasted_text` | function | `gui/bui_keys.c:198` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `key_is_repeatable` | function | `gui/bui_keys.c:1002` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_repeat_arm` | function | `gui/bui_keys.c:1018` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/bui_keys.c:1042` | `void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/bui_keys.c:1031` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/bui_keys.c:346` | `static const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/bui_keys.c:372` | `static int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/bui_keys.c:331` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/bui_keys.c:1056` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/bui_keys.c:310` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/bui_keys.c:338` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/bui_keys.c:1096` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/bui_keys.c:1105` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `loop` | function | `gui/bui_keys.c:189` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `mime_is_text` | function | `gui/bui_keys.c:16` | `static int mime_is_text(const char *mime)` |
| `page_key_default` | function | `gui/bui_keys.c:541` | `void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `BALANCE_MAX_LINES` | macro | `gui/bui_layout.h:521` | `#define BALANCE_MAX_LINES` |
| `BOX_HIT_MAX` | macro | `gui/bui_layout.h:705` | `#define BOX_HIT_MAX` |
| `BUI_CONIC_SLICES` | macro | `gui/bui_layout.h:606` | `#define BUI_CONIC_SLICES` |
| `FBW_COPY_BTN_H` | macro | `gui/bui_layout.h:736` | `#define FBW_COPY_BTN_H` |
| `FBW_COPY_BTN_W` | macro | `gui/bui_layout.h:735` | `#define FBW_COPY_BTN_W` |
| `FBW_GUTTER` | macro | `gui/bui_layout.h:732` | `#define FBW_GUTTER` |
| `FBW_H` | macro | `gui/bui_layout.h:725` | `#define FBW_H` |
| `FBW_HEADER` | macro | `gui/bui_layout.h:726` | `#define FBW_HEADER` |
| `FBW_LINE` | macro | `gui/bui_layout.h:731` | `#define FBW_LINE` |
| `FBW_MAX_SPLIT` | macro | `gui/bui_layout.h:734` | `#define FBW_MAX_SPLIT` |
| `FBW_MIN_SPLIT` | macro | `gui/bui_layout.h:733` | `#define FBW_MIN_SPLIT` |
| `FBW_PAD` | macro | `gui/bui_layout.h:730` | `#define FBW_PAD` |
| `FBW_TABBAR` | macro | `gui/bui_layout.h:727` | `#define FBW_TABBAR` |
| `FBW_TAB_PAD` | macro | `gui/bui_layout.h:729` | `#define FBW_TAB_PAD` |
| `FBW_TOP` | macro | `gui/bui_layout.h:728` | `#define FBW_TOP` |
| `FBW_W` | macro | `gui/bui_layout.h:724` | `#define FBW_W` |
| `FLEX_MEASURE_W` | macro | `gui/bui_layout.h:511` | `#define FLEX_MEASURE_W` |
| `FLEX_MIN_MEASURE_W` | macro | `gui/bui_layout.h:516` | `#define FLEX_MIN_MEASURE_W` |
| `FRAME_BOX_MAX` | macro | `gui/bui_layout.h:694` | `#define FRAME_BOX_MAX` |
| `FREEDOM_BUI_LAYOUT_H` | macro | `gui/bui_layout.h:7` | `#define FREEDOM_BUI_LAYOUT_H` |
| `GUI_EVAL_DEFAULT_AFTER_MS` | macro | `gui/bui_layout.h:777` | `#define GUI_EVAL_DEFAULT_AFTER_MS` |
| `OV_MAX_DEPTH` | macro | `gui/bui_layout.h:613` | `#define OV_MAX_DEPTH` |
| `PDF_MARGIN` | macro | `gui/bui_layout.h:663` | `#define PDF_MARGIN` |
| `PDF_PAGE_H` | macro | `gui/bui_layout.h:662` | `#define PDF_PAGE_H` |
| `PDF_PAGE_W` | macro | `gui/bui_layout.h:661` | `#define PDF_PAGE_W` |
| `PNG_MARGIN` | macro | `gui/bui_layout.h:680` | `#define PNG_MARGIN` |
| `PNG_MAX_H` | macro | `gui/bui_layout.h:681` | `#define PNG_MAX_H` |
| `PNG_PAGE_W` | macro | `gui/bui_layout.h:669` | `#define PNG_PAGE_W` |
| `RC_ATOM_SCAN` | macro | `gui/bui_layout.h:529` | `#define RC_ATOM_SCAN` |
| `RC_BOX_STACK_MAX` | macro | `gui/bui_layout.h:348` | `#define RC_BOX_STACK_MAX` |
| `RC_COL_FREE_MAX` | macro | `gui/bui_layout.h:540` | `#define RC_COL_FREE_MAX` |
| `RC_DEFER_BAND_RUNS` | macro | `gui/bui_layout.h:598` | `#define RC_DEFER_BAND_RUNS` |
| `RC_DEFER_COLS` | macro | `gui/bui_layout.h:564` | `#define RC_DEFER_COLS` |
| `RC_DEFER_RANGES` | macro | `gui/bui_layout.h:565` | `#define RC_DEFER_RANGES` |
| `RC_FLOAT_FIT_MIN` | macro | `gui/bui_layout.h:359` | `#define RC_FLOAT_FIT_MIN` |
| `RC_FLOAT_MAX` | macro | `gui/bui_layout.h:352` | `#define RC_FLOAT_MAX` |
| `RC_GLUE_TAIL_MAX` | macro | `gui/bui_layout.h:495` | `#define RC_GLUE_TAIL_MAX` |
| `RC_IBOX_ALIGN_SLACK` | macro | `gui/bui_layout.h:604` | `#define RC_IBOX_ALIGN_SLACK` |
| `RC_IBOX_MAX` | macro | `gui/bui_layout.h:346` | `#define RC_IBOX_MAX` |
| `RC_MAX_OUT_OF_FLOW` | macro | `gui/bui_layout.h:545` | `#define RC_MAX_OUT_OF_FLOW` |
| `RC_OOF_PENDING` | macro | `gui/bui_layout.h:550` | `#define RC_OOF_PENDING` |
| `RC_TABLE_SOLVED_N` | macro | `gui/bui_layout.h:193` | `#define RC_TABLE_SOLVED_N` |
| `ROW_PAINT_ALL` | macro | `gui/bui_layout.h:608` | `#define ROW_PAINT_ALL` |
| `ROW_PAINT_BAND` | macro | `gui/bui_layout.h:609` | `#define ROW_PAINT_BAND` |
| `ROW_PAINT_CONTENT` | macro | `gui/bui_layout.h:610` | `#define ROW_PAINT_CONTENT` |
| `TIMING_QUIET_MS` | macro | `gui/bui_layout.h:769` | `#define TIMING_QUIET_MS` |
| `block_id` | type_alias | `gui/bui_layout.h:263` | `typedef struct rc_open_box { int block_id;` |
| `bui_mask_ctx` | struct | `gui/bui_layout.h:623` | `` |
| `cid` | type_alias | `gui/bui_layout.h:186` | `typedef struct rc_table_ctx { int cid;` |
| `col` | type_alias | `gui/bui_layout.h:573` | `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];` |
| `col_founder_box` | type_alias | `gui/bui_layout.h:360` | `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...` |
| `family` | type_alias | `gui/bui_layout.h:461` | `typedef struct rc_ext { int family;` |
| `font_size` | type_alias | `gui/bui_layout.h:22` | `typedef struct rc_frag { double x, width, font_size;` |
| `frag_hit` | struct | `gui/bui_layout.h:700` | `` |
| `frame_tgt` | struct | `gui/bui_layout.h:709` | `` |
| `frame_undo` | struct | `gui/bui_layout.h:653` | `` |
| `freebug_window` | struct | `gui/bui_layout.h:738` | `` |
| `h` | type_alias | `gui/bui_layout.h:114` | `typedef struct rc_box { double x, top, w, h;` |
| `it` | function | `gui/bui_layout.h:525` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_sides` | struct | `gui/bui_layout.h:501` | `` |
| `key` | type_alias | `gui/bui_layout.h:566` | `typedef struct rc_defer_col { int key;` |
| `kind` | type_alias | `gui/bui_layout.h:90` | `typedef struct rc_row { rc_rowkind kind;` |
| `mr` | type_alias | `gui/bui_layout.h:501` | `typedef struct item_sides { double ml, mr;` |
| `node` | type_alias | `gui/bui_layout.h:699` | `typedef struct frag_hit { dom_node_id node;` |
| `png_flow_ctx` | struct | `gui/bui_layout.h:685` | `` |
| `rc_box` | struct | `gui/bui_layout.h:114` | `` |
| `rc_defer` | struct | `gui/bui_layout.h:573` | `` |
| `rc_defer_col` | struct | `gui/bui_layout.h:566` | `` |
| `rc_ext` | struct | `gui/bui_layout.h:461` | `` |
| `rc_frag` | struct | `gui/bui_layout.h:23` | `` |
| `rc_ibox` | struct | `gui/bui_layout.h:316` | `` |
| `rc_layout` | struct | `gui/bui_layout.h:195` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:182` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:253` | `` |
| `rc_open_box` | struct | `gui/bui_layout.h:263` | `` |
| `rc_row` | struct | `gui/bui_layout.h:91` | `` |
| `rc_rowkind` | enum | `gui/bui_layout.h:89` | `` |
| `rc_state` | struct | `gui/bui_layout.h:361` | `` |
| `rc_table_ctx` | struct | `gui/bui_layout.h:186` | `` |
| `screen_flow_ctx` | struct | `gui/bui_layout.h:636` | `` |
| `smaller` | function | `gui/bui_layout.h:143` | `* size when the content is smaller (height) or wider (min-width);` |
| `uid` | type_alias | `gui/bui_layout.h:709` | `typedef struct frame_tgt { uint32_t uid;` |
| `_GNU_SOURCE` | macro | `gui/bui_load.c:6` | `#define _GNU_SOURCE` |
| `aa_note` | function | `gui/bui_load.c:884` | `static void aa_note(browser_window *w, const char *abs, const char *host)` |
| `add_current_host_to_list` | function | `gui/bui_load.c:195` | `int add_current_host_to_list(browser_window *w, int sel)` |
| `apply_operator_override` | function | `gui/bui_load.c:874` | `void apply_operator_override(sf_config *cfg)` |
| `bookmark_star_state` | function | `gui/bui_load.c:323` | `int bookmark_star_state(const browser_window *w)` |
| `bookmark_toggle_current` | function | `gui/bui_load.c:330` | `void bookmark_toggle_current(browser_window *w)` |
| `build_file_origin` | function | `gui/bui_load.c:52` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` |
| `build_host_filter` | function | `gui/bui_load.c:66` | `hb_set *build_host_filter(void)` |
| `build_impersonate_optin` | function | `gui/bui_load.c:85` | `int build_impersonate_optin(void)` |
| `build_js_filter` | function | `gui/bui_load.c:82` | `hb_set *build_js_filter(void)` |
| `clear_doc` | function | `gui/bui_load.c:738` | `void clear_doc(browser_window *w)` |
| `fetch_follow_navigable` | function | `gui/bui_load.c:834` | `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,                                ...` |
| `fetch_post_navigable` | function | `gui/bui_load.c:840` | `sf_status fetch_post_navigable(const char *url, sf_config *cfg,                                  ...` |
| `find_bg_image` | function | `gui/bui_load.c:485` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` |
| `find_input_state` | function | `gui/bui_load.c:723` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` |
| `free_images` | function | `gui/bui_load.c:446` | `void free_images(browser_window *w)` |
| `free_inputs` | function | `gui/bui_load.c:438` | `static void free_inputs(browser_window *w)` |
| `freedom_write_dir` | function | `gui/bui_load.c:94` | `int freedom_write_dir(char *out, size_t cap)` |
| `gui_async_fetch` | function | `gui/bui_load.c:1046` | `int gui_async_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch` | function | `gui/bui_load.c:1094` | `int gui_image_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch_bg` | function | `gui/bui_load.c:1109` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                          ...` |
| `gui_net_ctx_free` | function | `gui/bui_load.c:1018` | `void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/bui_load.c:1025` | `gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/bui_load.c:1039` | `void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_sub_own` | function | `gui/bui_load.c:920` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/bui_load.c:974` | `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `gui_sub_prepare` | function | `gui/bui_load.c:933` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/bui_load.c:1004` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url,                       ...` |
| `hb_is_allowlisted` | function | `gui/bui_load.c:1175` | `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);` |
| `host_from_url` | function | `gui/bui_load.c:393` | `int host_from_url(const char *url, char *out, size_t outsz)` |
| `image_display_size` | function | `gui/bui_load.c:566` | `int image_display_size(const browser_window *w, const rd_block *blk,                             ...` |
| `img_css_h` | function | `gui/bui_load.c:773` | `uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/bui_load.c:772` | `uint32_t img_css_w(const tab_image *img)` |
| `init_net_config` | function | `gui/bui_load.c:368` | `void init_net_config(browser_window *w)` |
| `input_is_editable` | function | `gui/bui_load.c:432` | `int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/bui_load.c:426` | `static int input_is_interactive(int input_type)` |
| `is_http_url` | function | `gui/bui_load.c:382` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/bui_load.c:378` | `int is_https_url(const char *s)` |
| `list_append_host` | function | `gui/bui_load.c:116` | `static int list_append_host(const char *filename, const char *host)` |
| `load_favorites` | function | `gui/bui_load.c:229` | `void load_favorites(browser_window *w)` |
| `load_requests_reset` | function | `gui/bui_load.c:748` | `void load_requests_reset(browser_window *w)` |
| `net_ctx_lock` | function | `gui/bui_load.c:916` | `void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/bui_load.c:917` | `void net_ctx_unlock(browser_window *w)` |
| `omni_refresh` | function | `gui/bui_load.c:266` | `void omni_refresh(browser_window *w)` |
| `page_host_allowlisted` | function | `gui/bui_load.c:864` | `int page_host_allowlisted(const browser_window *w)` |
| `placeholder_display_size` | function | `gui/bui_load.c:642` | `int placeholder_display_size(const rd_block *blk, double box_w,                                  ...` |
| `prepare_fetch` | function | `gui/bui_load.c:1135` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                          fe...` |
| `proceed` | function | `gui/bui_load.c:1132` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `profile_sync` | function | `gui/bui_load.c:297` | `void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/bui_load.c:365` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/bui_load.c:354` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `rebuild_inputs` | function | `gui/bui_load.c:665` | `void rebuild_inputs(browser_window *w)` |
| `refresh_inputs` | function | `gui/bui_load.c:693` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `reload_host_list` | function | `gui/bui_load.c:146` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/bui_load.c:314` | `void remember_visit(browser_window *w, const char *url)` |
| `repl_edges_x` | function | `gui/bui_load.c:520` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_load.c:524` | `double repl_edges_y(const repl_edges *e)` |
| `replaced_edges` | function | `gui/bui_load.c:496` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `set_cache` | function | `gui/bui_load.c:756` | `void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_doc` | function | `gui/bui_load.c:731` | `void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/bui_load.c:530` | `void set_packed_rgba(cairo_t *cr, int col)` |
| `surface_from_pixels` | function | `gui/bui_load.c:775` | `cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `toggle_fullscreen` | function | `gui/bui_load.c:411` | `void toggle_fullscreen(browser_window *w)` |
| `ui_set_operator_insecure` | function | `gui/bui_load.c:873` | `void ui_set_operator_insecure(int on)` |
| `bui_paint_mask_image` | function | `gui/bui_mask_img.c:17` | `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,                 ...` |
| `_GNU_SOURCE` | macro | `gui/bui_media.c:6` | `#define _GNU_SOURCE` |
| `again` | function | `gui/bui_media.c:167` | `* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one...` |
| `audio_mark_dead` | function | `gui/bui_media.c:126` | `static void audio_mark_dead(browser_window *w)` |
| `audio_spawn` | function | `gui/bui_media.c:72` | `static void audio_spawn(browser_window *w, int rate, int channels)` |
| `audio_stop` | function | `gui/bui_media.c:158` | `static void audio_stop(browser_window *w)` |
| `audio_write` | function | `gui/bui_media.c:143` | `static void audio_write(browser_window *w, const uint8_t *data, size_t len)` |
| `bar` | function | `gui/bui_media.c:3` | `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...` |
| `blit_video_frame` | function | `gui/bui_media.c:658` | `int blit_video_frame(cairo_t *cr, browser_window *w,                             double x, double...` |
| `blocking` | function | `gui/bui_media.c:496` | `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);` |
| `descriptors` | function | `gui/bui_media.c:86` | `* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection —...` |
| `dies` | function | `gui/bui_media.c:63` | `* child dies (exec failed, device busy, daemon absent) is detected on the  * next PCM write (EPIP...` |
| `hb_is_allowlisted` | function | `gui/bui_media.c:360` | `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);` |
| `paint_video_row` | function | `gui/bui_media.c:686` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `row_line_slack` | function | `gui/bui_media.c:757` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `v_read` | function | `gui/bui_media.c:35` | `static int v_read(int fd, void *buf, size_t n)` |
| `video_draw_rect` | function | `gui/bui_media.c:619` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/bui_media.c:368` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/bui_media.c:12` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/bui_media.c:389` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/bui_media.c:374` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_up` | function | `gui/bui_media.c:473` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/bui_media.c:399` | `int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/bui_media.c:520` | `double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/bui_media.c:512` | `void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/bui_media.c:214` | `void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/bui_media.c:542` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/bui_media.c:527` | `void video_toggle_pause(browser_window *w)` |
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
| `GET` | function | `gui/bui_nav.c:962` | `* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...` |
| `_GNU_SOURCE` | macro | `gui/bui_nav.c:6` | `#define _GNU_SOURCE` |
| `apply_click_result` | function | `gui/bui_nav.c:645` | `int apply_click_result(browser_window *w, tab_page *page)` |
| `apply_history_ops` | function | `gui/bui_nav.c:216` | `void apply_history_ops(browser_window *w, const tab_page *page)` |
| `control_of_node` | function | `gui/bui_nav.c:723` | `static const rd_block *control_of_node(const browser_window *w, int node, int type)` |
| `follow_link` | function | `gui/bui_nav.c:30` | `static void follow_link(browser_window *w, const char *href)` |
| `form_has_password` | function | `gui/bui_nav.c:731` | `static int form_has_password(const browser_window *w, int node)` |
| `frame_owner_tab` | function | `gui/bui_nav.c:362` | `static int frame_owner_tab(const browser_window *w, uint32_t uid)` |
| `frames_apply` | function | `gui/bui_nav.c:157` | `static void frames_apply(browser_window *w, const tab_page *page)` |
| `frames_drain` | function | `gui/bui_nav.c:143` | `void frames_drain(browser_window *w)` |
| `gui_frame_top_msg` | function | `gui/bui_nav.c:130` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/bui_nav.c:398` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/bui_nav.c:406` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_navigate` | function | `gui/bui_nav.c:287` | `browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_port_hook` | function | `gui/bui_nav.c:427` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_ws_emit` | function | `gui/bui_nav.c:99` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `has_live_popup` | function | `gui/bui_nav.c:593` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `history_step` | function | `gui/bui_nav.c:228` | `void history_step(browser_window *w, int steps)` |
| `input_at_point` | function | `gui/bui_nav.c:938` | `const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_default` | function | `gui/bui_nav.c:759` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_post` | function | `gui/bui_nav.c:751` | `void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/bui_nav.c:741` | `void input_pump(browser_window *w)` |
| `key_wait_step` | function | `gui/bui_nav.c:786` | `int key_wait_step(browser_window *w, uint64_t now)` |
| `load` | function | `gui/bui_nav.c:45` | `* without a load (spec/anchor.md);` |
| `more` | function | `gui/bui_nav.c:620` | `* more (a reply, a close);` |
| `on_tab_async` | function | `gui/bui_nav.c:802` | `void on_tab_async(browser_window *w)` |
| `open_link_background` | function | `gui/bui_nav.c:69` | `void open_link_background(browser_window *w, const char *href)` |
| `page_render_caps` | function | `gui/bui_nav.c:295` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `popup_open` | function | `gui/bui_nav.c:334` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:270` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:92` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:842` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:189` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:446` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:301` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_top_url` | function | `gui/bui_nav.c:311` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `vcl_layout` | function | `gui/bui_nav.c:860` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_apply_ops` | function | `gui/bui_nav.c:370` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:477` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:602` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:621` | `void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:317` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,                    ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:461` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:350` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:178` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:1500` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |
| `band_common_box` | function | `gui/bui_oof.c:111` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:86` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_parent_box` | function | `gui/bui_oof.c:79` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `beside` | function | `gui/bui_oof.c:338` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_oof.c:181` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `box_path_of` | function | `gui/bui_oof.c:24` | `static int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:1381` | `* chain (the box that left the normal flow at this pen position);` |
| `context` | function | `gui/bui_oof.c:170` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `defer_append` | function | `gui/bui_oof.c:384` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_oof.c:464` | `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `defer_flush` | function | `gui/bui_oof.c:519` | `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                      ...` |
| `defer_key_block` | function | `gui/bui_oof.c:196` | `static int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_oof.c:228` | `static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                 ...` |
| `first` | function | `gui/bui_oof.c:1467` | `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...` |
| `float_founder_edges` | function | `gui/bui_oof.c:449` | `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `flow` | function | `gui/bui_oof.c:1199` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1606` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1571` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `it` | function | `gui/bui_oof.c:1217` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1569` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:1325` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:823` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `line` | function | `gui/bui_oof.c:1656` | `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...` |
| `oof_box_span` | function | `gui/bui_oof.c:12` | `static size_t oof_box_span(const rd_doc *doc)` |
| `oof_static_xy` | function | `gui/bui_oof.c:44` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,                      ...` |
| `rc_box_is_open` | function | `gui/bui_oof.c:71` | `static int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:174` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `standalone` | function | `gui/bui_oof.c:1627` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `width` | function | `gui/bui_oof.c:549` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_oof.c:601` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `yet` | function | `gui/bui_oof.c:1310` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:23` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `bg` | function | `gui/bui_paint.c:1132` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:88` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:101` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:313` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:651` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:654` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:700` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:703` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:761` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:764` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:856` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:858` | `cairo_set_dash(cr, (double[])` |
| `convention` | function | `gui/bui_paint.c:723` | `* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE \|\| style...` |
| `cr_mask_cache` | function | `gui/bui_paint.c:125` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:911` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:970` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:987` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:981` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:938` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:949` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:1059` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:1009` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:298` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:567` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1286` | `int ov_box_clips(const pv_box_def *d)` |
| `ov_collect_chain` | function | `gui/bui_paint.c:1293` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:377` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:497` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:203` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:1069` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:1075` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:822` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:423` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:470` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:899` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `paint_svg_at` | function | `gui/bui_paint.c:870` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `rect` | function | `gui/bui_paint.c:267` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `replaced_current_color` | function | `gui/bui_paint.c:890` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `set_rgb` | function | `gui/bui_paint.c:737` | `set_rgb(cr, (ui_rgb)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:163` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `spaced` | function | `gui/bui_paint.c:344` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:271` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:60` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `widths` | function | `gui/bui_paint.c:615` | `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight      * per-sid...` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:201` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `aa_commit` | function | `gui/bui_shared.h:23` | `void aa_commit(browser_window *w);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:24` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:347` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `apply_auth` | function | `gui/bui_shared.h:65` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:470` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:462` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:76` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:12` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:13` | `void apply_zoom(browser_window *w);` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:238` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:307` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:308` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blit_image_box` | function | `gui/bui_shared.h:329` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:341` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:273` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:184` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:182` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:212` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:29` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:30` | `void bookmark_toggle_current(browser_window *w);` |
| `box_edge_px` | function | `gui/bui_shared.h:222` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:375` | `int box_forms_stacking_context(const pv_box_def *def);` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
