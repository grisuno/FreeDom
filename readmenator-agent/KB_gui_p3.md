# Subsystem: gui (page 3 of 9)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_flow.c
- Doc: atom_line_edge: The right edge of an inline-block of declared width that opens at the pen, or...
- Layer: utility
- Language: c
- Symbols:
  - `atom_line_edge` (function, line 20) `static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge)`
  - `ibx_advance` (function, line 53) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `closing_side` (function, line 63) `static double closing_side(const rc_state *s, int block_id)`
  - `tail_word_start` (function, line 71) `static size_t tail_word_start(const rc_layout *L, const rc_state *s)`
  - `fit_piece` (function, line 92) `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...`
  - `split_tail` (function, line 116) `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)`
  - `flow_piece` (function, line 134) `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...`
  - `tab_columns` (function, line 154) `static int tab_columns(const rc_ext *x)`
  - `shown_bytes` (function, line 161) `static size_t shown_bytes(char c, int tab_n, size_t *col)`
  - `map_tab_frags` (function, line 171) `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)`
  - `flow_text` (function, line 190) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `svg_auto_height` (function, line 557) `static int svg_auto_height(const rd_block *b)`
  - `svg_pct_height` (function, line 570) `int svg_pct_height(const rd_doc *doc, const rd_block *b)`
  - `svg_display_size` (function, line 592) `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)`
  - `input_inline_eligible` (function, line 610) `static int input_inline_eligible(const rd_block *b)`
  - `bare_tick` (function, line 623) `static int bare_tick(const rd_block *b)`
  - `control_height` (function, line 628) `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...`
  - `input_inline_size` (function, line 641) `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...`
  - `is_picture` (function, line 656) `int is_picture(const rd_block *b)`
  - `replaced_inline_size` (function, line 658) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 690) `int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `line_mate_box` (function, line 699) `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)`
  - `run_in_atom` (function, line 712) `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)`
  - `inlines` (function, line 740) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `line_mate_of` (function, line 759) `static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end)`
  - `place_inline_replaced` (function, line 795) `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...`
  - `css_replaced_box` (function, line 904) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row_at` (function, line 949) `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
  - `strut_extents` (function, line 1053) `int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down)`
  - `lone_strut` (function, line 1068) `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double h, double *above...`
  - `emit_replaced_row` (function, line 1093) `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...`
  - `block_text_style` (function, line 1136) `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...`
  - `bullet_of` (function, line 1148) `static int bullet_of(const char *t, size_t n)`
  - `hang_marker` (function, line 1156) `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...`
  - `run_inline_opacity` (function, line 1185) `static int run_inline_opacity(const rd_doc *doc, const rd_block *b)`
  - `flow_text_block` (function, line 1192) `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`
  - `produced` (function, line 32) `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
  - `line` (function, line 262) `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
  - `nothing` (function, line 514) `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...`
  - `time` (function, line 986) `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);`
  - `box` (function, line 1003) `* declared intrinsic size reserves that box (broken-image parity);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLOW_WHOLE_MAX` (macro, line 152) `#define FLOW_WHOLE_MAX`
- Depends on: `gui/bui_shared.h`

