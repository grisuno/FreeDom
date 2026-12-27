# Symbols (page 5 of 42)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ext_panel_close` | function | `gui/bui_popup.c:195` | `void ext_panel_close(browser_window *w)` |
| `ext_panel_cursor` | function | `gui/bui_popup.c:476` | `int ext_panel_cursor(const browser_window *w)` |
| `ext_panel_deliver` | function | `gui/bui_popup.c:250` | `int ext_panel_deliver(browser_window *w, fetch_job *j)` |
| `ext_panel_editing` | function | `gui/bui_popup.c:519` | `int ext_panel_editing(const browser_window *w)` |
| `ext_panel_event` | function | `gui/bui_popup.c:322` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)` |
| `ext_panel_fd` | function | `gui/bui_popup.c:336` | `int ext_panel_fd(const browser_window *w)` |
| `ext_panel_key` | function | `gui/bui_popup.c:494` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)` |
| `ext_panel_motion` | function | `gui/bui_popup.c:455` | `int ext_panel_motion(browser_window *w, double px, double py)` |
| `ext_panel_open` | function | `gui/bui_popup.c:217` | `void ext_panel_open(browser_window *w, int action)` |
| `ext_panel_owns` | function | `gui/bui_popup.c:276` | `int ext_panel_owns(const browser_window *w, uint32_t uid)` |
| `ext_panel_paint` | function | `gui/bui_popup.c:523` | `void ext_panel_paint(cairo_t *cr, browser_window *w)` |
| `ext_panel_press` | function | `gui/bui_popup.c:407` | `int ext_panel_press(browser_window *w, double px, double py)` |
| `ext_panel_release` | function | `gui/bui_popup.c:434` | `int ext_panel_release(browser_window *w, double px, double py)` |
| `ext_panel_select` | function | `gui/bui_popup.c:313` | `void ext_panel_select(browser_window *w, dom_node_id node, int option)` |
| `ext_panel_step` | function | `gui/bui_popup.c:383` | `void ext_panel_step(browser_window *w)` |
| `ext_panel_timeout` | function | `gui/bui_popup.c:377` | `int ext_panel_timeout(const browser_window *w, uint64_t now)` |
| `ext_panel_uid` | function | `gui/bui_popup.c:272` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext)` |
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
| `SET_NOTE_MAX` | macro | `gui/bui_settings.c:14` | `#define SET_NOTE_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_settings.c:8` | `#define _GNU_SOURCE` |
| `activate` | function | `gui/bui_settings.c:444` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:293` | `static void add_typed_host(browser_window *w)` |
| `bit` | function | `gui/bui_settings.c:127` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:70` | `static int by_name(const void *a, const void *b)` |
| `choose_engine` | function | `gui/bui_settings.c:273` | `static void choose_engine(browser_window *w, int e)` |
| `edit_host` | function | `gui/bui_settings.c:253` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `exts_refresh` | function | `gui/bui_settings.c:95` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:308` | `static int field_number(const tf_field *f, double *v)` |
| `forget_history` | function | `gui/bui_settings.c:207` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:61` | `` |
| `hosts_free` | function | `gui/bui_settings.c:54` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:73` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:114` | `static void identity_to_fields(browser_window *w)` |
| `install_picked` | function | `gui/bui_settings.c:432` | `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `list_set` | function | `gui/bui_settings.c:48` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:49` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:50` | `static int list_window_id(stp_list l)` |
| `lock_refresh` | function | `gui/bui_settings.c:348` | `static void lock_refresh(browser_window *w)` |
| `logs_note` | function | `gui/bui_settings.c:129` | `const char *logs_note(char *out, size_t cap)` |
| `move_lists` | function | `gui/bui_settings.c:378` | `static void move_lists(browser_window *w, int seal)` |
| `open_ext_options` | function | `gui/bui_settings.c:421` | `static void open_ext_options(browser_window *w, size_t i)` |
| `panel_layout` | function | `gui/bui_settings.c:139` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:196` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `passwords_forget` | function | `gui/bui_settings.c:341` | `static void passwords_forget(struct settings_panel *p)` |
| `pick_host` | function | `gui/bui_settings.c:63` | `static int pick_host(void *ctx, const char *domain)` |
| `remove_ext` | function | `gui/bui_settings.c:402` | `static void remove_ext(browser_window *w, size_t i)` |
| `save_identity` | function | `gui/bui_settings.c:317` | `static void save_identity(browser_window *w)` |
| `save_password` | function | `gui/bui_settings.c:354` | `static void save_password(browser_window *w, int take_away)` |
| `settings_exts_changed` | function | `gui/bui_settings.c:110` | `void settings_exts_changed(browser_window *w)` |
| `settings_field` | function | `gui/bui_settings.c:536` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:541` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:567` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:508` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:560` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:574` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_open` | function | `gui/bui_settings.c:516` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:606` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:16` | `` |
| `settings_press` | function | `gui/bui_settings.c:548` | `void settings_press(browser_window *w, double x, double y)` |
| `toggle_ext` | function | `gui/bui_settings.c:394` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:214` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `ADDONS_MAX` | macro | `gui/bui_shared.h:53` | `#define ADDONS_MAX` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:460` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `PICKER_MAX_FILES` | macro | `gui/bui_shared.h:1244` | `#define PICKER_MAX_FILES` |
| `SVG_EMBEDDED_MAX` | macro | `gui/bui_shared.h:972` | `#define SVG_EMBEDDED_MAX` |
| `UI_FADE_REACH` | macro | `gui/bui_shared.h:879` | `#define UI_FADE_REACH` |
| `aa_commit` | function | `gui/bui_shared.h:24` | `void aa_commit(browser_window *w);` |
| `action_ext` | function | `gui/bui_shared.h:1047` | `size_t action_ext(const browser_window *w, int k);` |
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
| `align_inline_boxes` | function | `gui/bui_shared.h:762` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `alpha` | type_alias | `gui/bui_shared.h:880` | `typedef struct flow_fade { double alpha;` |
| `apply_auth` | function | `gui/bui_shared.h:226` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:1105` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:1016` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:237` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:13` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:14` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:649` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_opens_line` | function | `gui/bui_shared.h:571` | `int atom_opens_line(const rd_doc *doc, size_t i);` |
| `atom_outer_width` | function | `gui/bui_shared.h:650` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:496` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:691` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:693` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `behind_count` | function | `gui/bui_shared.h:907` | `size_t behind_count(const browser_window *w, const rc_layout *L);` |
| `blank_gap_run` | function | `gui/bui_shared.h:628` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:977` | `void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:727` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:755` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:585` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:430` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:428` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:473` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:156` | `int bookmark_star_state(const browser_window *w);` |
| `bookmarks_field` | function | `gui/bui_shared.h:102` | `tf_field *bookmarks_field(browser_window *w);` |
| `bookmarks_field_changed` | function | `gui/bui_shared.h:103` | `void bookmarks_field_changed(browser_window *w);` |
| `bookmarks_focus_search` | function | `gui/bui_shared.h:101` | `void bookmarks_focus_search(browser_window *w);` |
| `bookmarks_forget` | function | `gui/bui_shared.h:92` | `int bookmarks_forget(browser_window *w);` |
| `bookmarks_free` | function | `gui/bui_shared.h:94` | `void bookmarks_free(browser_window *w);` |
| `bookmarks_hover` | function | `gui/bui_shared.h:99` | `int bookmarks_hover(browser_window *w, double x, double y);` |
| `bookmarks_key` | function | `gui/bui_shared.h:100` | `int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `bookmarks_load` | function | `gui/bui_shared.h:93` | `void bookmarks_load(browser_window *w);` |
| `bookmarks_open` | function | `gui/bui_shared.h:95` | `int bookmarks_open(browser_window *w, int history);` |
| `bookmarks_open_background` | function | `gui/bui_shared.h:98` | `int bookmarks_open_background(browser_window *w, double x, double y);` |
| `bookmarks_paint` | function | `gui/bui_shared.h:96` | `void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `bookmarks_press` | function | `gui/bui_shared.h:97` | `void bookmarks_press(browser_window *w, double x, double y);` |
| `border_default_color` | function | `gui/bui_shared.h:773` | `int border_default_color(const ui_theme *th);` |
| `box_alpha_now` | function | `gui/bui_shared.h:886` | `double box_alpha_now(const pv_box_def *def);` |
| `box_at_point` | function | `gui/bui_shared.h:853` | `int box_at_point(browser_window *w, double px, double py);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:554` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:483` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:874` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:767` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:582` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:789` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:605` | `int box_line_visible(int style);` |
| `box_min_content_w` | function | `gui/bui_shared.h:529` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `box_min_width` | function | `gui/bui_shared.h:485` | `double box_min_width(const pv_box_def *d, double cb_w);` |
| `box_on_window` | function | `gui/bui_shared.h:961` | `int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `box_pad_px` | function | `gui/bui_shared.h:484` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:766` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:764` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:610` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_path_of` | function | `gui/bui_shared.h:609` | `int box_path_of(const rd_doc *doc, int block_id, int *out);` |
| `box_shrink_width` | function | `gui/bui_shared.h:667` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:790` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:580` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:920` | `int box_within(const rd_doc *doc, int box, int root);` |
| `break_line` | function | `gui/bui_shared.h:433` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `bui_blur_cache_key` | variable | `gui/bui_shared.h:768` | `extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;` |
| `bui_draw_picture` | function | `gui/bui_shared.h:725` | `void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box...` |
| `bui_group_begin` | function | `gui/bui_shared.h:893` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid);` |
| `bui_group_end` | function | `gui/bui_shared.h:894` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const...` |
| `bui_linear_grad` | function | `gui/bui_shared.h:769` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:875` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:896` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const...` |
| `build_file_origin` | function | `gui/bui_shared.h:19` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:22` | `int build_impersonate_optin(void);` |
| `button_box_width` | function | `gui/bui_shared.h:718` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `cap_outer_w` | function | `gui/bui_shared.h:525` | `double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);` |
| `caption_note` | function | `gui/bui_shared.h:395` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);` |
| `caption_place` | function | `gui/bui_shared.h:396` | `void caption_place(rc_layout *L, const rc_open_box *tbl);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:573` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_hidden` | function | `gui/bui_shared.h:176` | `int chrome_hidden(const browser_window *w);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:1147` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:415` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:219` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:1137` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `clipboard_copy` | function | `gui/bui_shared.h:1296` | `void clipboard_copy(browser_window *w);` |
| `clipboard_cut` | function | `gui/bui_shared.h:1297` | `void clipboard_cut(browser_window *w);` |
| `clipboard_from_page` | function | `gui/bui_shared.h:35` | `void clipboard_from_page(browser_window *w, const tab_page *page);` |
| `clipboard_paste` | function | `gui/bui_shared.h:1298` | `void clipboard_paste(browser_window *w);` |
| `clipboard_set` | function | `gui/bui_shared.h:29` | `void clipboard_set(browser_window *w, const char *text);` |
| `clipboard_set_image` | function | `gui/bui_shared.h:30` | `void clipboard_set_image(browser_window *w, cairo_surface_t *s);` |
| `close_all_boxes` | function | `gui/bui_shared.h:606` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:338` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:559` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:579` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_page_storage` | function | `gui/bui_shared.h:336` | `void collect_page_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:330` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:1156` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:1155` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:1157` | `int con_overflow(const browser_window *w);` |
| `cont_bound_box` | function | `gui/bui_shared.h:516` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);` |
| `cont_gap_px` | function | `gui/bui_shared.h:510` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:577` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:557` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:492` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:419` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:417` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:374` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_left` | function | `gui/bui_shared.h:379` | `double content_left(const browser_window *w);` |
| `content_margin_x` | function | `gui/bui_shared.h:376` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:377` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:713` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:715` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:712` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:717` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_on_line` | function | `gui/bui_shared.h:714` | `int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);` |
| `control_pad` | function | `gui/bui_shared.h:716` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `coop_adopt` | function | `gui/bui_shared.h:1010` | `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);` |
| `coop_keeps` | function | `gui/bui_shared.h:1009` | `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:482` | `int css_align_to_bt(int align_kw);` |
| `cull_band` | function | `gui/bui_shared.h:870` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);` |
| `cursor_at_point` | function | `gui/bui_shared.h:987` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:1211` | `extern const struct wl_data_device_listener data_device_listener;` |
| `debug_answer` | function | `gui/bui_shared.h:1178` | `void debug_answer(browser_window *w, int cmd, const char *text, size_t n);` |
| `debug_arm` | function | `gui/bui_shared.h:1175` | `void debug_arm(browser_window *w, tab *t);` |
| `debug_fd` | function | `gui/bui_shared.h:1169` | `int debug_fd(const browser_window *w);` |
| `debug_has_break` | function | `gui/bui_shared.h:1180` | `int debug_has_break(const browser_window *w, const char *file, size_t flen, int line);` |
| `debug_idle` | function | `gui/bui_shared.h:1171` | `void debug_idle(browser_window *w);` |
| `debug_is_on` | function | `gui/bui_shared.h:1174` | `int debug_is_on(const browser_window *w);` |
| `debug_key` | function | `gui/bui_shared.h:1179` | `int debug_key(browser_window *w, xkb_keysym_t sym, int shift);` |
| `debug_on_screen` | function | `gui/bui_shared.h:1176` | `void debug_on_screen(browser_window *w, const tab *t);` |
| `debug_reload` | function | `gui/bui_shared.h:1172` | `void debug_reload(browser_window *w);` |
| `debug_stopped` | function | `gui/bui_shared.h:1177` | `const char *debug_stopped(const browser_window *w);` |
| `debug_toggle_break` | function | `gui/bui_shared.h:1181` | `int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line);` |
| `debug_wake` | function | `gui/bui_shared.h:1170` | `void debug_wake(browser_window *w);` |
| `debug_watch` | function | `gui/bui_shared.h:1173` | `void debug_watch(browser_window *w, int open);` |
| `deco_listener` | variable | `gui/bui_shared.h:1153` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:611` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:509` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:508` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_anchor_floor` | function | `gui/bui_shared.h:624` | `void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);` |
| `defer_col_shrink_w` | function | `gui/bui_shared.h:657` | `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `defer_flush` | function | `gui/bui_shared.h:625` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:617` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:705` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:618` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:706` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:1123` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dir` | type_alias | `gui/bui_shared.h:54` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `dispatch_click` | function | `gui/bui_shared.h:1112` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:1213` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_key` | function | `gui/bui_shared.h:217` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:1216` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:358` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:1119` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:1117` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `doc_hit` | struct | `gui/bui_shared.h:1080` | `` |
| `doc_hit_at` | function | `gui/bui_shared.h:1095` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...` |
| `doc_pane` | type_alias | `gui/bui_shared.h:1079` | `typedef struct doc_pane doc_pane;` |
| `drain_fetch_results` | function | `gui/bui_shared.h:1136` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:720` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:383` | `void draw_scrollbar(cairo_t *cr, browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:424` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:339` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:414` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:470` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:558` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:493` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `end_line_before` | function | `gui/bui_shared.h:436` | `void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b);` |
| `ensure_buffer` | function | `gui/bui_shared.h:16` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:950` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:979` | `void export_png(browser_window *w);` |
| `ext_action_clicked` | function | `gui/bui_shared.h:1039` | `void ext_action_clicked(browser_window *w, size_t ext);` |
| `ext_action_count` | function | `gui/bui_shared.h:1043` | `int ext_action_count(const browser_window *w);` |
| `ext_action_fill` | function | `gui/bui_shared.h:1049` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` |
| `ext_action_name` | function | `gui/bui_shared.h:1046` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_action_tip` | function | `gui/bui_shared.h:1051` | `int ext_action_tip(browser_window *w, lp_preview *p);` |
| `ext_bg_start` | function | `gui/bui_shared.h:1028` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:1029` | `void ext_bg_stop(browser_window *w);` |
| `ext_entry` | struct | `gui/bui_shared.h:54` | `` |
| `ext_from_bg` | function | `gui/bui_shared.h:1037` | `void ext_from_bg(browser_window *w);` |
| `ext_gate_set` | function | `gui/bui_shared.h:273` | `void ext_gate_set(xh_group *g);` |
| `ext_grant_active` | function | `gui/bui_shared.h:1045` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_hdr_ask` | struct | `gui/bui_shared.h:279` | `` |
| `ext_hop` | function | `gui/bui_shared.h:304` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);` |
| `ext_icon_land` | function | `gui/bui_shared.h:1053` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` |
| `ext_icons_free` | function | `gui/bui_shared.h:1054` | `void ext_icons_free(browser_window *w);` |
| `ext_inject_drop` | function | `gui/bui_shared.h:1101` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);` |
| `ext_inject_lost` | function | `gui/bui_shared.h:1102` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);` |
| `ext_menu_clicked` | function | `gui/bui_shared.h:1304` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` |
| `ext_page_index` | function | `gui/bui_shared.h:1104` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:1055` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_async` | function | `gui/bui_shared.h:1066` | `void ext_panel_async(browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:1057` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_cursor` | function | `gui/bui_shared.h:1073` | `int ext_panel_cursor(const browser_window *w);` |
| `ext_panel_deliver` | function | `gui/bui_shared.h:1064` | `int ext_panel_deliver(browser_window *w, fetch_job *j);` |
| `ext_panel_editing` | function | `gui/bui_shared.h:1072` | `int ext_panel_editing(const browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:1059` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_fd` | function | `gui/bui_shared.h:1065` | `int ext_panel_fd(const browser_window *w);` |
| `ext_panel_key` | function | `gui/bui_shared.h:1071` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);` |
| `ext_panel_motion` | function | `gui/bui_shared.h:1069` | `int ext_panel_motion(browser_window *w, double px, double py);` |
| `ext_panel_open` | function | `gui/bui_shared.h:1056` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:1058` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:1063` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:1062` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_release` | function | `gui/bui_shared.h:1068` | `int ext_panel_release(browser_window *w, double px, double py);` |
| `ext_panel_select` | function | `gui/bui_shared.h:1276` | `void ext_panel_select(browser_window *w, dom_node_id node, int option);` |
| `ext_panel_step` | function | `gui/bui_shared.h:1061` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:1060` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_panel_uid` | function | `gui/bui_shared.h:1040` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext);` |
| `ext_panel_wheel` | function | `gui/bui_shared.h:1070` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta);` |
| `ext_reload` | function | `gui/bui_shared.h:1031` | `int ext_reload(browser_window *w);` |
| `ext_req` | struct | `gui/bui_shared.h:265` | `` |
| `ext_request_done` | function | `gui/bui_shared.h:277` | `void ext_request_done(ext_req *q, int status);` |
| `ext_request_file` | function | `gui/bui_shared.h:311` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);` |
| `ext_request_headers` | function | `gui/bui_shared.h:299` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `ext_route_page` | function | `gui/bui_shared.h:1035` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:1034` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_tabs_sync` | function | `gui/bui_shared.h:1038` | `void ext_tabs_sync(browser_window *w);` |
| `ext_window_gone` | function | `gui/bui_shared.h:1100` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:15` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:315` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:317` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:709` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_cut` | function | `gui/bui_shared.h:210` | `void field_cut(browser_window *w);` |
| `field_focus` | function | `gui/bui_shared.h:1295` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` |
| `field_focused` | function | `gui/bui_shared.h:206` | `ui_input_state *field_focused(const browser_window *w);` |
| `field_key` | function | `gui/bui_shared.h:212` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `field_motion` | function | `gui/bui_shared.h:214` | `int field_motion(browser_window *w, double x, double y);` |
| `field_paint` | function | `gui/bui_shared.h:207` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);` |
| `field_paste` | function | `gui/bui_shared.h:208` | `int field_paste(browser_window *w, const char *text, size_t len);` |
| `field_press` | function | `gui/bui_shared.h:213` | `void field_press(browser_window *w, double x, double y, int shift);` |
| `field_release` | function | `gui/bui_shared.h:215` | `void field_release(browser_window *w);` |
| `field_select_all` | function | `gui/bui_shared.h:211` | `void field_select_all(browser_window *w);` |
| `field_selected` | function | `gui/bui_shared.h:209` | `char *field_selected(const browser_window *w);` |
| `field_state_free` | function | `gui/bui_shared.h:204` | `void field_state_free(ui_input_state *st);` |
| `field_states_free` | function | `gui/bui_shared.h:205` | `void field_states_free(ui_input_state *st, size_t n);` |
| `field_text_height` | function | `gui/bui_shared.h:710` | `double field_text_height(const rd_block *b, double line_h);` |
| `field_wheel` | function | `gui/bui_shared.h:216` | `int field_wheel(browser_window *w, double x, double y, double dy);` |
| `files_forget` | function | `gui/bui_shared.h:1231` | `void files_forget(ui_input_state *st);` |
| `files_form_multipart` | function | `gui/bui_shared.h:1235` | `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);` |
| `files_from_page` | function | `gui/bui_shared.h:1234` | `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);` |
| `files_move` | function | `gui/bui_shared.h:1232` | `void files_move(ui_input_state *to, ui_input_state *from);` |
| `files_paint` | function | `gui/bui_shared.h:1237` | `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...` |
| `files_press` | function | `gui/bui_shared.h:1233` | `void files_press(browser_window *w, const rd_block *b);` |
| `files_width` | function | `gui/bui_shared.h:1236` | `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:323` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:955` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:181` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:179` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:199` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:779` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:1224` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:1223` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:1222` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:781` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:780` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `fit_container` | function | `gui/bui_shared.h:568` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);` |
| `flex_container_of` | function | `gui/bui_shared.h:685` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:521` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:550` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_band_begin` | function | `gui/bui_shared.h:663` | `int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j);` |
| `float_band_place` | function | `gui/bui_shared.h:664` | `void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `float_content_w` | function | `gui/bui_shared.h:622` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_declared_w` | function | `gui/bui_shared.h:621` | `double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_founder_box` | function | `gui/bui_shared.h:615` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:620` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:630` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:619` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:612` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:613` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `float_place_whole` | function | `gui/bui_shared.h:655` | `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `flow_emit_frag` | function | `gui/bui_shared.h:449` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_fade` | struct | `gui/bui_shared.h:880` | `` |
| `flow_group_close` | function | `gui/bui_shared.h:890` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_group_open` | function | `gui/bui_shared.h:887` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:888` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);` |
| `flow_matrix` | function | `gui/bui_shared.h:864` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_nested_block` | function | `gui/bui_shared.h:479` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_root_open` | function | `gui/bui_shared.h:889` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);` |
| `flow_row_close` | function | `gui/bui_shared.h:892` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_row_open` | function | `gui/bui_shared.h:891` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:454` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_span_shown` | function | `gui/bui_shared.h:871` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_text_block` | function | `gui/bui_shared.h:476` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_unproject` | function | `gui/bui_shared.h:866` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...` |
| `flush_line` | function | `gui/bui_shared.h:446` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:1106` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:343` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_from_page` | function | `gui/bui_shared.h:344` | `void fonts_from_page(browser_window *w, const tab_page *page);` |
| `fonts_grow` | function | `gui/bui_shared.h:345` | `void fonts_grow(browser_window *w);` |
| `fonts_sync` | function | `gui/bui_shared.h:346` | `void fonts_sync(browser_window *w);` |
| `form_fields` | function | `gui/bui_shared.h:1240` | `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);` |
| `frag_hold_check` | function | `gui/bui_shared.h:1002` | `void frag_hold_check(browser_window *w);` |
| `frag_in_pass` | function | `gui/bui_shared.h:918` | `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f);` |
| `frag_matrix` | function | `gui/bui_shared.h:868` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...` |
| `frag_styled` | function | `gui/bui_shared.h:425` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:995` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:997` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_doc_geometry` | function | `gui/bui_shared.h:963` | `int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out);` |
| `frame_hover` | function | `gui/bui_shared.h:996` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_href_abs` | function | `gui/bui_shared.h:970` | `int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]);` |
| `frame_href_token` | function | `gui/bui_shared.h:968` | `int frame_href_token(const char *href);` |
| `frame_press` | function | `gui/bui_shared.h:994` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:976` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frame_window_in` | function | `gui/bui_shared.h:966` | `void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name);` |
| `frames_after_input` | function | `gui/bui_shared.h:993` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:1014` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:180` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:178` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:1212` | `void freebug_copy_console(browser_window *w);` |
| `freebug_debug_changed` | function | `gui/bui_shared.h:1182` | `void freebug_debug_changed(browser_window *w, int was_stopped);` |
| `freebug_destroy` | function | `gui/bui_shared.h:1161` | `void freebug_destroy(browser_window *w);` |
| `freebug_geometry_sent` | function | `gui/bui_shared.h:1165` | `void freebug_geometry_sent(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:1197` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_idle` | function | `gui/bui_shared.h:1166` | `void freebug_idle(browser_window *w);` |
| `freebug_inspect` | function | `gui/bui_shared.h:1184` | `void freebug_inspect(browser_window *w, dom_node_id node, double x, double y);` |
| `freebug_is_open` | function | `gui/bui_shared.h:1163` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:1162` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:1164` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_peek` | function | `gui/bui_shared.h:1186` | `int freebug_peek(browser_window *w, dom_node_id node, double x, double y);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:1202` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:1199` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:1201` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:1158` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:1159` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:1160` | `void freebug_toggle(browser_window *w);` |
| `freebug_touch_page` | function | `gui/bui_shared.h:1167` | `void freebug_touch_page(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:23` | `int freedom_write_dir(char *out, size_t cap);` |
| `fullscreen_configured` | function | `gui/bui_shared.h:172` | `void fullscreen_configured(browser_window *w, int width, int height, int on);` |
| `fullscreen_escape` | function | `gui/bui_shared.h:170` | `int fullscreen_escape(browser_window *w);` |
| `fullscreen_from_page` | function | `gui/bui_shared.h:171` | `void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);` |
| `fullscreen_pointer` | function | `gui/bui_shared.h:175` | `void fullscreen_pointer(browser_window *w);` |
| `fullscreen_step` | function | `gui/bui_shared.h:173` | `int fullscreen_step(browser_window *w);` |
| `g_net_closed` | variable | `gui/bui_shared.h:238` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:236` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:936` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:1205` | `void go_omnibox(browser_window *w);` |
| `grid_cell` | struct | `gui/bui_shared.h:535` | `` |
| `grid_flow_columns` | function | `gui/bui_shared.h:539` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);` |
| `grid_intrinsic_w` | function | `gui/bui_shared.h:547` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `grid_item_cell` | function | `gui/bui_shared.h:536` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);` |
| `grid_solve_columns` | function | `gui/bui_shared.h:542` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `grow_container` | function | `gui/bui_shared.h:563` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:560` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:251` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_ext_fetch` | function | `gui/bui_shared.h:241` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:255` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:259` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_load_free` | function | `gui/bui_shared.h:1076` | `void gui_load_free(gui_load *g);` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
