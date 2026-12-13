# Subsystem: gui (page 2 of 5)
Previous: [KB_gui.md](KB_gui.md)

## gui/bui_flow.c
- Doc: ibx_advance: Advances the pen by the inter-word space `adv` before a word.
- Layer: utility
- Language: c
- Symbols:
  - `ibx_advance` (function, line 33) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `flow_text` (function, line 42) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `svg_display_size` (function, line 348) `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)`
  - `input_inline_eligible` (function, line 364) `static int input_inline_eligible(const rd_block *b)`
  - `input_inline_size` (function, line 378) `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...`
  - `replaced_inline_size` (function, line 393) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 424) `int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `inlines` (function, line 435) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `place_inline_replaced` (function, line 472) `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...`
  - `css_replaced_box` (function, line 571) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row_at` (function, line 616) `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
  - `emit_replaced_row` (function, line 731) `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...`
  - `block_text_style` (function, line 751) `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...`
  - `flow_text_block` (function, line 762) `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`
  - `block` (function, line 3) `* style of a block (CSS 2.1 9.4.2, 10.8). */ #define _GNU_SOURCE #include "bui_shared.h" /* Places the words of text...`
  - `line` (function, line 113) `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
  - `box` (function, line 669) `* declared intrinsic size reserves that box (broken-image parity);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_frame.c
- Doc: geom_from_layout: One rect per element from a final layout, in document coordinates...
- Layer: utility
- Language: c
- Symbols:
  - `geom_from_layout` (function, line 49) `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...`
  - `publish_geometry` (function, line 72) `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...`
  - `defer_root_z` (function, line 130) `static int defer_root_z(const rd_doc *doc, size_t root)`
  - `defer_root_before` (function, line 136) `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)`
  - `paint_positioned_layer` (function, line 169) `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
  - `flow_box_of` (function, line 232) `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)`
  - `flow_index_build` (function, line 246) `static void flow_index_build(screen_flow_ctx *c, void **blob)`
  - `flow_index_free` (function, line 310) `static void flow_index_free(void **blob)`
  - `paint_screen_inflow` (function, line 319) `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)`
  - `bui_pop_group_composite` (function, line 404) `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
  - `lazy_slot` (function, line 449) `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
  - `load_lazy_bg_images` (function, line 502) `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...`
  - `paint_screen_deferred` (function, line 534) `static void paint_screen_deferred(void *ctx, int root)`
  - `gui_prof_now_ms` (function, line 539) `double gui_prof_now_ms(void)`
  - `gui_prof_log` (function, line 544) `void gui_prof_log(const char *what, double ms)`
  - `layout_key_build` (function, line 555) `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...`
  - `layout_diff` (function, line 599) `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
  - `layout_for_frame` (function, line 639) `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `layout_cache_free` (function, line 680) `void layout_cache_free(browser_window *w)`
  - `frame_undo_restore` (function, line 690) `static void frame_undo_restore(rc_layout *L, frame_undo *u)`
  - `paint_structured` (function, line 701) `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`
  - `once` (function, line 501) `* box the layout never placed loads at once (fail open);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_freebug.c