## gui/bui_frame.c
- Doc: root_at: cairo_set_source_rgba(cr, c.r, c.g, c.b, a); cairo_paint(cr); cairo_restore(cr)...
- Layer: utility
- Language: c
- Symbols:
  - `root_at` (struct, line 218)
  - `positioned_pass` (struct, line 227)
  - `z` (type_alias, line 218) `typedef struct root_at { int z;`
  - `geom_map_range` (function, line 24) `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m, size_t self, const...`
  - `geom_flow_range` (function, line 32) `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...`
  - `geom_add_row` (function, line 43) `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...`
  - `geom_add_layout` (function, line 85) `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
           ...`
  - `geom_from_layout` (function, line 112) `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...`
  - `publish_geometry` (function, line 146) `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...`
  - `defer_root_z` (function, line 213) `static int defer_root_z(const rd_doc *doc, const rc_layout *L, size_t root)`
  - `root_at_cmp` (function, line 220) `static int root_at_cmp(const void *pa, const void *pb)`
  - `pass_close_clips` (function, line 244) `static void pass_close_clips(positioned_pass *p)`
  - `pass_paint_one` (function, line 297) `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)`
  - `pass_next_root` (function, line 310) `static size_t pass_next_root(const positioned_pass *p)`
  - `pass_sort_roots` (function, line 316) `static void pass_sort_roots(positioned_pass *p)`
  - `pass_paint_root` (function, line 332) `static void pass_paint_root(positioned_pass *p, size_t root)`
  - `paint_positioned_layer` (function, line 344) `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
  - `flow_box_of` (function, line 392) `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)`
  - `flow_index_build` (function, line 406) `static void flow_index_build(screen_flow_ctx *c, void **blob)`
  - `flow_index_free` (function, line 470) `static void flow_index_free(void **blob)`
  - `paint_screen_inflow` (function, line 479) `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)`
  - `bui_group_end` (function, line 554) `bui_group_end(cr, w, group, bx, left, origin,
                                    &(bui_mask_ctx)`
  - `lazy_slot` (function, line 610) `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
  - `load_lazy_bg_images` (function, line 663) `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...`
  - `paint_screen_deferred` (function, line 695) `static void paint_screen_deferred(void *ctx, int root)`
  - `gui_prof_now_ms` (function, line 700) `double gui_prof_now_ms(void)`
  - `gui_prof_log` (function, line 705) `void gui_prof_log(const char *what, double ms)`
  - `layout_key_build` (function, line 716) `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...`
  - `same_y` (function, line 763) `static int same_y(double a, double b)`
  - `layout_diff` (function, line 765) `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
  - `layout_for_frame` (function, line 805) `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `layout_cache_free` (function, line 851) `void layout_cache_free(browser_window *w)`
  - `paint_structured` (function, line 862) `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`
  - `context` (function, line 362) `* positive context sorts after that context (bt_resolve_positioning_ex) and paints * here, inside it. */ size_t...`
  - `height` (function, line 572) `* and a declared height (including 0px);`
  - `once` (function, line 662) `* box the layout never placed loads at once (fail open);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_freebug.c
- Doc: fbw_split_y: bui_freebug — Freebug, the developer console in its own Wayland window...
- Layer: utility
- Language: c
- Symbols:
  - `fbw_split_y` (function, line 12) `static double fbw_split_y(const freebug_window *fb)`
  - `freebug_ensure_buffer` (function, line 21) `static int freebug_ensure_buffer(freebug_window *fb)`
  - `fbw_level_rgb` (function, line 48) `static void fbw_level_rgb(int level, double *r, double *g, double *b)`
  - `con_count` (function, line 60) `size_t con_count(const browser_window *w)`
  - `con_at` (function, line 64) `const fb_entry *con_at(const browser_window *w, size_t i)`
  - `con_overflow` (function, line 69) `int con_overflow(const browser_window *w)`
  - `fbw_console_lines` (function, line 75) `static size_t fbw_console_lines(const browser_window *w, int filter)`
  - `fbw_cell_w` (function, line 87) `static double fbw_cell_w(cairo_t *cr)`
  - `fbw_text_lines` (function, line 93) `static size_t fbw_text_lines(const char *t)`
  - `fbw_arg_hint` (function, line 100) `static const char *fbw_arg_hint(int which)`
  - `fbw_paint_tabs` (function, line 111) `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)`
  - `fbw_pick_x` (function, line 145) `static double fbw_pick_x(const freebug_window *fb)`
  - `fbw_paint_pick` (function, line 147) `static void fbw_paint_pick(cairo_t *cr, const freebug_window *fb)`
  - `fbw_shown` (function, line 161) `static const char *fbw_shown(const freebug_window *fb)`
  - `fbw_paint_pane` (function, line 168) `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)`
  - `freebug_paint` (function, line 219) `static void freebug_paint(freebug_window *fb)`
  - `freebug_redraw_fb` (function, line 439) `static void freebug_redraw_fb(freebug_window *fb)`
  - `freebug_redraw` (function, line 448) `void freebug_redraw(browser_window *w)`
  - `freebug_hide` (function, line 452) `static void freebug_hide(browser_window *w)`
  - `fbw_xdg_surface_configure` (function, line 470) `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `fbw_toplevel_configure` (function, line 478) `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
  - `fbw_toplevel_close` (function, line 487) `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
  - `freebug_show` (function, line 497) `void freebug_show(browser_window *w)`
  - `freebug_toggle` (function, line 530) `void freebug_toggle(browser_window *w)`
  - `freebug_destroy` (function, line 535) `void freebug_destroy(browser_window *w)`
  - `freebug_owns_surface` (function, line 546) `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
  - `freebug_is_open` (function, line 550) `int freebug_is_open(const browser_window *w)`
  - `freebug_repl_worker` (function, line 557) `static tab *freebug_repl_worker(browser_window *w)`
  - `freebug_touch_page` (function, line 598) `void freebug_touch_page(browser_window *w)`
  - `freebug_pane_refresh` (function, line 611) `static void freebug_pane_refresh(browser_window *w)`
  - `freebug_set_editor` (function, line 654) `static void freebug_set_editor(freebug_window *fb, const char *s)`
  - `freebug_pick_eval` (function, line 660) `static char *freebug_pick_eval(browser_window *w, fbp_pick what, long n, double px, double py)`
  - `freebug_pick` (function, line 678) `static int freebug_pick(browser_window *w, fbp_pick what, long n, double px, double py)`
  - `freebug_css_cancel` (function, line 700) `static void freebug_css_cancel(freebug_window *fb)`
  - `freebug_css_reload` (function, line 710) `static void freebug_css_reload(browser_window *w)`
  - `freebug_css_apply` (function, line 718) `static void freebug_css_apply(browser_window *w, long line, int toggle)`
  - `freebug_geometry_sent` (function, line 744) `void freebug_geometry_sent(browser_window *w)`
  - `freebug_idle` (function, line 748) `void freebug_idle(browser_window *w)`
  - `freebug_css_press` (function, line 756) `static void freebug_css_press(browser_window *w, long line, double col)`
  - `freebug_script_press` (function, line 773) `static void freebug_script_press(browser_window *w, long line)`
  - `freebug_set_tab` (function, line 795) `static void freebug_set_tab(browser_window *w, int which)`
  - `freebug_panes_invalidate` (function, line 814) `void freebug_panes_invalidate(browser_window *w)`
  - `freebug_debug_changed` (function, line 826) `void freebug_debug_changed(browser_window *w, int was_stopped)`
  - `freebug_peek` (function, line 840) `int freebug_peek(browser_window *w, dom_node_id node, double x, double y)`
  - `freebug_inspect` (function, line 845) `void freebug_inspect(browser_window *w, dom_node_id node, double x, double y)`
  - `freebug_press_line` (function, line 859) `static void freebug_press_line(browser_window *w)`
  - `freebug_eval` (function, line 879) `static void freebug_eval(browser_window *w)`
  - `freebug_complete` (function, line 931) `static void freebug_complete(browser_window *w)`
  - `freebug_handle_key` (function, line 961) `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
  - `freebug_pointer_button` (function, line 1018) `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
  - `freebug_pointer_motion` (function, line 1053) `void freebug_pointer_motion(browser_window *w)`
  - `freebug_pointer_axis` (function, line 1075) `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`
  - `sees` (function, line 565) `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `FBW_PICK_W` (macro, line 144) `#define FBW_PICK_W`
