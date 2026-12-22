# API (page 2 of 25)
Previous: [API.md](API.md)

## gui/browser_ui_internal.h
Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`
- `set_rgb` (function) `gui/browser_ui_internal.h:121` `void set_rgb(cairo_t *cr, ui_rgb c);` -- /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THEME_DARK...
- `bui_paint_findbar` (function) `gui/browser_ui_internal.h:173` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function) `gui/browser_ui_internal.h:175` `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function) `gui/browser_ui_internal.h:177` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` -- const char        *text;        /* query size_t             len, cursor; int                focused; int...
- `bui_url_text_x` (function) `gui/browser_ui_internal.h:180` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_url_index_at` (function) `gui/browser_ui_internal.h:182` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_round_rect` (function) `gui/browser_ui_internal.h:184` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_paint_video_bar` (function) `gui/browser_ui_internal.h:189` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_site_panel` (function) `gui/browser_ui_internal.h:193` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_link_status` (function) `gui/browser_ui_internal.h:200` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` -- The status strip for the link under the pointer (spec/link_preview.md): bottom-left of the content area [left...
- `bui_link_status_flips` (function) `gui/browser_ui_internal.h:205` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` -- Whether the pointer sits over the strip's left placement `zone` (left, top, right) that the * last paint reported...
- `bui_paint_menu` (function) `gui/browser_ui_internal.h:220` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
- `area` (function) `gui/browser_ui_internal.h:225` `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`

