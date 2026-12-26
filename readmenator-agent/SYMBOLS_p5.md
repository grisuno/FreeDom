# Symbols (page 5 of 41)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ext_panel_wheel` | function | `gui/bui_popup.c:480` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta)` |
| `panel_apply` | function | `gui/bui_popup.c:139` | `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` |
| `panel_at` | function | `gui/bui_popup.c:388` | `static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, dou...` |
| `panel_follow` | function | `gui/bui_popup.c:342` | `static void panel_follow(browser_window *w, struct ext_panel *p, const char *href)` |
| `panel_load` | function | `gui/bui_popup.c:207` | `static int panel_load(browser_window *w, struct ext_panel *p)` |
| `panel_navigate` | function | `gui/bui_popup.c:125` | `static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to)` |
| `panel_post` | function | `gui/bui_popup.c:308` | `static void panel_post(struct ext_panel *p, iq_item *it)` |
| `panel_pump` | function | `gui/bui_popup.c:281` | `static void panel_pump(struct ext_panel *p)` |
| `panel_rect` | function | `gui/bui_popup.c:65` | `static void panel_rect(const browser_window *w, const struct ext_panel *p,                       ...` |
| `panel_repaint` | function | `gui/bui_popup.c:112` | `static void panel_repaint(browser_window *w, struct ext_panel *p)` |
| `panel_tab` | function | `gui/bui_popup.c:110` | `static tab *panel_tab(const struct ext_panel *p)` |
| `panel_unload` | function | `gui/bui_popup.c:177` | `static void panel_unload(struct ext_panel *p)` |
| `post_mouse` | function | `gui/bui_popup.c:396` | `static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, doubl...` |
| `_GNU_SOURCE` | macro | `gui/bui_replaced.c:8` | `#define _GNU_SOURCE` |
| `paint_svg_at` | function | `gui/bui_replaced.c:193` | `static void paint_svg_at(cairo_t *cr, const browser_window *w, const rd_block *blk, int cur,     ...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:220` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |
| `repl_ascent` | function | `gui/bui_replaced.c:128` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_avail` | function | `gui/bui_replaced.c:53` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...` |
| `repl_edges_x` | function | `gui/bui_replaced.c:65` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:69` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:139` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:161` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `repl_is_oof_root` | function | `gui/bui_replaced.c:47` | `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:211` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/bui_replaced.c:20` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `svg_embedded` | function | `gui/bui_replaced.c:167` | `int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX])` |
| `svg_pics` | struct | `gui/bui_replaced.c:178` | `` |
| `svg_picture` | function | `gui/bui_replaced.c:181` | `static cairo_surface_t *svg_picture(void *ctx, const sv_shape *sh)` |
| `bui_draw_picture` | function | `gui/bui_scaled.c:75` | `void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_...` |
| `built` | type_alias | `gui/bui_scaled.c:14` | `typedef struct scaled_copy { scaled_key seen, built;` |
| `check_hit` | function | `gui/bui_scaled.c:61` | `static void check_hit(cairo_surface_t *img, double nat_w, double nat_h, const scaled_copy *c, int...` |
| `copy_free` | function | `gui/bui_scaled.c:27` | `static void copy_free(void *p)` |
| `draw` | function | `gui/bui_scaled.c:34` | `static void draw(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, int nearest)` |
| `h` | type_alias | `gui/bui_scaled.c:9` | `typedef struct scaled_key { double x, y, w, h;` |
| `resample` | function | `gui/bui_scaled.c:44` | `static cairo_surface_t *resample(cairo_surface_t *img, double nat_w, double nat_h, const scaled_k...` |
| `same` | function | `gui/bui_scaled.c:22` | `static int same(const scaled_key *a, const scaled_key *b)` |
| `scaled_copy` | struct | `gui/bui_scaled.c:15` | `` |
| `scaled_key` | struct | `gui/bui_scaled.c:9` | `` |
| `SEL_FONT` | macro | `gui/bui_select.c:14` | `#define SEL_FONT` |
| `SEL_INDENT` | macro | `gui/bui_select.c:16` | `#define SEL_INDENT` |
| `SEL_MARGIN` | macro | `gui/bui_select.c:17` | `#define SEL_MARGIN` |
| `SEL_PAD` | macro | `gui/bui_select.c:15` | `#define SEL_PAD` |
| `SEL_ROW_H` | macro | `gui/bui_select.c:13` | `#define SEL_ROW_H` |
| `SEL_TYPE_MS` | macro | `gui/bui_select.c:18` | `#define SEL_TYPE_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_select.c:6` | `#define _GNU_SOURCE` |
| `anchor_of` | function | `gui/bui_select.c:65` | `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` |
| `box_of` | function | `gui/bui_select.c:50` | `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)` |
| `open_list` | function | `gui/bui_select.c:79` | `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...` |
| `pick` | function | `gui/bui_select.c:134` | `static void pick(browser_window *w, int row)` |
| `sel_menu` | struct | `gui/bui_select.c:20` | `` |
| `select_close` | function | `gui/bui_select.c:41` | `void select_close(browser_window *w)` |
| `select_key` | function | `gui/bui_select.c:209` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)` |
| `select_motion` | function | `gui/bui_select.c:172` | `int select_motion(browser_window *w, double x, double y)` |
| `select_open` | function | `gui/bui_select.c:107` | `void select_open(browser_window *w, const rd_block *b)` |
| `select_open_focused` | function | `gui/bui_select.c:120` | `int select_open_focused(browser_window *w, xkb_keysym_t sym)` |
| `select_open_panel` | function | `gui/bui_select.c:116` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...` |
| `select_paint` | function | `gui/bui_select.c:234` | `void select_paint(cairo_t *cr, browser_window *w)` |
| `select_press` | function | `gui/bui_select.c:153` | `int select_press(browser_window *w, double x, double y)` |
| `select_release` | function | `gui/bui_select.c:166` | `int select_release(browser_window *w)` |
| `select_rows` | function | `gui/bui_select.c:35` | `size_t select_rows(const char *opts, sm_opt **out)` |
| `select_wheel` | function | `gui/bui_select.c:184` | `int select_wheel(browser_window *w, double delta)` |
| `show_row` | function | `gui/bui_select.c:56` | `static void show_row(browser_window *w, int row)` |
| `type_ahead` | function | `gui/bui_select.c:196` | `static void type_ahead(browser_window *w, const char *utf8, size_t n)` |
| `SET_NOTE_MAX` | macro | `gui/bui_settings.c:13` | `#define SET_NOTE_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_settings.c:8` | `#define _GNU_SOURCE` |
| `activate` | function | `gui/bui_settings.c:367` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:269` | `static void add_typed_host(browser_window *w)` |
| `bit` | function | `gui/bui_settings.c:122` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:65` | `static int by_name(const void *a, const void *b)` |
| `choose_engine` | function | `gui/bui_settings.c:249` | `static void choose_engine(browser_window *w, int e)` |
| `edit_host` | function | `gui/bui_settings.c:229` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `exts_refresh` | function | `gui/bui_settings.c:90` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:284` | `static int field_number(const tf_field *f, double *v)` |
| `forget_history` | function | `gui/bui_settings.c:184` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:56` | `` |
| `hosts_free` | function | `gui/bui_settings.c:49` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:68` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:109` | `static void identity_to_fields(browser_window *w)` |
| `install_picked` | function | `gui/bui_settings.c:355` | `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `list_set` | function | `gui/bui_settings.c:43` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:44` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:45` | `static int list_window_id(stp_list l)` |
| `open_ext_options` | function | `gui/bui_settings.c:344` | `static void open_ext_options(browser_window *w, size_t i)` |
| `panel_layout` | function | `gui/bui_settings.c:125` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:173` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `pick_host` | function | `gui/bui_settings.c:58` | `static int pick_host(void *ctx, const char *domain)` |
| `remove_ext` | function | `gui/bui_settings.c:325` | `static void remove_ext(browser_window *w, size_t i)` |
| `save_identity` | function | `gui/bui_settings.c:293` | `static void save_identity(browser_window *w)` |
| `settings_exts_changed` | function | `gui/bui_settings.c:105` | `void settings_exts_changed(browser_window *w)` |
| `settings_field` | function | `gui/bui_settings.c:451` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:456` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:482` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:425` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:475` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:489` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_open` | function | `gui/bui_settings.c:433` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:520` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:15` | `` |
| `settings_press` | function | `gui/bui_settings.c:463` | `void settings_press(browser_window *w, double x, double y)` |
| `toggle_ext` | function | `gui/bui_settings.c:317` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:191` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `ADDONS_MAX` | macro | `gui/bui_shared.h:53` | `#define ADDONS_MAX` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:441` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `PICKER_MAX_FILES` | macro | `gui/bui_shared.h:1219` | `#define PICKER_MAX_FILES` |
| `SVG_EMBEDDED_MAX` | macro | `gui/bui_shared.h:947` | `#define SVG_EMBEDDED_MAX` |
| `UI_FADE_REACH` | macro | `gui/bui_shared.h:854` | `#define UI_FADE_REACH` |
| `aa_commit` | function | `gui/bui_shared.h:24` | `void aa_commit(browser_window *w);` |
| `action_ext` | function | `gui/bui_shared.h:1022` | `size_t action_ext(const browser_window *w, int k);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:25` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `addon_launch` | function | `gui/bui_shared.h:74` | `nt_token *addon_launch(browser_window *w, const char *url);` |
| `addons_arm_wait` | function | `gui/bui_shared.h:69` | `int addons_arm_wait(const browser_window *w, uint64_t now);` |
| `addons_deliver` | function | `gui/bui_shared.h:64` | `int addons_deliver(browser_window *w, fetch_job *j);` |
| `addons_enable` | function | `gui/bui_shared.h:57` | `int addons_enable(browser_window *w, const ext_entry *e, int on);` |
| `addons_escape` | function | `gui/bui_shared.h:67` | `int addons_escape(browser_window *w);` |
| `addons_free` | function | `gui/bui_shared.h:71` | `void addons_free(browser_window *w);` |
| `addons_from_page` | function | `gui/bui_shared.h:63` | `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);` |
| `addons_hover` | function | `gui/bui_shared.h:66` | `int addons_hover(browser_window *w, double x, double y);` |
| `addons_list` | function | `gui/bui_shared.h:56` | `size_t addons_list(browser_window *w, ext_entry *out, size_t cap);` |
| `addons_offer` | function | `gui/bui_shared.h:61` | `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why);` |
| `addons_offer_file` | function | `gui/bui_shared.h:62` | `int addons_offer_file(browser_window *w, const char *path, const char **why);` |
| `addons_paint` | function | `gui/bui_shared.h:70` | `void addons_paint(cairo_t *cr, browser_window *w);` |
| `addons_press` | function | `gui/bui_shared.h:65` | `int addons_press(browser_window *w, double x, double y);` |
| `addons_removed` | enum | `gui/bui_shared.h:55` | `` |
| `addons_step` | function | `gui/bui_shared.h:68` | `int addons_step(browser_window *w, uint64_t now);` |
| `addons_store_click` | function | `gui/bui_shared.h:73` | `void addons_store_click(browser_window *w);` |
| `addons_store_state` | function | `gui/bui_shared.h:72` | `int addons_store_state(const browser_window *w);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:737` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `alpha` | type_alias | `gui/bui_shared.h:855` | `typedef struct flow_fade { double alpha;` |
| `apply_auth` | function | `gui/bui_shared.h:210` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:1080` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:991` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:221` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:13` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:14` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:626` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_opens_line` | function | `gui/bui_shared.h:552` | `int atom_opens_line(const rd_doc *doc, size_t i);` |
| `atom_outer_width` | function | `gui/bui_shared.h:627` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:477` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:668` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:670` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `behind_count` | function | `gui/bui_shared.h:882` | `size_t behind_count(const browser_window *w, const rc_layout *L);` |
| `blank_gap_run` | function | `gui/bui_shared.h:609` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:952` | `void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:704` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:730` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:566` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:411` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:409` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:454` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:140` | `int bookmark_star_state(const browser_window *w);` |
| `bookmarks_field` | function | `gui/bui_shared.h:99` | `tf_field *bookmarks_field(browser_window *w);` |
| `bookmarks_field_changed` | function | `gui/bui_shared.h:100` | `void bookmarks_field_changed(browser_window *w);` |
| `bookmarks_focus_search` | function | `gui/bui_shared.h:98` | `void bookmarks_focus_search(browser_window *w);` |
| `bookmarks_free` | function | `gui/bui_shared.h:91` | `void bookmarks_free(browser_window *w);` |
| `bookmarks_hover` | function | `gui/bui_shared.h:96` | `int bookmarks_hover(browser_window *w, double x, double y);` |
| `bookmarks_key` | function | `gui/bui_shared.h:97` | `int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `bookmarks_load` | function | `gui/bui_shared.h:90` | `void bookmarks_load(browser_window *w);` |
| `bookmarks_open` | function | `gui/bui_shared.h:92` | `int bookmarks_open(browser_window *w, int history);` |
| `bookmarks_open_background` | function | `gui/bui_shared.h:95` | `int bookmarks_open_background(browser_window *w, double x, double y);` |
| `bookmarks_paint` | function | `gui/bui_shared.h:93` | `void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `bookmarks_press` | function | `gui/bui_shared.h:94` | `void bookmarks_press(browser_window *w, double x, double y);` |
| `border_default_color` | function | `gui/bui_shared.h:748` | `int border_default_color(const ui_theme *th);` |
| `box_alpha_now` | function | `gui/bui_shared.h:861` | `double box_alpha_now(const pv_box_def *def);` |
| `box_at_point` | function | `gui/bui_shared.h:828` | `int box_at_point(browser_window *w, double px, double py);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:535` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:464` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:849` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:742` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:563` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:764` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:586` | `int box_line_visible(int style);` |
| `box_min_content_w` | function | `gui/bui_shared.h:510` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `box_min_width` | function | `gui/bui_shared.h:466` | `double box_min_width(const pv_box_def *d, double cb_w);` |
| `box_on_window` | function | `gui/bui_shared.h:936` | `int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `box_pad_px` | function | `gui/bui_shared.h:465` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:741` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:739` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:591` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_path_of` | function | `gui/bui_shared.h:590` | `int box_path_of(const rd_doc *doc, int block_id, int *out);` |
| `box_shrink_width` | function | `gui/bui_shared.h:644` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:765` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:561` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:895` | `int box_within(const rd_doc *doc, int box, int root);` |
| `break_line` | function | `gui/bui_shared.h:414` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `bui_blur_cache_key` | variable | `gui/bui_shared.h:743` | `extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;` |
| `bui_draw_picture` | function | `gui/bui_shared.h:702` | `void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box...` |
| `bui_group_begin` | function | `gui/bui_shared.h:868` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid);` |
| `bui_group_end` | function | `gui/bui_shared.h:869` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const...` |
| `bui_linear_grad` | function | `gui/bui_shared.h:744` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:850` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:871` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const...` |
| `build_file_origin` | function | `gui/bui_shared.h:19` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:22` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:21` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:695` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `cap_outer_w` | function | `gui/bui_shared.h:506` | `double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);` |
| `caption_note` | function | `gui/bui_shared.h:376` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);` |
| `caption_place` | function | `gui/bui_shared.h:377` | `void caption_place(rc_layout *L, const rc_open_box *tbl);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:554` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_hidden` | function | `gui/bui_shared.h:160` | `int chrome_hidden(const browser_window *w);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:1122` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:396` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:203` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:1112` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `clipboard_copy` | function | `gui/bui_shared.h:1271` | `void clipboard_copy(browser_window *w);` |
| `clipboard_cut` | function | `gui/bui_shared.h:1272` | `void clipboard_cut(browser_window *w);` |
| `clipboard_from_page` | function | `gui/bui_shared.h:35` | `void clipboard_from_page(browser_window *w, const tab_page *page);` |
| `clipboard_paste` | function | `gui/bui_shared.h:1273` | `void clipboard_paste(browser_window *w);` |
| `clipboard_set` | function | `gui/bui_shared.h:29` | `void clipboard_set(browser_window *w, const char *text);` |
| `clipboard_set_image` | function | `gui/bui_shared.h:30` | `void clipboard_set_image(browser_window *w, cairo_surface_t *s);` |
| `close_all_boxes` | function | `gui/bui_shared.h:587` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:321` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:540` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:560` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_page_storage` | function | `gui/bui_shared.h:319` | `void collect_page_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:313` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:1131` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:1130` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:1132` | `int con_overflow(const browser_window *w);` |
| `cont_bound_box` | function | `gui/bui_shared.h:497` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);` |
| `cont_gap_px` | function | `gui/bui_shared.h:491` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:558` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:538` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:473` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:400` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:398` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:355` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_left` | function | `gui/bui_shared.h:360` | `double content_left(const browser_window *w);` |
| `content_margin_x` | function | `gui/bui_shared.h:357` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:358` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:690` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:692` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:689` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:694` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_on_line` | function | `gui/bui_shared.h:691` | `int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);` |
| `control_pad` | function | `gui/bui_shared.h:693` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `coop_adopt` | function | `gui/bui_shared.h:985` | `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);` |
| `coop_keeps` | function | `gui/bui_shared.h:984` | `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:463` | `int css_align_to_bt(int align_kw);` |
| `cull_band` | function | `gui/bui_shared.h:845` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);` |
| `cursor_at_point` | function | `gui/bui_shared.h:962` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:1186` | `extern const struct wl_data_device_listener data_device_listener;` |
| `debug_answer` | function | `gui/bui_shared.h:1153` | `void debug_answer(browser_window *w, int cmd, const char *text, size_t n);` |
| `debug_arm` | function | `gui/bui_shared.h:1150` | `void debug_arm(browser_window *w, tab *t);` |
| `debug_fd` | function | `gui/bui_shared.h:1144` | `int debug_fd(const browser_window *w);` |
| `debug_has_break` | function | `gui/bui_shared.h:1155` | `int debug_has_break(const browser_window *w, const char *file, size_t flen, int line);` |
| `debug_idle` | function | `gui/bui_shared.h:1146` | `void debug_idle(browser_window *w);` |
| `debug_is_on` | function | `gui/bui_shared.h:1149` | `int debug_is_on(const browser_window *w);` |
| `debug_key` | function | `gui/bui_shared.h:1154` | `int debug_key(browser_window *w, xkb_keysym_t sym, int shift);` |
| `debug_on_screen` | function | `gui/bui_shared.h:1151` | `void debug_on_screen(browser_window *w, const tab *t);` |
| `debug_reload` | function | `gui/bui_shared.h:1147` | `void debug_reload(browser_window *w);` |
| `debug_stopped` | function | `gui/bui_shared.h:1152` | `const char *debug_stopped(const browser_window *w);` |
| `debug_toggle_break` | function | `gui/bui_shared.h:1156` | `int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line);` |
| `debug_wake` | function | `gui/bui_shared.h:1145` | `void debug_wake(browser_window *w);` |
| `debug_watch` | function | `gui/bui_shared.h:1148` | `void debug_watch(browser_window *w, int open);` |
| `deco_listener` | variable | `gui/bui_shared.h:1128` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:592` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:490` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:489` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_anchor_floor` | function | `gui/bui_shared.h:605` | `void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);` |
| `defer_col_shrink_w` | function | `gui/bui_shared.h:634` | `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `defer_flush` | function | `gui/bui_shared.h:606` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:598` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:682` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:599` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:683` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:1098` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dir` | type_alias | `gui/bui_shared.h:54` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `dispatch_click` | function | `gui/bui_shared.h:1087` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:1188` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_key` | function | `gui/bui_shared.h:201` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:1191` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:341` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:1094` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:1092` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `doc_hit` | struct | `gui/bui_shared.h:1055` | `` |
| `doc_hit_at` | function | `gui/bui_shared.h:1070` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...` |
| `doc_pane` | type_alias | `gui/bui_shared.h:1054` | `typedef struct doc_pane doc_pane;` |
| `drain_fetch_results` | function | `gui/bui_shared.h:1111` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:697` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:364` | `void draw_scrollbar(cairo_t *cr, browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:405` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:322` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:395` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:451` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:539` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:474` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `end_line_before` | function | `gui/bui_shared.h:417` | `void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b);` |
| `ensure_buffer` | function | `gui/bui_shared.h:16` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:925` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:954` | `void export_png(browser_window *w);` |
| `ext_action_clicked` | function | `gui/bui_shared.h:1014` | `void ext_action_clicked(browser_window *w, size_t ext);` |
| `ext_action_count` | function | `gui/bui_shared.h:1018` | `int ext_action_count(const browser_window *w);` |
| `ext_action_fill` | function | `gui/bui_shared.h:1024` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` |
| `ext_action_name` | function | `gui/bui_shared.h:1021` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_action_tip` | function | `gui/bui_shared.h:1026` | `int ext_action_tip(browser_window *w, lp_preview *p);` |
| `ext_bg_start` | function | `gui/bui_shared.h:1003` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:1004` | `void ext_bg_stop(browser_window *w);` |
| `ext_entry` | struct | `gui/bui_shared.h:54` | `` |
| `ext_from_bg` | function | `gui/bui_shared.h:1012` | `void ext_from_bg(browser_window *w);` |
| `ext_gate_set` | function | `gui/bui_shared.h:257` | `void ext_gate_set(xh_group *g);` |
| `ext_grant_active` | function | `gui/bui_shared.h:1020` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_hdr_ask` | struct | `gui/bui_shared.h:263` | `` |
| `ext_hop` | function | `gui/bui_shared.h:287` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);` |
| `ext_icon_land` | function | `gui/bui_shared.h:1028` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` |
| `ext_icons_free` | function | `gui/bui_shared.h:1029` | `void ext_icons_free(browser_window *w);` |
| `ext_inject_drop` | function | `gui/bui_shared.h:1076` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);` |
| `ext_inject_lost` | function | `gui/bui_shared.h:1077` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);` |
| `ext_menu_clicked` | function | `gui/bui_shared.h:1279` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` |
| `ext_page_index` | function | `gui/bui_shared.h:1079` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:1030` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_async` | function | `gui/bui_shared.h:1041` | `void ext_panel_async(browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:1032` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_cursor` | function | `gui/bui_shared.h:1048` | `int ext_panel_cursor(const browser_window *w);` |
| `ext_panel_deliver` | function | `gui/bui_shared.h:1039` | `int ext_panel_deliver(browser_window *w, fetch_job *j);` |
| `ext_panel_editing` | function | `gui/bui_shared.h:1047` | `int ext_panel_editing(const browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:1034` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_fd` | function | `gui/bui_shared.h:1040` | `int ext_panel_fd(const browser_window *w);` |
| `ext_panel_key` | function | `gui/bui_shared.h:1046` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);` |
| `ext_panel_motion` | function | `gui/bui_shared.h:1044` | `int ext_panel_motion(browser_window *w, double px, double py);` |
| `ext_panel_open` | function | `gui/bui_shared.h:1031` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:1033` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:1038` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:1037` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_release` | function | `gui/bui_shared.h:1043` | `int ext_panel_release(browser_window *w, double px, double py);` |
| `ext_panel_select` | function | `gui/bui_shared.h:1251` | `void ext_panel_select(browser_window *w, dom_node_id node, int option);` |
| `ext_panel_step` | function | `gui/bui_shared.h:1036` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:1035` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_panel_uid` | function | `gui/bui_shared.h:1015` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext);` |
| `ext_panel_wheel` | function | `gui/bui_shared.h:1045` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta);` |
| `ext_reload` | function | `gui/bui_shared.h:1006` | `int ext_reload(browser_window *w);` |
| `ext_req` | struct | `gui/bui_shared.h:249` | `` |
| `ext_request_done` | function | `gui/bui_shared.h:261` | `void ext_request_done(ext_req *q, int status);` |
| `ext_request_file` | function | `gui/bui_shared.h:294` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);` |
| `ext_request_headers` | function | `gui/bui_shared.h:282` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `ext_route_page` | function | `gui/bui_shared.h:1010` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:1009` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_tabs_sync` | function | `gui/bui_shared.h:1013` | `void ext_tabs_sync(browser_window *w);` |
| `ext_window_gone` | function | `gui/bui_shared.h:1075` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:15` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:298` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:300` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:686` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_cut` | function | `gui/bui_shared.h:194` | `void field_cut(browser_window *w);` |
| `field_focus` | function | `gui/bui_shared.h:1270` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` |
| `field_focused` | function | `gui/bui_shared.h:190` | `ui_input_state *field_focused(const browser_window *w);` |
| `field_key` | function | `gui/bui_shared.h:196` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `field_motion` | function | `gui/bui_shared.h:198` | `int field_motion(browser_window *w, double x, double y);` |
| `field_paint` | function | `gui/bui_shared.h:191` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);` |
| `field_paste` | function | `gui/bui_shared.h:192` | `int field_paste(browser_window *w, const char *text, size_t len);` |
| `field_press` | function | `gui/bui_shared.h:197` | `void field_press(browser_window *w, double x, double y, int shift);` |
| `field_release` | function | `gui/bui_shared.h:199` | `void field_release(browser_window *w);` |
| `field_select_all` | function | `gui/bui_shared.h:195` | `void field_select_all(browser_window *w);` |
| `field_selected` | function | `gui/bui_shared.h:193` | `char *field_selected(const browser_window *w);` |
| `field_state_free` | function | `gui/bui_shared.h:188` | `void field_state_free(ui_input_state *st);` |
| `field_states_free` | function | `gui/bui_shared.h:189` | `void field_states_free(ui_input_state *st, size_t n);` |
| `field_text_height` | function | `gui/bui_shared.h:687` | `double field_text_height(const rd_block *b, double line_h);` |
| `field_wheel` | function | `gui/bui_shared.h:200` | `int field_wheel(browser_window *w, double x, double y, double dy);` |
| `files_forget` | function | `gui/bui_shared.h:1206` | `void files_forget(ui_input_state *st);` |
| `files_form_multipart` | function | `gui/bui_shared.h:1210` | `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);` |
| `files_from_page` | function | `gui/bui_shared.h:1209` | `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);` |
| `files_move` | function | `gui/bui_shared.h:1207` | `void files_move(ui_input_state *to, ui_input_state *from);` |
| `files_paint` | function | `gui/bui_shared.h:1212` | `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...` |
| `files_press` | function | `gui/bui_shared.h:1208` | `void files_press(browser_window *w, const rd_block *b);` |
| `files_width` | function | `gui/bui_shared.h:1211` | `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:306` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:930` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:165` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:163` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:183` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:754` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:1199` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:1198` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:1197` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:756` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:755` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `fit_container` | function | `gui/bui_shared.h:549` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);` |
| `flex_container_of` | function | `gui/bui_shared.h:662` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:502` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:531` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_band_begin` | function | `gui/bui_shared.h:640` | `int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j);` |
| `float_band_place` | function | `gui/bui_shared.h:641` | `void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `float_content_w` | function | `gui/bui_shared.h:603` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_declared_w` | function | `gui/bui_shared.h:602` | `double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_founder_box` | function | `gui/bui_shared.h:596` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:601` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:611` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:600` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:593` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:594` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `float_place_whole` | function | `gui/bui_shared.h:632` | `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `flow_emit_frag` | function | `gui/bui_shared.h:430` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_fade` | struct | `gui/bui_shared.h:855` | `` |
| `flow_group_close` | function | `gui/bui_shared.h:865` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_group_open` | function | `gui/bui_shared.h:862` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:863` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);` |
| `flow_matrix` | function | `gui/bui_shared.h:839` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_nested_block` | function | `gui/bui_shared.h:460` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_root_open` | function | `gui/bui_shared.h:864` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);` |
| `flow_row_close` | function | `gui/bui_shared.h:867` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_row_open` | function | `gui/bui_shared.h:866` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:435` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_span_shown` | function | `gui/bui_shared.h:846` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_text_block` | function | `gui/bui_shared.h:457` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_unproject` | function | `gui/bui_shared.h:841` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...` |
| `flush_line` | function | `gui/bui_shared.h:427` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:1081` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:326` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_from_page` | function | `gui/bui_shared.h:327` | `void fonts_from_page(browser_window *w, const tab_page *page);` |
| `fonts_grow` | function | `gui/bui_shared.h:328` | `void fonts_grow(browser_window *w);` |
| `fonts_sync` | function | `gui/bui_shared.h:329` | `void fonts_sync(browser_window *w);` |
| `form_fields` | function | `gui/bui_shared.h:1215` | `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);` |
| `frag_hold_check` | function | `gui/bui_shared.h:977` | `void frag_hold_check(browser_window *w);` |
| `frag_in_pass` | function | `gui/bui_shared.h:893` | `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f);` |
| `frag_matrix` | function | `gui/bui_shared.h:843` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...` |
| `frag_styled` | function | `gui/bui_shared.h:406` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:970` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:972` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_doc_geometry` | function | `gui/bui_shared.h:938` | `int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out);` |
| `frame_hover` | function | `gui/bui_shared.h:971` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_href_abs` | function | `gui/bui_shared.h:945` | `int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]);` |
| `frame_href_token` | function | `gui/bui_shared.h:943` | `int frame_href_token(const char *href);` |
| `frame_press` | function | `gui/bui_shared.h:969` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:951` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frame_window_in` | function | `gui/bui_shared.h:941` | `void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name);` |
| `frames_after_input` | function | `gui/bui_shared.h:968` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:989` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:164` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:162` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:1187` | `void freebug_copy_console(browser_window *w);` |
| `freebug_debug_changed` | function | `gui/bui_shared.h:1157` | `void freebug_debug_changed(browser_window *w, int was_stopped);` |
| `freebug_destroy` | function | `gui/bui_shared.h:1136` | `void freebug_destroy(browser_window *w);` |
| `freebug_geometry_sent` | function | `gui/bui_shared.h:1140` | `void freebug_geometry_sent(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:1172` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_idle` | function | `gui/bui_shared.h:1141` | `void freebug_idle(browser_window *w);` |
| `freebug_inspect` | function | `gui/bui_shared.h:1159` | `void freebug_inspect(browser_window *w, dom_node_id node, double x, double y);` |
| `freebug_is_open` | function | `gui/bui_shared.h:1138` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:1137` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:1139` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_peek` | function | `gui/bui_shared.h:1161` | `int freebug_peek(browser_window *w, dom_node_id node, double x, double y);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:1177` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:1174` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:1176` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:1133` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:1134` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:1135` | `void freebug_toggle(browser_window *w);` |
| `freebug_touch_page` | function | `gui/bui_shared.h:1142` | `void freebug_touch_page(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:23` | `int freedom_write_dir(char *out, size_t cap);` |
| `fullscreen_configured` | function | `gui/bui_shared.h:156` | `void fullscreen_configured(browser_window *w, int width, int height, int on);` |
| `fullscreen_escape` | function | `gui/bui_shared.h:154` | `int fullscreen_escape(browser_window *w);` |
| `fullscreen_from_page` | function | `gui/bui_shared.h:155` | `void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);` |
| `fullscreen_pointer` | function | `gui/bui_shared.h:159` | `void fullscreen_pointer(browser_window *w);` |
| `fullscreen_step` | function | `gui/bui_shared.h:157` | `int fullscreen_step(browser_window *w);` |
| `g_net_closed` | variable | `gui/bui_shared.h:222` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:220` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:911` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:1180` | `void go_omnibox(browser_window *w);` |
| `grid_cell` | struct | `gui/bui_shared.h:516` | `` |
| `grid_flow_columns` | function | `gui/bui_shared.h:520` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);` |
| `grid_intrinsic_w` | function | `gui/bui_shared.h:528` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `grid_item_cell` | function | `gui/bui_shared.h:517` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);` |
| `grid_solve_columns` | function | `gui/bui_shared.h:523` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `grow_container` | function | `gui/bui_shared.h:544` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:541` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:235` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_ext_fetch` | function | `gui/bui_shared.h:225` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:239` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:243` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_load_free` | function | `gui/bui_shared.h:1051` | `void gui_load_free(gui_load *g);` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:232` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:233` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:234` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:919` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:918` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:317` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:228` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:324` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:323` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:988` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:1195` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:992` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:955` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:957` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:958` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `holds` | function | `gui/bui_shared.h:637` | `* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int...` |
| `host_from_url` | function | `gui/bui_shared.h:151` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `host_list_edit` | function | `gui/bui_shared.h:26` | `int host_list_edit(browser_window *w, int sel, const char *host, int add);` |
| `host_list_ensure` | function | `gui/bui_shared.h:147` | `int host_list_ensure(browser_window *w, int sel, const char *host, int *added);` |
| `hot_actionable` | function | `gui/bui_shared.h:368` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:359` | `double html_center_offset(const browser_window *w);` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