- Depends on: `gui/bui_shared.h`, `include/dbg_core.h`

## gui/bui_fullscreen.c
- Doc: Fullscreen: the user's own (F11), the playing video's (Alt+Enter) and a page's request...
- Layer: utility
- Language: c
- Symbols:
  - `chrome_hidden` (function, line 13) `int chrome_hidden(const browser_window *w)`
  - `set_fullscreen` (function, line 19) `static void set_fullscreen(browser_window *w, int on)`
  - `answer_page` (function, line 33) `static void answer_page(browser_window *w, int ok)`
  - `page_leaves` (function, line 40) `static void page_leaves(browser_window *w)`
  - `toggle_fullscreen` (function, line 50) `void toggle_fullscreen(browser_window *w, int video)`
  - `fullscreen_escape` (function, line 59) `int fullscreen_escape(browser_window *w)`
  - `fullscreen_from_page` (function, line 65) `void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)`
  - `fullscreen_configured` (function, line 93) `void fullscreen_configured(browser_window *w, int width, int height, int on)`
  - `fullscreen_step` (function, line 103) `int fullscreen_step(browser_window *w)`
  - `viewport_step` (function, line 113) `int viewport_step(browser_window *w)`
  - `fullscreen_pointer` (function, line 127) `void fullscreen_pointer(browser_window *w)`