## gui/bui_action.c
Depends on: `gui/bui_shared.h`
- `icon_free` (function) `gui/bui_action.c:20` `static void icon_free(void *p)`
- `keep` (function) `gui/bui_action.c:27` `static void keep(browser_window *w, const char *key, cairo_surface_t *s)` -- #define ICON_BYTES     ((size_t)8u << 20) #define ICON_FILE_MAX  ((size_t)1u << 20) #define ICON_KEY_MAX   2048u /*...
- `from_rgba` (function) `gui/bui_action.c:36` `static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih)` -- if (ic->s != NULL) cairo_surface_destroy(ic->s); free(ic); } /* Takes s. static void keep(browser_window *w, const...
- `no_fetch` (function) `gui/bui_action.c:53` `static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body...` -- unsigned char *d = cairo_image_surface_get_data(s); int st = cairo_image_surface_get_stride(s); for (int y = 0; y <...
- `no_ctx` (function) `gui/bui_action.c:59` `static void no_ctx(void *ctx)`
- `data_url_of` (function) `gui/bui_action.c:61` `static char *data_url_of(const uint8_t *b, size_t n)`
- `icon_of` (function) `gui/bui_action.c:82` `static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v)` -- memcpy(p, head, h); p += h; for (size_t i = 0; i < n; i += 3) { uint32_t v = (uint32_t)b[i] << 16 | (i + 1 < n ?
- `ext_icon_land` (function) `gui/bui_action.c:109` `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)`
- `ext_icons_free` (function) `gui/bui_action.c:115` `void ext_icons_free(browser_window *w)`
- `ext_action_fill` (function) `gui/bui_action.c:122` `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)`
- `ext_action_tip` (function) `gui/bui_action.c:135` `int ext_action_tip(browser_window *w, lp_preview *p)`

## gui/bui_bfc.c
Depends on: `gui/bui_shared.h`
- `reroot_run` (function) `gui/bui_bfc.c:13` `static void reroot_run(rd_block *b, int key, int fbx)` -- One run of the view: the founder's float is gone (it is the root), and a run whose founder sits * inside another...
- `name_outer_founders` (function) `gui/bui_bfc.c:31` `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` -- Names every nested run's outermost founder inside the view, from the box tree: the wire carries * only the innermost...
- `drop_founder_clear` (function) `gui/bui_bfc.c:57` `static void drop_founder_clear(rd_block *blk, size_t n)` -- page_view stamps an element's `clear` on every run below it: one that all the founder's own runs * share is the...
- `settle_atom_runs` (function) `gui/bui_bfc.c:71` `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` -- vertical-align places the atom on ITS line, not its text inside it: page_view stamps it on the atom's own runs...
- `original_run` (function) `gui/bui_bfc.c:86` `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
          ...`
- `absorb` (function) `gui/bui_bfc.c:92` `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
 ...` -- id = d->parent_id; } if (id != atom) continue; blk[k].box_mt = blk[k].box_mb = 0; blk[k].box_mt_pct =...
- `adopt_text_bufs` (function) `gui/bui_bfc.c:128` `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` -- Takes over the text buffers the fragments of Ls point into.
- `blank_gap_run` (function) `gui/bui_bfc.c:143` `int blank_gap_run(const rd_block *b)`
- `float_gap_end` (function) `gui/bui_bfc.c:152` `size_t float_gap_end(const rd_doc *doc, size_t k)`
- `float_founder_box` (function) `gui/bui_bfc.c:164` `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
- `layout_bfc` (function) `gui/bui_bfc.c:181` `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
- `lift_line` (function) `gui/bui_bfc.c:227` `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` -- The fragments of a line are contiguous: what is laid out while one is open goes before them. * Takes the open line's...
- `lower_line` (function) `gui/bui_bfc.c:236` `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
- `float_beside_line` (function) `gui/bui_bfc.c:250` `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `unopened_atom` (function) `gui/bui_bfc.c:307` `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` -- for (size_t k = s->line_first; k < L->nfrag; ++k) L->frags[k].x += push; for (int k = 0; k < s->n_ibx; ++k)...
- `last_baseline` (function) `gui/bui_bfc.c:336` `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` -- static size_t atom_runs_end(const rd_doc *doc, size_t i, int atom, int *breaks) { const rd_block *b = rd_at(doc, i)...
- `flow_line_atom` (function) `gui/bui_bfc.c:344` `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `place_line_atom` (function) `gui/bui_bfc.c:447` `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`

## gui/bui_border.c
Depends on: `gui/bui_shared.h`
- `border_default_color` (function) `gui/bui_border.c:9` `int border_default_color(const ui_theme *th)`
- `bevel_shade` (function) `gui/bui_border.c:20` `static int bevel_shade(int col, int dark)` -- The shade of one side of a 3D border, as Gecko paints it: the author's colour and two thirds of it on * the shadowed...
- `set_bevel` (function) `gui/bui_border.c:28` `static void set_bevel(cairo_t *cr, int col, int dark)`
- `side_color` (function) `gui/bui_border.c:31` `static int side_color(int style, int col, int k, const ui_theme *th)` -- The shade of one side of a 3D border, as Gecko paints it: the author's colour and two thirds of it on * the shadowed...
- `paint_box_borders` (function) `gui/bui_border.c:107` `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
   ...`
- `cairo_set_dash` (function) `gui/bui_border.c:139` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:142` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:188` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:191` `cairo_set_dash(cr, (double[])`

## gui/bui_boxes.c
Depends on: `gui/bui_shared.h`
- `multicol_fragment` (function) `gui/bui_boxes.c:10` `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
- `box_line_visible` (function) `gui/bui_boxes.c:13` `int box_line_visible(int style)`
- `col_spend_free_space` (function) `gui/bui_boxes.c:16` `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
- `close_top_box` (function) `gui/bui_boxes.c:69` `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
- `two` (function) `gui/bui_boxes.c:83` `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
- `wins` (function) `gui/bui_boxes.c:118` `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
- `rc_box_context` (function) `gui/bui_boxes.c:250` `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...` -- Content rect (left, width) the current run/box is laid out in: the innermost open * box's, or the page content box...
- `box_margin_top` (function) `gui/bui_boxes.c:277` `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `box_margin_bottom` (function) `gui/bui_boxes.c:284` `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `open_box_definite_h` (function) `gui/bui_boxes.c:294` `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` -- The content height of an open box when it does not depend on its content (CSS 2.1 10.5): a fixed one -- declared, or...
- `collapse_into_parent` (function) `gui/bui_boxes.c:308` `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` -- The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no border or padding...
- `children` (function) `gui/bui_boxes.c:330` `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
- `behind` (function) `gui/bui_boxes.c:339` `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
- `column` (function) `gui/bui_boxes.c:618` `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
- `box_path_has` (function) `gui/bui_boxes.c:712` `int box_path_has(const rd_doc *doc, int block_id, int want)` -- Reconciles the open-box stack so it equals block b's box path (root..b->block_id), derived from the box-def...
- `columns` (function) `gui/bui_boxes.c:726` `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
- `float_item_stop` (function) `gui/bui_boxes.c:751` `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` -- The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it)...
- `nested_stop` (function) `gui/bui_boxes.c:778` `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` -- The cut for a nested flow's reconcile: the caller's stop box, or -- when the * enclosing state already holds a...
- `table_box_shrink_width` (function) `gui/bui_boxes.c:789` `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...` -- The used width of an auto-width table whose own box is `box`: its solved columns, the spacing between them and the...
- `run_out_of_flow_below` (function) `gui/bui_boxes.c:840` `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` -- Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such * content sizes its own...
- `outer_cont_below` (function) `gui/bui_boxes.c:853` `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` -- The outermost block-level flex/grid container run bk belongs to whose box lies strictly inside box_id, or -1: such a...
- `shrink_text_w` (function) `gui/bui_boxes.c:871` `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...` -- for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <= PV_CONT_DEPTH; ++n) { const pv_cont_def *cd =...
- `box_shrink_width` (function) `gui/bui_boxes.c:892` `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
- `atom_edges` (function) `gui/bui_boxes.c:957` `double atom_edges(const pv_box_def *d, double cb_w)`
- `atom_outer_width` (function) `gui/bui_boxes.c:962` `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
- `inside_atom` (function) `gui/bui_boxes.c:976` `static int inside_atom(const rc_state *s)` -- double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...
- `reconcile_boxes_below` (function) `gui/bui_boxes.c:982` `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
- `picture` (function) `gui/bui_boxes.c:989` `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
- `treatment` (function) `gui/bui_boxes.c:1059` `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
- `it` (function) `gui/bui_boxes.c:1150` `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
- `reconcile_nested_run` (function) `gui/bui_boxes.c:1186` `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...` -- reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line * inside an...
- `reconcile_boxes` (function) `gui/bui_boxes.c:1197` `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`

## gui/bui_caption.c
Depends on: `gui/bui_shared.h`
- `caption_note` (function) `gui/bui_caption.c:9` `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)`
- `caption_place` (function) `gui/bui_caption.c:20` `void caption_place(rc_layout *L, const rc_open_box *tbl)`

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
- `set_argb` (function) `gui/bui_chrome.c:475` `static void set_argb(cairo_t *cr, unsigned c)`
- `paint_badge` (function) `gui/bui_chrome.c:480` `static void paint_badge(cairo_t *cr, chl_rect r, const char *text, unsigned bg, unsigned fg)` -- } set_rgba(cr, v->th->chrome_text, enabled ?
- `paint_icon` (function) `gui/bui_chrome.c:511` `static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha)` -- if (bw > r.w) bw = r.w; double x = r.x + r.w - bw, y = r.y + r.h - BUI_ACT_BADGE; set_argb(cr, bg)...
- `paint_letter` (function) `gui/bui_chrome.c:525` `static void paint_letter(cairo_t *cr, const bui_chrome_view *v, chl_rect r, const char *nm, doubl...` -- static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha) { double w =...
- `paint_action` (function) `gui/bui_chrome.c:542` `static void paint_action(cairo_t *cr, const bui_chrome_view *v, int i)` -- set_rgba(cr, v->th->chrome_text, alpha); cairo_set_line_width(cr, 1.5); cairo_new_sub_path(cr); cairo_arc(cr...
- `paint_toolbar` (function) `gui/bui_chrome.c:558` `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
- `tab_title` (function) `gui/bui_chrome.c:578` `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...` -- round_button(cr, v, l->back, CHL_PART_BACK, v->can_back); icon_arrow(cr, rcx(l->back), rcy(l->back), 1)...
- `icon_side_chevron` (function) `gui/bui_chrome.c:610` `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` -- double f0 = x1 - BUI_TAB_FADE; if (f0 < x0) f0 = x0; cairo_pattern_t *fade = cairo_pattern_create_linear(f0, 0.0...
- `paint_tabstrip` (function) `gui/bui_chrome.c:643` `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
- `bui_paint_chrome` (function) `gui/bui_chrome.c:737` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
- `paint_find_field` (function) `gui/bui_chrome.c:754` `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
- `find_button` (function) `gui/bui_chrome.c:803` `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
- `icon_chevron` (function) `gui/bui_chrome.c:815` `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` -- } static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part, int enabled) { if...
- `bui_paint_findbar` (function) `gui/bui_chrome.c:823` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
- `mix_rgb` (function) `gui/bui_chrome.c:876` `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` -- set_rgb(cr, v->total == 0 ? v->th->id_bad : v->th->chrome_text); cairo_move_to(cr, f->count.x, rcy(f->count) +...
- `tone_rgb` (function) `gui/bui_chrome.c:884` `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
- `text_in` (function) `gui/bui_chrome.c:895` `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...` -- return c; } static ui_rgb tone_rgb(const ui_theme *th, sp_tone t) { switch (t) { case SP_TONE_GOOD: return...
- `bui_paint_site_panel` (function) `gui/bui_chrome.c:906` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
- `bui_paint_video_bar` (function) `gui/bui_chrome.c:994` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
- `bui_link_status_flips` (function) `gui/bui_chrome.c:1053` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
- `bui_paint_link_status` (function) `gui/bui_chrome.c:1057` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
 ...`

## gui/bui_clamp.c
Depends on: `gui/bui_shared.h`
- `stack` (function) `gui/bui_clamp.c:6` `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#in...`
- `clamp_lines` (function) `gui/bui_clamp.c:55` `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)`
- `drop_rows_past` (function) `gui/bui_clamp.c:80` `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` -- Drops the rows from row0 and the boxes from box0 that start at or past `bottom`: the scrolled-out part of a...

## gui/bui_container.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `TABLE` (function) `gui/bui_container.c:13` `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
- `block_is_oof` (function) `gui/bui_container.c:25` `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` -- True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2 positions it separately, so the...
- `item_vmargins` (function) `gui/bui_container.c:109` `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...` -- A flex/grid item's vertical margins: its root box's own (author, else the UA sheet's for its element).
- `container_inner_h` (function) `gui/bui_container.c:132` `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` -- A flex/grid container's definite inner (content-box) height: a declared height, or a min-height floor, of its OWN box.
- `container_fixed_h` (function) `gui/bui_container.c:139` `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...` -- The content height the container's own box holds its content to: the declared one, or the * max-height that content...
- `grow_item_sizes` (function) `gui/bui_container.c:152` `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)` -- max-height that content passes; 0 = none. static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv...
- `box_inner_h` (function) `gui/bui_container.c:167` `static double box_inner_h(const pv_box_def *cbd, double content_w)` -- int bb = d != NULL && d->box_sizing == CSS_BOXS_BORDER; gi->edge = edge; gi->basis = gi->min = -1.0; if (basis >= 0)...
- `cont_next_item` (function) `gui/bui_container.c:200` `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` -- The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.
- `table_item_slot` (function) `gui/bui_container.c:217` `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` -- The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not * stamped).
- `cell_declared` (function) `gui/bui_container.c:231` `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)` -- The declared width of a cell's box in solver terms: px of its margin box, or per-mille of the * table.
- `table_solve_fixed` (function) `gui/bui_container.c:247` `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...` -- cell->decl_w = -1.0; if (bd == NULL) return 0; /* A px width only: a percentage of a width still being solved is...
- `table_solve` (function) `gui/bui_container.c:278` `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).
- `row` (function) `gui/bui_container.c:374` `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...`
- `grid_item_sizes` (function) `gui/bui_container.c:406` `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...` -- Lays out a table: solves its columns ONCE over every cell, then hands its rows to the grid engine in chunks that fit...
- `layout_table` (function) `gui/bui_container.c:420` `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                    ...`
- `layout_container` (function) `gui/bui_container.c:540` `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
- `axis` (function) `gui/bui_container.c:696` `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
- `struct` (function) `gui/bui_container.c:909` `* struct (0 = auto);`
- `descriptor` (function) `gui/bui_container.c:918` `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
- `builds` (function) `gui/bui_container.c:1135` `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
- `flow` (function) `gui/bui_container.c:1243` `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
- `own` (function) `gui/bui_container.c:1286` `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
- `box` (function) `gui/bui_container.c:1351` `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
- `items` (function) `gui/bui_container.c:1387` `* items (Flexbox 4.2);`
- `container_inner_h` (function) `gui/bui_container.c:1552` `container_inner_h(doc, ncd, content_w) <= 0.0)`
- `grow_record` (function) `gui/bui_container.c:1664` `grow_record(L, &(rc_grow_cont)`

## gui/bui_control.c
Depends on: `gui/bui_shared.h`
- `input_box_width` (function) `gui/bui_control.c:11` `double input_box_width(double content_w)` -- bui_control -- native form controls: their font, sizes and painting.
- `input_field_width` (function) `gui/bui_control.c:32` `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
               ...` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `field_chars_width` (function) `gui/bui_control.c:41` `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- The content width of a text field: its characters (20 unless size/cols says otherwise) at the * font's average...
- `field_text_height` (function) `gui/bui_control.c:56` `double field_text_height(const rd_block *b, double line_h)` -- double cols = (b->ctl_cols > 0) ?
- `control_pad` (function) `gui/bui_control.c:62` `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` -- double avg = (b->font_family == CSS_FF_SERIF) ?
- `select_box_width` (function) `gui/bui_control.c:69` `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` -- /* The height of a field's text: one line, or the rows of a textarea. line_h is its font's. double...
- `control_font` (function) `gui/bui_control.c:86` `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- Selects the font a native control's text is drawn in: the UA control font unless the author's cascade reached the...
- `button_label` (function) `gui/bui_control.c:97` `static const char *button_label(const rd_block *b)` -- A button's label is what page_view resolved from the markup (HTML 4.10.5.1.18-21), never * an engine string: an...
- `button_box_width` (function) `gui/bui_control.c:102` `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...` -- A button's label is what page_view resolved from the markup (HTML 4.10.5.1.18-21), never * an engine string: an...
- `control_atom_box` (function) `gui/bui_control.c:113` `int control_atom_box(const rd_doc *doc, const rd_block *b)` -- The box of an author-styled control: an inline-block atom of its line, like the native one * (HTML Rendering 15.5)...
- `control_content_width` (function) `gui/bui_control.c:123` `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` -- The max-content width of a control's content: what a line, a shrink-to-fit box and a flex * item reserve for it.
- `control_atom_width` (function) `gui/bui_control.c:147` `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...` -- return select_box_width(cr, th, b, avail_w); case PV_IN_COLOR: return UI_COLOR_H; case PV_IN_TEXT: case...
- `paint_tick` (function) `gui/bui_control.c:159` `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...` -- A checkbox or radio of UI_TICK_SIZE at (x, y), the native theme of Firefox: a white face with a * one-pixel border...
- `paint_button_face` (function) `gui/bui_control.c:198` `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
         ...` -- Firefox's UA face for a non-native button -- the same values PV_UA_CSS gives <button> -- * unless the user forced...
- `set_rgb` (function) `gui/bui_control.c:243` `else set_rgb(cr, (ui_rgb)`
- `set_rgb` (function) `gui/bui_control.c:296` `else set_rgb(cr, (ui_rgb)`
- `field_paint` (function) `gui/bui_control.c:534` `field_paint(cr, w, b, focused, author_face,
                (field_box)`

## gui/bui_defer.c
Depends on: `gui/bui_shared.h`
- `block_in_table_caption` (function) `gui/bui_defer.c:16` `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` -- True when a block sits inside a `display: table-caption` box.
- `defer_key_block` (function) `gui/bui_defer.c:31` `int defer_key_block(const rd_block *bk)` -- The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).
- `defer_split` (function) `gui/bui_defer.c:63` `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       ...`
- `beside` (function) `gui/bui_defer.c:172` `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
- `defer_append` (function) `gui/bui_defer.c:218` `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
- `float_founder_edges` (function) `gui/bui_defer.c:282` `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` -- The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER...
- `float_content_w` (function) `gui/bui_defer.c:303` `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)` -- The border-box width a floated element declares, 0 when it declares none: a content-box width leaves * its own...
- `runs_take_room` (function) `gui/bui_defer.c:310` `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` -- Whether runs [k, e) hold anything that takes room on a line (a clearfix `::before` of * `content:" "` does not).
- `defer_col_shrink_w` (function) `gui/bui_defer.c:324` `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Shrink-to-fit width of an outer float that holds floats (a `ul{float:right}` of `li{float:left}` items, `Login <ul...
- `run_width_in_float` (function) `gui/bui_defer.c:371` `int run_width_in_float(const rd_doc *doc, const rd_block *b)` -- Whether the declared width a float's run carries was declared inside the float: the run inherits the nearest one...
- `box_floats` (function) `gui/bui_defer.c:396` `static int box_floats(const rd_doc *doc, int bid)`
- `defer_flush` (function) `gui/bui_defer.c:436` `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...` -- Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked...
- `width` (function) `gui/bui_defer.c:466` `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
- `x` (function) `gui/bui_defer.c:518` `* reported x is already the BORDER x (the §7c.2 rule);`

## gui/bui_docflow.c
Depends on: `gui/bui_shared.h`
- `count` (function) `gui/bui_docflow.c:17` `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
- `approximation` (function) `gui/bui_docflow.c:39` `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
- `it` (function) `gui/bui_docflow.c:197` `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
- `margin` (function) `gui/bui_docflow.c:245` `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
- `page` (function) `gui/bui_docflow.c:299` `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
- `position_doc` (function) `gui/bui_docflow.c:315` `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
- `position_boxes` (function) `gui/bui_docflow.c:333` `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
- `one` (function) `gui/bui_docflow.c:428` `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
- `defer_root_of` (function) `gui/bui_docflow.c:529` `int defer_root_of(const rc_layout *L, int bid)` -- An in-flow positioned subtree that follows an out-of-flow box in the tree paints * above it (CSS 2.1 App E step 8)...
- `defer_wants` (function) `gui/bui_docflow.c:537` `int defer_wants(const rc_layout *L, int bid, int only_root)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `blit_image_box` (function) `gui/bui_docflow.c:546` `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...` -- Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.
- `paint_image_row` (function) `gui/bui_docflow.c:645` `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`

## gui/bui_events.c
Depends on: `gui/bui_shared.h`
- `ensure_download_dir` (function) `gui/bui_events.c:19` `static int ensure_download_dir(char *out, size_t outsz)` -- Builds ~/Downloads/freedom into out and creates both levels (best effort; an existing directory is fine).
- `write_file_atomic` (function) `gui/bui_events.c:34` `static int write_file_atomic(const char *path, const void *bytes, size_t len)` -- Writes len bytes to path with 0600 perms via a temp file + atomic rename (the disk_store convention): a crash...
- `save_download` (function) `gui/bui_events.c:56` `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...` -- Saves a fetched resource to ~/Downloads/freedom instead of rendering it.
- `save_current_page` (function) `gui/bui_events.c:89` `void save_current_page(browser_window *w)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `adopt_document` (function) `gui/bui_events.c:105` `static void adopt_document(browser_window *w, fetch_job *j)` -- browser_set_status(&w->bs, "Nothing to save.", now_ms()); redraw(w); return; } const char *url = (w->cur_top !=...
- `show_preview` (function) `gui/bui_events.c:126` `static void show_preview(browser_window *w, fetch_job *j)` -- j->html = NULL; /* ownership moves into the page cache if (html == NULL) { html = strdup(""); len = 0; } /* Image...
- `preview_drop` (function) `gui/bui_events.c:140` `void preview_drop(browser_window *w)`
- `preview_step` (function) `gui/bui_events.c:146` `int preview_step(browser_window *w, uint64_t now)` -- rd_doc *doc = NULL; if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w...
- `ext_navigation_stopped` (function) `gui/bui_events.c:181` `static void ext_navigation_stopped(browser_window *w, fetch_job *j)` -- An extension's webRequest cancelled the document or sends the tab elsewhere: to an https address, * judged as any...
- `deliver_fetch_result` (function) `gui/bui_events.c:214` `void deliver_fetch_result(browser_window *w, fetch_job *j)`
- `it` (function) `gui/bui_events.c:310` `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
- `save_deliver` (function) `gui/bui_events.c:315` `static int save_deliver(browser_window *w, const fetch_job *j)` -- The document is in; its scripts run on another thread and the page on screen stays alive until * the new one can...
- `drain_fetch_results` (function) `gui/bui_events.c:332` `void drain_fetch_results(browser_window *w)` -- Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are...
- `toggle_choice` (function) `gui/bui_events.c:380` `void toggle_choice(browser_window *w, const rd_block *ctl)`
- `submit_form_now` (function) `gui/bui_events.c:413` `void submit_form_now(browser_window *w, const rd_block *rep)`
- `toggle_reader` (function) `gui/bui_events.c:480` `void toggle_reader(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `reopen_closed_tab` (function) `gui/bui_events.c:491` `void reopen_closed_tab(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `open_site_panel` (function) `gui/bui_events.c:498` `void open_site_panel(browser_window *w)` -- ? "Distraction-free mode ON (boilerplate and author styles hidden)." : "Distraction-free mode OFF.", now_ms())...
- `menu_checked_bits` (function) `gui/bui_events.c:506` `static unsigned menu_checked_bits(const browser_window *w)` -- char u[BROWSER_URL_MAX]; if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u); else...
- `menu_activate` (function) `gui/bui_events.c:518` `void menu_activate(browser_window *w, int row, am_part part)` -- Runs a row of the application menu (spec/app_menu.md).
- `draw_menu` (function) `gui/bui_events.c:548` `static void draw_menu(cairo_t *cr, browser_window *w)` -- case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break; case AM_FIND:          fip_open_bar(w); break...
- `draw_hover_url` (function) `gui/bui_events.c:566` `static double draw_hover_url(cairo_t *cr, browser_window *w)` -- Persistent bottom strip showing where a click on the link under the pointer goes: the destination ln_resolve decides...
- `draw_toast` (function) `gui/bui_events.c:578` `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` -- Draws the transient status toast (a banner near the bottom of the window), * raised by bottom_offset so it stacks...
- `page_identity` (function) `gui/bui_events.c:604` `static chl_identity page_identity(const browser_window *w)` -- double bh = fe.height + 2.0 * UI_TOAST_PAD; double bw = te.width + 2.0 * UI_TOAST_PAD; double bx = 2.0 * UI_MARGIN...
- `site_panel_now` (function) `gui/bui_events.c:610` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` -- The site identity panel for the page on screen and where it sits (spec/site_panel.md). * Built from live state every...
- `draw_site_panel` (function) `gui/bui_events.c:630` `static void draw_site_panel(cairo_t *cr, browser_window *w)`
- `site_panel_act` (function) `gui/bui_events.c:638` `void site_panel_act(browser_window *w, sp_action a)` -- && he_make_line(host, line, sizeof line) == HE_OK; if (sp_build(&f, p) != SP_OK) return 0; chl_layout l =...
- `chrome_view_fill` (function) `gui/bui_events.c:645` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...` -- if (!w->site_panel_open) return; sp_panel p; sp_geom g; if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr...
- `paint_chrome` (function) `gui/bui_events.c:678` `static void paint_chrome(cairo_t *cr, browser_window *w)`
- `draw_omnibox` (function) `gui/bui_events.c:690` `static void draw_omnibox(cairo_t *cr, browser_window *w)` -- Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL bar, drawn as an overlay (on top...
- `draw_findbar` (function) `gui/bui_events.c:725` `static void draw_findbar(cairo_t *cr, browser_window *w)` -- double ry = top + UI_OMNI_ROW_H * (double)i; if (i == w->omni_sel) { set_rgb(cr, th->btn_hover_bg)...
- `paint` (function) `gui/bui_events.c:740` `static void paint(browser_window *w)`
- `redraw` (function) `gui/bui_events.c:852` `void redraw(browser_window *w)`
- `wm_base_ping` (function) `gui/bui_events.c:906` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/bui_events.c:912` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/bui_events.c:920` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `resizes` (function) `gui/bui_events.c:928` `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
- `wl_array_for_each` (function) `gui/bui_events.c:936` `wl_array_for_each(st, states)`
- `toplevel_close` (function) `gui/bui_events.c:942` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/bui_events.c:951` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`

## gui/bui_export.c
Depends on: `gui/bui_shared.h`
- `write_doc_pdf` (function) `gui/bui_export.c:26` `static long write_doc_pdf(browser_window *w, const char *path)` -- Writes the window's current laid-out document to a vector PDF at `path`, paginated to US Letter.
- `export_pdf` (function) `gui/bui_export.c:140` `void export_pdf(browser_window *w)`
- `ui_persisted_prefs` (function) `gui/bui_export.c:178` `int ui_persisted_prefs(prefs_state *out)`
- `ui_render_viewport_w` (function) `gui/bui_export.c:189` `int ui_render_viewport_w(void)`
- `first` (function) `gui/bui_export.c:193` `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
- `paint_png_inflow` (function) `gui/bui_export.c:195` `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): -1 = everything that is not...
- `paint_png_deferred` (function) `gui/bui_export.c:242` `static void paint_png_deferred(void *ctx, int root)`
- `paint_doc_layout` (function) `gui/bui_export.c:274` `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
 ...` -- double cw = page_w - 2.0 * png_margin - ((w->doc != NULL) ?
- `paint_doc_surface` (function) `gui/bui_export.c:307` `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
- `write_doc_png` (function) `gui/bui_export.c:363` `static long write_doc_png(browser_window *w, const char *path)`
- `render_frame_surface` (function) `gui/bui_export.c:375` `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...` -- Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at * that width from the...
- `live_frame_view` (function) `gui/bui_export.c:430` `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...` -- The live frame document a freedom-frame: block names (NULL when none is loaded): its src * resolves against the top...
- `frame_view_size` (function) `gui/bui_export.c:446` `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` -- The viewport of the live frame in block b: the box it was last painted in, or the size it * declares before that.
- `blit_frame_box` (function) `gui/bui_export.c:457` `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` -- Blits a live frame over its box dw x dh; a box of another size than its picture asks for a new * one at that size on...
- `fill_frame_slot` (function) `gui/bui_export.c:474` `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
- `refresh_canvas_slots` (function) `gui/bui_export.c:502` `void refresh_canvas_slots(browser_window *w)`
- `ensure_image_slots` (function) `gui/bui_export.c:520` `static int ensure_image_slots(browser_window *w)` -- The document changed after the load that sized w->images: a script inserted an image, or a live frame was marked by...
- `ensure_bg_slots` (function) `gui/bui_export.c:550` `static void ensure_bg_slots(browser_window *w)` -- The same for CSS backgrounds: a class a script set can name an image nothing asked for yet.
- `image_fill` (function) `gui/bui_export.c:581` `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...` -- ui_bg_image *g = (ui_bg_image *)realloc(w->bg_images, (w->bg_image_count + 1) * sizeof *g); if (g == NULL) return...
- `frame_image_land` (function) `gui/bui_export.c:607` `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` -- if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue; bg[i].deferred = IMG_SETTLED; if (surf...
- `images_land` (function) `gui/bui_export.c:619` `void images_land(browser_window *w)` -- /* Keeps an image a frame of this page is waiting for.
- `repaint_frames_of` (function) `gui/bui_export.c:646` `void repaint_frames_of(browser_window *w, const void *engine)` -- tab_ctx *c = &w->tab_slots[i]; if (i == w->active_tab || c->live.imgs == NULL || il_uid(c->live.imgs) != r->uid)...
- `refresh_frame_images` (function) `gui/bui_export.c:659` `void refresh_frame_images(browser_window *w)`
- `export_png` (function) `gui/bui_export.c:676` `void export_png(browser_window *w)`
- `caller` (function) `gui/bui_export.c:710` `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
- `ui_render_png` (function) `gui/bui_export.c:733` `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` -- Headless PNG export (no Wayland; see include/ui.h).
- `origin` (function) `gui/bui_export.c:789` `* top_url is the page origin (https or file://);`
- `render_doc_images` (function) `gui/bui_export.c:793` `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...` -- Headless PNG/PDF export WITH image decoding (see include/ui.h).
- `ui_render_png_images` (function) `gui/bui_export.c:826` `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_png_frames` (function) `gui/bui_export.c:832` `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_pdf_images` (function) `gui/bui_export.c:838` `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `print_layout` (function) `gui/bui_export.c:854` `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` -- Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the...
- `in` (function) `gui/bui_export.c:859` `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
- `ui_dump_layout` (function) `gui/bui_export.c:899` `ui_status ui_dump_layout(const rd_doc *doc)`

## gui/bui_ext.c
Depends on: `gui/bui_shared.h`, `include/ext_persist.h`
- `storage_restore` (function) `gui/bui_ext.c:16` `static void storage_restore(browser_window *w, size_t i)` -- storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b).
- `ext_storage_flush` (function) `gui/bui_ext.c:30` `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
- `ext_bg_start` (function) `gui/bui_ext.c:48` `void ext_bg_start(browser_window *w)`
- `ext_bg_stop` (function) `gui/bui_ext.c:84` `void ext_bg_stop(browser_window *w)`
- `inject_answer` (function) `gui/bui_ext.c:101` `static void inject_answer(browser_window *w, xj_done *d)` -- ext_icons_free(w); xh_group_free(w->xhosts); w->xhosts = NULL; free(w->xmr); w->xmr = NULL; xj_free(w->xinj)...
- `inject_gone` (function) `gui/bui_ext.c:111` `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` -- static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len); /* A finished...
- `ext_inject_drop` (function) `gui/bui_ext.c:162` `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)` -- Delivery (win_drain): the tab may have navigated since the call was checked.
- `ext_inject_lost` (function) `gui/bui_ext.c:171` `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` -- Delivery (win_drain): the tab may have navigated since the call was checked.
- `trace` (function) `gui/bui_ext.c:179` `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)` -- if (ext >= 0 && ext <= 0xffff && xa_may_inject(w->xapi, (uint16_t)ext, uid)) return 0; ext_inject_lost(w, uid, d...
- `post_own_pages` (function) `gui/bui_ext.c:185` `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)` -- void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len) { uint64_t id = 0; if (d == NULL ||...
- `ext_tabs_sync` (function) `gui/bui_ext.c:200` `void ext_tabs_sync(browser_window *w)` -- The window's tabs as the extensions see them, and what changed since the last look as events *...
- `ext_action_clicked` (function) `gui/bui_ext.c:234` `void ext_action_clicked(browser_window *w, size_t ext)`
- `ext_menu_clicked` (function) `gui/bui_ext.c:243` `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)`
- `is_tabs_call` (function) `gui/bui_ext.c:256` `static int is_tabs_call(const char *d, size_t len)` -- void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c) { if (w->xapi == NULL || ext >...
- `tab_action` (function) `gui/bui_ext.c:281` `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` -- tabs.reload/update/create/remove, runtime.openOptionsPage (spec/ext_pages.md 8): queued for the loop, never run...
- `deliver` (function) `gui/bui_ext.c:361` `static void deliver(browser_window *w, xm_delivery *d)` -- Hands one delivery to its end: a window through the cross-window queue (it may be parked or a * frame), a background...
- `notices` (function) `gui/bui_ext.c:375` `static void notices(browser_window *w, const xm_req *g, size_t n)`
- `ext_route_page` (function) `gui/bui_ext.c:382` `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
- `ext_from_bg` (function) `gui/bui_ext.c:409` `void ext_from_bg(browser_window *w)`
- `ext_grant_active` (function) `gui/bui_ext.c:431` `void ext_grant_active(browser_window *w, size_t ext)`
- `ext_window_gone` (function) `gui/bui_ext.c:438` `void ext_window_gone(browser_window *w, uint32_t uid)`

## gui/bui_fetch.c
Depends on: `gui/bui_shared.h`
- `records` (function) `gui/bui_fetch.c:3` `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
- `fetch_job_free` (function) `gui/bui_fetch.c:19` `void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function) `gui/bui_fetch.c:49` `static int fetch_job_cancelled(void *ctx)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_thread` (function) `gui/bui_fetch.c:57` `static void *fetch_thread(void *arg)` -- Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the event loop.
- `nav_supersede` (function) `gui/bui_fetch.c:180` `void nav_supersede(browser_window *w)` -- Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its result is dropped)...
- `launch` (function) `gui/bui_fetch.c:188` `static int launch(browser_window *w, const char *url, const sf_config *cfg,
                     ...` -- Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
- `fetch_launch` (function) `gui/bui_fetch.c:255` `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
- `save_url_as` (function) `gui/bui_fetch.c:261` `void save_url_as(browser_window *w, const char *url)`
- `memo_surface_free` (function) `gui/bui_fetch.c:271` `void memo_surface_free(void *v)`
- `fetch_decode_image` (function) `gui/bui_fetch.c:272` `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
- `fetch_decode_image_now` (function) `gui/bui_fetch.c:309` `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
- `is_frame_href` (function) `gui/bui_fetch.c:368` `int is_frame_href(const char *href)` -- A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its "image" is a...
- `is_canvas_href` (function) `gui/bui_fetch.c:371` `int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function) `gui/bui_fetch.c:375` `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` -- A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no decode.
- `page_images` (function) `gui/bui_fetch.c:393` `static il_loader *page_images(browser_window *w)`
- `frame_image_ask` (function) `gui/bui_fetch.c:400` `static void frame_image_ask(browser_window *w, const char *href)` -- memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u)...
- `image_ask` (function) `gui/bui_fetch.c:413` `void image_ask(browser_window *w, const char *href, int *state)` -- Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.
- `load_images` (function) `gui/bui_fetch.c:427` `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
- `string` (function) `gui/bui_fetch.c:515` `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
- `toggle` (function) `gui/bui_fetch.c:578` `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
- `page_js_host_allowlisted` (function) `gui/bui_fetch.c:589` `int page_js_host_allowlisted(const browser_window *w)` -- Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host...
- `compute_page_js` (function) `gui/bui_fetch.c:595` `int compute_page_js(const browser_window *w)`
- `page_wc` (function) `gui/bui_fetch.c:609` `wc_caps page_wc(const browser_window *w)` -- The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, * or an extension's own page.
- `wc_derive` (function) `gui/bui_fetch.c:610` `return wc_derive((wc_input)`
- `ext_page_index` (function) `gui/bui_fetch.c:622` `size_t ext_page_index(const browser_window *w, const char *url)`
- `gui_seed_extensions` (function) `gui/bui_fetch.c:628` `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)`
- `seed_session_cookies` (function) `gui/bui_fetch.c:639` `void seed_session_cookies(tab *t, int trusted, const char *url)` -- Seeds document.cookie for the next load from the ephemeral network jar (trusted host * only); reset to none...
- `seed_local_storage` (function) `gui/bui_fetch.c:663` `void seed_local_storage(browser_window *w, tab *t, int trusted)` -- Seeds the next load's localStorage from the window's in-memory store (trusted host * only; cleared otherwise so a...
- `collect_local_storage` (function) `gui/bui_fetch.c:678` `void collect_local_storage(browser_window *w, const tab_page *page)` -- Takes the page's changed localStorage (already validated by the tab reader) into * the window's store.
- `foldback_session_cookies` (function) `gui/bui_fetch.c:688` `static void foldback_session_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network jar * one pair at a time, so JS-set...
- `live_close` (function) `gui/bui_fetch.c:703` `static void live_close(page_live *l)`
- `live_release` (function) `gui/bui_fetch.c:736` `void live_release(page_live *l)` -- l->imgs = NULL; l->imgs_pending = 0; gui_net_ctx_retire(l->net_ctx);   /* in-flight requests never touch the window...
- `close_page_worker` (function) `gui/bui_fetch.c:743` `void close_page_worker(browser_window *w)`
- `drop_repl_worker` (function) `gui/bui_fetch.c:749` `void drop_repl_worker(browser_window *w)`
- `gui_viewport_w` (function) `gui/bui_fetch.c:761` `int gui_viewport_w(const browser_window *w)` -- The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4...
- `schedule_js_tick` (function) `gui/bui_fetch.c:775` `void schedule_js_tick(browser_window *w, int next_ms)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_free` (function) `gui/bui_fetch.c:786` `void gui_load_free(gui_load *g)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_new` (function) `gui/bui_fetch.c:800` `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)` -- Spawns and configures the worker for `html` as the document of `top`. html stays the caller's * until the load ran.
- `window` (function) `gui/bui_fetch.c:813` `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
- `stage_thread` (function) `gui/bui_fetch.c:854` `static void *stage_thread(void *arg)` -- g->l.html_len = len; g->l.url = g->url; g->l.run_js = g->wc.js; g->l.reader = w->reader; /* The dark theme makes the...
- `stage_launch` (function) `gui/bui_fetch.c:867` `static int stage_launch(browser_window *w, fetch_job *j)`
- `panel_launch` (function) `gui/bui_fetch.c:875` `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...`
- `fonts_drop` (function) `gui/bui_fetch.c:903` `void fonts_drop(pgl_fonts *f)`
- `fonts_sync` (function) `gui/bui_fetch.c:912` `void fonts_sync(browser_window *w)` -- } /* The page whose faces the text shaper holds: the registry is one per process, the pages are many. static const...
- `show_images` (function) `gui/bui_fetch.c:957` `void show_images(browser_window *w)` -- The document on screen ends here: its controls, images and JS realm.
- `ALIVE` (function) `gui/bui_fetch.c:1063` `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
- `render_current_ex` (function) `gui/bui_fetch.c:1093` `void render_current_ex(browser_window *w, int allow_js_nav)` -- Renders the cached source here and now.
- `post_preview` (function) `gui/bui_fetch.c:1106` `static void post_preview(void *ctx, char *title, pv_view *view)` -- lands before the call returns. void render_current_ex(browser_window *w, int allow_js_nav) { if (w->cur_html ==...
- `render_current` (function) `gui/bui_fetch.c:1156` `void render_current(browser_window *w)` -- Re-renders the page on screen from its cached source (a toggle changed what it may show).
- `show_busy` (function) `gui/bui_fetch.c:1189` `void show_busy(browser_window *w)` -- Marks a request in flight and paints a frame so the spinner appears at once.
- `show_fetch_error` (function) `gui/bui_fetch.c:1198` `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...` -- Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint...
- `identity_load` (function) `gui/bui_fetch.c:1265` `void identity_load(browser_window *w)` -- worker.


Next: [API_p3.md](API_p3.md)
