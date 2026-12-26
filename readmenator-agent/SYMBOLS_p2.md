# Symbols (page 2 of 41)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `go` | function | `gui/bui_bookmarks.c:333` | `static void go(browser_window *w, const char *url)` |
| `import_path` | function | `gui/bui_bookmarks.c:185` | `static void import_path(browser_window *w, const char *path)` |
| `import_picked` | function | `gui/bui_bookmarks.c:215` | `static void import_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `lay` | function | `gui/bui_bookmarks.c:307` | `static stp_layout *lay(browser_window *w, cairo_t *cr)` |
| `lay_now` | function | `gui/bui_bookmarks.c:324` | `static stp_layout *lay_now(browser_window *w)` |
| `marks_panel` | struct | `gui/bui_bookmarks.c:18` | `` |
| `marks_source` | struct | `gui/bui_bookmarks.c:16` | `` |
| `panel` | function | `gui/bui_bookmarks.c:43` | `static struct marks_panel *panel(browser_window *w)` |
| `refresh` | function | `gui/bui_bookmarks.c:287` | `static void refresh(browser_window *w)` |
| `remember` | function | `gui/bui_bookmarks.c:100` | `static void remember(browser_window *w)` |
| `save` | function | `gui/bui_bookmarks.c:54` | `static int save(browser_window *w)` |
| `save_edit` | function | `gui/bui_bookmarks.c:138` | `static void save_edit(browser_window *w)` |
| `say` | function | `gui/bui_bookmarks.c:97` | `static void say(struct marks_panel *p, const char *s)` |
| `shift` | function | `gui/bui_bookmarks.c:152` | `static void shift(browser_window *w, int up)` |
| `star_act` | function | `gui/bui_bookmarks.c:590` | `static void star_act(browser_window *w, bkp_act a, int arg)` |
| `star_close` | function | `gui/bui_bookmarks.c:526` | `void star_close(browser_window *w)` |
| `star_field` | function | `gui/bui_bookmarks.c:638` | `tf_field *star_field(browser_window *w)` |
| `star_field_changed` | function | `gui/bui_bookmarks.c:642` | `void star_field_changed(browser_window *w)` |
| `star_hover` | function | `gui/bui_bookmarks.c:630` | `int star_hover(browser_window *w, double x, double y)` |
| `star_key` | function | `gui/bui_bookmarks.c:644` | `int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `star_lay` | function | `gui/bui_bookmarks.c:572` | `static stp_layout *star_lay(browser_window *w, cairo_t *cr, stp_rect *box)` |
| `star_lay_now` | function | `gui/bui_bookmarks.c:583` | `static stp_layout *star_lay_now(browser_window *w, stp_rect *box)` |
| `star_open` | function | `gui/bui_bookmarks.c:538` | `void star_open(browser_window *w)` |
| `star_paint` | function | `gui/bui_bookmarks.c:660` | `void star_paint(cairo_t *cr, browser_window *w)` |
| `star_press` | function | `gui/bui_bookmarks.c:611` | `int star_press(browser_window *w, double x, double y)` |
| `star_save` | function | `gui/bui_bookmarks.c:511` | `static int star_save(browser_window *w)` |
| `star_shown` | function | `gui/bui_bookmarks.c:519` | `int star_shown(const browser_window *w)` |
| `undo` | function | `gui/bui_bookmarks.c:173` | `static void undo(browser_window *w)` |
| `walk_key` | function | `gui/bui_bookmarks.c:474` | `static int walk_key(panel_ui *ui, const stp_layout *l, xkb_keysym_t sym)` |
| `BEVEL_BLACK` | macro | `gui/bui_border.c:16` | `#define BEVEL_BLACK` |
| `bevel_shade` | function | `gui/bui_border.c:20` | `static int bevel_shade(int col, int dark)` |
| `border_default_color` | function | `gui/bui_border.c:9` | `int border_default_color(const ui_theme *th)` |
| `cairo_set_dash` | function | `gui/bui_border.c:139` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:142` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:188` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:191` | `cairo_set_dash(cr, (double[])` |
| `paint_box_borders` | function | `gui/bui_border.c:107` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,    ...` |
| `set_bevel` | function | `gui/bui_border.c:28` | `static void set_bevel(cairo_t *cr, int col, int dark)` |
| `side_color` | function | `gui/bui_border.c:31` | `static int side_color(int style, int col, int k, const ui_theme *th)` |
| `_GNU_SOURCE` | macro | `gui/bui_boxes.c:6` | `#define _GNU_SOURCE` |
| `atom_edges` | function | `gui/bui_boxes.c:973` | `double atom_edges(const pv_box_def *d, double cb_w)` |
| `atom_outer_width` | function | `gui/bui_boxes.c:978` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,                ...` |
| `behind` | function | `gui/bui_boxes.c:350` | `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...` |
| `box_line_visible` | function | `gui/bui_boxes.c:13` | `int box_line_visible(int style)` |
| `box_margin_bottom` | function | `gui/bui_boxes.c:295` | `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_margin_top` | function | `gui/bui_boxes.c:288` | `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_path_has` | function | `gui/bui_boxes.c:728` | `int box_path_has(const rd_doc *doc, int block_id, int want)` |
| `box_shrink_width` | function | `gui/bui_boxes.c:908` | `double box_shrink_width(cairo_t *cr, const browser_window *w,                                cons...` |
| `children` | function | `gui/bui_boxes.c:341` | `* own content rect onto the stack so its children (text or nested boxes) place inside  * it. At t...` |
| `close_top_box` | function | `gui/bui_boxes.c:77` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `col_spend_free_space` | function | `gui/bui_boxes.c:16` | `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)` |
| `collapse_into_parent` | function | `gui/bui_boxes.c:319` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` |
| `column` | function | `gui/bui_boxes.c:634` | `*  * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...` |
| `columns` | function | `gui/bui_boxes.c:742` | `* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...` |
| `float_item_stop` | function | `gui/bui_boxes.c:767` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` |
| `inside_atom` | function | `gui/bui_boxes.c:994` | `static int inside_atom(const rc_state *s)` |
| `it` | function | `gui/bui_boxes.c:1164` | `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...` |
| `multicol_fragment` | function | `gui/bui_boxes.c:10` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nested_stop` | function | `gui/bui_boxes.c:794` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `open_box_definite_h` | function | `gui/bui_boxes.c:305` | `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` |
| `outer_cont_below` | function | `gui/bui_boxes.c:869` | `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` |
| `picture` | function | `gui/bui_boxes.c:1006` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `rc_box_context` | function | `gui/bui_boxes.c:261` | `void rc_box_context(const rc_state *s, double content_w,                            double *ctx_l...` |
| `reconcile_boxes` | function | `gui/bui_boxes.c:1221` | `void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_layout ...` |
| `reconcile_boxes_below` | function | `gui/bui_boxes.c:1000` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                                 ...` |
| `reconcile_nested_run` | function | `gui/bui_boxes.c:1200` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,       ...` |
| `run_out_of_flow_below` | function | `gui/bui_boxes.c:856` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `shrink_text_w` | function | `gui/bui_boxes.c:887` | `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,            ...` |
| `spend_last_margin` | function | `gui/bui_boxes.c:71` | `void spend_last_margin(rc_state *s, double top)` |
| `table_box_shrink_width` | function | `gui/bui_boxes.c:805` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `treatment` | function | `gui/bui_boxes.c:1070` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `two` | function | `gui/bui_boxes.c:91` | `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...` |
| `wins` | function | `gui/bui_boxes.c:125` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `caption_note` | function | `gui/bui_caption.c:9` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)` |
| `caption_place` | function | `gui/bui_caption.c:20` | `void caption_place(rc_layout *L, const rc_open_box *tbl)` |
| `BUI_ACT_BADGE` | macro | `gui/bui_chrome.c:494` | `#define BUI_ACT_BADGE` |
| `BUI_ACT_BCHARS` | macro | `gui/bui_chrome.c:496` | `#define BUI_ACT_BCHARS` |
| `BUI_ACT_BFONT` | macro | `gui/bui_chrome.c:495` | `#define BUI_ACT_BFONT` |
| `BUI_ACT_ICON` | macro | `gui/bui_chrome.c:493` | `#define BUI_ACT_ICON` |
| `BUI_DISABLED` | macro | `gui/bui_chrome.c:30` | `#define BUI_DISABLED` |
| `BUI_FOCUS_RING` | macro | `gui/bui_chrome.c:28` | `#define BUI_FOCUS_RING` |
| `BUI_ICON_LINE` | macro | `gui/bui_chrome.c:19` | `#define BUI_ICON_LINE` |
| `BUI_INACTIVE_TEXT` | macro | `gui/bui_chrome.c:29` | `#define BUI_INACTIVE_TEXT` |
| `BUI_LS_FONT` | macro | `gui/bui_chrome.c:1133` | `#define BUI_LS_FONT` |
| `BUI_LS_MAX_FRAC` | macro | `gui/bui_chrome.c:1132` | `#define BUI_LS_MAX_FRAC` |
| `BUI_LS_PAD_X` | macro | `gui/bui_chrome.c:1129` | `#define BUI_LS_PAD_X` |
| `BUI_LS_PAD_Y` | macro | `gui/bui_chrome.c:1130` | `#define BUI_LS_PAD_Y` |
| `BUI_LS_RADIUS` | macro | `gui/bui_chrome.c:1131` | `#define BUI_LS_RADIUS` |
| `BUI_PILL_RADIUS` | macro | `gui/bui_chrome.c:21` | `#define BUI_PILL_RADIUS` |
| `BUI_SPINNER_R` | macro | `gui/bui_chrome.c:24` | `#define BUI_SPINNER_R` |
| `BUI_SP_LABEL_W` | macro | `gui/bui_chrome.c:896` | `#define BUI_SP_LABEL_W` |
| `BUI_SP_RADIUS` | macro | `gui/bui_chrome.c:895` | `#define BUI_SP_RADIUS` |
| `BUI_STOP_HALF` | macro | `gui/bui_chrome.c:25` | `#define BUI_STOP_HALF` |
| `BUI_TAB_FADE` | macro | `gui/bui_chrome.c:23` | `#define BUI_TAB_FADE` |
| `BUI_TAB_PAD` | macro | `gui/bui_chrome.c:22` | `#define BUI_TAB_PAD` |
| `BUI_TAB_RADIUS` | macro | `gui/bui_chrome.c:20` | `#define BUI_TAB_RADIUS` |
| `BUI_TWO_PI` | macro | `gui/bui_chrome.c:18` | `#define BUI_TWO_PI` |
| `BUI_URL_END_PAD` | macro | `gui/bui_chrome.c:27` | `#define BUI_URL_END_PAD` |
| `BUI_URL_MEASURE` | macro | `gui/bui_chrome.c:31` | `#define BUI_URL_MEASURE` |
| `BUI_URL_TEXT_PAD` | macro | `gui/bui_chrome.c:26` | `#define BUI_URL_TEXT_PAD` |
| `BUI_VBAR_ALPHA` | macro | `gui/bui_chrome.c:1017` | `#define BUI_VBAR_ALPHA` |
| `BUI_VKNOB_R` | macro | `gui/bui_chrome.c:1019` | `#define BUI_VKNOB_R` |
| `BUI_VTEXT_SIZE` | macro | `gui/bui_chrome.c:1020` | `#define BUI_VTEXT_SIZE` |
| `BUI_VTRACK_ALPHA` | macro | `gui/bui_chrome.c:1018` | `#define BUI_VTRACK_ALPHA` |
| `bui_chrome_font` | function | `gui/bui_chrome.c:61` | `void bui_chrome_font(cairo_t *cr, double size)` |
| `bui_link_status_flips` | function | `gui/bui_chrome.c:1135` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)` |
| `bui_paint_chrome` | function | `gui/bui_chrome.c:760` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)` |
| `bui_paint_findbar` | function | `gui/bui_chrome.c:846` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)` |
| `bui_paint_link_status` | function | `gui/bui_chrome.c:1139` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,  ...` |
| `bui_paint_popup_box` | function | `gui/bui_chrome.c:930` | `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b)` |
| `bui_paint_site_panel` | function | `gui/bui_chrome.c:948` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,  ...` |
| `bui_paint_video_bar` | function | `gui/bui_chrome.c:1063` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, do...` |
| `bui_round_rect` | function | `gui/bui_chrome.c:35` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `bui_url_index_at` | function | `gui/bui_chrome.c:371` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)` |
| `bui_url_text_x` | function | `gui/bui_chrome.c:357` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)` |
| `find_button` | function | `gui/bui_chrome.c:826` | `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,     ...` |
| `glyph_info` | function | `gui/bui_chrome.c:210` | `static void glyph_info(cairo_t *cr, double cx, double cy)` |
| `glyph_lock` | function | `gui/bui_chrome.c:161` | `static void glyph_lock(cairo_t *cr, double cx, double cy)` |
| `glyph_overlay` | function | `gui/bui_chrome.c:192` | `static void glyph_overlay(cairo_t *cr, double cx, double cy)` |
| `glyph_page` | function | `gui/bui_chrome.c:200` | `static void glyph_page(cairo_t *cr, double cx, double cy)` |
| `glyph_shield` | function | `gui/bui_chrome.c:137` | `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)` |
| `glyph_warning` | function | `gui/bui_chrome.c:173` | `static void glyph_warning(cairo_t *cr, double cx, double cy)` |
| `icon_arrow` | function | `gui/bui_chrome.c:76` | `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_chevron` | function | `gui/bui_chrome.c:838` | `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_cross` | function | `gui/bui_chrome.c:107` | `static void icon_cross(cairo_t *cr, double cx, double cy, double h)` |
| `icon_menu` | function | `gui/bui_chrome.c:99` | `static void icon_menu(cairo_t *cr, double cx, double cy)` |
| `icon_plus` | function | `gui/bui_chrome.c:115` | `static void icon_plus(cairo_t *cr, double cx, double cy, double h)` |
| `icon_reload` | function | `gui/bui_chrome.c:87` | `static void icon_reload(cairo_t *cr, double cx, double cy)` |
| `icon_side_chevron` | function | `gui/bui_chrome.c:633` | `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_stroke` | function | `gui/bui_chrome.c:69` | `static void icon_stroke(cairo_t *cr)` |
| `mix_rgb` | function | `gui/bui_chrome.c:899` | `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` |
| `paint_action` | function | `gui/bui_chrome.c:565` | `static void paint_action(cairo_t *cr, const bui_chrome_view *v, int i)` |
| `paint_badge` | function | `gui/bui_chrome.c:503` | `static void paint_badge(cairo_t *cr, chl_rect r, const char *text, unsigned bg, unsigned fg)` |
| `paint_corners` | function | `gui/bui_chrome.c:1050` | `static void paint_corners(cairo_t *cr, const vcl_rect *r, int inwards)` |
| `paint_find_field` | function | `gui/bui_chrome.c:777` | `static void paint_find_field(cairo_t *cr, const bui_find_view *v)` |
| `paint_icon` | function | `gui/bui_chrome.c:534` | `static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha)` |
| `paint_identity` | function | `gui/bui_chrome.c:220` | `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_letter` | function | `gui/bui_chrome.c:548` | `static void paint_letter(cairo_t *cr, const bui_chrome_view *v, chl_rect r, const char *nm, doubl...` |
| `paint_offer` | function | `gui/bui_chrome.c:302` | `static void paint_offer(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_speaker` | function | `gui/bui_chrome.c:1023` | `static void paint_speaker(cairo_t *cr, const vcl_rect *r, double volume)` |
| `paint_star` | function | `gui/bui_chrome.c:280` | `static void paint_star(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_tabstrip` | function | `gui/bui_chrome.c:666` | `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_toolbar` | function | `gui/bui_chrome.c:581` | `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_url` | function | `gui/bui_chrome.c:408` | `static void paint_url(cairo_t *cr, const bui_chrome_view *v)` |
| `rcx` | function | `gui/bui_chrome.c:66` | `static double rcx(chl_rect r)` |
| `rcy` | function | `gui/bui_chrome.c:67` | `static double rcy(chl_rect r)` |
| `round_button` | function | `gui/bui_chrome.c:482` | `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,       ...` |
| `set_argb` | function | `gui/bui_chrome.c:498` | `static void set_argb(cairo_t *cr, unsigned c)` |
| `set_rgba` | function | `gui/bui_chrome.c:57` | `static void set_rgba(cairo_t *cr, ui_rgb c, double a)` |
| `show_n` | function | `gui/bui_chrome.c:349` | `static void show_n(cairo_t *cr, const char *s, size_t n)` |
| `spinner` | function | `gui/bui_chrome.c:123` | `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)` |
| `star_path` | function | `gui/bui_chrome.c:269` | `static void star_path(cairo_t *cr, double cx, double cy, double ro)` |
| `tab_path` | function | `gui/bui_chrome.c:48` | `static void tab_path(cairo_t *cr, chl_rect t, double r)` |
| `tab_title` | function | `gui/bui_chrome.c:601` | `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,                       d...` |
| `text_in` | function | `gui/bui_chrome.c:918` | `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top, ...` |
| `text_w` | function | `gui/bui_chrome.c:339` | `static double text_w(cairo_t *cr, const char *s, size_t n)` |
| `tone_rgb` | function | `gui/bui_chrome.c:907` | `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)` |
| `url_text_end` | function | `gui/bui_chrome.c:323` | `static double url_text_end(const bui_chrome_view *v)` |
| `utf8_next` | function | `gui/bui_chrome.c:332` | `static size_t utf8_next(const char *s, size_t n, size_t i)` |
| `clamp_lines` | function | `gui/bui_clamp.c:55` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)` |
| `drop_rows_past` | function | `gui/bui_clamp.c:80` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` |
| `stack` | function | `gui/bui_clamp.c:6` | `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */  #in...` |
| `TABLE` | function | `gui/bui_container.c:13` | `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...` |
| `_GNU_SOURCE` | macro | `gui/bui_container.c:6` | `#define _GNU_SOURCE` |
| `axis` | function | `gui/bui_container.c:755` | `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...` |
| `block_is_oof` | function | `gui/bui_container.c:25` | `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` |
| `box` | function | `gui/bui_container.c:1440` | `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...` |
| `box_inner_h` | function | `gui/bui_container.c:183` | `static double box_inner_h(const pv_box_def *cbd, double content_w)` |
| `builds` | function | `gui/bui_container.c:1201` | `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);` |
| `cell_declared` | function | `gui/bui_container.c:247` | `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)` |
| `cont_next_item` | function | `gui/bui_container.c:216` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` |
| `container_fixed_h` | function | `gui/bui_container.c:155` | `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...` |
| `container_inner_h` | function | `gui/bui_container.c:132` | `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` |
| `container_inner_h` | function | `gui/bui_container.c:1664` | `container_inner_h(doc, ncd, content_w) <= 0.0)` |
| `descriptor` | function | `gui/bui_container.c:984` | `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);` |
| `flow` | function | `gui/bui_container.c:1318` | `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...` |
| `grid_item_sizes` | function | `gui/bui_container.c:424` | `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...` |
| `grow_item_sizes` | function | `gui/bui_container.c:168` | `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)` |
| `grow_record` | function | `gui/bui_container.c:1775` | `grow_record(L, &(rc_grow_cont)` |
| `item_vmargins` | function | `gui/bui_container.c:109` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/bui_container.c:1484` | `* items (Flexbox 4.2);` |
| `layout_container` | function | `gui/bui_container.c:599` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                        ...` |
| `layout_table` | function | `gui/bui_container.c:517` | `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,                     ...` |
| `own` | function | `gui/bui_container.c:1361` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `row` | function | `gui/bui_container.c:392` | `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...` |
| `struct` | function | `gui/bui_container.c:975` | `* struct (0 = auto);` |
| `table_grown_w` | function | `gui/bui_container.c:489` | `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, cons...` |
| `table_item_slot` | function | `gui/bui_container.c:233` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/bui_container.c:294` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `table_solve_fixed` | function | `gui/bui_container.c:263` | `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `table_tracks` | function | `gui/bui_container.c:441` | `static double table_tracks(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L...` |
| `_GNU_SOURCE` | macro | `gui/bui_control.c:6` | `#define _GNU_SOURCE` |
| `button_box_width` | function | `gui/bui_control.c:103` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,                      ...` |
| `button_label` | function | `gui/bui_control.c:98` | `static const char *button_label(const rd_block *b)` |
| `control_atom_box` | function | `gui/bui_control.c:114` | `int control_atom_box(const rd_doc *doc, const rd_block *b)` |
| `control_atom_width` | function | `gui/bui_control.c:150` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,               ...` |
| `control_content_width` | function | `gui/bui_control.c:124` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` |
| `control_font` | function | `gui/bui_control.c:87` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `control_pad` | function | `gui/bui_control.c:63` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` |
| `field_chars_width` | function | `gui/bui_control.c:42` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `field_paint` | function | `gui/bui_control.c:544` | `field_paint(cr, w, b, focused, author_face,                 (field_box)` |
| `field_text_height` | function | `gui/bui_control.c:57` | `double field_text_height(const rd_block *b, double line_h)` |
| `input_box_width` | function | `gui/bui_control.c:11` | `double input_box_width(double content_w)` |
| `input_field_width` | function | `gui/bui_control.c:32` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,                ...` |
| `paint_button_face` | function | `gui/bui_control.c:201` | `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,                 ...` |
| `paint_tick` | function | `gui/bui_control.c:162` | `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...` |
| `select_box_width` | function | `gui/bui_control.c:70` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` |
| `set_rgb` | function | `gui/bui_control.c:246` | `else set_rgb(cr, (ui_rgb)` |
| `set_rgb` | function | `gui/bui_control.c:306` | `else set_rgb(cr, (ui_rgb)` |
| `DEBUG_LOOK_MS` | macro | `gui/bui_debug.c:11` | `#define DEBUG_LOOK_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_debug.c:6` | `#define _GNU_SOURCE` |
| `answer` | function | `gui/bui_debug.c:101` | `static void answer(debug_hub *h, char *cmd)` |
| `breaks_text` | function | `gui/bui_debug.c:153` | `static char *breaks_text(const debug_hub *h, size_t *n)` |
| `debug_answer` | function | `gui/bui_debug.c:181` | `void debug_answer(browser_window *w, int cmd, const char *text, size_t n)` |
| `debug_arm` | function | `gui/bui_debug.c:171` | `void debug_arm(browser_window *w, tab *t)` |
| `debug_fd` | function | `gui/bui_debug.c:109` | `int debug_fd(const browser_window *w)` |
| `debug_has_break` | function | `gui/bui_debug.c:191` | `int debug_has_break(const browser_window *w, const char *file, size_t flen, int line)` |
| `debug_hub` | struct | `gui/bui_debug.c:14` | `` |
| `debug_idle` | function | `gui/bui_debug.c:203` | `void debug_idle(browser_window *w)` |
| `debug_is_on` | function | `gui/bui_debug.c:110` | `int debug_is_on(const browser_window *w)` |
| `debug_key` | function | `gui/bui_debug.c:218` | `int debug_key(browser_window *w, xkb_keysym_t sym, int shift)` |
| `debug_on_screen` | function | `gui/bui_debug.c:161` | `void debug_on_screen(browser_window *w, const tab *t)` |
| `debug_reload` | function | `gui/bui_debug.c:135` | `void debug_reload(browser_window *w)` |
| `debug_stopped` | function | `gui/bui_debug.c:112` | `const char *debug_stopped(const browser_window *w)` |
| `debug_toggle_break` | function | `gui/bui_debug.c:195` | `int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line)` |
| `debug_wake` | function | `gui/bui_debug.c:116` | `void debug_wake(browser_window *w)` |
| `debug_watch` | function | `gui/bui_debug.c:143` | `void debug_watch(browser_window *w, int open)` |
| `hub_get` | function | `gui/bui_debug.c:89` | `static debug_hub *hub_get(browser_window *w)` |
| `hub_recheck` | function | `gui/bui_debug.c:84` | `static void hub_recheck(debug_hub *h)` |
| `hub_signal` | function | `gui/bui_debug.c:33` | `static void hub_signal(debug_hub *h)` |
| `on_poke` | function | `gui/bui_debug.c:76` | `static void on_poke(void *ctx)` |
| `on_stop` | function | `gui/bui_debug.c:39` | `static char *on_stop(void *ctx, tab *t, const char *state, size_t n)` |
| `_GNU_SOURCE` | macro | `gui/bui_defer.c:6` | `#define _GNU_SOURCE` |
| `beside` | function | `gui/bui_defer.c:172` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_defer.c:16` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `box_floats` | function | `gui/bui_defer.c:396` | `static int box_floats(const rd_doc *doc, int bid)` |
| `defer_append` | function | `gui/bui_defer.c:218` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_defer.c:324` | `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,              ...` |
| `defer_flush` | function | `gui/bui_defer.c:436` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                         rc_s...` |
| `defer_key_block` | function | `gui/bui_defer.c:31` | `int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_defer.c:63` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                        ...` |
| `float_content_w` | function | `gui/bui_defer.c:303` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)` |
| `float_founder_edges` | function | `gui/bui_defer.c:282` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `run_width_in_float` | function | `gui/bui_defer.c:371` | `int run_width_in_float(const rd_doc *doc, const rd_block *b)` |
| `runs_take_room` | function | `gui/bui_defer.c:310` | `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` |
| `width` | function | `gui/bui_defer.c:466` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_defer.c:521` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `_GNU_SOURCE` | macro | `gui/bui_docflow.c:6` | `#define _GNU_SOURCE` |
| `abs_is_replaced` | function | `gui/bui_docflow.c:31` | `static int abs_is_replaced(const rd_doc *doc, size_t run, int a)` |
| `approximation` | function | `gui/bui_docflow.c:45` | `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...` |
| `blit_image_box` | function | `gui/bui_docflow.c:708` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,                         ...` |
| `collect_mixed_rows` | function | `gui/bui_docflow.c:400` | `static void collect_mixed_rows(rc_layout *L)` |
| `count` | function | `gui/bui_docflow.c:17` | `* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...` |
| `cut_or_moving` | function | `gui/bui_docflow.c:357` | `static int cut_or_moving(const rd_doc *doc, int id)` |
| `defer_root_of` | function | `gui/bui_docflow.c:638` | `int defer_root_of(const rc_layout *L, int bid)` |
| `defer_wants` | function | `gui/bui_docflow.c:646` | `int defer_wants(const rc_layout *L, int bid, int only_root)` |
| `it` | function | `gui/bui_docflow.c:243` | `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);` |
| `margin` | function | `gui/bui_docflow.c:291` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `moved_bottom` | function | `gui/bui_docflow.c:345` | `static double moved_bottom(const cairo_matrix_t *m, double x, double y, double bw, double bh)` |
| `one` | function | `gui/bui_docflow.c:536` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `page` | function | `gui/bui_docflow.c:373` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `paint_image_row` | function | `gui/bui_docflow.c:755` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `place_object` | function | `gui/bui_docflow.c:654` | `void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, d...` |
| `position_boxes` | function | `gui/bui_docflow.c:441` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/bui_docflow.c:423` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w,                        ...` |
| `LOAD_BAR_H` | macro | `gui/bui_events.c:10` | `#define LOAD_BAR_H` |
| `LOAD_SHIMMER_MS` | macro | `gui/bui_events.c:12` | `#define LOAD_SHIMMER_MS` |
| `LOAD_SHIMMER_W` | macro | `gui/bui_events.c:11` | `#define LOAD_SHIMMER_W` |
| `LOAD_TEXT_AFTER_MS` | macro | `gui/bui_events.c:13` | `#define LOAD_TEXT_AFTER_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_events.c:6` | `#define _GNU_SOURCE` |
| `adopt_document` | function | `gui/bui_events.c:150` | `static void adopt_document(browser_window *w, fetch_job *j)` |
| `chrome_view_fill` | function | `gui/bui_events.c:758` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,               ...` |
| `deco_configure` | function | `gui/bui_events.c:1075` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `deliver_fetch_result` | function | `gui/bui_events.c:268` | `void deliver_fetch_result(browser_window *w, fetch_job *j)` |
| `drain_fetch_results` | function | `gui/bui_events.c:386` | `void drain_fetch_results(browser_window *w)` |
| `draw_findbar` | function | `gui/bui_events.c:839` | `static void draw_findbar(cairo_t *cr, browser_window *w)` |
| `draw_hover_url` | function | `gui/bui_events.c:672` | `static double draw_hover_url(cairo_t *cr, browser_window *w)` |
| `draw_load_bar` | function | `gui/bui_events.c:645` | `static void draw_load_bar(cairo_t *cr, browser_window *w)` |
| `draw_menu` | function | `gui/bui_events.c:630` | `static void draw_menu(cairo_t *cr, browser_window *w)` |
| `draw_omnibox` | function | `gui/bui_events.c:804` | `static void draw_omnibox(cairo_t *cr, browser_window *w)` |
| `draw_site_panel` | function | `gui/bui_events.c:743` | `static void draw_site_panel(cairo_t *cr, browser_window *w)` |
| `draw_toast` | function | `gui/bui_events.c:692` | `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` |
| `ensure_download_dir` | function | `gui/bui_events.c:24` | `static int ensure_download_dir(char *out, size_t outsz)` |
| `ext_navigation_stopped` | function | `gui/bui_events.c:237` | `static void ext_navigation_stopped(browser_window *w, fetch_job *j)` |
| `form_fields` | function | `gui/bui_events.c:473` | `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const...` |
| `image_save_png` | function | `gui/bui_events.c:124` | `void image_save_png(browser_window *w, cairo_surface_t *s)` |
| `it` | function | `gui/bui_events.c:364` | `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);` |
| `menu_activate` | function | `gui/bui_events.c:598` | `void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/bui_events.c:586` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `open_site_panel` | function | `gui/bui_events.c:578` | `void open_site_panel(browser_window *w)` |
| `over` | function | `gui/bui_events.c:257` | `* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block !=...` |
| `page_identity` | function | `gui/bui_events.c:718` | `static chl_identity page_identity(const browser_window *w)` |
| `paint` | function | `gui/bui_events.c:854` | `static void paint(browser_window *w)` |
| `paint_chrome` | function | `gui/bui_events.c:792` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `png_buf` | struct | `gui/bui_events.c:92` | `` |
| `png_grow` | function | `gui/bui_events.c:94` | `static cairo_status_t png_grow(void *closure, const unsigned char *data, unsigned len)` |
| `preview_drop` | function | `gui/bui_events.c:189` | `void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/bui_events.c:195` | `int preview_step(browser_window *w, uint64_t now)` |
| `redraw` | function | `gui/bui_events.c:974` | `void redraw(browser_window *w)` |
| `reopen_closed_tab` | function | `gui/bui_events.c:571` | `void reopen_closed_tab(browser_window *w)` |
| `resizes` | function | `gui/bui_events.c:1051` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `save_current_page` | function | `gui/bui_events.c:134` | `void save_current_page(browser_window *w)` |
| `save_deliver` | function | `gui/bui_events.c:369` | `static int save_deliver(browser_window *w, const fetch_job *j)` |
| `save_download` | function | `gui/bui_events.c:61` | `void save_download(browser_window *w, const char *url, const char *bytes,                        ...` |
| `show_preview` | function | `gui/bui_events.c:175` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/bui_events.c:751` | `void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/bui_events.c:724` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `submit_form_now` | function | `gui/bui_events.c:510` | `void submit_form_now(browser_window *w, const rd_block *rep)` |
| `toggle_choice` | function | `gui/bui_events.c:439` | `void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_reader` | function | `gui/bui_events.c:560` | `void toggle_reader(browser_window *w)` |
| `toplevel_close` | function | `gui/bui_events.c:1066` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/bui_events.c:1043` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `wl_array_for_each` | function | `gui/bui_events.c:1059` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/bui_events.c:1029` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_file_atomic` | function | `gui/bui_events.c:39` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `xdg_surface_configure` | function | `gui/bui_events.c:1035` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `_GNU_SOURCE` | macro | `gui/bui_export.c:6` | `#define _GNU_SOURCE` |
| `bg_slot_add` | function | `gui/bui_export.c:610` | `static void bg_slot_add(browser_window *w, char *url)` |
| `blit_frame_box` | function | `gui/bui_export.c:514` | `void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double...` |
| `caller` | function | `gui/bui_export.c:786` | `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the  * out_path ve...` |
| `ensure_bg_slots` | function | `gui/bui_export.c:633` | `static void ensure_bg_slots(browser_window *w)` |
| `ensure_image_slots` | function | `gui/bui_export.c:581` | `static int ensure_image_slots(browser_window *w)` |
| `export_pdf` | function | `gui/bui_export.c:142` | `void export_pdf(browser_window *w)` |
| `export_png` | function | `gui/bui_export.c:752` | `void export_png(browser_window *w)` |
| `fill_frame_slot` | function | `gui/bui_export.c:535` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,                       ...` |
| `first` | function | `gui/bui_export.c:195` | `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);` |
| `frame_doc_geometry` | function | `gui/bui_export.c:401` | `int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out)` |
| `frame_href_abs` | function | `gui/bui_export.c:480` | `int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1])` |
| `frame_href_token` | function | `gui/bui_export.c:473` | `int frame_href_token(const char *href)` |
| `frame_image_land` | function | `gui/bui_export.c:683` | `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` |
| `frame_view_size` | function | `gui/bui_export.c:503` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` |
| `frame_window` | function | `gui/bui_export.c:384` | `static void frame_window(browser_window *fw, rd_doc *doc, jg_table *geom)` |
| `frame_window_in` | function | `gui/bui_export.c:392` | `void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name)` |
| `frames_soon` | function | `gui/bui_export.c:410` | `static void frames_soon(browser_window *w, uint64_t due)` |
| `image_fill` | function | `gui/bui_export.c:657` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/bui_export.c:695` | `void images_land(browser_window *w)` |
| `in` | function | `gui/bui_export.c:936` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `live_frame_view` | function | `gui/bui_export.c:468` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,              ...` |
| `origin` | function | `gui/bui_export.c:865` | `* top_url is the page origin (https or file://);` |
| `paint_doc_layout` | function | `gui/bui_export.c:281` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,  ...` |
| `paint_doc_surface` | function | `gui/bui_export.c:315` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_png_deferred` | function | `gui/bui_export.c:249` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/bui_export.c:197` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `print_layout` | function | `gui/bui_export.c:931` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` |
| `refresh_canvas_slots` | function | `gui/bui_export.c:563` | `void refresh_canvas_slots(browser_window *w)` |
| `refresh_frame_images` | function | `gui/bui_export.c:735` | `void refresh_frame_images(browser_window *w)` |
| `render_doc_images` | function | `gui/bui_export.c:869` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/bui_export.c:416` | `static cairo_surface_t *render_frame_surface(browser_window *w, const pv_view *view, tab *ft, con...` |
| `repaint_frames_of` | function | `gui/bui_export.c:722` | `void repaint_frames_of(browser_window *w, const void *engine)` |
| `svg_picture_slots` | function | `gui/bui_export.c:624` | `void svg_picture_slots(browser_window *w)` |
| `ui_dump_layout` | function | `gui/bui_export.c:976` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_persisted_prefs` | function | `gui/bui_export.c:180` | `int ui_persisted_prefs(prefs_state *out)` |
| `ui_render_pdf_images` | function | `gui/bui_export.c:915` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/bui_export.c:809` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/bui_export.c:909` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/bui_export.c:903` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/bui_export.c:191` | `int ui_render_viewport_w(void)` |
| `write_doc_pdf` | function | `gui/bui_export.c:26` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/bui_export.c:373` | `static long write_doc_png(browser_window *w, const char *path)` |
| `deliver` | function | `gui/bui_ext.c:375` | `static void deliver(browser_window *w, xm_delivery *d)` |
| `ext_action_clicked` | function | `gui/bui_ext.c:234` | `void ext_action_clicked(browser_window *w, size_t ext)` |
| `ext_bg_start` | function | `gui/bui_ext.c:48` | `void ext_bg_start(browser_window *w)` |
| `ext_bg_stop` | function | `gui/bui_ext.c:84` | `void ext_bg_stop(browser_window *w)` |
| `ext_from_bg` | function | `gui/bui_ext.c:423` | `void ext_from_bg(browser_window *w)` |
| `ext_grant_active` | function | `gui/bui_ext.c:445` | `void ext_grant_active(browser_window *w, size_t ext)` |
| `ext_inject_drop` | function | `gui/bui_ext.c:162` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)` |
| `ext_inject_lost` | function | `gui/bui_ext.c:171` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` |
| `ext_menu_clicked` | function | `gui/bui_ext.c:243` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)` |
| `ext_route_page` | function | `gui/bui_ext.c:396` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,          ...` |
| `ext_storage_flush` | function | `gui/bui_ext.c:30` | `int ext_storage_flush(browser_window *w, uint64_t now, int force)` |
| `ext_tabs_sync` | function | `gui/bui_ext.c:200` | `void ext_tabs_sync(browser_window *w)` |
| `ext_window_gone` | function | `gui/bui_ext.c:452` | `void ext_window_gone(browser_window *w, uint32_t uid)` |
| `inject_answer` | function | `gui/bui_ext.c:101` | `static void inject_answer(browser_window *w, xj_done *d)` |
| `inject_gone` | function | `gui/bui_ext.c:111` | `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` |
| `is_tabs_call` | function | `gui/bui_ext.c:256` | `static int is_tabs_call(const char *d, size_t len)` |
| `notices` | function | `gui/bui_ext.c:389` | `static void notices(browser_window *w, const xm_req *g, size_t n)` |
| `post_own_pages` | function | `gui/bui_ext.c:185` | `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)` |
| `storage_restore` | function | `gui/bui_ext.c:16` | `static void storage_restore(browser_window *w, size_t i)` |
| `tab_action` | function | `gui/bui_ext.c:281` | `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` |
| `trace` | function | `gui/bui_ext.c:179` | `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)` |
| `box_alpha_now` | function | `gui/bui_fade.c:11` | `double box_alpha_now(const pv_box_def *def)` |
| `box_filters` | function | `gui/bui_fade.c:33` | `static int box_filters(const pv_box_def *def)` |
| `bui_group_begin` | function | `gui/bui_fade.c:43` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid)` |
| `bui_group_end` | function | `gui/bui_fade.c:54` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,                   ...` |
| `doc_blends` | function | `gui/bui_fade.c:22` | `static int doc_blends(browser_window *w)` |
| `fade_chain` | function | `gui/bui_fade.c:65` | `static double fade_chain(browser_window *w, int box, int stop)` |
| `fade_open` | function | `gui/bui_fade.c:82` | `static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)` |
| `flow_group_close` | function | `gui/bui_fade.c:129` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)` |
| `flow_group_open` | function | `gui/bui_fade.c:91` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)` |
| `flow_group_open_self` | function | `gui/bui_fade.c:97` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)` |
| `flow_root_open` | function | `gui/bui_fade.c:104` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)` |
| `flow_row_close` | function | `gui/bui_fade.c:136` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)` |
| `flow_row_open` | function | `gui/bui_fade.c:114` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, ...` |
| `ALIVE` | function | `gui/bui_fetch.c:1115` | `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...` |
| `_GNU_SOURCE` | macro | `gui/bui_fetch.c:6` | `#define _GNU_SOURCE` |
| `addon_launch` | function | `gui/bui_fetch.c:299` | `nt_token *addon_launch(browser_window *w, const char *url)` |
| `close_page_worker` | function | `gui/bui_fetch.c:776` | `void close_page_worker(browser_window *w)` |
| `collect_page_storage` | function | `gui/bui_fetch.c:722` | `void collect_page_storage(browser_window *w, const tab_page *page)` |
| `compute_page_js` | function | `gui/bui_fetch.c:646` | `int compute_page_js(const browser_window *w)` |
| `drop_repl_worker` | function | `gui/bui_fetch.c:782` | `void drop_repl_worker(browser_window *w)` |
| `ext_page_index` | function | `gui/bui_fetch.c:673` | `size_t ext_page_index(const browser_window *w, const char *url)` |
| `fetch_decode_image` | function | `gui/bui_fetch.c:311` | `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,     ...` |
| `fetch_decode_image_now` | function | `gui/bui_fetch.c:348` | `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch, ...` |
| `fetch_job_cancelled` | function | `gui/bui_fetch.c:54` | `static int fetch_job_cancelled(void *ctx)` |
| `fetch_job_free` | function | `gui/bui_fetch.c:21` | `void fetch_job_free(fetch_job *j)` |
| `fetch_job_phase` | function | `gui/bui_fetch.c:60` | `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total)` |
| `fetch_launch` | function | `gui/bui_fetch.c:282` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,                       ...` |
| `fetch_thread` | function | `gui/bui_fetch.c:68` | `static void *fetch_thread(void *arg)` |
| `fill_canvas_slot` | function | `gui/bui_fetch.c:414` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` |
| `fonts_drop` | function | `gui/bui_fetch.c:939` | `void fonts_drop(pgl_fonts *f)` |
| `fonts_from_page` | function | `gui/bui_fetch.c:981` | `void fonts_from_page(browser_window *w, const tab_page *page)` |
| `fonts_grow` | function | `gui/bui_fetch.c:971` | `void fonts_grow(browser_window *w)` |
| `fonts_launch` | function | `gui/bui_fetch.c:956` | `static int fonts_launch(browser_window *w, pgl_fonts *f)` |
| `fonts_sync` | function | `gui/bui_fetch.c:948` | `void fonts_sync(browser_window *w)` |
| `frame_image_ask` | function | `gui/bui_fetch.c:439` | `static void frame_image_ask(browser_window *w, const char *href)` |
| `gui_load_free` | function | `gui/bui_fetch.c:819` | `void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/bui_fetch.c:833` | `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top, int inl...` |
| `gui_seed_extensions` | function | `gui/bui_fetch.c:679` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)` |
| `gui_viewport_w` | function | `gui/bui_fetch.c:794` | `int gui_viewport_w(const browser_window *w)` |
| `identity_load` | function | `gui/bui_fetch.c:1344` | `void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/bui_fetch.c:452` | `void image_ask(browser_window *w, const char *href, int *state)` |
| `is_canvas_href` | function | `gui/bui_fetch.c:410` | `int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/bui_fetch.c:407` | `int is_frame_href(const char *href)` |
| `launch` | function | `gui/bui_fetch.c:209` | `static int launch(browser_window *w, const char *url, const sf_config *cfg,                      ...` |
| `live_close` | function | `gui/bui_fetch.c:733` | `static void live_close(page_live *l)` |
| `live_release` | function | `gui/bui_fetch.c:769` | `void live_release(page_live *l)` |
| `load_bg_images` | function | `gui/bui_fetch.c:616` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy)` |
| `load_images` | function | `gui/bui_fetch.c:466` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,             ...` |
| `memo_surface_free` | function | `gui/bui_fetch.c:310` | `void memo_surface_free(void *v)` |
| `nav_supersede` | function | `gui/bui_fetch.c:201` | `void nav_supersede(browser_window *w)` |
| `page_images` | function | `gui/bui_fetch.c:432` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/bui_fetch.c:640` | `int page_js_host_allowlisted(const browser_window *w)` |
| `page_store` | function | `gui/bui_fetch.c:700` | `static wst_db **page_store(browser_window *w, wst_area a, char *key, size_t cap)` |
| `page_wc` | function | `gui/bui_fetch.c:660` | `wc_caps page_wc(const browser_window *w)` |
| `panel_launch` | function | `gui/bui_fetch.c:911` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...` |
| `post_preview` | function | `gui/bui_fetch.c:1161` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `records` | function | `gui/bui_fetch.c:3` | `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "csp.h" #include...` |
| `render_current` | function | `gui/bui_fetch.c:1235` | `void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/bui_fetch.c:1145` | `void render_current_ex(browser_window *w, int allow_js_nav)` |
| `save_url_as` | function | `gui/bui_fetch.c:288` | `void save_url_as(browser_window *w, const char *url)` |
| `schedule_js_tick` | function | `gui/bui_fetch.c:808` | `void schedule_js_tick(browser_window *w, int next_ms)` |
| `seed_page_storage` | function | `gui/bui_fetch.c:710` | `void seed_page_storage(browser_window *w, tab *t, int trusted)` |
| `show_busy` | function | `gui/bui_fetch.c:1268` | `void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/bui_fetch.c:1277` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss,                          ...` |
| `show_images` | function | `gui/bui_fetch.c:1024` | `void show_images(browser_window *w)` |
| `stage_launch` | function | `gui/bui_fetch.c:903` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/bui_fetch.c:890` | `static void *stage_thread(void *arg)` |
| `storage_forget` | function | `gui/bui_fetch.c:1187` | `static void storage_forget(browser_window *w, fetch_job *j)` |
| `string` | function | `gui/bui_fetch.c:554` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `toggle` | function | `gui/bui_fetch.c:629` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `wc_derive` | function | `gui/bui_fetch.c:661` | `return wc_derive((wc_input)` |
| `window` | function | `gui/bui_fetch.c:847` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `FLD_CARET_W` | macro | `gui/bui_field.c:16` | `#define FLD_CARET_W` |
| `FLD_GUESS` | macro | `gui/bui_field.c:18` | `#define FLD_GUESS` |
| `FLD_MASK` | macro | `gui/bui_field.c:19` | `#define FLD_MASK` |
| `FLD_MASK_LEN` | macro | `gui/bui_field.c:20` | `#define FLD_MASK_LEN` |
| `FLD_SEL_ALPHA` | macro | `gui/bui_field.c:21` | `#define FLD_SEL_ALPHA` |
| `FLD_SLOP` | macro | `gui/bui_field.c:17` | `#define FLD_SLOP` |
| `_GNU_SOURCE` | macro | `gui/bui_field.c:6` | `#define _GNU_SOURCE` |
| `break_rows` | function | `gui/bui_field.c:80` | `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)` |
| `byte_at` | function | `gui/bui_field.c:136` | `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)` |
| `drag_to` | function | `gui/bui_field.c:508` | `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)` |
| `edited` | function | `gui/bui_field.c:368` | `static void edited(browser_window *w, ui_input_state *st, const char *what)` |
| `em_of` | function | `gui/bui_field.c:100` | `static double em_of(cairo_t *cr)` |
| `field_cut` | function | `gui/bui_field.c:390` | `void field_cut(browser_window *w)` |
| `field_focused` | function | `gui/bui_field.c:36` | `ui_input_state *field_focused(const browser_window *w)` |
| `field_key` | function | `gui/bui_field.c:440` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)` |
| `field_motion` | function | `gui/bui_field.c:547` | `int field_motion(browser_window *w, double x, double y)` |
| `field_paint` | function | `gui/bui_field.c:297` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...` |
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

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
