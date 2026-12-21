# API (page 2 of 22)
Previous: [API.md](API.md)

## gui/bui_boxes.c
Depends on: `gui/bui_shared.h`
- `multicol_fragment` (function) `gui/bui_boxes.c:10` `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
- `box_line_visible` (function) `gui/bui_boxes.c:13` `int box_line_visible(int style)`
- `col_spend_free_space` (function) `gui/bui_boxes.c:16` `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
- `close_top_box` (function) `gui/bui_boxes.c:69` `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
- `two` (function) `gui/bui_boxes.c:83` `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
- `wins` (function) `gui/bui_boxes.c:118` `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
- `rc_box_context` (function) `gui/bui_boxes.c:228` `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...` -- Content rect (left, width) the current run/box is laid out in: the innermost open * box's, or the page content box...
- `box_margin_top` (function) `gui/bui_boxes.c:255` `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `box_margin_bottom` (function) `gui/bui_boxes.c:262` `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `open_box_definite_h` (function) `gui/bui_boxes.c:272` `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` -- The content height of an open box when it does not depend on its content (CSS 2.1 10.5): a fixed one -- declared, or...
- `collapse_into_parent` (function) `gui/bui_boxes.c:286` `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` -- The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no border or padding...
- `children` (function) `gui/bui_boxes.c:308` `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
- `behind` (function) `gui/bui_boxes.c:317` `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
- `column` (function) `gui/bui_boxes.c:570` `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
- `box_path_has` (function) `gui/bui_boxes.c:664` `int box_path_has(const rd_doc *doc, int block_id, int want)` -- Reconciles the open-box stack so it equals block b's box path (root..b->block_id), derived from the box-def...
- `columns` (function) `gui/bui_boxes.c:678` `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
- `float_item_stop` (function) `gui/bui_boxes.c:703` `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` -- The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it)...
- `nested_stop` (function) `gui/bui_boxes.c:730` `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` -- The cut for a nested flow's reconcile: the caller's stop box, or -- when the * enclosing state already holds a...
- `table_box_shrink_width` (function) `gui/bui_boxes.c:741` `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...` -- The used width of an auto-width table whose own box is `box`: its solved columns, the spacing between them and the...
- `run_out_of_flow_below` (function) `gui/bui_boxes.c:792` `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` -- Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such * content sizes its own...
- `outer_cont_below` (function) `gui/bui_boxes.c:805` `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` -- The outermost block-level flex/grid container run bk belongs to whose box lies strictly inside box_id, or -1: such a...
- `shrink_text_w` (function) `gui/bui_boxes.c:824` `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...` -- The max-content width of runs [start, j) of box_id flowed as text, with the padding and border of * the boxes...
- `box_shrink_width` (function) `gui/bui_boxes.c:855` `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
- `atom_edges` (function) `gui/bui_boxes.c:937` `double atom_edges(const pv_box_def *d, double cb_w)`
- `atom_outer_width` (function) `gui/bui_boxes.c:942` `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
- `reconcile_boxes_below` (function) `gui/bui_boxes.c:955` `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
- `picture` (function) `gui/bui_boxes.c:962` `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
- `treatment` (function) `gui/bui_boxes.c:1032` `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
- `it` (function) `gui/bui_boxes.c:1125` `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
- `reconcile_nested_run` (function) `gui/bui_boxes.c:1151` `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...` -- reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line * inside an...
- `reconcile_boxes` (function) `gui/bui_boxes.c:1162` `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`

## gui/bui_chrome.c
Depends on: `gui/browser_ui_internal.h`
- `bui_round_rect` (function) `gui/bui_chrome.c:35` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)`
- `tab_path` (function) `gui/bui_chrome.c:48` `static void tab_path(cairo_t *cr, chl_rect t, double r)` -- void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) { if (r > w / 2.0) r = w / 2.0...
- `set_rgba` (function) `gui/bui_chrome.c:57` `static void set_rgba(cairo_t *cr, ui_rgb c, double a)`
- `bui_chrome_font` (function) `gui/bui_chrome.c:61` `void bui_chrome_font(cairo_t *cr, double size)`
- `rcx` (function) `gui/bui_chrome.c:66` `static double rcx(chl_rect r)`
- `rcy` (function) `gui/bui_chrome.c:67` `static double rcy(chl_rect r)`
- `icon_stroke` (function) `gui/bui_chrome.c:69` `static void icon_stroke(cairo_t *cr)`
- `icon_arrow` (function) `gui/bui_chrome.c:76` `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)`
- `icon_reload` (function) `gui/bui_chrome.c:87` `static void icon_reload(cairo_t *cr, double cx, double cy)` -- cairo_stroke(cr); } static void icon_arrow(cairo_t *cr, double cx, double cy, int dir) { double s = 6.0 *...
- `icon_menu` (function) `gui/bui_chrome.c:99` `static void icon_menu(cairo_t *cr, double cx, double cy)`
- `icon_cross` (function) `gui/bui_chrome.c:107` `static void icon_cross(cairo_t *cr, double cx, double cy, double h)`
- `icon_plus` (function) `gui/bui_chrome.c:115` `static void icon_plus(cairo_t *cr, double cx, double cy, double h)`
- `spinner` (function) `gui/bui_chrome.c:123` `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)`
- `glyph_shield` (function) `gui/bui_chrome.c:137` `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)`
- `glyph_lock` (function) `gui/bui_chrome.c:161` `static void glyph_lock(cairo_t *cr, double cx, double cy)`
- `glyph_warning` (function) `gui/bui_chrome.c:173` `static void glyph_warning(cairo_t *cr, double cx, double cy)`
- `glyph_overlay` (function) `gui/bui_chrome.c:192` `static void glyph_overlay(cairo_t *cr, double cx, double cy)`
- `glyph_page` (function) `gui/bui_chrome.c:200` `static void glyph_page(cairo_t *cr, double cx, double cy)`
- `glyph_info` (function) `gui/bui_chrome.c:210` `static void glyph_info(cairo_t *cr, double cx, double cy)`
- `paint_identity` (function) `gui/bui_chrome.c:220` `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)`
- `star_path` (function) `gui/bui_chrome.c:269` `static void star_path(cairo_t *cr, double cx, double cy, double ro)` -- break; case CHL_ID_INTERNAL: set_rgb(cr, th->url_text_dim); glyph_shield(cr, cx, cy, 0, 0); break; case...
- `paint_star` (function) `gui/bui_chrome.c:280` `static void paint_star(cairo_t *cr, const bui_chrome_view *v)`
- `url_text_end` (function) `gui/bui_chrome.c:302` `static double url_text_end(const bui_chrome_view *v)` -- } star_path(cr, rcx(r), rcy(r), 7.5); if (v->star == 2) { set_rgb(cr, th->accent); cairo_fill_preserve(cr); } else {...
- `utf8_next` (function) `gui/bui_chrome.c:310` `static size_t utf8_next(const char *s, size_t n, size_t i)`
- `text_w` (function) `gui/bui_chrome.c:317` `static double text_w(cairo_t *cr, const char *s, size_t n)`
- `show_n` (function) `gui/bui_chrome.c:327` `static void show_n(cairo_t *cr, const char *s, size_t n)`
- `bui_url_text_x` (function) `gui/bui_chrome.c:335` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)`
- `bui_url_index_at` (function) `gui/bui_chrome.c:349` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)`
- `paint_url` (function) `gui/bui_chrome.c:386` `static void paint_url(cairo_t *cr, const bui_chrome_view *v)`
- `round_button` (function) `gui/bui_chrome.c:459` `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,
      ...`