- Doc: fbw_split_y: bui_freebug — Freebug, the developer console in its own Wayland window...
- Layer: utility
- Language: c
- Symbols:
  - `fbw_split_y` (function, line 11) `static double fbw_split_y(const freebug_window *fb)`
  - `freebug_ensure_buffer` (function, line 20) `static int freebug_ensure_buffer(freebug_window *fb)`
  - `fbw_level_rgb` (function, line 47) `static void fbw_level_rgb(int level, double *r, double *g, double *b)`
  - `con_count` (function, line 59) `size_t con_count(const browser_window *w)`
  - `con_at` (function, line 63) `const fb_entry *con_at(const browser_window *w, size_t i)`
  - `con_overflow` (function, line 68) `int con_overflow(const browser_window *w)`
  - `fbw_console_lines` (function, line 74) `static size_t fbw_console_lines(const browser_window *w, int filter)`
  - `fbw_cell_w` (function, line 86) `static double fbw_cell_w(cairo_t *cr)`
  - `fbw_text_lines` (function, line 92) `static size_t fbw_text_lines(const char *t)`
  - `fbw_arg_hint` (function, line 99) `static const char *fbw_arg_hint(int which)`
  - `fbw_paint_tabs` (function, line 110) `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)`
  - `fbw_paint_pane` (function, line 143) `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)`
  - `freebug_paint` (function, line 174) `static void freebug_paint(freebug_window *fb)`
  - `freebug_redraw_fb` (function, line 386) `static void freebug_redraw_fb(freebug_window *fb)`
  - `freebug_redraw` (function, line 395) `void freebug_redraw(browser_window *w)`
  - `freebug_hide` (function, line 399) `static void freebug_hide(browser_window *w)`
  - `fbw_xdg_surface_configure` (function, line 415) `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `fbw_toplevel_configure` (function, line 423) `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
  - `fbw_toplevel_close` (function, line 432) `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
  - `freebug_show` (function, line 442) `void freebug_show(browser_window *w)`
  - `freebug_toggle` (function, line 472) `void freebug_toggle(browser_window *w)`
  - `freebug_destroy` (function, line 477) `void freebug_destroy(browser_window *w)`
  - `freebug_owns_surface` (function, line 486) `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
  - `freebug_is_open` (function, line 490) `int freebug_is_open(const browser_window *w)`
  - `freebug_repl_worker` (function, line 497) `static tab *freebug_repl_worker(browser_window *w)`
  - `freebug_pane_refresh` (function, line 534) `static void freebug_pane_refresh(browser_window *w)`
  - `freebug_set_tab` (function, line 571) `static void freebug_set_tab(browser_window *w, int which)`
  - `freebug_panes_invalidate` (function, line 589) `void freebug_panes_invalidate(browser_window *w)`
  - `freebug_eval` (function, line 596) `static void freebug_eval(browser_window *w)`
  - `freebug_set_editor` (function, line 639) `static void freebug_set_editor(freebug_window *fb, const char *s)`
  - `freebug_complete` (function, line 647) `static void freebug_complete(browser_window *w)`
  - `freebug_handle_key` (function, line 677) `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
  - `freebug_pointer_button` (function, line 730) `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
  - `freebug_pointer_motion` (function, line 759) `void freebug_pointer_motion(browser_window *w)`
  - `freebug_pointer_axis` (function, line 781) `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`
  - `sees` (function, line 504) `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_hit.c
- Doc: hit_scroll: The scroll the last frame was painted at: w->scroll clamped to the page, exactly as...
- Layer: utility
- Language: c
- Symbols:
  - `hit_layout` (function, line 16) `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `hit_layout_done` (function, line 26) `void hit_layout_done(rc_layout *own, int owned)`
  - `hit_scroll` (function, line 32) `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)`
  - `hit_layout_rows` (function, line 39) `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,
   ...`
  - `hit_text_frags` (function, line 78) `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
  - `hit_href` (function, line 99) `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
  - `link_at_point` (function, line 106) `const char *link_at_point(browser_window *w, double px, double py)`
  - `video_at_point` (function, line 152) `const char *video_at_point(browser_window *w, double px, double py,
                             ...`
  - `resolve_box_cursor` (function, line 201) `static int resolve_box_cursor(const rd_doc *doc, int block_id)`
  - `box_pointer_events_none` (function, line 215) `static int box_pointer_events_none(const rd_doc *doc, int block_id)`
  - `hit_cursor` (function, line 231) `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)`
  - `cursor_at_point` (function, line 236) `int cursor_at_point(browser_window *w, double px, double py)`
  - `node_at_point` (function, line 273) `dom_node_id node_at_point(browser_window *w, double px, double py)`
  - `Firefox` (function, line 281) `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
  - `hit_node` (function, line 300) `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
  - `frag_at_point` (function, line 309) `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
  - `box_rects` (function, line 342) `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...`
  - `frame_node_at` (function, line 389) `static dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
          ...`
  - `frame_row_hit` (function, line 423) `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...`
  - `frame_box_above` (function, line 453) `static int frame_box_above(const rd_doc *doc, int fbox, int occ)`
  - `frame_target_at` (function, line 475) `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)`
  - `frames_after_input` (function, line 513) `void frames_after_input(browser_window *w)`
  - `frame_press` (function, line 520) `int frame_press(browser_window *w, double px, double py)`
  - `frame_capture_move` (function, line 546) `int frame_capture_move(browser_window *w, double px, double py)`
  - `frame_hover` (function, line 560) `void frame_hover(browser_window *w, double px, double py)`
  - `frame_capture_release` (function, line 588) `int frame_capture_release(browser_window *w, double px, double py)`
  - `SRQ_SMOOTH` (function, line 604) `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
  - `started` (function, line 654) `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
  - `scroll_to_fragment` (function, line 687) `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
  - `url_fragment` (function, line 693) `const char *url_fragment(const char *url)`
  - `scroll_to_url_fragment_inner` (function, line 712) `static void scroll_to_url_fragment_inner(browser_window *w)`
  - `frag_hold_check` (function, line 750) `void frag_hold_check(browser_window *w)`
  - `navigate_fragment_ex` (function, line 774) `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)`
  - `navigate_fragment` (function, line 800) `void navigate_fragment(browser_window *w, const char *fragment)`
  - `scrolling` (function, line 3) `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
  - `box_node_at` (function, line 11) `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...`
  - `box` (function, line 149) `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
  - `fragment` (function, line 227) `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_items.c
- Doc: run_is_content: Whether a run is real content, as opposed to the empty or whitespace-only...
- Layer: utility
- Language: c
- Symbols:
  - `run_is_content` (function, line 37) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 47) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 100) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 121) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 129) `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 140) `double box_edge_px(int wpx)`
  - `rc_box_copy_decoration` (function, line 160) `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 243) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_outer` (function, line 266) `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...`
  - `block_space_px` (function, line 301) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 318) `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...`
  - `item_sides_at_level_raw` (function, line 337) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 389) `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 411) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 466) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `empty_atom_outer_w` (function, line 502) `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
  - `sized_block_content_w` (function, line 521) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `box_declared_content_w` (function, line 527) `double box_declared_content_w(const pv_box_def *d)`
  - `inside` (function, line 547) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `measure_item_w_ex` (function, line 566) `double measure_item_w_ex(cairo_t *cr, const browser_window *w,
                                co...`
  - `measure_item_w_at` (function, line 668) `double measure_item_w_at(cairo_t *cr, const browser_window *w,
                                co...`
  - `lines_at` (function, line 676) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 689) `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
  - `item_inner_inset_ex` (function, line 710) `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,
            ...`
  - `item_inner_inset` (function, line 741) `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_item_content_w` (function, line 751) `double measure_item_content_w(cairo_t *cr, const browser_window *w,
                             ...`
  - `run_width_cap` (function, line 771) `double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 775) `double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 781) `double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 790) `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `item_declared_basis` (function, line 797) `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
  - `nested_cont_basis` (function, line 811) `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
  - `flex_item_basis` (function, line 893) `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
  - `icon_atom_box` (function, line 958) `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)`
  - `text_atom_continues_line` (function, line 972) `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `item_at_level` (function, line 997) `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `child_cont_at_level` (function, line 1012) `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 1031) `int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 1045) `int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 1056) `int box_under(const rd_doc *doc, int child, int anc)`
  - `box_inside_item` (function, line 1067) `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
  - `root_cont_in` (function, line 1077) `int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `alone` (function, line 285) `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
  - `container` (function, line 421) `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
  - `width` (function, line 624) `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
  - `layout` (function, line 879) `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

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
  - `insert_pasted_text` (function, line 198) `static void insert_pasted_text(browser_window *w, const char *text, size_t len)`
  - `clipboard_copy` (function, line 262) `static void clipboard_copy(browser_window *w)`
  - `keyboard_keymap` (function, line 310) `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
  - `keyboard_enter` (function, line 331) `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
  - `keyboard_leave` (function, line 338) `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
  - `key_sym_to_js_key` (function, line 346) `static const char *key_sym_to_js_key(xkb_keysym_t sym)`
  - `key_sym_to_keycode` (function, line 372) `static int key_sym_to_keycode(xkb_keysym_t sym)`
  - `dispatch_js_event` (function, line 402) `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...`
  - `dispatch_mouse_event` (function, line 420) `void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                               ...`
  - `fip_focus` (function, line 437) `static void fip_focus(browser_window *w)`
  - `fip_open_bar` (function, line 446) `void fip_open_bar(browser_window *w)`
  - `fip_close_bar` (function, line 457) `void fip_close_bar(browser_window *w)`
  - `fip_step` (function, line 468) `static void fip_step(browser_window *w, int dir)`
  - `fip_edited` (function, line 477) `static void fip_edited(browser_window *w)`
  - `fip_type` (function, line 483) `static void fip_type(browser_window *w, const char *s, size_t n)`
  - `fip_key` (function, line 494) `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...`
  - `fip_click` (function, line 527) `int fip_click(browser_window *w, double x, double y)`
  - `fip_hot_at` (function, line 542) `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
  - `page_key_default` (function, line 550) `void page_key_default(browser_window *w, xkb_keysym_t sym)`
  - `key_mark_sent` (function, line 593) `static void key_mark_sent(browser_window *w)`
  - `key_released` (function, line 597) `static void key_released(browser_window *w, uint32_t key)`
  - `dispatch_key` (function, line 621) `static void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code,
     ...`
  - `focus_next_field` (function, line 636) `static void focus_next_field(browser_window *w, int dir)`
  - `handle_key_press` (function, line 654) `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...`
  - `key_is_repeatable` (function, line 1071) `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)`
  - `key_repeat_arm` (function, line 1087) `static void key_repeat_arm(browser_window *w, uint32_t key)`
  - `key_repeat_stop` (function, line 1100) `static void key_repeat_stop(browser_window *w)`
  - `key_repeat_fire` (function, line 1111) `void key_repeat_fire(browser_window *w)`
  - `keyboard_key` (function, line 1125) `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
  - `keyboard_modifiers` (function, line 1167) `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
  - `keyboard_repeat_info` (function, line 1176) `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
  - `control` (function, line 3) `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
  - `loop` (function, line 189) `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_layout.h
