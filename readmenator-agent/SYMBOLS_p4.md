# Symbols (page 4 of 33)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `repl_ascent` | function | `gui/bui_replaced.c:108` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_avail` | function | `gui/bui_replaced.c:44` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...` |
| `repl_edges_x` | function | `gui/bui_replaced.c:56` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:60` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:119` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:142` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `repl_is_oof_root` | function | `gui/bui_replaced.c:38` | `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:169` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/bui_replaced.c:12` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `SEL_FONT` | macro | `gui/bui_select.c:14` | `#define SEL_FONT` |
| `SEL_INDENT` | macro | `gui/bui_select.c:16` | `#define SEL_INDENT` |
| `SEL_MARGIN` | macro | `gui/bui_select.c:17` | `#define SEL_MARGIN` |
| `SEL_PAD` | macro | `gui/bui_select.c:15` | `#define SEL_PAD` |
| `SEL_ROW_H` | macro | `gui/bui_select.c:13` | `#define SEL_ROW_H` |
| `SEL_TYPE_MS` | macro | `gui/bui_select.c:18` | `#define SEL_TYPE_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_select.c:6` | `#define _GNU_SOURCE` |
| `anchor_of` | function | `gui/bui_select.c:65` | `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` |
| `box_of` | function | `gui/bui_select.c:50` | `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)` |
| `open_list` | function | `gui/bui_select.c:93` | `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...` |
| `pick` | function | `gui/bui_select.c:148` | `static void pick(browser_window *w, int row)` |
| `sel_menu` | struct | `gui/bui_select.c:20` | `` |
| `select_close` | function | `gui/bui_select.c:41` | `void select_close(browser_window *w)` |
| `select_key` | function | `gui/bui_select.c:223` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)` |
| `select_motion` | function | `gui/bui_select.c:186` | `int select_motion(browser_window *w, double x, double y)` |
| `select_open` | function | `gui/bui_select.c:121` | `void select_open(browser_window *w, const rd_block *b)` |
| `select_open_focused` | function | `gui/bui_select.c:134` | `int select_open_focused(browser_window *w, xkb_keysym_t sym)` |
| `select_open_panel` | function | `gui/bui_select.c:130` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...` |
| `select_paint` | function | `gui/bui_select.c:248` | `void select_paint(cairo_t *cr, browser_window *w)` |
| `select_press` | function | `gui/bui_select.c:167` | `int select_press(browser_window *w, double x, double y)` |
| `select_release` | function | `gui/bui_select.c:180` | `int select_release(browser_window *w)` |
| `select_rows` | function | `gui/bui_select.c:35` | `size_t select_rows(const char *opts, sm_opt **out)` |
| `select_wheel` | function | `gui/bui_select.c:198` | `int select_wheel(browser_window *w, double delta)` |
| `show_row` | function | `gui/bui_select.c:56` | `static void show_row(browser_window *w, int row)` |
| `type_ahead` | function | `gui/bui_select.c:210` | `static void type_ahead(browser_window *w, const char *utf8, size_t n)` |
| `SET_CARET_W` | macro | `gui/bui_settings.c:19` | `#define SET_CARET_W` |
| `SET_CTL_R` | macro | `gui/bui_settings.c:17` | `#define SET_CTL_R` |
| `SET_DIM` | macro | `gui/bui_settings.c:18` | `#define SET_DIM` |
| `SET_FIELD_PAD` | macro | `gui/bui_settings.c:20` | `#define SET_FIELD_PAD` |
| `SET_NOTE_MAX` | macro | `gui/bui_settings.c:21` | `#define SET_NOTE_MAX` |
| `SET_PI` | macro | `gui/bui_settings.c:22` | `#define SET_PI` |
| `SET_RADIUS` | macro | `gui/bui_settings.c:16` | `#define SET_RADIUS` |
| `_GNU_SOURCE` | macro | `gui/bui_settings.c:8` | `#define _GNU_SOURCE` |
| `activate` | function | `gui/bui_settings.c:513` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:340` | `static void add_typed_host(browser_window *w)` |
| `advance` | function | `gui/bui_settings.c:65` | `static double advance(cairo_t *cr, const char *s, size_t n)` |
| `bit` | function | `gui/bui_settings.c:190` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:106` | `static int by_name(const void *a, const void *b)` |
| `cat_icon` | function | `gui/bui_settings.c:767` | `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` |
| `check_mark` | function | `gui/bui_settings.c:755` | `static void check_mark(cairo_t *cr, double x, double cy)` |
| `choose_engine` | function | `gui/bui_settings.c:320` | `static void choose_engine(browser_window *w, int e)` |
| `dir` | type_alias | `gui/bui_settings.c:23` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `draw_label` | function | `gui/bui_settings.c:740` | `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` |
| `draw_label` | function | `gui/bui_settings.c:882` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:933` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:959` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:961` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_text` | function | `gui/bui_settings.c:720` | `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` |
| `edit_host` | function | `gui/bui_settings.c:291` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `ensure_listed` | function | `gui/bui_settings.c:309` | `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` |
| `ext_cmp` | function | `gui/bui_settings.c:130` | `static int ext_cmp(const void *a, const void *b)` |
| `ext_entry` | struct | `gui/bui_settings.c:24` | `` |
| `exts_refresh` | function | `gui/bui_settings.c:135` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:355` | `static int field_number(const tf_field *f, double *v)` |
| `field_shift` | function | `gui/bui_settings.c:613` | `static double field_shift(cairo_t *cr, const tf_field *f, double room)` |
| `forget_history` | function | `gui/bui_settings.c:253` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:97` | `` |
| `hosts_free` | function | `gui/bui_settings.c:90` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:109` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:177` | `static void identity_to_fields(browser_window *w)` |
| `ink` | function | `gui/bui_settings.c:717` | `static void ink(cairo_t *cr, ui_rgb c, double a)` |
| `install_dir` | function | `gui/bui_settings.c:405` | `static int install_dir(char *out, size_t cap)` |
| `list_set` | function | `gui/bui_settings.c:84` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:85` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:86` | `static int list_window_id(stp_list l)` |
| `measure` | function | `gui/bui_settings.c:76` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `offer_drop` | function | `gui/bui_settings.c:416` | `static void offer_drop(browser_window *w)` |
| `offer_install` | function | `gui/bui_settings.c:425` | `static void offer_install(browser_window *w)` |
| `open_ext_options` | function | `gui/bui_settings.c:496` | `static void open_ext_options(browser_window *w, size_t i)` |
| `paint_field` | function | `gui/bui_settings.c:820` | `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `paint_item` | function | `gui/bui_settings.c:856` | `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `panel_layout` | function | `gui/bui_settings.c:193` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:242` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `pick_host` | function | `gui/bui_settings.c:99` | `static int pick_host(void *ctx, const char *domain)` |
| `remove_ext` | function | `gui/bui_settings.c:463` | `static void remove_ext(browser_window *w, size_t i)` |
| `reveal_focus` | function | `gui/bui_settings.c:659` | `static void reveal_focus(browser_window *w)` |
| `save_identity` | function | `gui/bui_settings.c:364` | `static void save_identity(browser_window *w)` |
| `set_focus` | function | `gui/bui_settings.c:507` | `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` |
| `settings_field` | function | `gui/bui_settings.c:600` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:605` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:672` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:574` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:647` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:679` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_offer_extension` | function | `gui/bui_settings.c:481` | `int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *w...` |
| `settings_open` | function | `gui/bui_settings.c:583` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:973` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:26` | `` |
| `settings_press` | function | `gui/bui_settings.c:618` | `void settings_press(browser_window *w, double x, double y)` |
| `settings_shown` | function | `gui/bui_settings.c:572` | `int settings_shown(const browser_window *w)` |
| `toggle_ext` | function | `gui/bui_settings.c:388` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:260` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `use_font` | function | `gui/bui_settings.c:59` | `static void use_font(cairo_t *cr, stp_font f)` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:330` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `aa_commit` | function | `gui/bui_shared.h:23` | `void aa_commit(browser_window *w);` |
| `action_ext` | function | `gui/bui_shared.h:826` | `size_t action_ext(const browser_window *w, int k);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:24` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:587` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `apply_auth` | function | `gui/bui_shared.h:120` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:885` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:798` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:131` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:12` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:13` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:497` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_outer_width` | function | `gui/bui_shared.h:498` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:365` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:528` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:529` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blank_gap_run` | function | `gui/bui_shared.h:480` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:764` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:558` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:581` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:445` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:311` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:309` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:343` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:66` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:67` | `void bookmark_toggle_current(browser_window *w);` |
| `border_default_color` | function | `gui/bui_shared.h:598` | `int border_default_color(const ui_theme *th);` |
| `box_at_point` | function | `gui/bui_shared.h:678` | `int box_at_point(browser_window *w, double px, double py);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:415` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:353` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:696` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:592` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:442` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:614` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:458` | `int box_line_visible(int style);` |
| `box_pad_px` | function | `gui/bui_shared.h:354` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:591` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:589` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:462` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_shrink_width` | function | `gui/bui_shared.h:505` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:615` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:440` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:723` | `int box_within(const rd_doc *doc, int box, int root);` |
| `break_line` | function | `gui/bui_shared.h:314` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `bui_linear_grad` | function | `gui/bui_shared.h:594` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_mask_cache_key` | variable | `gui/bui_shared.h:593` | `extern const cairo_user_data_key_t bui_mask_cache_key;` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:697` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:704` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox...` |
| `build_file_origin` | function | `gui/bui_shared.h:18` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:19` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:21` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:553` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `cap_outer_w` | function | `gui/bui_shared.h:391` | `double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);` |
| `caption_note` | function | `gui/bui_shared.h:278` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);` |
| `caption_place` | function | `gui/bui_shared.h:279` | `void caption_place(rc_layout *L, const rc_open_box *tbl);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:433` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:915` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:296` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:113` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:905` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `clipboard_copy` | function | `gui/bui_shared.h:1002` | `void clipboard_copy(browser_window *w);` |
| `clipboard_cut` | function | `gui/bui_shared.h:1003` | `void clipboard_cut(browser_window *w);` |
| `clipboard_from_page` | function | `gui/bui_shared.h:29` | `void clipboard_from_page(browser_window *w, const tab_page *page);` |
| `clipboard_paste` | function | `gui/bui_shared.h:1004` | `void clipboard_paste(browser_window *w);` |
| `clipboard_set` | function | `gui/bui_shared.h:28` | `void clipboard_set(browser_window *w, const char *text);` |
| `close_all_boxes` | function | `gui/bui_shared.h:459` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:228` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:420` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:439` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_local_storage` | function | `gui/bui_shared.h:226` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:219` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:924` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:923` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:925` | `int con_overflow(const browser_window *w);` |
| `cont_bound_box` | function | `gui/bui_shared.h:382` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);` |
| `cont_gap_px` | function | `gui/bui_shared.h:377` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:437` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:418` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:361` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:300` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:298` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:258` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_left` | function | `gui/bui_shared.h:263` | `double content_left(const browser_window *w);` |
| `content_margin_x` | function | `gui/bui_shared.h:260` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:261` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:549` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:550` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:548` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:552` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_pad` | function | `gui/bui_shared.h:551` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:352` | `int css_align_to_bt(int align_kw);` |
| `cull_band` | function | `gui/bui_shared.h:692` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);` |
| `cursor_at_point` | function | `gui/bui_shared.h:774` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:947` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:921` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:463` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:376` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:375` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_anchor_floor` | function | `gui/bui_shared.h:476` | `void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);` |
| `defer_flush` | function | `gui/bui_shared.h:477` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:469` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:541` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:470` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:542` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:903` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dispatch_click` | function | `gui/bui_shared.h:892` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:949` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_key` | function | `gui/bui_shared.h:111` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:952` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:246` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:899` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:897` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `doc_hit` | struct | `gui/bui_shared.h:859` | `` |
| `doc_hit_at` | function | `gui/bui_shared.h:874` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...` |
| `doc_pane` | type_alias | `gui/bui_shared.h:858` | `typedef struct doc_pane doc_pane;` |
| `drain_fetch_results` | function | `gui/bui_shared.h:904` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:555` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:267` | `void draw_scrollbar(cairo_t *cr, const browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:305` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:229` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:295` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:340` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:419` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:362` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:15` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:753` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:766` | `void export_png(browser_window *w);` |
| `ext_action_clicked` | function | `gui/bui_shared.h:818` | `void ext_action_clicked(browser_window *w, size_t ext);` |
| `ext_action_count` | function | `gui/bui_shared.h:822` | `int ext_action_count(const browser_window *w);` |
| `ext_action_fill` | function | `gui/bui_shared.h:828` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` |
| `ext_action_name` | function | `gui/bui_shared.h:825` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_action_tip` | function | `gui/bui_shared.h:830` | `int ext_action_tip(browser_window *w, lp_preview *p);` |
| `ext_bg_start` | function | `gui/bui_shared.h:807` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:808` | `void ext_bg_stop(browser_window *w);` |
| `ext_from_bg` | function | `gui/bui_shared.h:816` | `void ext_from_bg(browser_window *w);` |
| `ext_gate_set` | function | `gui/bui_shared.h:167` | `void ext_gate_set(xh_group *g);` |
| `ext_grant_active` | function | `gui/bui_shared.h:824` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_hdr_ask` | struct | `gui/bui_shared.h:173` | `` |
| `ext_hop` | function | `gui/bui_shared.h:193` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);` |
| `ext_icon_land` | function | `gui/bui_shared.h:832` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` |
| `ext_icons_free` | function | `gui/bui_shared.h:833` | `void ext_icons_free(browser_window *w);` |
| `ext_inject_drop` | function | `gui/bui_shared.h:881` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);` |
| `ext_inject_lost` | function | `gui/bui_shared.h:882` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);` |
| `ext_menu_clicked` | function | `gui/bui_shared.h:1010` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` |
| `ext_page_index` | function | `gui/bui_shared.h:884` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:834` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_async` | function | `gui/bui_shared.h:845` | `void ext_panel_async(browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:836` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_cursor` | function | `gui/bui_shared.h:852` | `int ext_panel_cursor(const browser_window *w);` |
| `ext_panel_deliver` | function | `gui/bui_shared.h:843` | `int ext_panel_deliver(browser_window *w, fetch_job *j);` |
| `ext_panel_editing` | function | `gui/bui_shared.h:851` | `int ext_panel_editing(const browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:838` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_fd` | function | `gui/bui_shared.h:844` | `int ext_panel_fd(const browser_window *w);` |
| `ext_panel_key` | function | `gui/bui_shared.h:850` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);` |
| `ext_panel_motion` | function | `gui/bui_shared.h:848` | `int ext_panel_motion(browser_window *w, double px, double py);` |
| `ext_panel_open` | function | `gui/bui_shared.h:835` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:837` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:842` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:841` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_release` | function | `gui/bui_shared.h:847` | `int ext_panel_release(browser_window *w, double px, double py);` |
| `ext_panel_select` | function | `gui/bui_shared.h:982` | `void ext_panel_select(browser_window *w, dom_node_id node, int option);` |
| `ext_panel_step` | function | `gui/bui_shared.h:840` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:839` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_panel_uid` | function | `gui/bui_shared.h:819` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext);` |
| `ext_panel_wheel` | function | `gui/bui_shared.h:849` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta);` |
| `ext_reload` | function | `gui/bui_shared.h:810` | `int ext_reload(browser_window *w);` |
| `ext_req` | struct | `gui/bui_shared.h:159` | `` |
| `ext_request_done` | function | `gui/bui_shared.h:171` | `void ext_request_done(ext_req *q, int status);` |
| `ext_request_file` | function | `gui/bui_shared.h:200` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);` |
| `ext_request_headers` | function | `gui/bui_shared.h:190` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `ext_route_page` | function | `gui/bui_shared.h:814` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:813` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_tabs_sync` | function | `gui/bui_shared.h:817` | `void ext_tabs_sync(browser_window *w);` |
| `ext_window_gone` | function | `gui/bui_shared.h:880` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:14` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:204` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:206` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:545` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_cut` | function | `gui/bui_shared.h:104` | `void field_cut(browser_window *w);` |
| `field_focus` | function | `gui/bui_shared.h:1001` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` |
| `field_focused` | function | `gui/bui_shared.h:100` | `ui_input_state *field_focused(const browser_window *w);` |
| `field_key` | function | `gui/bui_shared.h:106` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `field_motion` | function | `gui/bui_shared.h:108` | `int field_motion(browser_window *w, double x, double y);` |
| `field_paint` | function | `gui/bui_shared.h:101` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);` |
| `field_paste` | function | `gui/bui_shared.h:102` | `int field_paste(browser_window *w, const char *text, size_t len);` |
| `field_press` | function | `gui/bui_shared.h:107` | `void field_press(browser_window *w, double x, double y, int shift);` |
| `field_release` | function | `gui/bui_shared.h:109` | `void field_release(browser_window *w);` |
| `field_select_all` | function | `gui/bui_shared.h:105` | `void field_select_all(browser_window *w);` |
| `field_selected` | function | `gui/bui_shared.h:103` | `char *field_selected(const browser_window *w);` |
| `field_state_free` | function | `gui/bui_shared.h:98` | `void field_state_free(ui_input_state *st);` |
| `field_states_free` | function | `gui/bui_shared.h:99` | `void field_states_free(ui_input_state *st, size_t n);` |
| `field_text_height` | function | `gui/bui_shared.h:546` | `double field_text_height(const rd_block *b, double line_h);` |
| `field_wheel` | function | `gui/bui_shared.h:110` | `int field_wheel(browser_window *w, double x, double y, double dy);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:212` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:758` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:77` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:75` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:93` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:604` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:960` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:959` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:958` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:606` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:605` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `fit_container` | function | `gui/bui_shared.h:429` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);` |
| `flex_container_of` | function | `gui/bui_shared.h:523` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:387` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:411` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_content_w` | function | `gui/bui_shared.h:474` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_declared_w` | function | `gui/bui_shared.h:473` | `double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_founder_box` | function | `gui/bui_shared.h:467` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:472` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:482` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:471` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:464` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:465` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `flow_emit_frag` | function | `gui/bui_shared.h:319` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_group_close` | function | `gui/bui_shared.h:703` | `void flow_group_close(cairo_t *cr, double alpha);` |
| `flow_group_open` | function | `gui/bui_shared.h:701` | `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:702` | `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha);` |
| `flow_matrix` | function | `gui/bui_shared.h:686` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_nested_block` | function | `gui/bui_shared.h:349` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_row_transparent` | function | `gui/bui_shared.h:700` | `int flow_row_transparent(const browser_window *w, int box, int stop);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:324` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_span_shown` | function | `gui/bui_shared.h:693` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_text_block` | function | `gui/bui_shared.h:346` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_unproject` | function | `gui/bui_shared.h:688` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...` |
| `flush_line` | function | `gui/bui_shared.h:316` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:886` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:233` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:234` | `void fonts_sync(browser_window *w);` |
| `frag_hold_check` | function | `gui/bui_shared.h:788` | `void frag_hold_check(browser_window *w);` |
| `frag_matrix` | function | `gui/bui_shared.h:690` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...` |
| `frag_styled` | function | `gui/bui_shared.h:306` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:781` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:783` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:782` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:780` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:763` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frames_after_input` | function | `gui/bui_shared.h:779` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:796` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:76` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:74` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:948` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:929` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:933` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:931` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:930` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:932` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:938` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:935` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:937` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:926` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:927` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:928` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:22` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:132` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:130` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:739` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:941` | `void go_omnibox(browser_window *w);` |
| `grid_cell` | struct | `gui/bui_shared.h:396` | `` |
| `grid_flow_columns` | function | `gui/bui_shared.h:400` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);` |
| `grid_intrinsic_w` | function | `gui/bui_shared.h:408` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `grid_item_cell` | function | `gui/bui_shared.h:397` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);` |
| `grid_solve_columns` | function | `gui/bui_shared.h:403` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `grow_container` | function | `gui/bui_shared.h:424` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:421` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:145` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_ext_fetch` | function | `gui/bui_shared.h:135` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:149` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:153` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_load_free` | function | `gui/bui_shared.h:855` | `void gui_load_free(gui_load *g);` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:142` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:143` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:144` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:747` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:746` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:224` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:138` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:231` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:230` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:795` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:956` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:799` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:767` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:769` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:770` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `holds` | function | `gui/bui_shared.h:501` | `* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int...` |
| `host_from_url` | function | `gui/bui_shared.h:71` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `host_list_edit` | function | `gui/bui_shared.h:25` | `int host_list_edit(browser_window *w, int sel, const char *host, int add);` |
| `hot_actionable` | function | `gui/bui_shared.h:270` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:262` | `double html_center_offset(const browser_window *w);` |
| `http_cache_enable` | function | `gui/bui_shared.h:26` | `void http_cache_enable(browser_window *w, int on);` |
| `icon_atom_box` | function | `gui/bui_shared.h:430` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:244` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:245` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:88` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:213` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_at_point` | function | `gui/bui_shared.h:999` | `const rd_block *image_at_point(browser_window *w, double px, double py);` |
| `image_display_size` | function | `gui/bui_shared.h:85` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:87` | `int image_is_alt_text(const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:560` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int...` |
| `images_land` | function | `gui/bui_shared.h:761` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:117` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:116` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:68` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:896` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:543` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:544` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:893` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:73` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:888` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:887` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:211` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:210` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:69` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:70` | `int is_overlay_http_url(const char *s);` |
| `iscroll_apply` | function | `gui/bui_shared.h:649` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);` |
| `iscroll_by` | function | `gui/bui_shared.h:659` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate);` |
| `iscroll_container` | function | `gui/bui_shared.h:643` | `int iscroll_container(const pv_box_def *d);` |
| `iscroll_drag_to` | function | `gui/bui_shared.h:675` | `void iscroll_drag_to(browser_window *w);` |
| `iscroll_misses` | function | `gui/bui_shared.h:646` | `int iscroll_misses(const rc_view *v, double y);` |
| `iscroll_move` | function | `gui/bui_shared.h:661` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);` |
| `iscroll_out_of_view` | function | `gui/bui_shared.h:645` | `int iscroll_out_of_view(const rc_view *v, double top, double h);` |
| `iscroll_page` | function | `gui/bui_shared.h:664` | `void iscroll_page(browser_window *w);` |
| `iscroll_paint_thumb` | function | `gui/bui_shared.h:676` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w);` |
| `iscroll_press` | function | `gui/bui_shared.h:674` | `int iscroll_press(browser_window *w);` |
| `iscroll_request` | function | `gui/bui_shared.h:668` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);` |
| `iscroll_reveal` | function | `gui/bui_shared.h:671` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double...` |
| `iscroll_settle` | function | `gui/bui_shared.h:666` | `void iscroll_settle(browser_window *w, const rc_layout *L);` |
| `iscroll_step` | function | `gui/bui_shared.h:662` | `void iscroll_step(browser_window *w);` |
| `iscroll_views` | function | `gui/bui_shared.h:651` | `void iscroll_views(const browser_window *w, rc_layout *L);` |
| `item_at_level` | function | `gui/bui_shared.h:432` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_child_cont` | function | `gui/bui_shared.h:436` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:380` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_least_w` | function | `gui/bui_shared.h:379` | `double item_least_w(const item_sides *sd);` |
| `item_max_contribution` | function | `gui/bui_shared.h:392` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_order_at` | function | `gui/bui_shared.h:444` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segment_end` | function | `gui/bui_shared.h:416` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:446` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:791` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:963` | `void key_repeat_fire(browser_window *w);` |
| `key_sym_to_js_key` | function | `gui/bui_shared.h:94` | `const char *key_sym_to_js_key(xkb_keysym_t sym);` |
| `key_sym_to_keycode` | function | `gui/bui_shared.h:95` | `int key_sym_to_keycode(xkb_keysym_t sym);` |
| `key_wait_step` | function | `gui/bui_shared.h:889` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:964` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_bfc` | function | `gui/bui_shared.h:487` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end...` |
| `layout_cache_free` | function | `gui/bui_shared.h:750` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:454` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:537` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:532` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:748` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:315` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:287` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:334` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `link_at_point` | function | `gui/bui_shared.h:771` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:756` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:227` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:216` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:940` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:62` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:214` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:239` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:114` | `void load_requests_reset(browser_window *w);` |
| `measure_cell_w` | function | `gui/bui_shared.h:363` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_flow` | function | `gui/bui_shared.h:417` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `measure_inner_w` | function | `gui/bui_shared.h:369` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:304` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:209` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:912` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `mse_close_frame` | function | `gui/bui_shared.h:572` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:571` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:570` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:580` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:579` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_supersede` | function | `gui/bui_shared.h:205` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:790` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:789` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:714` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:383` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:504` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:356` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:133` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:134` | `void net_ctx_unlock(browser_window *w);` |
| `net_host_refused` | function | `gui/bui_shared.h:195` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);` |
| `node` | type_alias | `gui/bui_shared.h:859` | `typedef struct doc_hit { dom_node_id node;` |
| `now_ms` | function | `gui/bui_shared.h:11` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:63` | `void omni_refresh(browser_window *w);` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
