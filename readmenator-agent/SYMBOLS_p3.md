# Symbols (page 3 of 42)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `field_paste` | function | `gui/bui_field.c:374` | `int field_paste(browser_window *w, const char *text, size_t len)` |
| `field_press` | function | `gui/bui_field.c:519` | `void field_press(browser_window *w, double x, double y, int shift)` |
| `field_release` | function | `gui/bui_field.c:557` | `void field_release(browser_window *w)` |
| `field_select_all` | function | `gui/bui_field.c:401` | `void field_select_all(browser_window *w)` |
| `field_selected` | function | `gui/bui_field.c:383` | `char *field_selected(const browser_window *w)` |
| `field_state_free` | function | `gui/bui_field.c:23` | `void field_state_free(ui_input_state *st)` |
| `field_states_free` | function | `gui/bui_field.c:31` | `void field_states_free(ui_input_state *st, size_t n)` |
| `field_wheel` | function | `gui/bui_field.c:563` | `int field_wheel(browser_window *w, double x, double y, double dy)` |
| `fit` | function | `gui/bui_field.c:43` | `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)` |
| `in_view` | function | `gui/bui_field.c:204` | `static double in_view(double scroll, double at, double size, double view, double total)` |
| `mask_of` | function | `gui/bui_field.c:146` | `static char *mask_of(const char *t, size_t len)` |
| `mask_pos` | function | `gui/bui_field.c:156` | `static size_t mask_pos(const char *t, size_t len, size_t pos)` |
| `next_row` | function | `gui/bui_field.c:66` | `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)` |
| `paint_area` | function | `gui/bui_field.c:211` | `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_caret` | function | `gui/bui_field.c:196` | `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...` |
| `paint_line` | function | `gui/bui_field.c:248` | `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_placeholder` | function | `gui/bui_field.c:275` | `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...` |
| `paint_selection` | function | `gui/bui_field.c:189` | `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...` |
| `pick` | function | `gui/bui_field.c:500` | `static void pick(tf_field *f, int unit, size_t pos)` |
| `pos_under` | function | `gui/bui_field.c:321` | `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)` |
| `row_edge` | function | `gui/bui_field.c:431` | `static void row_edge(ui_input_state *st, int dir, int extend)` |
| `row_end` | function | `gui/bui_field.c:128` | `static size_t row_end(const ui_input_state *st, size_t i)` |
| `row_of` | function | `gui/bui_field.c:117` | `static size_t row_of(const ui_input_state *st, size_t pos)` |
| `rows_ready` | function | `gui/bui_field.c:106` | `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)` |
| `set_placeholder_color` | function | `gui/bui_field.c:182` | `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...` |
| `set_text_color` | function | `gui/bui_field.c:176` | `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)` |
| `tell` | function | `gui/bui_field.c:357` | `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)` |
| `unmask_pos` | function | `gui/bui_field.c:162` | `static size_t unmask_pos(const char *t, size_t len, size_t shown)` |
| `utf16_units` | function | `gui/bui_field.c:346` | `static int utf16_units(const char *s, size_t n)` |
| `vertical` | function | `gui/bui_field.c:410` | `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)` |
| `FILES_BROWSE` | macro | `gui/bui_files.c:16` | `#define FILES_BROWSE` |
| `FILES_BTN_PX` | macro | `gui/bui_files.c:19` | `#define FILES_BTN_PX` |
| `FILES_EMPTY` | macro | `gui/bui_files.c:14` | `#define FILES_EMPTY` |
| `FILES_EMPTYS` | macro | `gui/bui_files.c:15` | `#define FILES_EMPTYS` |
| `FILES_GAP` | macro | `gui/bui_files.c:17` | `#define FILES_GAP` |
| `FILES_LABEL_EM` | macro | `gui/bui_files.c:18` | `#define FILES_LABEL_EM` |
| `_GNU_SOURCE` | macro | `gui/bui_files.c:6` | `#define _GNU_SOURCE` |
| `button_w` | function | `gui/bui_files.c:160` | `static double button_w(cairo_t *cr)` |
| `files_forget` | function | `gui/bui_files.c:21` | `void files_forget(ui_input_state *st)` |
| `files_form_multipart` | function | `gui/bui_files.c:118` | `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len)` |
| `files_from_page` | function | `gui/bui_files.c:96` | `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page)` |
| `files_move` | function | `gui/bui_files.c:30` | `void files_move(ui_input_state *to, ui_input_state *from)` |
| `files_paint` | function | `gui/bui_files.c:170` | `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double wi...` |
| `files_press` | function | `gui/bui_files.c:89` | `void files_press(browser_window *w, const rd_block *b)` |
| `files_width` | function | `gui/bui_files.c:162` | `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail)` |
| `keep` | function | `gui/bui_files.c:49` | `static void keep(ui_input_state *st, char **paths, size_t n)` |
| `open_panel` | function | `gui/bui_files.c:84` | `static void open_panel(browser_window *w, int many, const char *accept, picker_done done, uint32_...` |
| `page_picked` | function | `gui/bui_files.c:61` | `static void page_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `state_of` | function | `gui/bui_files.c:40` | `static ui_input_state *state_of(browser_window *w, dom_node_id node, const rd_block *b)` |
| `window_picked` | function | `gui/bui_files.c:78` | `static void window_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `FLOW_WHOLE_MAX` | macro | `gui/bui_flow.c:152` | `#define FLOW_WHOLE_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_flow.c:6` | `#define _GNU_SOURCE` |
| `atom_line_edge` | function | `gui/bui_flow.c:20` | `static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge)` |
| `bare_tick` | function | `gui/bui_flow.c:623` | `static int bare_tick(const rd_block *b)` |
| `block_text_style` | function | `gui/bui_flow.c:1136` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,            ...` |
| `box` | function | `gui/bui_flow.c:1003` | `* declared intrinsic size reserves that box (broken-image parity);` |
| `bullet_of` | function | `gui/bui_flow.c:1148` | `static int bullet_of(const char *t, size_t n)` |
| `closing_side` | function | `gui/bui_flow.c:63` | `static double closing_side(const rc_state *s, int block_id)` |
| `control_height` | function | `gui/bui_flow.c:628` | `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...` |
| `css_replaced_box` | function | `gui/bui_flow.c:904` | `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,                ...` |
| `emit_replaced_row` | function | `gui/bui_flow.c:1093` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,                       r...` |
| `emit_replaced_row_at` | function | `gui/bui_flow.c:949` | `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,              ...` |
| `fit_piece` | function | `gui/bui_flow.c:92` | `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...` |
| `flow_piece` | function | `gui/bui_flow.c:134` | `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...` |
| `flow_text` | function | `gui/bui_flow.c:190` | `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,                ...` |
| `flow_text_block` | function | `gui/bui_flow.c:1192` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,                         ...` |
| `hang_marker` | function | `gui/bui_flow.c:1156` | `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...` |
| `ibx_advance` | function | `gui/bui_flow.c:53` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `inlines` | function | `gui/bui_flow.c:740` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_inline_eligible` | function | `gui/bui_flow.c:610` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/bui_flow.c:641` | `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` |
| `is_picture` | function | `gui/bui_flow.c:656` | `int is_picture(const rd_block *b)` |
| `line` | function | `gui/bui_flow.c:262` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_mate_box` | function | `gui/bui_flow.c:699` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` |
| `line_mate_of` | function | `gui/bui_flow.c:759` | `static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end)` |
| `lone_strut` | function | `gui/bui_flow.c:1068` | `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double h, double *above...` |
| `map_tab_frags` | function | `gui/bui_flow.c:171` | `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)` |
| `nothing` | function | `gui/bui_flow.c:514` | `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...` |
| `place_inline_replaced` | function | `gui/bui_flow.c:795` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,            ...` |
| `produced` | function | `gui/bui_flow.c:32` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `replaced_inline_size` | function | `gui/bui_flow.c:658` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/bui_flow.c:690` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `run_in_atom` | function | `gui/bui_flow.c:712` | `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` |
| `run_inline_opacity` | function | `gui/bui_flow.c:1185` | `static int run_inline_opacity(const rd_doc *doc, const rd_block *b)` |
| `shown_bytes` | function | `gui/bui_flow.c:161` | `static size_t shown_bytes(char c, int tab_n, size_t *col)` |
| `split_tail` | function | `gui/bui_flow.c:116` | `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)` |
| `strut_extents` | function | `gui/bui_flow.c:1053` | `int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down)` |
| `svg_auto_height` | function | `gui/bui_flow.c:557` | `static int svg_auto_height(const rd_block *b)` |
| `svg_display_size` | function | `gui/bui_flow.c:592` | `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` |
| `svg_pct_height` | function | `gui/bui_flow.c:570` | `int svg_pct_height(const rd_doc *doc, const rd_block *b)` |
| `tab_columns` | function | `gui/bui_flow.c:154` | `static int tab_columns(const rc_ext *x)` |
| `tail_word_start` | function | `gui/bui_flow.c:71` | `static size_t tail_word_start(const rc_layout *L, const rc_state *s)` |
| `time` | function | `gui/bui_flow.c:986` | `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);` |
| `_GNU_SOURCE` | macro | `gui/bui_frame.c:6` | `#define _GNU_SOURCE` |
| `bui_group_end` | function | `gui/bui_frame.c:554` | `bui_group_end(cr, w, group, bx, left, origin,                                     &(bui_mask_ctx)` |
| `context` | function | `gui/bui_frame.c:362` | `* positive context sorts after that context (bt_resolve_positioning_ex) and paints * here, inside it. */ size_t...` |
| `defer_root_z` | function | `gui/bui_frame.c:213` | `static int defer_root_z(const rd_doc *doc, const rc_layout *L, size_t root)` |
| `flow_box_of` | function | `gui/bui_frame.c:392` | `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` |
| `flow_index_build` | function | `gui/bui_frame.c:406` | `static void flow_index_build(screen_flow_ctx *c, void **blob)` |
| `flow_index_free` | function | `gui/bui_frame.c:470` | `static void flow_index_free(void **blob)` |
| `geom_add_layout` | function | `gui/bui_frame.c:85` | `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,            ...` |
| `geom_add_row` | function | `gui/bui_frame.c:43` | `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...` |
| `geom_flow_range` | function | `gui/bui_frame.c:32` | `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...` |
| `geom_from_layout` | function | `gui/bui_frame.c:112` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,                  ...` |
| `geom_map_range` | function | `gui/bui_frame.c:24` | `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m, size_t self, const...` |
| `gui_prof_log` | function | `gui/bui_frame.c:705` | `void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/bui_frame.c:700` | `double gui_prof_now_ms(void)` |
| `height` | function | `gui/bui_frame.c:572` | `* and a declared height (including 0px);` |
| `layout_cache_free` | function | `gui/bui_frame.c:851` | `void layout_cache_free(browser_window *w)` |
| `layout_diff` | function | `gui/bui_frame.c:765` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_for_frame` | function | `gui/bui_frame.c:805` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `layout_key_build` | function | `gui/bui_frame.c:716` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/bui_frame.c:610` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `load_lazy_bg_images` | function | `gui/bui_frame.c:663` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `once` | function | `gui/bui_frame.c:662` | `* box the layout never placed loads at once (fail open);` |
| `paint_positioned_layer` | function | `gui/bui_frame.c:344` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,                  ...` |
| `paint_screen_deferred` | function | `gui/bui_frame.c:695` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/bui_frame.c:479` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/bui_frame.c:862` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top,                        ...` |
| `pass_close_clips` | function | `gui/bui_frame.c:244` | `static void pass_close_clips(positioned_pass *p)` |
| `pass_next_root` | function | `gui/bui_frame.c:310` | `static size_t pass_next_root(const positioned_pass *p)` |
| `pass_paint_one` | function | `gui/bui_frame.c:297` | `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)` |
| `pass_paint_root` | function | `gui/bui_frame.c:332` | `static void pass_paint_root(positioned_pass *p, size_t root)` |
| `pass_sort_roots` | function | `gui/bui_frame.c:316` | `static void pass_sort_roots(positioned_pass *p)` |
| `positioned_pass` | struct | `gui/bui_frame.c:227` | `` |
| `publish_geometry` | function | `gui/bui_frame.c:146` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `root_at` | struct | `gui/bui_frame.c:218` | `` |
| `root_at_cmp` | function | `gui/bui_frame.c:220` | `static int root_at_cmp(const void *pa, const void *pb)` |
| `same_y` | function | `gui/bui_frame.c:763` | `static int same_y(double a, double b)` |
| `z` | type_alias | `gui/bui_frame.c:218` | `typedef struct root_at { int z;` |
| `FBW_PICK_W` | macro | `gui/bui_freebug.c:144` | `#define FBW_PICK_W` |
| `_GNU_SOURCE` | macro | `gui/bui_freebug.c:5` | `#define _GNU_SOURCE` |
| `con_at` | function | `gui/bui_freebug.c:64` | `const fb_entry *con_at(const browser_window *w, size_t i)` |
| `con_count` | function | `gui/bui_freebug.c:60` | `size_t con_count(const browser_window *w)` |
| `con_overflow` | function | `gui/bui_freebug.c:69` | `int con_overflow(const browser_window *w)` |
| `fbw_arg_hint` | function | `gui/bui_freebug.c:100` | `static const char *fbw_arg_hint(int which)` |
| `fbw_cell_w` | function | `gui/bui_freebug.c:87` | `static double fbw_cell_w(cairo_t *cr)` |
| `fbw_console_lines` | function | `gui/bui_freebug.c:75` | `static size_t fbw_console_lines(const browser_window *w, int filter)` |
| `fbw_level_rgb` | function | `gui/bui_freebug.c:48` | `static void fbw_level_rgb(int level, double *r, double *g, double *b)` |
| `fbw_paint_pane` | function | `gui/bui_freebug.c:168` | `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` |
| `fbw_paint_pick` | function | `gui/bui_freebug.c:147` | `static void fbw_paint_pick(cairo_t *cr, const freebug_window *fb)` |
| `fbw_paint_tabs` | function | `gui/bui_freebug.c:111` | `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` |
| `fbw_pick_x` | function | `gui/bui_freebug.c:145` | `static double fbw_pick_x(const freebug_window *fb)` |
| `fbw_shown` | function | `gui/bui_freebug.c:161` | `static const char *fbw_shown(const freebug_window *fb)` |
| `fbw_split_y` | function | `gui/bui_freebug.c:12` | `static double fbw_split_y(const freebug_window *fb)` |
| `fbw_text_lines` | function | `gui/bui_freebug.c:93` | `static size_t fbw_text_lines(const char *t)` |
| `fbw_toplevel_close` | function | `gui/bui_freebug.c:487` | `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)` |
| `fbw_toplevel_configure` | function | `gui/bui_freebug.c:478` | `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,                           ...` |
| `fbw_xdg_surface_configure` | function | `gui/bui_freebug.c:470` | `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `freebug_complete` | function | `gui/bui_freebug.c:932` | `static void freebug_complete(browser_window *w)` |
| `freebug_css_apply` | function | `gui/bui_freebug.c:719` | `static void freebug_css_apply(browser_window *w, long line, int toggle)` |
| `freebug_css_cancel` | function | `gui/bui_freebug.c:701` | `static void freebug_css_cancel(freebug_window *fb)` |
| `freebug_css_press` | function | `gui/bui_freebug.c:757` | `static void freebug_css_press(browser_window *w, long line, double col)` |
| `freebug_css_reload` | function | `gui/bui_freebug.c:711` | `static void freebug_css_reload(browser_window *w)` |
| `freebug_debug_changed` | function | `gui/bui_freebug.c:827` | `void freebug_debug_changed(browser_window *w, int was_stopped)` |
| `freebug_destroy` | function | `gui/bui_freebug.c:535` | `void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/bui_freebug.c:21` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/bui_freebug.c:880` | `static void freebug_eval(browser_window *w)` |
| `freebug_geometry_sent` | function | `gui/bui_freebug.c:745` | `void freebug_geometry_sent(browser_window *w)` |
| `freebug_handle_key` | function | `gui/bui_freebug.c:962` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                                const...` |
| `freebug_hide` | function | `gui/bui_freebug.c:452` | `static void freebug_hide(browser_window *w)` |
| `freebug_idle` | function | `gui/bui_freebug.c:749` | `void freebug_idle(browser_window *w)` |
| `freebug_inspect` | function | `gui/bui_freebug.c:846` | `void freebug_inspect(browser_window *w, dom_node_id node, double x, double y)` |
| `freebug_is_open` | function | `gui/bui_freebug.c:550` | `int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/bui_freebug.c:546` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/bui_freebug.c:219` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/bui_freebug.c:612` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/bui_freebug.c:815` | `void freebug_panes_invalidate(browser_window *w)` |
| `freebug_peek` | function | `gui/bui_freebug.c:841` | `int freebug_peek(browser_window *w, dom_node_id node, double x, double y)` |
| `freebug_pick` | function | `gui/bui_freebug.c:679` | `static int freebug_pick(browser_window *w, fbp_pick what, long n, double px, double py)` |
| `freebug_pick_eval` | function | `gui/bui_freebug.c:661` | `static char *freebug_pick_eval(browser_window *w, fbp_pick what, long n, double px, double py)` |
| `freebug_pointer_axis` | function | `gui/bui_freebug.c:1076` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/bui_freebug.c:1019` | `void freebug_pointer_button(browser_window *w, uint32_t serial,                                  ...` |
| `freebug_pointer_motion` | function | `gui/bui_freebug.c:1054` | `void freebug_pointer_motion(browser_window *w)` |
| `freebug_press_line` | function | `gui/bui_freebug.c:860` | `static void freebug_press_line(browser_window *w)` |
| `freebug_redraw` | function | `gui/bui_freebug.c:448` | `void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/bui_freebug.c:439` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/bui_freebug.c:557` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_script_press` | function | `gui/bui_freebug.c:774` | `static void freebug_script_press(browser_window *w, long line)` |
| `freebug_set_editor` | function | `gui/bui_freebug.c:655` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/bui_freebug.c:796` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/bui_freebug.c:497` | `void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/bui_freebug.c:530` | `void freebug_toggle(browser_window *w)` |
| `freebug_touch_page` | function | `gui/bui_freebug.c:599` | `void freebug_touch_page(browser_window *w)` |
| `sees` | function | `gui/bui_freebug.c:565` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `answer_page` | function | `gui/bui_fullscreen.c:33` | `static void answer_page(browser_window *w, int ok)` |
| `chrome_hidden` | function | `gui/bui_fullscreen.c:13` | `int chrome_hidden(const browser_window *w)` |
| `fullscreen_configured` | function | `gui/bui_fullscreen.c:93` | `void fullscreen_configured(browser_window *w, int width, int height, int on)` |
| `fullscreen_escape` | function | `gui/bui_fullscreen.c:59` | `int fullscreen_escape(browser_window *w)` |
| `fullscreen_from_page` | function | `gui/bui_fullscreen.c:65` | `void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)` |
| `fullscreen_pointer` | function | `gui/bui_fullscreen.c:127` | `void fullscreen_pointer(browser_window *w)` |
| `fullscreen_step` | function | `gui/bui_fullscreen.c:103` | `int fullscreen_step(browser_window *w)` |
| `page_leaves` | function | `gui/bui_fullscreen.c:40` | `static void page_leaves(browser_window *w)` |
| `set_fullscreen` | function | `gui/bui_fullscreen.c:19` | `static void set_fullscreen(browser_window *w, int on)` |
| `toggle_fullscreen` | function | `gui/bui_fullscreen.c:50` | `void toggle_fullscreen(browser_window *w, int video)` |
| `viewport_step` | function | `gui/bui_fullscreen.c:113` | `int viewport_step(browser_window *w)` |
| `fit_column` | function | `gui/bui_grow.c:104` | `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `fit_container` | function | `gui/bui_grow.c:152` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)` |
| `fit_row` | function | `gui/bui_grow.c:135` | `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `grow_container` | function | `gui/bui_grow.c:51` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)` |
| `grow_record` | function | `gui/bui_grow.c:20` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)` |
| `grow_reserve` | function | `gui/bui_grow.c:8` | `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)` |
| `item_resize` | function | `gui/bui_grow.c:87` | `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)` |
| `least_h` | function | `gui/bui_grow.c:100` | `static double least_h(const rc_grow_item *it)` |
| `record_of` | function | `gui/bui_grow.c:45` | `static rc_grow_cont *record_of(rc_layout *L, int cont_id)` |
| `shift_content` | function | `gui/bui_grow.c:32` | `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)` |
| `shift_item` | function | `gui/bui_grow.c:39` | `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)` |
| `Firefox` | function | `gui/bui_hit.c:539` | `* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...` |
| `SRQ_SMOOTH` | function | `gui/bui_hit.c:1024` | `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when  * the...` |
| `_GNU_SOURCE` | macro | `gui/bui_hit.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_hit.c:393` | `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...` |
| `box_at_point` | function | `gui/bui_hit.c:730` | `int box_at_point(browser_window *w, double px, double py)` |
| `box_is_shaped` | function | `gui/bui_hit.c:680` | `static int box_is_shaped(const rd_doc *doc, int id)` |
| `box_node_at` | function | `gui/bui_hit.c:724` | `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...` |
| `box_paints_surface` | function | `gui/bui_hit.c:94` | `static int box_paints_surface(const pv_box_def *d)` |
| `box_pointer_events_none` | function | `gui/bui_hit.c:473` | `static int box_pointer_events_none(const rd_doc *doc, int block_id)` |
| `box_rect_at` | function | `gui/bui_hit.c:15` | `static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py, double origin, double...` |
| `box_rects` | function | `gui/bui_hit.c:631` | `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left, ...` |
| `clipped_away` | function | `gui/bui_hit.c:261` | `static int clipped_away(const browser_window *w, const hit_spot *at, int id)` |
| `cursor_at_point` | function | `gui/bui_hit.c:494` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `doc_hit_at` | function | `gui/bui_hit.c:740` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,    ...` |
| `event_node_at` | function | `gui/bui_hit.c:569` | `dom_node_id event_node_at(browser_window *w, double px, double py)` |
| `frag_at_point` | function | `gui/bui_hit.c:577` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:1172` | `void frag_hold_check(browser_window *w)` |
| `frag_picture_rect` | function | `gui/bui_hit.c:133` | `static void frag_picture_rect(const rc_layout *L, const rc_row *r, const rc_frag *f, double left,...` |
| `fragment` | function | `gui/bui_hit.c:485` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:861` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:965` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:1007` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:979` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_in_layout` | function | `gui/bui_hit.c:883` | `static int frame_in_layout(browser_window *w, const rc_layout *L, double px, double py, double or...` |
| `frame_in_row` | function | `gui/bui_hit.c:808` | `static const rd_block *frame_in_row(const browser_window *w, const rc_layout *L, const rc_row *r,...` |
| `frame_node_at` | function | `gui/bui_hit.c:764` | `static void frame_node_at(const browser_window *w, const pv_view *view, const char *name, int bw,...` |
| `frame_press` | function | `gui/bui_hit.c:938` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_rect` | struct | `gui/bui_hit.c:801` | `` |
| `frame_row_hit` | function | `gui/bui_hit.c:831` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:908` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:931` | `void frames_after_input(browser_window *w)` |
| `h` | type_alias | `gui/bui_hit.c:800` | `typedef struct frame_rect { double x, y, w, h;` |
| `hit_cursor` | function | `gui/bui_hit.c:489` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:312` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_image` | function | `gui/bui_hit.c:347` | `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:20` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_content` | function | `gui/bui_hit.c:174` | `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py, ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:30` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_pictures` | function | `gui/bui_hit.c:141` | `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...` |
| `hit_layout_rows` | function | `gui/bui_hit.c:45` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,    ...` |
| `hit_node` | function | `gui/bui_hit.c:558` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:36` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_spot` | struct | `gui/bui_hit.c:238` | `` |
| `hit_text_frags` | function | `gui/bui_hit.c:305` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `image_at_point` | function | `gui/bui_hit.c:353` | `const rd_block *image_at_point(browser_window *w, double px, double py)` |
| `link_at_point` | function | `gui/bui_hit.c:319` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:1222` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:1196` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:531` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `own_level` | function | `gui/bui_hit.c:112` | `static int own_level(const pv_box_def *d)` |
| `own_player_url` | function | `gui/bui_hit.c:388` | `static const char *own_player_url(browser_window *w, const rd_block *b)` |
| `paint_level` | function | `gui/bui_hit.c:120` | `static int paint_level(const rd_doc *doc, int id, int other)` |
| `pic_guard` | struct | `gui/bui_hit.c:275` | `` |
| `px_inside` | function | `gui/bui_hit.c:803` | `static int px_inside(const frame_rect *r, double px, double py)` |
| `rect_through` | function | `gui/bui_hit.c:615` | `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:459` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `row_picture_rect` | function | `gui/bui_hit.c:78` | `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,   ...` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:1109` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:1134` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `shape_misses` | function | `gui/bui_hit.c:245` | `static int shape_misses(const browser_window *w, const hit_spot *at, int id)` |
| `started` | function | `gui/bui_hit.c:1076` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `sublayout_occludes` | function | `gui/bui_hit.c:184` | `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy, ...` |
| `surface_at` | function | `gui/bui_hit.c:99` | `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...` |
| `url_fragment` | function | `gui/bui_hit.c:1115` | `const char *url_fragment(const char *url)` |
| `video_at_point` | function | `gui/bui_hit.c:396` | `const char *video_at_point(browser_window *w, double px, double py,                              ...` |
| `walk_frags` | function | `gui/bui_hit.c:206` | `static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,         ...` |
| `INSP_FONT` | macro | `gui/bui_inspect.c:10` | `#define INSP_FONT` |
| `INSP_TAG_H` | macro | `gui/bui_inspect.c:11` | `#define INSP_TAG_H` |
| `_GNU_SOURCE` | macro | `gui/bui_inspect.c:6` | `#define _GNU_SOURCE` |
| `box_on_window` | function | `gui/bui_inspect.c:66` | `int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh)` |
| `inspect_motion` | function | `gui/bui_inspect.c:38` | `int inspect_motion(browser_window *w, double x, double y)` |
| `inspect_node` | function | `gui/bui_inspect.c:20` | `void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label)` |
| `inspect_over` | function | `gui/bui_inspect.c:50` | `void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label)` |
| `inspect_paint` | function | `gui/bui_inspect.c:97` | `void inspect_paint(cairo_t *cr, browser_window *w)` |
| `inspect_pick_mode` | function | `gui/bui_inspect.c:28` | `void inspect_pick_mode(browser_window *w, int on)` |
| `inspect_press` | function | `gui/bui_inspect.c:56` | `int inspect_press(browser_window *w, double x, double y)` |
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
| `alone` | function | `gui/bui_items.c:296` | `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...` |
| `atom_is_one_line` | function | `gui/bui_items.c:627` | `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)` |
| `atom_opens_line` | function | `gui/bui_items.c:1268` | `int atom_opens_line(const rd_doc *doc, size_t i)` |
| `balanced_wrap_width` | function | `gui/bui_items.c:914` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,             ...` |
| `blank_row` | function | `gui/bui_items.c:615` | `static int blank_row(const rc_layout *M, const rc_row *r)` |
| `block_floor_w` | function | `gui/bui_items.c:565` | `static double block_floor_w(const rd_doc *doc, const rd_block *bk)` |
| `block_space_px` | function | `gui/bui_items.c:312` | `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `box_declared_content_w` | function | `gui/bui_items.c:578` | `double box_declared_content_w(const pv_box_def *d)` |
| `box_edge_px` | function | `gui/bui_items.c:143` | `double box_edge_px(int wpx)` |
| `box_inside_item` | function | `gui/bui_items.c:1366` | `int box_inside_item(const rd_doc *doc, int bid, int cbox)` |
| `box_is_strict_descendant` | function | `gui/bui_items.c:254` | `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` |
| `box_min_width` | function | `gui/bui_items.c:159` | `double box_min_width(const pv_box_def *d, double cb_w)` |
| `box_under` | function | `gui/bui_items.c:1355` | `int box_under(const rd_doc *doc, int child, int anc)` |
| `chain_has` | function | `gui/bui_items.c:659` | `static int chain_has(const int *chain, int n, int id)` |
| `child_cont_at_level` | function | `gui/bui_items.c:1309` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `cont_bound_box` | function | `gui/bui_items.c:1013` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)` |
| `cont_element_box` | function | `gui/bui_items.c:1372` | `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)` |
| `cont_gap_px` | function | `gui/bui_items.c:971` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `cont_in_view` | function | `gui/bui_items.c:1328` | `int cont_in_view(const rd_doc *doc, int cid)` |
| `container` | function | `gui/bui_items.c:432` | `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);` |
| `container_box_of` | function | `gui/bui_items.c:400` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)` |
| `def_declared_width` | function | `gui/bui_items.c:962` | `double def_declared_width(const pv_box_def *d, double avail_w)` |
| `def_width_cap` | function | `gui/bui_items.c:956` | `double def_width_cap(const pv_box_def *d, double avail_w)` |
| `empty_atom_outer_w` | function | `gui/bui_items.c:544` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` |
| `flex_item_basis` | function | `gui/bui_items.c:1160` | `double flex_item_basis(cairo_t *cr, const browser_window *w,                               const ...` |
| `flows_as_text` | function | `gui/bui_items.c:1238` | `static int flows_as_text(const rd_block *b)` |
| `icon_atom_box` | function | `gui/bui_items.c:1223` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` |
| `inline_chain` | function | `gui/bui_items.c:640` | `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,  ...` |
| `inline_floor_slack` | function | `gui/bui_items.c:672` | `static double inline_floor_slack(const pv_box_def *d, double used)` |
| `inline_side_w` | function | `gui/bui_items.c:665` | `static double inline_side_w(const pv_box_def *d, int right)` |
| `inside` | function | `gui/bui_items.c:598` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `item_at_level` | function | `gui/bui_items.c:1285` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_child_cont` | function | `gui/bui_items.c:1300` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)` |
| `item_contribution` | function | `gui/bui_items.c:1028` | `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `item_declared_basis` | function | `gui/bui_items.c:984` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd,                              ...` |
| `item_inner_inset` | function | `gui/bui_items.c:713` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms, int ...` |
| `item_least_w` | function | `gui/bui_items.c:979` | `double item_least_w(const item_sides *sd)` |
| `item_max_contribution` | function | `gui/bui_items.c:1082` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `item_root_box` | function | `gui/bui_items.c:124` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/bui_items.c:50` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_row_base` | function | `gui/bui_items.c:1001` | `double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w)` |
| `item_run_floats` | function | `gui/bui_items.c:1089` | `static int item_run_floats(const rd_doc *doc, const rd_block *b)` |
| `item_sides_at_level` | function | `gui/bui_items.c:329` | `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,         ...` |
| `item_sides_at_level_raw` | function | `gui/bui_items.c:348` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `itself` | function | `gui/bui_items.c:132` | `* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)` |
| `layout` | function | `gui/bui_items.c:1070` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)...` |
| `lines_at` | function | `gui/bui_items.c:901` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `measure_cell_w` | function | `gui/bui_items.c:893` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` |
| `measure_flow` | function | `gui/bui_items.c:690` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `measure_inner_w` | function | `gui/bui_items.c:881` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...` |
| `measure_root` | function | `gui/bui_items.c:682` | `static int measure_root(const rd_doc *doc, size_t k, int root)` |
| `measure_runs_w` | function | `gui/bui_items.c:737` | `static double measure_runs_w(cairo_t *cr, const browser_window *w,                               ...` |
| `nested_cont_basis` | function | `gui/bui_items.c:1107` | `double nested_cont_basis(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_wrap_outer` | function | `gui/bui_items.c:277` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                         ...` |
| `rc_box_copy_decoration` | function | `gui/bui_items.c:170` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `root_cont_in` | function | `gui/bui_items.c:1385` | `int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/bui_items.c:1342` | `int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/bui_items.c:479` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `run_cap_in_box` | function | `gui/bui_items.c:942` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)` |
| `run_is_content` | function | `gui/bui_items.c:40` | `static int run_is_content(const rd_block *bk)` |
| `run_of_frag` | function | `gui/bui_items.c:725` | `static size_t run_of_frag(const rd_doc *doc, size_t from, size_t b1, const rc_frag *f)` |
| `run_width_cap` | function | `gui/bui_items.c:952` | `double run_width_cap(const rd_block *b, double avail_w)` |
| `runs_flow` | function | `gui/bui_items.c:1097` | `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)` |
| `sized_atom_outer_w` | function | `gui/bui_items.c:531` | `static double sized_atom_outer_w(const pv_box_def *d)` |
| `sized_block_content_w` | function | `gui/bui_items.c:555` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `table` | function | `gui/bui_items.c:422` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `text` | function | `gui/bui_items.c:1035` | `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...` |
| `text_atom_continues_line` | function | `gui/bui_items.c:1242` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `them` | function | `gui/bui_items.c:103` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `width` | function | `gui/bui_items.c:816` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `COPY_PNG` | macro | `gui/bui_keys.c:14` | `#define COPY_PNG` |
| `_GNU_SOURCE` | macro | `gui/bui_keys.c:6` | `#define _GNU_SOURCE` |
| `clipboard_copy` | function | `gui/bui_keys.c:341` | `void clipboard_copy(browser_window *w)` |
| `clipboard_cut` | function | `gui/bui_keys.c:413` | `void clipboard_cut(browser_window *w)` |
| `clipboard_from_page` | function | `gui/bui_keys.c:403` | `void clipboard_from_page(browser_window *w, const tab_page *page)` |
| `clipboard_set` | function | `gui/bui_keys.c:372` | `void clipboard_set(browser_window *w, const char *text)` |
| `clipboard_set_image` | function | `gui/bui_keys.c:384` | `void clipboard_set_image(browser_window *w, cairo_surface_t *img)` |
| `control` | function | `gui/bui_keys.c:3` | `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...` |
| `data_device_data_offer` | function | `gui/bui_keys.c:48` | `static void data_device_data_offer(void *data, struct wl_data_device *dev,                       ...` |
| `data_device_drop` | function | `gui/bui_keys.c:89` | `static void data_device_drop(void *d, struct wl_data_device *dev)` |
| `data_device_enter` | function | `gui/bui_keys.c:79` | `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,              ...` |
| `data_device_leave` | function | `gui/bui_keys.c:84` | `static void data_device_leave(void *d, struct wl_data_device *dev)` |
| `data_device_motion` | function | `gui/bui_keys.c:85` | `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,                  ...` |
| `data_device_selection` | function | `gui/bui_keys.c:60` | `static void data_device_selection(void *data, struct wl_data_device *dev,                        ...` |
| `data_offer_action` | function | `gui/bui_keys.c:38` | `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_offer_source_actions` | function | `gui/bui_keys.c:35` | `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_source_cancelled` | function | `gui/bui_keys.c:100` | `static void data_source_cancelled(void *data, struct wl_data_source *src)` |
| `data_source_send` | function | `gui/bui_keys.c:122` | `static void data_source_send(void *data, struct wl_data_source *src,                             ...` |
| `data_source_target` | function | `gui/bui_keys.c:139` | `static void data_source_target(void *d, struct wl_data_source *s, const char *m)` |
| `dispatch_js_event` | function | `gui/bui_keys.c:515` | `void dispatch_js_event(browser_window *w, dom_node_id node_id,                               cons...` |
| `dispatch_key` | function | `gui/bui_keys.c:752` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...` |
| `dispatch_mouse_release` | function | `gui/bui_keys.c:556` | `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)` |
| `drop_copied_image` | function | `gui/bui_keys.c:148` | `static void drop_copied_image(browser_window *w)` |
| `fd` | type_alias | `gui/bui_keys.c:105` | `typedef struct paste_job { int fd;` |
| `fip_click` | function | `gui/bui_keys.c:656` | `int fip_click(browser_window *w, double x, double y)` |
| `fip_close_bar` | function | `gui/bui_keys.c:586` | `void fip_close_bar(browser_window *w)` |
| `fip_edited` | function | `gui/bui_keys.c:606` | `static void fip_edited(browser_window *w)` |
| `fip_focus` | function | `gui/bui_keys.c:566` | `static void fip_focus(browser_window *w)` |
| `fip_hot_at` | function | `gui/bui_keys.c:671` | `chl_find_part fip_hot_at(const browser_window *w, double x, double y)` |
| `fip_key` | function | `gui/bui_keys.c:623` | `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,       ...` |
| `fip_open_bar` | function | `gui/bui_keys.c:575` | `void fip_open_bar(browser_window *w)` |
| `fip_step` | function | `gui/bui_keys.c:597` | `static void fip_step(browser_window *w, int dir)` |
| `fip_type` | function | `gui/bui_keys.c:612` | `static void fip_type(browser_window *w, const char *s, size_t n)` |
| `focus_next_field` | function | `gui/bui_keys.c:766` | `static void focus_next_field(browser_window *w, int dir)` |
| `freebug_copy_console` | function | `gui/bui_keys.c:171` | `void freebug_copy_console(browser_window *w)` |
| `handle_key_press` | function | `gui/bui_keys.c:784` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `insert_pasted_text` | function | `gui/bui_keys.c:243` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `key_is_repeatable` | function | `gui/bui_keys.c:1222` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_mark_sent` | function | `gui/bui_keys.c:723` | `static void key_mark_sent(browser_window *w)` |
| `key_released` | function | `gui/bui_keys.c:727` | `static void key_released(browser_window *w, uint32_t key)` |
| `key_repeat_arm` | function | `gui/bui_keys.c:1238` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/bui_keys.c:1262` | `void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/bui_keys.c:1251` | `void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/bui_keys.c:458` | `const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/bui_keys.c:485` | `int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/bui_keys.c:443` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/bui_keys.c:1276` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/bui_keys.c:422` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/bui_keys.c:450` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/bui_keys.c:1319` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/bui_keys.c:1328` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `loop` | function | `gui/bui_keys.c:226` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `mime_is_text` | function | `gui/bui_keys.c:17` | `static int mime_is_text(const char *mime)` |
| `mouse_item` | function | `gui/bui_keys.c:532` | `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...` |
| `offer_copy` | function | `gui/bui_keys.c:155` | `static void offer_copy(browser_window *w)` |
| `page_key_default` | function | `gui/bui_keys.c:679` | `void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `paste_job` | struct | `gui/bui_keys.c:105` | `` |
| `paste_write` | function | `gui/bui_keys.c:107` | `static void *paste_write(void *arg)` |
| `BALANCE_MAX_LINES` | macro | `gui/bui_layout.h:652` | `#define BALANCE_MAX_LINES` |
| `BOX_HIT_MAX` | macro | `gui/bui_layout.h:827` | `#define BOX_HIT_MAX` |
| `BUI_CONIC_LUT` | macro | `gui/bui_layout.h:737` | `#define BUI_CONIC_LUT` |
| `FBW_COPY_BTN_H` | macro | `gui/bui_layout.h:858` | `#define FBW_COPY_BTN_H` |
| `FBW_COPY_BTN_W` | macro | `gui/bui_layout.h:857` | `#define FBW_COPY_BTN_W` |
| `FBW_GUTTER` | macro | `gui/bui_layout.h:854` | `#define FBW_GUTTER` |
| `FBW_H` | macro | `gui/bui_layout.h:847` | `#define FBW_H` |
| `FBW_HEADER` | macro | `gui/bui_layout.h:848` | `#define FBW_HEADER` |
| `FBW_LINE` | macro | `gui/bui_layout.h:853` | `#define FBW_LINE` |
| `FBW_MAX_SPLIT` | macro | `gui/bui_layout.h:856` | `#define FBW_MAX_SPLIT` |
| `FBW_MIN_SPLIT` | macro | `gui/bui_layout.h:855` | `#define FBW_MIN_SPLIT` |
| `FBW_PAD` | macro | `gui/bui_layout.h:852` | `#define FBW_PAD` |
| `FBW_TABBAR` | macro | `gui/bui_layout.h:849` | `#define FBW_TABBAR` |
| `FBW_TAB_PAD` | macro | `gui/bui_layout.h:851` | `#define FBW_TAB_PAD` |
| `FBW_TOP` | macro | `gui/bui_layout.h:850` | `#define FBW_TOP` |
| `FBW_W` | macro | `gui/bui_layout.h:846` | `#define FBW_W` |
| `FLEX_MEASURE_W` | macro | `gui/bui_layout.h:642` | `#define FLEX_MEASURE_W` |
| `FLEX_MIN_MEASURE_W` | macro | `gui/bui_layout.h:647` | `#define FLEX_MIN_MEASURE_W` |
| `FRAME_BOX_MAX` | macro | `gui/bui_layout.h:816` | `#define FRAME_BOX_MAX` |
| `FREEDOM_BUI_LAYOUT_H` | macro | `gui/bui_layout.h:7` | `#define FREEDOM_BUI_LAYOUT_H` |
| `GUI_EVAL_DEFAULT_AFTER_MS` | macro | `gui/bui_layout.h:904` | `#define GUI_EVAL_DEFAULT_AFTER_MS` |
| `OV_MAX_DEPTH` | macro | `gui/bui_layout.h:744` | `#define OV_MAX_DEPTH` |
| `PDF_MARGIN` | macro | `gui/bui_layout.h:785` | `#define PDF_MARGIN` |
| `PDF_PAGE_H` | macro | `gui/bui_layout.h:784` | `#define PDF_PAGE_H` |
| `PDF_PAGE_W` | macro | `gui/bui_layout.h:783` | `#define PDF_PAGE_W` |
| `PNG_MARGIN` | macro | `gui/bui_layout.h:802` | `#define PNG_MARGIN` |
| `PNG_MAX_H` | macro | `gui/bui_layout.h:803` | `#define PNG_MAX_H` |
| `PNG_PAGE_W` | macro | `gui/bui_layout.h:791` | `#define PNG_PAGE_W` |
| `RC_ATOM_SCAN` | macro | `gui/bui_layout.h:660` | `#define RC_ATOM_SCAN` |
| `RC_BOX_STACK_MAX` | macro | `gui/bui_layout.h:450` | `#define RC_BOX_STACK_MAX` |
| `RC_COL_FREE_MAX` | macro | `gui/bui_layout.h:671` | `#define RC_COL_FREE_MAX` |
| `RC_DEFER_BAND_RUNS` | macro | `gui/bui_layout.h:729` | `#define RC_DEFER_BAND_RUNS` |
| `RC_DEFER_COLS` | macro | `gui/bui_layout.h:695` | `#define RC_DEFER_COLS` |
| `RC_DEFER_RANGES` | macro | `gui/bui_layout.h:696` | `#define RC_DEFER_RANGES` |
| `RC_FLOAT_FIT_MIN` | macro | `gui/bui_layout.h:461` | `#define RC_FLOAT_FIT_MIN` |
| `RC_FLOAT_MAX` | macro | `gui/bui_layout.h:454` | `#define RC_FLOAT_MAX` |
| `RC_FLOAT_STRUT` | macro | `gui/bui_layout.h:462` | `#define RC_FLOAT_STRUT` |
| `RC_GLUE_TAIL_MAX` | macro | `gui/bui_layout.h:626` | `#define RC_GLUE_TAIL_MAX` |
| `RC_IBOX_ALIGN_SLACK` | macro | `gui/bui_layout.h:735` | `#define RC_IBOX_ALIGN_SLACK` |
| `RC_IBOX_MAX` | macro | `gui/bui_layout.h:448` | `#define RC_IBOX_MAX` |
| `RC_MAX_OUT_OF_FLOW` | macro | `gui/bui_layout.h:676` | `#define RC_MAX_OUT_OF_FLOW` |
| `RC_OOF_PENDING` | macro | `gui/bui_layout.h:681` | `#define RC_OOF_PENDING` |
| `RC_TABLE_SOLVED_N` | macro | `gui/bui_layout.h:224` | `#define RC_TABLE_SOLVED_N` |
| `ROW_PAINT_ALL` | macro | `gui/bui_layout.h:739` | `#define ROW_PAINT_ALL` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