- Doc: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with...
- Layer: presentation
- Language: h
- Symbols:
  - `rc_frag` (struct, line 23)
  - `rc_row` (struct, line 91)
  - `rc_box` (struct, line 114)
  - `rc_oof_sub` (struct, line 183)
  - `rc_table_ctx` (struct, line 187)
  - `rc_layout` (struct, line 196)
  - `rc_oof_sub` (struct, line 260)
  - `rc_open_box` (struct, line 270)
  - `rc_ibox` (struct, line 323)
  - `rc_state` (struct, line 370)
  - `rc_ext` (struct, line 471)
  - `item_sides` (struct, line 511)
  - `rc_defer_col` (struct, line 576)
  - `rc_defer` (struct, line 583)
  - `bui_mask_ctx` (struct, line 633)
  - `screen_flow_ctx` (struct, line 646)
  - `frame_undo` (struct, line 663)
  - `png_flow_ctx` (struct, line 695)
  - `frag_hit` (struct, line 710)
  - `frame_tgt` (struct, line 719)
  - `freebug_window` (struct, line 748)
  - `rc_rowkind` (enum, line 89)
  - `font_size` (type_alias, line 22) `typedef struct rc_frag { double x, width, font_size;`
  - `kind` (type_alias, line 90) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 114) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 187) `typedef struct rc_table_ctx { int cid;`
  - `block_id` (type_alias, line 270) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 369) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 471) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 511) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 576) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 583) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 709) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 719) `typedef struct frame_tgt { uint32_t uid;`
  - `smaller` (function, line 143) `* size when the content is smaller (height) or wider (min-width);`
  - `it` (function, line 535) `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`
  - `FREEDOM_BUI_LAYOUT_H` (macro, line 7) `#define FREEDOM_BUI_LAYOUT_H`
  - `RC_TABLE_SOLVED_N` (macro, line 194) `#define RC_TABLE_SOLVED_N`
  - `RC_IBOX_MAX` (macro, line 355) `#define RC_IBOX_MAX`
  - `RC_BOX_STACK_MAX` (macro, line 357) `#define RC_BOX_STACK_MAX`
  - `RC_FLOAT_MAX` (macro, line 361) `#define RC_FLOAT_MAX`
  - `RC_FLOAT_FIT_MIN` (macro, line 368) `#define RC_FLOAT_FIT_MIN`
  - `RC_GLUE_TAIL_MAX` (macro, line 505) `#define RC_GLUE_TAIL_MAX`
  - `FLEX_MEASURE_W` (macro, line 521) `#define FLEX_MEASURE_W`
  - `FLEX_MIN_MEASURE_W` (macro, line 526) `#define FLEX_MIN_MEASURE_W`
  - `BALANCE_MAX_LINES` (macro, line 531) `#define BALANCE_MAX_LINES`
  - `RC_ATOM_SCAN` (macro, line 539) `#define RC_ATOM_SCAN`
  - `RC_COL_FREE_MAX` (macro, line 550) `#define RC_COL_FREE_MAX`
  - `RC_MAX_OUT_OF_FLOW` (macro, line 555) `#define RC_MAX_OUT_OF_FLOW`
  - `RC_OOF_PENDING` (macro, line 560) `#define RC_OOF_PENDING`
  - `RC_DEFER_COLS` (macro, line 574) `#define RC_DEFER_COLS`
  - `RC_DEFER_RANGES` (macro, line 575) `#define RC_DEFER_RANGES`
  - `RC_DEFER_BAND_RUNS` (macro, line 608) `#define RC_DEFER_BAND_RUNS`
  - `RC_IBOX_ALIGN_SLACK` (macro, line 614) `#define RC_IBOX_ALIGN_SLACK`
  - `BUI_CONIC_SLICES` (macro, line 616) `#define BUI_CONIC_SLICES`
  - `ROW_PAINT_ALL` (macro, line 618) `#define ROW_PAINT_ALL`
  - `ROW_PAINT_BAND` (macro, line 619) `#define ROW_PAINT_BAND`
  - `ROW_PAINT_CONTENT` (macro, line 620) `#define ROW_PAINT_CONTENT`
  - `OV_MAX_DEPTH` (macro, line 623) `#define OV_MAX_DEPTH`
  - `PDF_PAGE_W` (macro, line 671) `#define PDF_PAGE_W`
  - `PDF_PAGE_H` (macro, line 672) `#define PDF_PAGE_H`
  - `PDF_MARGIN` (macro, line 673) `#define PDF_MARGIN`
  - `PNG_PAGE_W` (macro, line 679) `#define PNG_PAGE_W`
  - `PNG_MARGIN` (macro, line 690) `#define PNG_MARGIN`
  - `PNG_MAX_H` (macro, line 691) `#define PNG_MAX_H`
  - `FRAME_BOX_MAX` (macro, line 704) `#define FRAME_BOX_MAX`
  - `BOX_HIT_MAX` (macro, line 715) `#define BOX_HIT_MAX`
  - `FBW_W` (macro, line 734) `#define FBW_W`
  - `FBW_H` (macro, line 735) `#define FBW_H`
  - `FBW_HEADER` (macro, line 736) `#define FBW_HEADER`
  - `FBW_TABBAR` (macro, line 737) `#define FBW_TABBAR`
  - `FBW_TOP` (macro, line 738) `#define FBW_TOP`
  - `FBW_TAB_PAD` (macro, line 739) `#define FBW_TAB_PAD`
  - `FBW_PAD` (macro, line 740) `#define FBW_PAD`
  - `FBW_LINE` (macro, line 741) `#define FBW_LINE`
  - `FBW_GUTTER` (macro, line 742) `#define FBW_GUTTER`
  - `FBW_MIN_SPLIT` (macro, line 743) `#define FBW_MIN_SPLIT`
  - `FBW_MAX_SPLIT` (macro, line 744) `#define FBW_MAX_SPLIT`
  - `FBW_COPY_BTN_W` (macro, line 745) `#define FBW_COPY_BTN_W`
  - `FBW_COPY_BTN_H` (macro, line 746) `#define FBW_COPY_BTN_H`
  - `TIMING_QUIET_MS` (macro, line 779) `#define TIMING_QUIET_MS`
  - `GUI_EVAL_DEFAULT_AFTER_MS` (macro, line 787) `#define GUI_EVAL_DEFAULT_AFTER_MS`
