# API (page 4 of 22)
Previous: [API_p3.md](API_p3.md)

## gui/bui_paint.c
Depends on: `gui/bui_shared.h`
- `row_align_offset` (function) `gui/bui_paint.c:17` `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `atom_hosts_offset` (function) `gui/bui_paint.c:24` `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `align_inline_boxes` (function) `gui/bui_paint.c:36` `void align_inline_boxes(rc_layout *L, double content_w)`
- `upstream` (function) `gui/bui_paint.c:78` `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
- `box_path` (function) `gui/bui_paint.c:106` `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/bui_paint.c:119` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/bui_paint.c:143` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/bui_paint.c:181` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/bui_paint.c:221` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/bui_paint.c:285` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/bui_paint.c:289` `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
- `grad_stop` (function) `gui/bui_paint.c:316` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/bui_paint.c:331` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `spaced` (function) `gui/bui_paint.c:362` `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
- `paint_bg_layer` (function) `gui/bui_paint.c:395` `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/bui_paint.c:441` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/bui_paint.c:488` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `snap_to_device` (function) `gui/bui_paint.c:517` `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` -- Moves a rectangle's edges to whole device pixels, as Firefox does at paint time: a 1px border on a * fractional edge...
- `paint_box_decoration` (function) `gui/bui_paint.c:529` `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
- `layer` (function) `gui/bui_paint.c:600` `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
- `cairo_set_dash` (function) `gui/bui_paint.c:636` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:639` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/bui_paint.c:697` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/bui_paint.c:731` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:733` `cairo_set_dash(cr, (double[])`
- `paint_inline_replaced` (function) `gui/bui_paint.c:743` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- if (style == CSS_TDS_DASHED) { double on = 4.0 * thick, off = 2.0 * thick; cairo_set_dash(cr, (double[]){ on, off }...
- `exactly` (function) `gui/bui_paint.c:754` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/bui_paint.c:784` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/bui_paint.c:795` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/bui_paint.c:816` `void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/bui_paint.c:827` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/bui_paint.c:833` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/bui_paint.c:855` `void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/bui_paint.c:905` `void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/bui_paint.c:915` `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
- `paint_content_row_ex` (function) `gui/bui_paint.c:921` `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
- `bg` (function) `gui/bui_paint.c:976` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/bui_paint.c:1134` `int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...

## gui/bui_popup.c
Depends on: `gui/bui_shared.h`
- `action_ext` (function) `gui/bui_popup.c:31` `static size_t action_ext(const browser_window *w, int k)` -- gui_net_ctx      net;      /* package-only fetcher context: top = the popup's own URL char             url[2048]...
- `ext_action_count` (function) `gui/bui_popup.c:41` `int ext_action_count(const browser_window *w)`
- `ext_action_name` (function) `gui/bui_popup.c:47` `const char *ext_action_name(const browser_window *w, int k)`
- `ext_panel_action` (function) `gui/bui_popup.c:52` `int ext_panel_action(const browser_window *w)`
- `panel_rect` (function) `gui/bui_popup.c:57` `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...` -- while (c < (int)CHL_MAX_ACTIONS && action_ext(w, c) != (size_t)-1) ++c; return c; } const char...
- `painted_width` (function) `gui/bui_popup.c:71` `static int painted_width(cairo_surface_t *s)` -- A popup is as wide as what it paints (Firefox sizes it to its content): the rightmost column * that differs from the...
- `panel_repaint` (function) `gui/bui_popup.c:91` `static void panel_repaint(browser_window *w, struct ext_panel *p)`
- `panel_apply` (function) `gui/bui_popup.c:106` `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` -- if (p->surf != NULL) cairo_surface_destroy(p->surf); p->surf = NULL; if (p->view == NULL) return; long h = 0...
- `ext_panel_close` (function) `gui/bui_popup.c:121` `void ext_panel_close(browser_window *w)`
- `ext_panel_open` (function) `gui/bui_popup.c:134` `void ext_panel_open(browser_window *w, int action)`
- `ext_panel_owns` (function) `gui/bui_popup.c:184` `int ext_panel_owns(const browser_window *w, uint32_t uid)`
- `ext_panel_event` (function) `gui/bui_popup.c:188` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
- `ext_panel_timeout` (function) `gui/bui_popup.c:197` `int ext_panel_timeout(const browser_window *w, uint64_t now)`
- `ext_panel_step` (function) `gui/bui_popup.c:203` `void ext_panel_step(browser_window *w)`
- `ext_panel_press` (function) `gui/bui_popup.c:216` `int ext_panel_press(browser_window *w, double px, double py)`
- `ext_panel_paint` (function) `gui/bui_popup.c:239` `void ext_panel_paint(cairo_t *cr, browser_window *w)`

## gui/bui_replaced.c
Depends on: `gui/bui_shared.h`
- `replaced_edges` (function) `gui/bui_replaced.c:12` `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_avail` (function) `gui/bui_replaced.c:36` `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
- `repl_edges_x` (function) `gui/bui_replaced.c:48` `double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/bui_replaced.c:52` `double repl_edges_y(const repl_edges *e)`
- `repl_ascent` (function) `gui/bui_replaced.c:100` `double repl_ascent(const rd_block *b, double h, double font_px)` -- The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says...
- `repl_fx_begin` (function) `gui/bui_replaced.c:111` `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...` -- Opens the group a replaced element composes in; repl_fx_end closes it.
- `repl_fx_end` (function) `gui/bui_replaced.c:134` `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
- `paint_svg_at` (function) `gui/bui_replaced.c:143` `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/bui_replaced.c:161` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_svg_box` (function) `gui/bui_replaced.c:170` `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...

## gui/bui_settings.c
Depends on: `gui/bui_shared.h`, `include/utf8_step.h`
- `settings_page` (function) `gui/bui_settings.c:3` `* rectangle comes from settings_page (pure);`
- `use_font` (function) `gui/bui_settings.c:58` `static void use_font(cairo_t *cr, stp_font f)`
- `advance` (function) `gui/bui_settings.c:64` `static double advance(cairo_t *cr, const char *s, size_t n)`
- `measure` (function) `gui/bui_settings.c:75` `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `list_set` (function) `gui/bui_settings.c:83` `static hb_set *list_set(const browser_window *w, stp_list l)`
- `list_side` (function) `gui/bui_settings.c:84` `static hb_list list_side(stp_list l)`
- `list_window_id` (function) `gui/bui_settings.c:85` `static int list_window_id(stp_list l)`
- `hosts_free` (function) `gui/bui_settings.c:89` `static void hosts_free(struct settings_panel *p)`
- `pick_host` (function) `gui/bui_settings.c:98` `static int pick_host(void *ctx, const char *domain)`
- `by_name` (function) `gui/bui_settings.c:105` `static int by_name(const void *a, const void *b)`
- `hosts_refresh` (function) `gui/bui_settings.c:108` `static void hosts_refresh(browser_window *w)` -- } typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick; static int pick_host(void...
- `ext_cmp` (function) `gui/bui_settings.c:129` `static int ext_cmp(const void *a, const void *b)`
- `exts_refresh` (function) `gui/bui_settings.c:134` `static void exts_refresh(browser_window *w)` -- p->hosts = (char **)calloc(show ? show : 1, sizeof *p->hosts); for (size_t i = 0; p->hosts != NULL && i < show; ++i)...
- `identity_to_fields` (function) `gui/bui_settings.c:167` `static void identity_to_fields(browser_window *w)`
- `bit` (function) `gui/bui_settings.c:180` `static unsigned bit(stp_opt o, int on)`
- `panel_layout` (function) `gui/bui_settings.c:183` `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` -- const idn_config *id = &w->identity; char num[32]; (void)tf_set(&p->field[STP_F_UA], id->user_agent)...
- `panel_layout_now` (function) `gui/bui_settings.c:226` `static stp_layout *panel_layout_now(browser_window *w)` -- s.geo_on = id->geo_mode == IDN_GEO_FIXED; s.id_note = p->id_note[0] != '\0' ? p->id_note : NULL; s.list_note =...
- `forget_history` (function) `gui/bui_settings.c:237` `static void forget_history(browser_window *w)` -- } /* The layout for an input event: the state may have changed since the last paint. static stp_layout...
- `toggle_option` (function) `gui/bui_settings.c:244` `static void toggle_option(browser_window *w, stp_opt o)`
- `edit_host` (function) `gui/bui_settings.c:275` `static void edit_host(browser_window *w, const char *host, int add)`
- `ensure_listed` (function) `gui/bui_settings.c:293` `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` -- if (r == LIST_APPENDED) snprintf(p->list_note, sizeof p->list_note, "%s %s.
- `choose_engine` (function) `gui/bui_settings.c:304` `static void choose_engine(browser_window *w, int e)` -- The engine the address bar searches.
- `add_typed_host` (function) `gui/bui_settings.c:324` `static void add_typed_host(browser_window *w)` -- snprintf(p->engine_note, sizeof p->engine_note, "Not changed: %s could not be added to the site lists (the...
- `field_number` (function) `gui/bui_settings.c:339` `static int field_number(const tf_field *f, double *v)` -- struct settings_panel *p = w->settings; const char *t = tf_text(&p->field[STP_F_HOST]); char host[HE_MAX_HOST + 1]...
- `save_identity` (function) `gui/bui_settings.c:348` `static void save_identity(browser_window *w)`
- `toggle_ext` (function) `gui/bui_settings.c:372` `static void toggle_ext(browser_window *w, size_t i)`
- `open_ext_options` (function) `gui/bui_settings.c:385` `static void open_ext_options(browser_window *w, size_t i)`
- `set_focus` (function) `gui/bui_settings.c:396` `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` -- exts_refresh(w); } static void open_ext_options(browser_window *w, size_t i) { struct settings_panel *p =...
- `activate` (function) `gui/bui_settings.c:402` `static void activate(browser_window *w, stp_act act, int arg)`
- `settings_shown` (function) `gui/bui_settings.c:455` `int settings_shown(const browser_window *w)`
- `settings_free` (function) `gui/bui_settings.c:457` `void settings_free(browser_window *w)`
- `settings_open` (function) `gui/bui_settings.c:464` `int settings_open(browser_window *w, const char *query)`
- `settings_field` (function) `gui/bui_settings.c:480` `tf_field *settings_field(browser_window *w)`
- `settings_field_changed` (function) `gui/bui_settings.c:485` `void settings_field_changed(browser_window *w)`
- `field_shift` (function) `gui/bui_settings.c:493` `static double field_shift(cairo_t *cr, const tf_field *f, double room)` -- tf_field *settings_field(browser_window *w) { if (!settings_shown(w) || w->url_bar_focused || w->settings->focus !=...
- `settings_press` (function) `gui/bui_settings.c:498` `void settings_press(browser_window *w, double x, double y)`
- `settings_hover` (function) `gui/bui_settings.c:527` `int settings_hover(browser_window *w, double x, double y)`
- `reveal_focus` (function) `gui/bui_settings.c:539` `static void reveal_focus(browser_window *w)` -- } int settings_hover(browser_window *w, double x, double y) { struct settings_panel *p = w->settings; double top, h...
- `settings_focus_search` (function) `gui/bui_settings.c:552` `void settings_focus_search(browser_window *w)`
- `settings_key` (function) `gui/bui_settings.c:559` `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `ink` (function) `gui/bui_settings.c:597` `static void ink(cairo_t *cr, ui_rgb c, double a)`
- `draw_text` (function) `gui/bui_settings.c:600` `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` -- else if (sym == XKB_KEY_Home)  tf_home(f); else if (sym == XKB_KEY_End)   tf_end(f); else if (n > 0 && (unsigned...
- `draw_label` (function) `gui/bui_settings.c:620` `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` -- memcpy(line, s, len); line[len] = '\0'; use_font(cr, f); cairo_font_extents_t fe; cairo_font_extents(cr, &fe)...
- `check_mark` (function) `gui/bui_settings.c:635` `static void check_mark(cairo_t *cr, double x, double cy)`
- `cat_icon` (function) `gui/bui_settings.c:647` `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` -- } static void check_mark(cairo_t *cr, double x, double cy) { cairo_new_path(cr); cairo_set_line_width(cr, 2.0)...
- `paint_field` (function) `gui/bui_settings.c:700` `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)`
- `paint_item` (function) `gui/bui_settings.c:736` `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)`
- `draw_label` (function) `gui/bui_settings.c:762` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:813` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:839` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:841` `draw_label(cr, it->sub, (stp_rect)`
- `settings_paint` (function) `gui/bui_settings.c:853` `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`


Next: [API_p5.md](API_p5.md)