- Depends on: `gui/bui_shared.h`

## gui/bui_grow.c
- Doc: A nested flex container is laid out before the line it sits on has a height.
- Layer: utility
- Language: c
- Symbols:
  - `grow_reserve` (function, line 8) `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)`
  - `grow_record` (function, line 20) `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)`
  - `shift_content` (function, line 32) `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)`
  - `shift_item` (function, line 39) `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)`
  - `record_of` (function, line 45) `static rc_grow_cont *record_of(rc_layout *L, int cont_id)`
  - `grow_container` (function, line 51) `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)`
  - `item_resize` (function, line 87) `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)`
  - `least_h` (function, line 100) `static double least_h(const rc_grow_item *it)`
  - `fit_column` (function, line 104) `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
  - `fit_row` (function, line 135) `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
  - `fit_container` (function, line 152) `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)`
- Depends on: `gui/bui_shared.h`

## gui/bui_hit.c
- Doc: hit_spot: if (sub != NULL && sublayout_occludes(w, sub->L, qx, qy, left + sub->dx, o + sub->dy...
- Layer: utility
- Language: c
- Symbols:
  - `frame_rect` (struct, line 801)
  - `hit_spot` (struct, line 238)
  - `pic_guard` (struct, line 275)
  - `h` (type_alias, line 800) `typedef struct frame_rect { double x, y, w, h;`
  - `hit_layout` (function, line 20) `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `hit_layout_done` (function, line 30) `void hit_layout_done(rc_layout *own, int owned)`
  - `hit_scroll` (function, line 36) `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)`
  - `hit_layout_rows` (function, line 45) `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,
   ...`
  - `row_picture_rect` (function, line 78) `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,
  ...`
  - `box_paints_surface` (function, line 94) `static int box_paints_surface(const pv_box_def *d)`
  - `surface_at` (function, line 99) `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...`
  - `own_level` (function, line 112) `static int own_level(const pv_box_def *d)`
  - `paint_level` (function, line 120) `static int paint_level(const rd_doc *doc, int id, int other)`
  - `frag_picture_rect` (function, line 133) `static void frag_picture_rect(const rc_layout *L, const rc_row *r, const rc_frag *f, double left,...`
  - `hit_layout_pictures` (function, line 141) `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...`
  - `hit_layout_content` (function, line 174) `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py,
...`
  - `sublayout_occludes` (function, line 184) `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy,
...`
  - `walk_frags` (function, line 206) `static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,
        ...`
  - `shape_misses` (function, line 245) `static int shape_misses(const browser_window *w, const hit_spot *at, int id)`
  - `clipped_away` (function, line 261) `static int clipped_away(const browser_window *w, const hit_spot *at, int id)`
  - `hit_text_frags` (function, line 305) `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
  - `hit_href` (function, line 312) `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
  - `link_at_point` (function, line 319) `const char *link_at_point(browser_window *w, double px, double py)`
  - `hit_image` (function, line 347) `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)`
  - `image_at_point` (function, line 353) `const rd_block *image_at_point(browser_window *w, double px, double py)`
  - `own_player_url` (function, line 388) `static const char *own_player_url(browser_window *w, const rd_block *b)`
  - `video_at_point` (function, line 396) `const char *video_at_point(browser_window *w, double px, double py,
                             ...`
  - `resolve_box_cursor` (function, line 459) `static int resolve_box_cursor(const rd_doc *doc, int block_id)`
  - `box_pointer_events_none` (function, line 473) `static int box_pointer_events_none(const rd_doc *doc, int block_id)`
  - `hit_cursor` (function, line 489) `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)`
  - `cursor_at_point` (function, line 494) `int cursor_at_point(browser_window *w, double px, double py)`
  - `node_at_point` (function, line 531) `dom_node_id node_at_point(browser_window *w, double px, double py)`
  - `Firefox` (function, line 539) `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
  - `hit_node` (function, line 558) `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
  - `event_node_at` (function, line 569) `dom_node_id event_node_at(browser_window *w, double px, double py)`
  - `frag_at_point` (function, line 577) `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
  - `rect_through` (function, line 615) `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)`
  - `box_rects` (function, line 631) `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...`
  - `box_is_shaped` (function, line 680) `static int box_is_shaped(const rd_doc *doc, int id)`
  - `box_node_at` (function, line 724) `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...`
  - `box_at_point` (function, line 730) `int box_at_point(browser_window *w, double px, double py)`
  - `doc_hit_at` (function, line 740) `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
   ...`
  - `frame_node_at` (function, line 764) `static void frame_node_at(const browser_window *w, const pv_view *view, const char *name, int bw,...`
  - `px_inside` (function, line 803) `static int px_inside(const frame_rect *r, double px, double py)`
  - `frame_in_row` (function, line 808) `static const rd_block *frame_in_row(const browser_window *w, const rc_layout *L, const rc_row *r,...`
  - `frame_row_hit` (function, line 831) `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...`
  - `frame_box_above` (function, line 861) `static int frame_box_above(const rd_doc *doc, int fbox, int occ)`
  - `frame_in_layout` (function, line 883) `static int frame_in_layout(browser_window *w, const rc_layout *L, double px, double py, double or...`
  - `frame_target_at` (function, line 908) `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)`
  - `frames_after_input` (function, line 931) `void frames_after_input(browser_window *w)`
  - `frame_press` (function, line 938) `int frame_press(browser_window *w, double px, double py)`
  - `frame_capture_move` (function, line 965) `int frame_capture_move(browser_window *w, double px, double py)`
  - `frame_hover` (function, line 979) `void frame_hover(browser_window *w, double px, double py)`
  - `frame_capture_release` (function, line 1007) `int frame_capture_release(browser_window *w, double px, double py)`
  - `SRQ_SMOOTH` (function, line 1024) `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
  - `started` (function, line 1076) `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
  - `scroll_to_fragment` (function, line 1109) `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
  - `url_fragment` (function, line 1115) `const char *url_fragment(const char *url)`
  - `scroll_to_url_fragment_inner` (function, line 1134) `static void scroll_to_url_fragment_inner(browser_window *w)`
  - `frag_hold_check` (function, line 1172) `void frag_hold_check(browser_window *w)`
  - `navigate_fragment_ex` (function, line 1196) `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)`
  - `navigate_fragment` (function, line 1222) `void navigate_fragment(browser_window *w, const char *fragment)`
  - `scrolling` (function, line 3) `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
  - `box_rect_at` (function, line 15) `static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py, double origin, double...`
  - `box` (function, line 393) `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
  - `fragment` (function, line 485) `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/hit_stack.h`

## gui/bui_inspect.c
- Doc: box_on_window: inspect_node(w, node, box, label); w->insp_hover = node; } int...
- Layer: utility
- Language: c
- Symbols:
  - `inspect_node` (function, line 20) `void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label)`
  - `inspect_pick_mode` (function, line 28) `void inspect_pick_mode(browser_window *w, int on)`
  - `inspect_motion` (function, line 38) `int inspect_motion(browser_window *w, double x, double y)`
  - `inspect_over` (function, line 50) `void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label)`
  - `inspect_press` (function, line 56) `int inspect_press(browser_window *w, double x, double y)`
  - `box_on_window` (function, line 66) `int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh)`
  - `inspect_paint` (function, line 97) `void inspect_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `INSP_FONT` (macro, line 10) `#define INSP_FONT`
  - `INSP_TAG_H` (macro, line 11) `#define INSP_TAG_H`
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
  - `box_is_strict_descendant` (function, line 254) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_outer` (function, line 277) `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...`
  - `block_space_px` (function, line 312) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 329) `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...`
  - `item_sides_at_level_raw` (function, line 348) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 400) `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 422) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 479) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `sized_atom_outer_w` (function, line 531) `static double sized_atom_outer_w(const pv_box_def *d)`
  - `empty_atom_outer_w` (function, line 544) `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
  - `sized_block_content_w` (function, line 555) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `block_floor_w` (function, line 565) `static double block_floor_w(const rd_doc *doc, const rd_block *bk)`
  - `box_declared_content_w` (function, line 578) `double box_declared_content_w(const pv_box_def *d)`
  - `inside` (function, line 598) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `blank_row` (function, line 615) `static int blank_row(const rc_layout *M, const rc_row *r)`
  - `atom_is_one_line` (function, line 627) `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)`
  - `inline_chain` (function, line 640) `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,
 ...`
  - `chain_has` (function, line 659) `static int chain_has(const int *chain, int n, int id)`
  - `inline_side_w` (function, line 665) `static double inline_side_w(const pv_box_def *d, int right)`
  - `inline_floor_slack` (function, line 672) `static double inline_floor_slack(const pv_box_def *d, double used)`
  - `measure_root` (function, line 682) `static int measure_root(const rd_doc *doc, size_t k, int root)`
  - `measure_flow` (function, line 690) `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `item_inner_inset` (function, line 713) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms, int ...`
  - `run_of_frag` (function, line 725) `static size_t run_of_frag(const rd_doc *doc, size_t from, size_t b1, const rc_frag *f)`
  - `measure_runs_w` (function, line 737) `static double measure_runs_w(cairo_t *cr, const browser_window *w,
                              ...`
  - `measure_inner_w` (function, line 881) `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...`
  - `measure_cell_w` (function, line 893) `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...`
  - `lines_at` (function, line 901) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 914) `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
  - `run_cap_in_box` (function, line 942) `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)`
  - `run_width_cap` (function, line 952) `double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 956) `double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 962) `double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 971) `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `item_least_w` (function, line 979) `double item_least_w(const item_sides *sd)`
  - `item_declared_basis` (function, line 984) `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
  - `item_row_base` (function, line 1001) `double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w)`
  - `cont_bound_box` (function, line 1013) `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)`
  - `item_contribution` (function, line 1028) `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `item_max_contribution` (function, line 1082) `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_run_floats` (function, line 1089) `static int item_run_floats(const rd_doc *doc, const rd_block *b)`
  - `runs_flow` (function, line 1097) `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)`
  - `nested_cont_basis` (function, line 1107) `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
  - `flex_item_basis` (function, line 1160) `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
  - `icon_atom_box` (function, line 1223) `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)`
  - `flows_as_text` (function, line 1238) `static int flows_as_text(const rd_block *b)`
  - `text_atom_continues_line` (function, line 1242) `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `atom_opens_line` (function, line 1268) `int atom_opens_line(const rd_doc *doc, size_t i)`
  - `item_at_level` (function, line 1285) `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `item_child_cont` (function, line 1300) `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)`
  - `child_cont_at_level` (function, line 1309) `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 1328) `int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 1342) `int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 1355) `int box_under(const rd_doc *doc, int child, int anc)`
  - `box_inside_item` (function, line 1366) `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
  - `cont_element_box` (function, line 1372) `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)`
  - `root_cont_in` (function, line 1385) `int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `alone` (function, line 296) `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
  - `container` (function, line 432) `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
  - `width` (function, line 816) `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
  - `text` (function, line 1035) `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...`
  - `layout` (function, line 1070) `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