- `paint_toolbar` (function) `gui/bui_chrome.c:497` `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
- `tab_title` (function) `gui/bui_chrome.c:517` `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...` -- round_button(cr, v, l->back, CHL_PART_BACK, v->can_back); icon_arrow(cr, rcx(l->back), rcy(l->back), 1)...
- `icon_side_chevron` (function) `gui/bui_chrome.c:549` `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` -- double f0 = x1 - BUI_TAB_FADE; if (f0 < x0) f0 = x0; cairo_pattern_t *fade = cairo_pattern_create_linear(f0, 0.0...
- `paint_tabstrip` (function) `gui/bui_chrome.c:582` `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
- `bui_paint_chrome` (function) `gui/bui_chrome.c:676` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
- `paint_find_field` (function) `gui/bui_chrome.c:693` `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
- `find_button` (function) `gui/bui_chrome.c:742` `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
- `icon_chevron` (function) `gui/bui_chrome.c:754` `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` -- } static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part, int enabled) { if...
- `bui_paint_findbar` (function) `gui/bui_chrome.c:762` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
- `mix_rgb` (function) `gui/bui_chrome.c:815` `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` -- set_rgb(cr, v->total == 0 ? v->th->id_bad : v->th->chrome_text); cairo_move_to(cr, f->count.x, rcy(f->count) +...
- `tone_rgb` (function) `gui/bui_chrome.c:823` `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
- `text_in` (function) `gui/bui_chrome.c:834` `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...` -- return c; } static ui_rgb tone_rgb(const ui_theme *th, sp_tone t) { switch (t) { case SP_TONE_GOOD: return...
- `bui_paint_site_panel` (function) `gui/bui_chrome.c:845` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
- `bui_paint_video_bar` (function) `gui/bui_chrome.c:933` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
- `bui_link_status_flips` (function) `gui/bui_chrome.c:992` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
- `bui_paint_link_status` (function) `gui/bui_chrome.c:996` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
 ...`

## gui/bui_clamp.c
Depends on: `gui/bui_shared.h`
- `stack` (function) `gui/bui_clamp.c:6` `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#in...`
- `clamp_lines` (function) `gui/bui_clamp.c:55` `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)`
- `drop_rows_past` (function) `gui/bui_clamp.c:80` `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` -- Drops the rows from row0 and the boxes from box0 that start at or past `bottom`: the scrolled-out part of a...

## gui/bui_container.c
Depends on: `gui/bui_shared.h`
- `TABLE` (function) `gui/bui_container.c:12` `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
- `block_is_oof` (function) `gui/bui_container.c:24` `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` -- True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2 positions it separately, so the...
- `item_vmargins` (function) `gui/bui_container.c:103` `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...` -- A flex/grid item's vertical margins: its root box's own (author, else the UA sheet's for its element).
- `container_inner_h` (function) `gui/bui_container.c:124` `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` -- A flex/grid container's definite inner (content-box) height: a declared height, or a min-height floor, of its OWN box.
- `cont_next_item` (function) `gui/bui_container.c:159` `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` -- The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.
- `table_item_slot` (function) `gui/bui_container.c:176` `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` -- The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not * stamped).
- `table_solve` (function) `gui/bui_container.c:193` `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).
- `layout_container` (function) `gui/bui_container.c:413` `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
- `axis` (function) `gui/bui_container.c:565` `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
- `struct` (function) `gui/bui_container.c:776` `* struct (0 = auto);`
- `descriptor` (function) `gui/bui_container.c:785` `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
- `builds` (function) `gui/bui_container.c:1044` `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
- `flow` (function) `gui/bui_container.c:1152` `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
- `own` (function) `gui/bui_container.c:1195` `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
- `box` (function) `gui/bui_container.c:1260` `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
- `items` (function) `gui/bui_container.c:1291` `* items (Flexbox 4.2);`
- `container_inner_h` (function) `gui/bui_container.c:1447` `container_inner_h(doc, ncd, content_w) <= 0.0)`
- `grow_record` (function) `gui/bui_container.c:1534` `grow_record(L, &(rc_grow_cont)`

## gui/bui_control.c
Depends on: `gui/bui_shared.h`
- `input_box_width` (function) `gui/bui_control.c:11` `double input_box_width(double content_w)` -- bui_control -- native form controls: their font, sizes and painting.
- `input_field_width` (function) `gui/bui_control.c:32` `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
               ...` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `field_chars_width` (function) `gui/bui_control.c:41` `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- The content width of a text field: its characters (20 unless size/cols says otherwise) at the * font's average...
- `field_text_height` (function) `gui/bui_control.c:56` `double field_text_height(const rd_block *b, double line_h)` -- double cols = (b->ctl_cols > 0) ?
- `control_pad` (function) `gui/bui_control.c:62` `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` -- double avg = (b->font_family == CSS_FF_SERIF) ?
- `next_option` (function) `gui/bui_control.c:70` `static const char *next_option(const char **cursor, const char **value, size_t *vlen,
           ...` -- Walks "value||label||value||label": returns the next label and its length and advances * *cursor, or NULL at the end.
- `select_box_width` (function) `gui/bui_control.c:86` `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` -- const char *opts = *cursor; const char *sep = (opts != NULL && *opts != '\0') ? strstr(opts, "||") : NULL; if (sep...
- `control_font` (function) `gui/bui_control.c:102` `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- Selects the font a native control's text is drawn in: the UA control font unless the author's cascade reached the...
- `button_box_width` (function) `gui/bui_control.c:112` `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...` -- Selects the font a native control's text is drawn in: the UA control font unless the author's cascade reached the...
- `control_atom_box` (function) `gui/bui_control.c:124` `int control_atom_box(const rd_doc *doc, const rd_block *b)` -- The box of an author-styled control: an inline-block atom of its line, like the native one * (HTML Rendering 15.5)...
- `control_content_width` (function) `gui/bui_control.c:134` `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` -- The max-content width of a control's content: what a line, a shrink-to-fit box and a flex * item reserve for it.
- `control_atom_width` (function) `gui/bui_control.c:156` `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...` -- ?
- `paint_tick` (function) `gui/bui_control.c:168` `static void paint_tick(cairo_t *cr, const ui_theme *th, int radio, int checked, int focused,
    ...` -- A checkbox or radio of UI_TICK_SIZE at (x, y), the native theme of Firefox: a white face with a * one-pixel border...
- `paint_button_face` (function) `gui/bui_control.c:206` `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
         ...` -- Firefox's UA face for a non-native button -- the same values PV_UA_CSS gives <button> -- * unless the user forced...
- `area_line_len` (function) `gui/bui_control.c:227` `static size_t area_line_len(cairo_t *cr, const char *t, double maxw)` -- How many bytes of `t` one line of a textarea holds: up to a newline, or the last space (or * whole character) that...
- `draw_area_text` (function) `gui/bui_control.c:241` `static void draw_area_text(cairo_t *cr, const browser_window *w, const rd_block *b, int author_fa...` -- static size_t area_line_len(cairo_t *cr, const char *t, double maxw) { size_t n = strcspn(t, "\n"), fit = 0, brk =...
- `set_rgb` (function) `gui/bui_control.c:300` `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
- `set_rgb` (function) `gui/bui_control.c:347` `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
- `rd_build` (function) `gui/bui_control.c:661` `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`

## gui/bui_defer.c
Depends on: `gui/bui_shared.h`
- `block_in_table_caption` (function) `gui/bui_defer.c:16` `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` -- True when a block sits inside a `display: table-caption` box.
- `defer_key_block` (function) `gui/bui_defer.c:31` `int defer_key_block(const rd_block *bk)` -- The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).
- `defer_split` (function) `gui/bui_defer.c:63` `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       ...`
- `beside` (function) `gui/bui_defer.c:172` `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
- `defer_append` (function) `gui/bui_defer.c:218` `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
- `float_founder_edges` (function) `gui/bui_defer.c:283` `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` -- The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER...
- `runs_take_room` (function) `gui/bui_defer.c:294` `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` -- Whether runs [k, e) hold anything that takes room on a line (a clearfix `::before` of * `content:" "` does not).
- `defer_col_shrink_w` (function) `gui/bui_defer.c:308` `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Shrink-to-fit width of an outer float that holds floats (a `ul{float:right}` of `li{float:left}` items, `Login <ul...
- `run_width_in_float` (function) `gui/bui_defer.c:355` `int run_width_in_float(const rd_doc *doc, const rd_block *b)` -- Whether the declared width a float's run carries was declared inside the float: the run inherits the nearest one...
- `defer_flush` (function) `gui/bui_defer.c:392` `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...` -- Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked...
- `width` (function) `gui/bui_defer.c:422` `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
- `x` (function) `gui/bui_defer.c:474` `* reported x is already the BORDER x (the §7c.2 rule);`

## gui/bui_docflow.c
Depends on: `gui/bui_shared.h`
- `count` (function) `gui/bui_docflow.c:17` `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
- `approximation` (function) `gui/bui_docflow.c:39` `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
- `it` (function) `gui/bui_docflow.c:197` `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
- `margin` (function) `gui/bui_docflow.c:245` `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
- `page` (function) `gui/bui_docflow.c:298` `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
- `position_doc` (function) `gui/bui_docflow.c:314` `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
- `position_boxes` (function) `gui/bui_docflow.c:320` `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
- `one` (function) `gui/bui_docflow.c:415` `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
- `defer_root_of` (function) `gui/bui_docflow.c:515` `int defer_root_of(const rc_layout *L, int bid)` -- An in-flow positioned subtree that follows an out-of-flow box in the tree paints * above it (CSS 2.1 App E step 8)...
- `defer_wants` (function) `gui/bui_docflow.c:523` `int defer_wants(const rc_layout *L, int bid, int only_root)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `blit_image_box` (function) `gui/bui_docflow.c:532` `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...` -- Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.
- `paint_image_row` (function) `gui/bui_docflow.c:627` `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`

## gui/bui_events.c
Depends on: `gui/bui_shared.h`
- `ensure_download_dir` (function) `gui/bui_events.c:19` `static int ensure_download_dir(char *out, size_t outsz)` -- Builds ~/Downloads/freedom into out and creates both levels (best effort; an existing directory is fine).
- `write_file_atomic` (function) `gui/bui_events.c:34` `static int write_file_atomic(const char *path, const void *bytes, size_t len)` -- Writes len bytes to path with 0600 perms via a temp file + atomic rename (the disk_store convention): a crash...
- `save_download` (function) `gui/bui_events.c:56` `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...` -- Saves a fetched resource to ~/Downloads/freedom instead of rendering it.
- `save_current_page` (function) `gui/bui_events.c:89` `void save_current_page(browser_window *w)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `adopt_document` (function) `gui/bui_events.c:100` `static void adopt_document(browser_window *w, fetch_job *j)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `show_preview` (function) `gui/bui_events.c:121` `static void show_preview(browser_window *w, fetch_job *j)` -- j->html = NULL; /* ownership moves into the page cache if (html == NULL) { html = strdup(""); len = 0; } /* Image...
- `preview_drop` (function) `gui/bui_events.c:135` `void preview_drop(browser_window *w)`
- `preview_step` (function) `gui/bui_events.c:141` `int preview_step(browser_window *w, uint64_t now)` -- rd_doc *doc = NULL; if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w...
- `deliver_fetch_result` (function) `gui/bui_events.c:174` `void deliver_fetch_result(browser_window *w, fetch_job *j)`
- `it` (function) `gui/bui_events.c:241` `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
- `drain_fetch_results` (function) `gui/bui_events.c:248` `void drain_fetch_results(browser_window *w)` -- Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are...
- `toggle_choice` (function) `gui/bui_events.c:295` `void toggle_choice(browser_window *w, const rd_block *ctl)`
- `submit_form_now` (function) `gui/bui_events.c:328` `void submit_form_now(browser_window *w, const rd_block *rep)`
- `toggle_reader` (function) `gui/bui_events.c:386` `void toggle_reader(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `reopen_closed_tab` (function) `gui/bui_events.c:397` `void reopen_closed_tab(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `open_site_panel` (function) `gui/bui_events.c:404` `void open_site_panel(browser_window *w)` -- ? "Distraction-free mode ON (boilerplate and author styles hidden)." : "Distraction-free mode OFF.", now_ms())...
- `menu_checked_bits` (function) `gui/bui_events.c:412` `static unsigned menu_checked_bits(const browser_window *w)` -- char u[BROWSER_URL_MAX]; if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u); else...
- `menu_activate` (function) `gui/bui_events.c:424` `void menu_activate(browser_window *w, int row, am_part part)` -- Runs a row of the application menu (spec/app_menu.md).
- `draw_menu` (function) `gui/bui_events.c:454` `static void draw_menu(cairo_t *cr, browser_window *w)` -- case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break; case AM_FIND:          fip_open_bar(w); break...
- `draw_toast` (function) `gui/bui_events.c:485` `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` -- Draws the transient status toast (a banner near the bottom of the window), * raised by bottom_offset so it stacks...
- `page_identity` (function) `gui/bui_events.c:511` `static chl_identity page_identity(const browser_window *w)` -- double bh = fe.height + 2.0 * UI_TOAST_PAD; double bw = te.width + 2.0 * UI_TOAST_PAD; double bx = 2.0 * UI_MARGIN...
- `site_panel_now` (function) `gui/bui_events.c:517` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` -- The site identity panel for the page on screen and where it sits (spec/site_panel.md). * Built from live state every...
- `draw_site_panel` (function) `gui/bui_events.c:537` `static void draw_site_panel(cairo_t *cr, browser_window *w)`
- `site_panel_act` (function) `gui/bui_events.c:545` `void site_panel_act(browser_window *w, sp_action a)` -- && he_make_line(host, line, sizeof line) == HE_OK; if (sp_build(&f, p) != SP_OK) return 0; chl_layout l =...
- `chrome_view_fill` (function) `gui/bui_events.c:552` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...` -- if (!w->site_panel_open) return; sp_panel p; sp_geom g; if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr...
- `paint_chrome` (function) `gui/bui_events.c:585` `static void paint_chrome(cairo_t *cr, browser_window *w)`
- `draw_omnibox` (function) `gui/bui_events.c:597` `static void draw_omnibox(cairo_t *cr, browser_window *w)` -- Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL bar, drawn as an overlay (on top...
- `draw_findbar` (function) `gui/bui_events.c:632` `static void draw_findbar(cairo_t *cr, browser_window *w)` -- double ry = top + UI_OMNI_ROW_H * (double)i; if (i == w->omni_sel) { set_rgb(cr, th->btn_hover_bg)...
- `paint` (function) `gui/bui_events.c:647` `static void paint(browser_window *w)`
- `redraw` (function) `gui/bui_events.c:755` `void redraw(browser_window *w)`
- `wm_base_ping` (function) `gui/bui_events.c:809` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/bui_events.c:815` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/bui_events.c:823` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `resizes` (function) `gui/bui_events.c:831` `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
- `wl_array_for_each` (function) `gui/bui_events.c:839` `wl_array_for_each(st, states)`
- `toplevel_close` (function) `gui/bui_events.c:845` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/bui_events.c:854` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`

## gui/bui_export.c
Depends on: `gui/bui_shared.h`
- `write_doc_pdf` (function) `gui/bui_export.c:26` `static long write_doc_pdf(browser_window *w, const char *path)` -- Writes the window's current laid-out document to a vector PDF at `path`, paginated to US Letter.
- `export_pdf` (function) `gui/bui_export.c:140` `void export_pdf(browser_window *w)`
- `ui_persisted_prefs` (function) `gui/bui_export.c:178` `int ui_persisted_prefs(prefs_state *out)`
- `ui_render_viewport_w` (function) `gui/bui_export.c:189` `int ui_render_viewport_w(void)`
- `first` (function) `gui/bui_export.c:193` `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
- `paint_png_inflow` (function) `gui/bui_export.c:195` `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): -1 = everything that is not...
- `paint_png_deferred` (function) `gui/bui_export.c:238` `static void paint_png_deferred(void *ctx, int root)`
- `paint_doc_surface` (function) `gui/bui_export.c:269` `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
- `write_doc_png` (function) `gui/bui_export.c:358` `static long write_doc_png(browser_window *w, const char *path)`
- `ext_view_surface` (function) `gui/bui_export.c:368` `cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetc...`
- `render_frame_surface` (function) `gui/bui_export.c:398` `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...` -- Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at * that width from the...
- `live_frame_view` (function) `gui/bui_export.c:449` `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...` -- The live frame document a freedom-frame: block names (NULL when none is loaded): its src * resolves against the top...
- `frame_view_size` (function) `gui/bui_export.c:465` `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` -- The viewport of the live frame in block b: the box it was last painted in, or the size it * declares before that.
- `blit_frame_box` (function) `gui/bui_export.c:476` `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` -- Blits a live frame over its box dw x dh; a box of another size than its picture asks for a new * one at that size on...
- `fill_frame_slot` (function) `gui/bui_export.c:493` `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
- `refresh_canvas_slots` (function) `gui/bui_export.c:521` `void refresh_canvas_slots(browser_window *w)`
- `ensure_image_slots` (function) `gui/bui_export.c:539` `static int ensure_image_slots(browser_window *w)` -- The document changed after the load that sized w->images: a script inserted an image, or a live frame was marked by...
- `ensure_bg_slots` (function) `gui/bui_export.c:569` `static void ensure_bg_slots(browser_window *w)` -- The same for CSS backgrounds: a class a script set can name an image nothing asked for yet.
- `image_fill` (function) `gui/bui_export.c:600` `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...` -- ui_bg_image *g = (ui_bg_image *)realloc(w->bg_images, (w->bg_image_count + 1) * sizeof *g); if (g == NULL) return...
- `frame_image_land` (function) `gui/bui_export.c:626` `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` -- if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue; bg[i].deferred = IMG_SETTLED; if (surf...
- `images_land` (function) `gui/bui_export.c:638` `void images_land(browser_window *w)` -- /* Keeps an image a frame of this page is waiting for.
- `repaint_frames_of` (function) `gui/bui_export.c:664` `void repaint_frames_of(browser_window *w, const void *engine)` -- tab_ctx *c = &w->tab_slots[i]; if (i == w->active_tab || c->live.imgs == NULL || il_uid(c->live.imgs) != r->uid)...
- `refresh_frame_images` (function) `gui/bui_export.c:677` `void refresh_frame_images(browser_window *w)`
- `export_png` (function) `gui/bui_export.c:694` `void export_png(browser_window *w)`
- `caller` (function) `gui/bui_export.c:728` `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
- `ui_render_png` (function) `gui/bui_export.c:751` `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` -- Headless PNG export (no Wayland; see include/ui.h).
- `origin` (function) `gui/bui_export.c:807` `* top_url is the page origin (https or file://);`
- `render_doc_images` (function) `gui/bui_export.c:811` `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...` -- Headless PNG/PDF export WITH image decoding (see include/ui.h).
- `ui_render_png_images` (function) `gui/bui_export.c:844` `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_png_frames` (function) `gui/bui_export.c:850` `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_pdf_images` (function) `gui/bui_export.c:856` `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `print_layout` (function) `gui/bui_export.c:872` `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` -- Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the...
- `in` (function) `gui/bui_export.c:877` `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
- `ui_dump_layout` (function) `gui/bui_export.c:917` `ui_status ui_dump_layout(const rd_doc *doc)`

## gui/bui_ext.c
Depends on: `gui/bui_shared.h`, `include/ext_persist.h`
- `storage_restore` (function) `gui/bui_ext.c:16` `static void storage_restore(browser_window *w, size_t i)` -- storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b).
- `ext_storage_flush` (function) `gui/bui_ext.c:30` `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
- `ext_bg_start` (function) `gui/bui_ext.c:48` `void ext_bg_start(browser_window *w)`
- `ext_bg_stop` (function) `gui/bui_ext.c:62` `void ext_bg_stop(browser_window *w)`
- `tabs_to_api` (function) `gui/bui_ext.c:109` `static void tabs_to_api(browser_window *w)` -- memcpy(text + n, f->inject_css ? "\n" : "\n;\n", f->inject_css ?
- `is_tabs_call` (function) `gui/bui_ext.c:122` `static int is_tabs_call(const char *d, size_t len)` -- /* The window's tabs as tabs.query sees them (spec/ext_background.md 4b). static void tabs_to_api(browser_window *w)...
- `tab_action` (function) `gui/bui_ext.c:146` `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` -- tabs.reload/update/create/remove, runtime.openOptionsPage (spec/ext_pages.md 8): queued for the loop, never run...
- `deliver` (function) `gui/bui_ext.c:207` `static void deliver(browser_window *w, xm_delivery *d)` -- Hands one delivery to its end: a window through the cross-window queue (it may be parked or a * frame), a background...
- `notices` (function) `gui/bui_ext.c:220` `static void notices(browser_window *w, const xm_req *g, size_t n)`
- `ext_route_page` (function) `gui/bui_ext.c:227` `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
- `ext_from_bg` (function) `gui/bui_ext.c:243` `void ext_from_bg(browser_window *w)`
- `ext_grant_active` (function) `gui/bui_ext.c:263` `void ext_grant_active(browser_window *w, size_t ext)`
- `ext_window_gone` (function) `gui/bui_ext.c:270` `void ext_window_gone(browser_window *w, uint32_t uid)`

## gui/bui_fetch.c
Depends on: `gui/bui_shared.h`
- `records` (function) `gui/bui_fetch.c:3` `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
- `fetch_job_free` (function) `gui/bui_fetch.c:19` `void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function) `gui/bui_fetch.c:46` `static int fetch_job_cancelled(void *ctx)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_thread` (function) `gui/bui_fetch.c:54` `static void *fetch_thread(void *arg)` -- Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the event loop.
- `nav_supersede` (function) `gui/bui_fetch.c:116` `void nav_supersede(browser_window *w)` -- Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its result is dropped)...
- `fetch_launch` (function) `gui/bui_fetch.c:124` `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...` -- Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
- `memo_surface_free` (function) `gui/bui_fetch.c:184` `void memo_surface_free(void *v)`
- `fetch_decode_image` (function) `gui/bui_fetch.c:185` `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
- `fetch_decode_image_now` (function) `gui/bui_fetch.c:222` `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
- `is_frame_href` (function) `gui/bui_fetch.c:281` `int is_frame_href(const char *href)` -- A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its "image" is a...
- `is_canvas_href` (function) `gui/bui_fetch.c:284` `int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function) `gui/bui_fetch.c:288` `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` -- A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no decode.
- `page_images` (function) `gui/bui_fetch.c:306` `static il_loader *page_images(browser_window *w)`
- `frame_image_ask` (function) `gui/bui_fetch.c:313` `static void frame_image_ask(browser_window *w, const char *href)` -- memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u)...
- `image_ask` (function) `gui/bui_fetch.c:326` `void image_ask(browser_window *w, const char *href, int *state)` -- Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.
- `load_images` (function) `gui/bui_fetch.c:339` `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
- `string` (function) `gui/bui_fetch.c:427` `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
- `toggle` (function) `gui/bui_fetch.c:489` `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
- `page_js_host_allowlisted` (function) `gui/bui_fetch.c:500` `int page_js_host_allowlisted(const browser_window *w)` -- Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host...
- `compute_page_js` (function) `gui/bui_fetch.c:506` `int compute_page_js(const browser_window *w)`
- `page_wc` (function) `gui/bui_fetch.c:520` `wc_caps page_wc(const browser_window *w)` -- The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, * or an extension's own page.
- `wc_derive` (function) `gui/bui_fetch.c:521` `return wc_derive((wc_input)`
- `ext_page_index` (function) `gui/bui_fetch.c:533` `size_t ext_page_index(const browser_window *w, const char *url)`
- `gui_seed_extensions` (function) `gui/bui_fetch.c:539` `void gui_seed_extensions(browser_window *w, tab *t, const char *url)`
- `seed_session_cookies` (function) `gui/bui_fetch.c:550` `void seed_session_cookies(tab *t, int trusted, const char *url)` -- Seeds document.cookie for the next load from the ephemeral network jar (trusted host * only); reset to none...
- `seed_local_storage` (function) `gui/bui_fetch.c:574` `void seed_local_storage(browser_window *w, tab *t, int trusted)` -- Seeds the next load's localStorage from the window's in-memory store (trusted host * only; cleared otherwise so a...
- `collect_local_storage` (function) `gui/bui_fetch.c:589` `void collect_local_storage(browser_window *w, const tab_page *page)` -- Takes the page's changed localStorage (already validated by the tab reader) into * the window's store.
- `foldback_session_cookies` (function) `gui/bui_fetch.c:599` `static void foldback_session_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network jar * one pair at a time, so JS-set...
- `live_close` (function) `gui/bui_fetch.c:614` `static void live_close(page_live *l)`
- `live_release` (function) `gui/bui_fetch.c:647` `void live_release(page_live *l)` -- l->imgs = NULL; l->imgs_pending = 0; gui_net_ctx_retire(l->net_ctx);   /* in-flight requests never touch the window...
- `close_page_worker` (function) `gui/bui_fetch.c:654` `void close_page_worker(browser_window *w)`
- `drop_repl_worker` (function) `gui/bui_fetch.c:660` `void drop_repl_worker(browser_window *w)`
- `gui_viewport_w` (function) `gui/bui_fetch.c:672` `int gui_viewport_w(const browser_window *w)` -- The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4...
- `schedule_js_tick` (function) `gui/bui_fetch.c:686` `void schedule_js_tick(browser_window *w, int next_ms)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_free` (function) `gui/bui_fetch.c:697` `static void gui_load_free(gui_load *g)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_new` (function) `gui/bui_fetch.c:711` `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` -- Spawns and configures the worker for `html` as the document of `top`. html stays the caller's * until the load ran.
- `window` (function) `gui/bui_fetch.c:721` `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
- `stage_thread` (function) `gui/bui_fetch.c:760` `static void *stage_thread(void *arg)` -- g->l.html_len = len; g->l.url = g->url; g->l.run_js = g->wc.js; g->l.reader = w->reader; /* The dark theme makes the...
- `stage_launch` (function) `gui/bui_fetch.c:768` `static int stage_launch(browser_window *w, fetch_job *j)`
- `fonts_drop` (function) `gui/bui_fetch.c:779` `void fonts_drop(pgl_fonts *f)`
- `fonts_sync` (function) `gui/bui_fetch.c:788` `void fonts_sync(browser_window *w)` -- } /* The page whose faces the text shaper holds: the registry is one per process, the pages are many. static const...
- `show_images` (function) `gui/bui_fetch.c:832` `void show_images(browser_window *w)` -- The document on screen ends here: its controls, images and JS realm.
- `ALIVE` (function) `gui/bui_fetch.c:938` `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
- `render_current_ex` (function) `gui/bui_fetch.c:968` `void render_current_ex(browser_window *w, int allow_js_nav)` -- Renders the cached source here and now.
- `post_preview` (function) `gui/bui_fetch.c:981` `static void post_preview(void *ctx, char *title, pv_view *view)` -- lands before the call returns. void render_current_ex(browser_window *w, int allow_js_nav) { if (w->cur_html ==...
- `render_current` (function) `gui/bui_fetch.c:1031` `void render_current(browser_window *w)` -- Re-renders the page on screen from its cached source (a toggle changed what it may show).
- `show_busy` (function) `gui/bui_fetch.c:1064` `void show_busy(browser_window *w)` -- Marks a request in flight and paints a frame so the spinner appears at once.
- `show_fetch_error` (function) `gui/bui_fetch.c:1073` `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...` -- Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint...
- `identity_load` (function) `gui/bui_fetch.c:1140` `void identity_load(browser_window *w)` -- worker.

## gui/bui_flow.c
Depends on: `gui/bui_shared.h`
- `produced` (function) `gui/bui_flow.c:19` `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
- `ibx_advance` (function) `gui/bui_flow.c:40` `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` -- Advances the pen by the inter-word space `adv` before a word.
- `flow_text` (function) `gui/bui_flow.c:49` `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
- `line` (function) `gui/bui_flow.c:120` `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
- `svg_auto_height` (function) `gui/bui_flow.c:354` `static int svg_auto_height(const rd_block *b)` -- `height: auto` of an <svg>: the viewBox ratio derives it (-1 leaves that to svg_display_size), and * without one it...
- `svg_pct_height` (function) `gui/bui_flow.c:367` `int svg_pct_height(const rd_doc *doc, const rd_block *b)` -- The px height of an <svg> whose `height` is a percentage (PV_SVG_H_IS_PCT), against the content height of the...
- `svg_display_size` (function) `gui/bui_flow.c:389` `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` -- The size an inline <svg> takes in a column of avail_w px: a percentage width IS the used width (CSS 2.1 10.3.2) and...
- `input_inline_eligible` (function) `gui/bui_flow.c:405` `static int input_inline_eligible(const rd_block *b)` -- A native form control (no author box of its own -- one with a box goes through the box engine) is an inline-level...
- `bare_tick` (function) `gui/bui_flow.c:418` `static int bare_tick(const rd_block *b)` -- (hidden, legend, the submit proxy of a <button>) never are. static int input_inline_eligible(const rd_block *b) { if...
- `control_height` (function) `gui/bui_flow.c:423` `static double control_height(const rd_block *b, const cairo_font_extents_t *fe, double pad_y)`
- `input_inline_size` (function) `gui/bui_flow.c:429` `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` -- The size of a native control in its line: the same widths draw_input_row paints * and the field height the row path...
- `replaced_inline_size` (function) `gui/bui_flow.c:444` `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
- `replaced_is_inline_level` (function) `gui/bui_flow.c:475` `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` -- True when a replaced block is INLINE-LEVEL content of the line already being built, rather than a block of its own.
- `line_mate_box` (function) `gui/bui_flow.c:484` `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` -- The box a line-opening replaced element shares with the run that follows it on the line: the mate's, or the one...
- `run_in_atom` (function) `gui/bui_flow.c:497` `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` -- after the field, not around it). *align gets the line's text-align. int line_mate_box(const rd_doc *doc, const...
- `inlines` (function) `gui/bui_flow.c:513` `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
- `place_inline_replaced` (function) `gui/bui_flow.c:552` `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...` -- Places an inline-level replaced element inside the open line as an atomic inline: it advances the pen like a word...
- `css_replaced_box` (function) `gui/bui_flow.c:655` `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...` -- The box an unavailable replaced element gets from its own CSS: a definite width plus an aspect-ratio (CSS Sizing 4...
- `emit_replaced_row_at` (function) `gui/bui_flow.c:700` `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
- `time` (function) `gui/bui_flow.c:736` `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);`
- `box` (function) `gui/bui_flow.c:753` `* declared intrinsic size reserves that box (broken-image parity);`
- `emit_replaced_row` (function) `gui/bui_flow.c:807` `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...` -- Lays a replaced element out as a row of its own.
- `block_text_style` (function) `gui/bui_flow.c:827` `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...` -- The text style a block's text is drawn in: the UA style of its kind, the author colour (unless the theme is forced)...
- `flow_text_block` (function) `gui/bui_flow.c:838` `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`

## gui/bui_frame.c
Depends on: `gui/bui_shared.h`
- `geom_add_layout` (function) `gui/bui_frame.c:22` `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
           ...` -- The rows and boxes of one layout (the page's or an out-of-flow subtree's own), shifted to document coordinates.
- `geom_from_layout` (function) `gui/bui_frame.c:102` `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...` -- One rect per element from a final layout, in document coordinates (spec/js_geom.md): every text fragment under its...
- `publish_geometry` (function) `gui/bui_frame.c:128` `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...` -- Hands the window's final layout to a TRUSTED page's JS.
- `defer_root_z` (function) `gui/bui_frame.c:186` `static int defer_root_z(const rd_doc *doc, size_t root)` -- if (!bx->canvas_bg || bx->bg_rgb < 0 || bx->canvas_done) continue; double a = (bx->bg_alpha != PV_LEN_UNSET) ?
- `defer_root_before` (function) `gui/bui_frame.c:192` `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` -- cairo_paint(cr); cairo_restore(cr); bx->canvas_done = 1; return; } } /* The z-index a deferred root paints at (auto...
- `pass_close_clips` (function) `gui/bui_frame.c:239` `static void pass_close_clips(positioned_pass *p)`
- `pass_paint_one` (function) `gui/bui_frame.c:243` `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)`
- `pass_next_root` (function) `gui/bui_frame.c:255` `static size_t pass_next_root(const positioned_pass *p)` -- } static void pass_paint_one(positioned_pass *p, const bt_positioned *pb) { if (p->w->nsub_defer > 0) {...
- `pass_paint_root` (function) `gui/bui_frame.c:265` `static void pass_paint_root(positioned_pass *p, size_t root)` -- p->w->sub_defer_on = 0; } /* The next unpainted deferred root in paint order, or (size_t)-1. static size_t...
- `paint_positioned_layer` (function) `gui/bui_frame.c:276` `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
- `flow_box_of` (function) `gui/bui_frame.c:323` `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` -- int in = (p.root_done != NULL) ? defer_root_of(L, (int)pb->box_index) : -1; if (in >= 0 && p.held != NULL &&...
- `flow_index_build` (function) `gui/bui_frame.c:337` `static void flow_index_build(screen_flow_ctx *c, void **blob)` -- Builds the frame index into c (spec/group_index.md); on any allocation failure the * index stays NULL and the passes...
- `flow_index_free` (function) `gui/bui_frame.c:401` `static void flow_index_free(void **blob)`
- `paint_screen_inflow` (function) `gui/bui_frame.c:410` `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): * -1 = everything that is not...
- `bui_pop_group_composite` (function) `gui/bui_frame.c:497` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `lazy_slot` (function) `gui/bui_frame.c:544` `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
- `once` (function) `gui/bui_frame.c:596` `* box the layout never placed loads at once (fail open);`
- `load_lazy_bg_images` (function) `gui/bui_frame.c:597` `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...` -- Fetches the deferred CSS background-images whose box is near the viewport (spec/lazy_load.md).
- `paint_screen_deferred` (function) `gui/bui_frame.c:629` `static void paint_screen_deferred(void *ctx, int root)`
- `gui_prof_now_ms` (function) `gui/bui_frame.c:634` `double gui_prof_now_ms(void)` -- if (twin != NULL) { slot->surface = cairo_surface_reference(twin->surface); slot->nat_w = twin->nat_w; slot->nat_h =...
- `gui_prof_log` (function) `gui/bui_frame.c:639` `void gui_prof_log(const char *what, double ms)`
- `layout_key_build` (function) `gui/bui_frame.c:650` `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...` -- Every input layout_doc + position_doc read, observed into k: the document and its serial, the sizes, the whole theme...
- `layout_diff` (function) `gui/bui_frame.c:696` `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` -- First difference between two layouts of the same inputs, or NULL when they are the same * geometry: the differential...
- `layout_for_frame` (function) `gui/bui_frame.c:736` `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...` -- Lays the document out for this frame and returns the layout to paint: the retained one when every observed input is...
- `layout_cache_free` (function) `gui/bui_frame.c:777` `void layout_cache_free(browser_window *w)` -- } rc_free(L); ++w->lc_gen; double prof_t0 = gui_prof_now_ms(); layout_doc(cr, w, content_w, L); double prof_t1 =...
- `frame_undo_restore` (function) `gui/bui_frame.c:787` `static void frame_undo_restore(rc_layout *L, frame_undo *u)`
- `paint_structured` (function) `gui/bui_frame.c:798` `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`

## gui/bui_freebug.c
Depends on: `gui/bui_shared.h`
- `fbw_split_y` (function) `gui/bui_freebug.c:11` `static double fbw_split_y(const freebug_window *fb)` -- bui_freebug — Freebug, the developer console in its own Wayland window (spec/freebug.md).  #define _GNU_SOURCE...
- `freebug_ensure_buffer` (function) `gui/bui_freebug.c:20` `static int freebug_ensure_buffer(freebug_window *fb)`
- `fbw_level_rgb` (function) `gui/bui_freebug.c:47` `static void fbw_level_rgb(int level, double *r, double *g, double *b)` -- struct wl_shm_pool *pool = wl_shm_create_pool(fb->owner->shm, fd, (int32_t)size); fb->buffer =...
- `con_count` (function) `gui/bui_freebug.c:59` `size_t con_count(const browser_window *w)` -- The console Freebug shows: the page's transcript, then its frames' (spec/frame_broker.md * section 7), one index space.
- `con_at` (function) `gui/bui_freebug.c:63` `const fb_entry *con_at(const browser_window *w, size_t i)`
- `con_overflow` (function) `gui/bui_freebug.c:68` `int con_overflow(const browser_window *w)`
- `fbw_console_lines` (function) `gui/bui_freebug.c:74` `static size_t fbw_console_lines(const browser_window *w, int filter)` -- return fb_buffer_count(&w->live.console) + fb_buffer_count(fh_console(w->live.frames)); } const fb_entry...
- `fbw_cell_w` (function) `gui/bui_freebug.c:86` `static double fbw_cell_w(cairo_t *cr)` -- /* Counts the visual lines the console occupies (entries split on '\n'). static size_t fbw_console_lines(const...
- `fbw_text_lines` (function) `gui/bui_freebug.c:92` `static size_t fbw_text_lines(const char *t)`
- `fbw_arg_hint` (function) `gui/bui_freebug.c:99` `static const char *fbw_arg_hint(int which)`
- `fbw_paint_tabs` (function) `gui/bui_freebug.c:110` `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` -- return n; } static const char *fbw_arg_hint(int which) { switch (which) { case FBP_HTML:   return "CSS selector...
- `fbw_paint_pane` (function) `gui/bui_freebug.c:143` `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` -- cairo_show_text(cr, fbp_tab_label(t)); } if (fb->tab == FBP_CONSOLE) { char flt[40]; snprintf(flt, sizeof flt...
- `freebug_paint` (function) `gui/bui_freebug.c:174` `static void freebug_paint(freebug_window *fb)`
- `freebug_redraw_fb` (function) `gui/bui_freebug.c:386` `static void freebug_redraw_fb(freebug_window *fb)`
- `freebug_redraw` (function) `gui/bui_freebug.c:395` `void freebug_redraw(browser_window *w)`
- `freebug_hide` (function) `gui/bui_freebug.c:399` `static void freebug_hide(browser_window *w)`
- `fbw_xdg_surface_configure` (function) `gui/bui_freebug.c:415` `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `fbw_toplevel_configure` (function) `gui/bui_freebug.c:423` `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
- `fbw_toplevel_close` (function) `gui/bui_freebug.c:432` `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
- `freebug_show` (function) `gui/bui_freebug.c:442` `void freebug_show(browser_window *w)`
- `freebug_toggle` (function) `gui/bui_freebug.c:472` `void freebug_toggle(browser_window *w)`
- `freebug_destroy` (function) `gui/bui_freebug.c:477` `void freebug_destroy(browser_window *w)`
- `freebug_owns_surface` (function) `gui/bui_freebug.c:486` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
- `freebug_is_open` (function) `gui/bui_freebug.c:490` `int freebug_is_open(const browser_window *w)`
- `freebug_repl_worker` (function) `gui/bui_freebug.c:497` `static tab *freebug_repl_worker(browser_window *w)` -- Returns the live page worker for the REPL, lazily (re)opening one bound to the active page's cache if none is kept...
- `sees` (function) `gui/bui_freebug.c:504` `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
- `freebug_pane_refresh` (function) `gui/bui_freebug.c:535` `static void freebug_pane_refresh(browser_window *w)` -- Runs the active panel's expression (fb_panes) in the page's REPL worker and stores the text it returns.
- `freebug_set_tab` (function) `gui/bui_freebug.c:572` `static void freebug_set_tab(browser_window *w, int which)` -- Activates `tab`: each tab keeps its own editor text and scroll, so switching back finds the * argument and position...
- `freebug_panes_invalidate` (function) `gui/bui_freebug.c:590` `void freebug_panes_invalidate(browser_window *w)` -- A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the * window shows one...
- `freebug_eval` (function) `gui/bui_freebug.c:597` `static void freebug_eval(browser_window *w)`
- `freebug_set_editor` (function) `gui/bui_freebug.c:640` `static void freebug_set_editor(freebug_window *fb, const char *s)` -- char out[1100]; int m = snprintf(out, sizeof out, "%s %.1000s", r.is_exception ? "x" : "=", r.value ? r.value...
- `freebug_complete` (function) `gui/bui_freebug.c:648` `static void freebug_complete(browser_window *w)` -- Tab in the console: completes the property path before the cursor.
- `freebug_handle_key` (function) `gui/bui_freebug.c:678` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
- `freebug_pointer_button` (function) `gui/bui_freebug.c:731` `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
- `freebug_pointer_motion` (function) `gui/bui_freebug.c:760` `void freebug_pointer_motion(browser_window *w)`
- `freebug_pointer_axis` (function) `gui/bui_freebug.c:782` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`

## gui/bui_grow.c
Depends on: `gui/bui_shared.h`
- `grow_reserve` (function) `gui/bui_grow.c:6` `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)`
- `grow_record` (function) `gui/bui_grow.c:18` `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)`
- `shift_content` (function) `gui/bui_grow.c:30` `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)`
- `shift_item` (function) `gui/bui_grow.c:37` `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)`
- `grow_container` (function) `gui/bui_grow.c:42` `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)`


Next: [API_p3.md](API_p3.md)