- Depends on: `gui/bui_window.h`
- Imported by: `gui/bui_shared.h`

## gui/bui_load.c
- Doc: build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or...
- Layer: utility
- Language: c
- Symbols:
  - `build_file_origin` (function, line 52) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 66) `hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 82) `hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 85) `int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 94) `int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 116) `static int list_append_host(const char *filename, const char *host)`
  - `reload_host_list` (function, line 146) `static void reload_host_list(browser_window *w, int sel)`
  - `add_current_host_to_list` (function, line 195) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 229) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 266) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 297) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 314) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 323) `int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 330) `void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 354) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 368) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 378) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 382) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 393) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 411) `void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 426) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 432) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 438) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 446) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 485) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `replaced_edges` (function, line 496) `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_edges_x` (function, line 520) `double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 524) `double repl_edges_y(const repl_edges *e)`
  - `set_packed_rgba` (function, line 530) `void set_packed_rgba(cairo_t *cr, int col)`
  - `image_display_size` (function, line 566) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 642) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 674) `void rebuild_inputs(browser_window *w)`
  - `refresh_inputs` (function, line 702) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 732) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 740) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 747) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 757) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 765) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 781) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 782) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 784) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 843) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 849) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 873) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 882) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 883) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 893) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 925) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 926) `void net_ctx_unlock(browser_window *w)`
  - `gui_sub_own` (function, line 929) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 944) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted)`
  - `gui_sub_prepare` (function, line 955) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 997) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1027) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_net_ctx_free` (function, line 1041) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1048) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1062) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1069) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1120) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1135) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1161) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 365) `* and enable each proxy ("1" => the default port);`
  - `proceed` (function, line 1158) `* may proceed (cfg and pr->allowlisted are then set);`
  - `hb_is_allowlisted` (function, line 1201) `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p3.md](KB_gui_p3.md)
