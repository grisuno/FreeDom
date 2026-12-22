# Symbols (page 3 of 33)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `width` | function | `gui/bui_items.c:721` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `_GNU_SOURCE` | macro | `gui/bui_keys.c:6` | `#define _GNU_SOURCE` |
| `clipboard_copy` | function | `gui/bui_keys.c:304` | `void clipboard_copy(browser_window *w)` |
| `clipboard_cut` | function | `gui/bui_keys.c:362` | `void clipboard_cut(browser_window *w)` |
| `clipboard_from_page` | function | `gui/bui_keys.c:352` | `void clipboard_from_page(browser_window *w, const tab_page *page)` |
| `clipboard_set` | function | `gui/bui_keys.c:334` | `void clipboard_set(browser_window *w, const char *text)` |
| `control` | function | `gui/bui_keys.c:3` | `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...` |
| `data_device_data_offer` | function | `gui/bui_keys.c:47` | `static void data_device_data_offer(void *data, struct wl_data_device *dev,                       ...` |
| `data_device_drop` | function | `gui/bui_keys.c:88` | `static void data_device_drop(void *d, struct wl_data_device *dev)` |
| `data_device_enter` | function | `gui/bui_keys.c:78` | `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,              ...` |
| `data_device_leave` | function | `gui/bui_keys.c:83` | `static void data_device_leave(void *d, struct wl_data_device *dev)` |
| `data_device_motion` | function | `gui/bui_keys.c:84` | `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,                  ...` |
| `data_device_selection` | function | `gui/bui_keys.c:59` | `static void data_device_selection(void *data, struct wl_data_device *dev,                        ...` |
| `data_offer_action` | function | `gui/bui_keys.c:37` | `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_offer_source_actions` | function | `gui/bui_keys.c:34` | `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)` |
| `data_source_cancelled` | function | `gui/bui_keys.c:99` | `static void data_source_cancelled(void *data, struct wl_data_source *src)` |
| `data_source_send` | function | `gui/bui_keys.c:105` | `static void data_source_send(void *data, struct wl_data_source *src,                             ...` |
| `data_source_target` | function | `gui/bui_keys.c:118` | `static void data_source_target(void *d, struct wl_data_source *s, const char *m)` |
| `dispatch_js_event` | function | `gui/bui_keys.c:464` | `void dispatch_js_event(browser_window *w, dom_node_id node_id,                               cons...` |
| `dispatch_key` | function | `gui/bui_keys.c:701` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...` |
| `dispatch_mouse_release` | function | `gui/bui_keys.c:505` | `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)` |
| `fip_click` | function | `gui/bui_keys.c:605` | `int fip_click(browser_window *w, double x, double y)` |
| `fip_close_bar` | function | `gui/bui_keys.c:535` | `void fip_close_bar(browser_window *w)` |
| `fip_edited` | function | `gui/bui_keys.c:555` | `static void fip_edited(browser_window *w)` |
| `fip_focus` | function | `gui/bui_keys.c:515` | `static void fip_focus(browser_window *w)` |
| `fip_hot_at` | function | `gui/bui_keys.c:620` | `chl_find_part fip_hot_at(const browser_window *w, double x, double y)` |
| `fip_key` | function | `gui/bui_keys.c:572` | `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,       ...` |
| `fip_open_bar` | function | `gui/bui_keys.c:524` | `void fip_open_bar(browser_window *w)` |
| `fip_step` | function | `gui/bui_keys.c:546` | `static void fip_step(browser_window *w, int dir)` |
| `fip_type` | function | `gui/bui_keys.c:561` | `static void fip_type(browser_window *w, const char *s, size_t n)` |
| `focus_next_field` | function | `gui/bui_keys.c:715` | `static void focus_next_field(browser_window *w, int dir)` |
| `freebug_copy_console` | function | `gui/bui_keys.c:130` | `void freebug_copy_console(browser_window *w)` |
| `handle_key_press` | function | `gui/bui_keys.c:733` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `insert_pasted_text` | function | `gui/bui_keys.c:206` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `key_is_repeatable` | function | `gui/bui_keys.c:1169` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_mark_sent` | function | `gui/bui_keys.c:672` | `static void key_mark_sent(browser_window *w)` |
| `key_released` | function | `gui/bui_keys.c:676` | `static void key_released(browser_window *w, uint32_t key)` |
| `key_repeat_arm` | function | `gui/bui_keys.c:1185` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/bui_keys.c:1209` | `void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/bui_keys.c:1198` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/bui_keys.c:407` | `const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/bui_keys.c:434` | `int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/bui_keys.c:392` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/bui_keys.c:1223` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/bui_keys.c:371` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/bui_keys.c:399` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/bui_keys.c:1265` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/bui_keys.c:1274` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `loop` | function | `gui/bui_keys.c:189` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `mime_is_text` | function | `gui/bui_keys.c:16` | `static int mime_is_text(const char *mime)` |
| `mouse_item` | function | `gui/bui_keys.c:481` | `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...` |
| `page_key_default` | function | `gui/bui_keys.c:628` | `void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `BALANCE_MAX_LINES` | macro | `gui/bui_layout.h:624` | `#define BALANCE_MAX_LINES` |
| `BOX_HIT_MAX` | macro | `gui/bui_layout.h:798` | `#define BOX_HIT_MAX` |
| `BUI_CONIC_SLICES` | macro | `gui/bui_layout.h:709` | `#define BUI_CONIC_SLICES` |
| `FBW_COPY_BTN_H` | macro | `gui/bui_layout.h:829` | `#define FBW_COPY_BTN_H` |
| `FBW_COPY_BTN_W` | macro | `gui/bui_layout.h:828` | `#define FBW_COPY_BTN_W` |
| `FBW_GUTTER` | macro | `gui/bui_layout.h:825` | `#define FBW_GUTTER` |
| `FBW_H` | macro | `gui/bui_layout.h:818` | `#define FBW_H` |
| `FBW_HEADER` | macro | `gui/bui_layout.h:819` | `#define FBW_HEADER` |
| `FBW_LINE` | macro | `gui/bui_layout.h:824` | `#define FBW_LINE` |
| `FBW_MAX_SPLIT` | macro | `gui/bui_layout.h:827` | `#define FBW_MAX_SPLIT` |
| `FBW_MIN_SPLIT` | macro | `gui/bui_layout.h:826` | `#define FBW_MIN_SPLIT` |
| `FBW_PAD` | macro | `gui/bui_layout.h:823` | `#define FBW_PAD` |
| `FBW_TABBAR` | macro | `gui/bui_layout.h:820` | `#define FBW_TABBAR` |
| `FBW_TAB_PAD` | macro | `gui/bui_layout.h:822` | `#define FBW_TAB_PAD` |
| `FBW_TOP` | macro | `gui/bui_layout.h:821` | `#define FBW_TOP` |
| `FBW_W` | macro | `gui/bui_layout.h:817` | `#define FBW_W` |
| `FLEX_MEASURE_W` | macro | `gui/bui_layout.h:614` | `#define FLEX_MEASURE_W` |
| `FLEX_MIN_MEASURE_W` | macro | `gui/bui_layout.h:619` | `#define FLEX_MIN_MEASURE_W` |
| `FRAME_BOX_MAX` | macro | `gui/bui_layout.h:787` | `#define FRAME_BOX_MAX` |
| `FREEDOM_BUI_LAYOUT_H` | macro | `gui/bui_layout.h:7` | `#define FREEDOM_BUI_LAYOUT_H` |
| `GUI_EVAL_DEFAULT_AFTER_MS` | macro | `gui/bui_layout.h:870` | `#define GUI_EVAL_DEFAULT_AFTER_MS` |
| `OV_MAX_DEPTH` | macro | `gui/bui_layout.h:716` | `#define OV_MAX_DEPTH` |
| `PDF_MARGIN` | macro | `gui/bui_layout.h:756` | `#define PDF_MARGIN` |
| `PDF_PAGE_H` | macro | `gui/bui_layout.h:755` | `#define PDF_PAGE_H` |
| `PDF_PAGE_W` | macro | `gui/bui_layout.h:754` | `#define PDF_PAGE_W` |
| `PNG_MARGIN` | macro | `gui/bui_layout.h:773` | `#define PNG_MARGIN` |
| `PNG_MAX_H` | macro | `gui/bui_layout.h:774` | `#define PNG_MAX_H` |
| `PNG_PAGE_W` | macro | `gui/bui_layout.h:762` | `#define PNG_PAGE_W` |
| `RC_ATOM_SCAN` | macro | `gui/bui_layout.h:632` | `#define RC_ATOM_SCAN` |
| `RC_BOX_STACK_MAX` | macro | `gui/bui_layout.h:430` | `#define RC_BOX_STACK_MAX` |
| `RC_COL_FREE_MAX` | macro | `gui/bui_layout.h:643` | `#define RC_COL_FREE_MAX` |
| `RC_DEFER_BAND_RUNS` | macro | `gui/bui_layout.h:701` | `#define RC_DEFER_BAND_RUNS` |
| `RC_DEFER_COLS` | macro | `gui/bui_layout.h:667` | `#define RC_DEFER_COLS` |
| `RC_DEFER_RANGES` | macro | `gui/bui_layout.h:668` | `#define RC_DEFER_RANGES` |
| `RC_FLOAT_FIT_MIN` | macro | `gui/bui_layout.h:441` | `#define RC_FLOAT_FIT_MIN` |
| `RC_FLOAT_MAX` | macro | `gui/bui_layout.h:434` | `#define RC_FLOAT_MAX` |
| `RC_FLOAT_STRUT` | macro | `gui/bui_layout.h:442` | `#define RC_FLOAT_STRUT` |
| `RC_GLUE_TAIL_MAX` | macro | `gui/bui_layout.h:598` | `#define RC_GLUE_TAIL_MAX` |
| `RC_IBOX_ALIGN_SLACK` | macro | `gui/bui_layout.h:707` | `#define RC_IBOX_ALIGN_SLACK` |
| `RC_IBOX_MAX` | macro | `gui/bui_layout.h:428` | `#define RC_IBOX_MAX` |
| `RC_MAX_OUT_OF_FLOW` | macro | `gui/bui_layout.h:648` | `#define RC_MAX_OUT_OF_FLOW` |
| `RC_OOF_PENDING` | macro | `gui/bui_layout.h:653` | `#define RC_OOF_PENDING` |
| `RC_TABLE_SOLVED_N` | macro | `gui/bui_layout.h:219` | `#define RC_TABLE_SOLVED_N` |
| `ROW_PAINT_ALL` | macro | `gui/bui_layout.h:711` | `#define ROW_PAINT_ALL` |
| `ROW_PAINT_BAND` | macro | `gui/bui_layout.h:712` | `#define ROW_PAINT_BAND` |
| `ROW_PAINT_CONTENT` | macro | `gui/bui_layout.h:713` | `#define ROW_PAINT_CONTENT` |
| `TIMING_QUIET_MS` | macro | `gui/bui_layout.h:862` | `#define TIMING_QUIET_MS` |
| `block_id` | type_alias | `gui/bui_layout.h:323` | `typedef struct rc_open_box { int block_id;` |
| `bui_mask_ctx` | struct | `gui/bui_layout.h:726` | `` |
| `cid` | type_alias | `gui/bui_layout.h:211` | `typedef struct rc_table_ctx { int cid;` |
| `col` | type_alias | `gui/bui_layout.h:676` | `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];` |
| `col_founder_box` | type_alias | `gui/bui_layout.h:443` | `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...` |
| `cont_id` | type_alias | `gui/bui_layout.h:234` | `typedef struct rc_grow_cont { int cont_id;` |
| `family` | type_alias | `gui/bui_layout.h:562` | `typedef struct rc_ext { int family;` |
| `font_size` | type_alias | `gui/bui_layout.h:22` | `typedef struct rc_frag { double x, width, font_size;` |
| `frag_hit` | struct | `gui/bui_layout.h:793` | `` |
| `frame_tgt` | struct | `gui/bui_layout.h:802` | `` |
| `freebug_window` | struct | `gui/bui_layout.h:831` | `` |
| `h` | type_alias | `gui/bui_layout.h:131` | `typedef struct rc_box { double x, top, w, h;` |
| `it` | function | `gui/bui_layout.h:628` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_sides` | struct | `gui/bui_layout.h:604` | `` |
| `key` | type_alias | `gui/bui_layout.h:669` | `typedef struct rc_defer_col { int key;` |
| `kind` | type_alias | `gui/bui_layout.h:99` | `typedef struct rc_row { rc_rowkind kind;` |
| `mr` | type_alias | `gui/bui_layout.h:604` | `typedef struct item_sides { double ml, mr;` |
| `node` | type_alias | `gui/bui_layout.h:792` | `typedef struct frag_hit { dom_node_id node;` |
| `noof` | type_alias | `gui/bui_layout.h:222` | `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;` |
| `on` | type_alias | `gui/bui_layout.h:98` | `typedef struct rc_view { int on;` |
| `png_flow_ctx` | struct | `gui/bui_layout.h:778` | `` |
| `rc_box` | struct | `gui/bui_layout.h:131` | `` |
| `rc_defer` | struct | `gui/bui_layout.h:676` | `` |
| `rc_defer_col` | struct | `gui/bui_layout.h:669` | `` |
| `rc_ext` | struct | `gui/bui_layout.h:562` | `` |
| `rc_frag` | struct | `gui/bui_layout.h:23` | `` |
| `rc_grow_cont` | struct | `gui/bui_layout.h:234` | `` |
| `rc_grow_item` | struct | `gui/bui_layout.h:222` | `` |
| `rc_ibox` | struct | `gui/bui_layout.h:386` | `` |
| `rc_layout` | struct | `gui/bui_layout.h:244` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:207` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:313` | `` |
| `rc_open_box` | struct | `gui/bui_layout.h:323` | `` |
| `rc_row` | struct | `gui/bui_layout.h:100` | `` |
| `rc_rowkind` | enum | `gui/bui_layout.h:95` | `` |
| `rc_state` | struct | `gui/bui_layout.h:444` | `` |
| `rc_table_ctx` | struct | `gui/bui_layout.h:211` | `` |
| `rc_view` | struct | `gui/bui_layout.h:98` | `` |
| `screen_flow_ctx` | struct | `gui/bui_layout.h:739` | `` |
| `smaller` | function | `gui/bui_layout.h:165` | `* size when the content is smaller (height) or wider (min-width);` |
| `uid` | type_alias | `gui/bui_layout.h:802` | `typedef struct frame_tgt { uint32_t uid;` |
| `EXT_INITIATOR` | macro | `gui/bui_load.c:1022` | `#define EXT_INITIATOR` |
| `SUB_REDIRECT` | macro | `gui/bui_load.c:1130` | `#define SUB_REDIRECT` |
| `_GNU_SOURCE` | macro | `gui/bui_load.c:6` | `#define _GNU_SOURCE` |
| `aa_note` | function | `gui/bui_load.c:935` | `static void aa_note(browser_window *w, const char *abs, const char *host)` |
| `add_current_host_to_list` | function | `gui/bui_load.c:271` | `int add_current_host_to_list(browser_window *w, int sel)` |
| `apply_operator_override` | function | `gui/bui_load.c:925` | `void apply_operator_override(sf_config *cfg)` |
| `bookmark_star_state` | function | `gui/bui_load.c:398` | `int bookmark_star_state(const browser_window *w)` |
| `bookmark_toggle_current` | function | `gui/bui_load.c:405` | `void bookmark_toggle_current(browser_window *w)` |
| `build_file_origin` | function | `gui/bui_load.c:53` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` |
| `build_host_filter` | function | `gui/bui_load.c:67` | `hb_set *build_host_filter(void)` |
| `build_impersonate_optin` | function | `gui/bui_load.c:86` | `int build_impersonate_optin(void)` |
| `build_js_filter` | function | `gui/bui_load.c:83` | `hb_set *build_js_filter(void)` |
| `clear_doc` | function | `gui/bui_load.c:785` | `void clear_doc(browser_window *w)` |
| `ext_net_perform` | function | `gui/bui_load.c:1111` | `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `ext_net_prepare` | function | `gui/bui_load.c:1026` | `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_page_prepare` | function | `gui/bui_load.c:1011` | `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_sub_redirected` | function | `gui/bui_load.c:1134` | `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,    ...` |
| `fetch_follow_navigable` | function | `gui/bui_load.c:885` | `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,                                ...` |
| `fetch_post_navigable` | function | `gui/bui_load.c:891` | `sf_status fetch_post_navigable(const char *url, sf_config *cfg,                                  ...` |
| `find_bg_image` | function | `gui/bui_load.c:560` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` |
| `find_input_state` | function | `gui/bui_load.c:770` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` |
| `frame_auto_height` | function | `gui/bui_load.c:581` | `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` |
| `free_images` | function | `gui/bui_load.c:521` | `void free_images(browser_window *w)` |
| `free_inputs` | function | `gui/bui_load.c:513` | `static void free_inputs(browser_window *w)` |
| `freedom_write_dir` | function | `gui/bui_load.c:95` | `int freedom_write_dir(char *out, size_t cap)` |
| `gui_async_fetch` | function | `gui/bui_load.c:1344` | `int gui_async_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_ext_fetch` | function | `gui/bui_load.c:1303` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...` |
| `gui_image_fetch` | function | `gui/bui_load.c:1397` | `int gui_image_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch_bg` | function | `gui/bui_load.c:1410` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                          ...` |
| `gui_image_prepare` | function | `gui/bui_load.c:1252` | `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);` |
| `gui_net_ctx_free` | function | `gui/bui_load.c:1315` | `void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/bui_load.c:1322` | `gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/bui_load.c:1337` | `void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_sub_deliver` | function | `gui/bui_load.c:1095` | `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...` |
| `gui_sub_fetch` | function | `gui/bui_load.c:1257` | `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...` |
| `gui_sub_from` | function | `gui/bui_load.c:996` | `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` |
| `gui_sub_own` | function | `gui/bui_load.c:981` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/bui_load.c:1152` | `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...` |
| `gui_sub_prepare` | function | `gui/bui_load.c:1048` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/bui_load.c:1292` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url,                       ...` |
| `hb_is_allowlisted` | function | `gui/bui_load.c:1381` | `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);` |
| `host_from_url` | function | `gui/bui_load.c:468` | `int host_from_url(const char *url, char *out, size_t outsz)` |
| `host_list_edit` | function | `gui/bui_load.c:216` | `int host_list_edit(browser_window *w, int sel, const char *host, int add)` |
| `image_display_size` | function | `gui/bui_load.c:588` | `int image_display_size(const browser_window *w, const rd_block *blk,                             ...` |
| `img_css_h` | function | `gui/bui_load.c:824` | `uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/bui_load.c:823` | `uint32_t img_css_w(const tab_image *img)` |
| `init_net_config` | function | `gui/bui_load.c:443` | `void init_net_config(browser_window *w)` |
| `input_is_editable` | function | `gui/bui_load.c:507` | `int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/bui_load.c:501` | `static int input_is_interactive(int input_type)` |
| `is_http_url` | function | `gui/bui_load.c:457` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/bui_load.c:453` | `int is_https_url(const char *s)` |
| `list_append_host` | function | `gui/bui_load.c:117` | `static int list_append_host(const char *filename, const char *host)` |
| `list_replace` | function | `gui/bui_load.c:162` | `static int list_replace(const char *path, const char *txt)` |
| `list_text` | function | `gui/bui_load.c:148` | `static char *list_text(const char *path)` |
| `load_favorites` | function | `gui/bui_load.c:304` | `void load_favorites(browser_window *w)` |
| `load_requests_reset` | function | `gui/bui_load.c:798` | `void load_requests_reset(browser_window *w)` |
| `net_ctx_lock` | function | `gui/bui_load.c:967` | `void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/bui_load.c:968` | `void net_ctx_unlock(browser_window *w)` |
| `net_host_refused` | function | `gui/bui_load.c:970` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)` |
| `omni_refresh` | function | `gui/bui_load.c:341` | `void omni_refresh(browser_window *w)` |
| `page_host_allowlisted` | function | `gui/bui_load.c:915` | `int page_host_allowlisted(const browser_window *w)` |
| `placeholder_display_size` | function | `gui/bui_load.c:669` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,               ...` |
| `prepare_fetch` | function | `gui/bui_load.c:1430` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                          fe...` |
| `proceed` | function | `gui/bui_load.c:1427` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `profile_sync` | function | `gui/bui_load.c:372` | `void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/bui_load.c:440` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/bui_load.c:429` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `rebuild_inputs` | function | `gui/bui_load.c:701` | `void rebuild_inputs(browser_window *w)` |
| `refresh_inputs` | function | `gui/bui_load.c:733` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `reload_host_list` | function | `gui/bui_load.c:184` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/bui_load.c:389` | `void remember_visit(browser_window *w, const char *url)` |
| `rewrite_list` | function | `gui/bui_load.c:197` | `static int rewrite_list(const char *file, const char *host, he_edit op)` |
| `select_opts_of` | function | `gui/bui_load.c:728` | `static const char *select_opts_of(const rd_block *b)` |
| `set_cache` | function | `gui/bui_load.c:806` | `void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_doc` | function | `gui/bui_load.c:778` | `void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/bui_load.c:573` | `void set_packed_rgba(cairo_t *cr, int col)` |
| `surface_from_pixels` | function | `gui/bui_load.c:826` | `cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `toggle_fullscreen` | function | `gui/bui_load.c:486` | `void toggle_fullscreen(browser_window *w)` |
| `ui_set_operator_insecure` | function | `gui/bui_load.c:924` | `void ui_set_operator_insecure(int on)` |
| `bui_paint_mask_image` | function | `gui/bui_mask_img.c:17` | `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,                 ...` |
| `_GNU_SOURCE` | macro | `gui/bui_media.c:6` | `#define _GNU_SOURCE` |
| `bar` | function | `gui/bui_media.c:3` | `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...` |
| `blit_video_frame` | function | `gui/bui_media.c:536` | `int blit_video_frame(cairo_t *cr, browser_window *w,                             double x, double...` |
| `blocking` | function | `gui/bui_media.c:374` | `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);` |
| `hb_is_allowlisted` | function | `gui/bui_media.c:236` | `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);` |
| `paint_video_row` | function | `gui/bui_media.c:564` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `row_line_slack` | function | `gui/bui_media.c:636` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `v_read` | function | `gui/bui_media.c:34` | `static int v_read(int fd, void *buf, size_t n)` |
| `video_draw_rect` | function | `gui/bui_media.c:497` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/bui_media.c:244` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/bui_media.c:11` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/bui_media.c:265` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/bui_media.c:250` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_up` | function | `gui/bui_media.c:351` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/bui_media.c:275` | `int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/bui_media.c:398` | `double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/bui_media.c:390` | `void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/bui_media.c:90` | `void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/bui_media.c:420` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/bui_media.c:405` | `void video_toggle_pause(browser_window *w)` |
| `BUI_MENU_CHECK_W` | macro | `gui/bui_menu.c:14` | `#define BUI_MENU_CHECK_W` |
| `BUI_MENU_DIM` | macro | `gui/bui_menu.c:18` | `#define BUI_MENU_DIM` |
| `BUI_MENU_GLYPH` | macro | `gui/bui_menu.c:19` | `#define BUI_MENU_GLYPH` |
| `BUI_MENU_RADIUS` | macro | `gui/bui_menu.c:12` | `#define BUI_MENU_RADIUS` |
| `BUI_MENU_ROW_RADIUS` | macro | `gui/bui_menu.c:13` | `#define BUI_MENU_ROW_RADIUS` |
| `BUI_MENU_SHADOW` | macro | `gui/bui_menu.c:16` | `#define BUI_MENU_SHADOW` |
| `BUI_MENU_SHADOW_A` | macro | `gui/bui_menu.c:17` | `#define BUI_MENU_SHADOW_A` |
| `BUI_MENU_TEXT_PAD` | macro | `gui/bui_menu.c:15` | `#define BUI_MENU_TEXT_PAD` |
| `bui_paint_menu` | function | `gui/bui_menu.c:79` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)` |
| `paint_zoom_row` | function | `gui/bui_menu.c:43` | `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...` |
| `text_baseline` | function | `gui/bui_menu.c:31` | `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)` |
| `zoom_button` | function | `gui/bui_menu.c:37` | `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)` |
| `box_edges_x` | function | `gui/bui_minsize.c:6` | `static double box_edges_x(const pv_box_def *d)` |
| `cont_min_content_w` | function | `gui/bui_minsize.c:96` | `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `flex_item_min_main` | function | `gui/bui_minsize.c:147` | `double flex_item_min_main(cairo_t *cr, const browser_window *w,                                  ...` |
| `flow_min_content_w` | function | `gui/bui_minsize.c:32` | `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `grid_flow_columns` | function | `gui/bui_minsize.c:190` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)` |
| `grid_intrinsic_w` | function | `gui/bui_minsize.c:248` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...` |
| `grid_item_cell` | function | `gui/bui_minsize.c:176` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)` |
| `grid_solve_columns` | function | `gui/bui_minsize.c:211` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...` |
| `grid_template` | function | `gui/bui_minsize.c:202` | `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` |
| `item_min_content_w` | function | `gui/bui_minsize.c:121` | `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `item_min_contribution` | function | `gui/bui_minsize.c:75` | `static double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,    ...` |
| `run_compressible` | function | `gui/bui_minsize.c:27` | `static int run_compressible(const rd_block *bk)` |
| `sized_box_below` | function | `gui/bui_minsize.c:13` | `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` |
| `MSE_MIN_GAP_MS` | macro | `gui/bui_mse.c:12` | `#define MSE_MIN_GAP_MS` |
| `MSE_PAINT_SHARE` | macro | `gui/bui_mse.c:11` | `#define MSE_PAINT_SHARE` |
| `_GNU_SOURCE` | macro | `gui/bui_mse.c:5` | `#define _GNU_SOURCE` |
| `mse_answer` | function | `gui/bui_mse.c:14` | `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)` |
| `mse_close_frame` | function | `gui/bui_mse.c:27` | `void mse_close_frame(void *engine)` |
| `mse_for_frame` | function | `gui/bui_mse.c:26` | `void *mse_for_frame(tab *t)` |
| `mse_for_tab` | function | `gui/bui_mse.c:19` | `msp_hub *mse_for_tab(tab *t)` |
| `mse_gap` | function | `gui/bui_mse.c:62` | `static uint64_t mse_gap(const browser_window *w)` |
| `mse_release` | function | `gui/bui_mse.c:15` | `static void mse_release(void *ctx)` |
| `mse_step` | function | `gui/bui_mse.c:79` | `void mse_step(browser_window *w)` |
| `mse_timeout` | function | `gui/bui_mse.c:68` | `int mse_timeout(browser_window *w, uint64_t now)` |
| `paint_mse_frame` | function | `gui/bui_mse.c:33` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,                     doub...` |
| `video_display_size` | function | `gui/bui_mse.c:97` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,              ...` |
| `video_row_rect` | function | `gui/bui_mse.c:119` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,        ...` |
| `GET` | function | `gui/bui_nav.c:1054` | `* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...` |
| `_GNU_SOURCE` | macro | `gui/bui_nav.c:6` | `#define _GNU_SOURCE` |
| `apply_click_result` | function | `gui/bui_nav.c:713` | `int apply_click_result(browser_window *w, tab_page *page)` |
| `apply_history_ops` | function | `gui/bui_nav.c:234` | `void apply_history_ops(browser_window *w, const tab_page *page)` |
| `control_of_node` | function | `gui/bui_nav.c:792` | `static const rd_block *control_of_node(const browser_window *w, int node, int type)` |
| `do_load_as` | function | `gui/bui_nav.c:31` | `void do_load_as(browser_window *w, const char *url, nav_cause why)` |
| `focus_follow_page` | function | `gui/bui_nav.c:697` | `void focus_follow_page(browser_window *w, dom_node_id node)` |
| `follow_link` | function | `gui/bui_nav.c:49` | `static void follow_link(browser_window *w, const char *href)` |
| `form_has_password` | function | `gui/bui_nav.c:800` | `static int form_has_password(const browser_window *w, int node)` |
| `frame_owner_tab` | function | `gui/bui_nav.c:380` | `static int frame_owner_tab(const browser_window *w, uint32_t uid)` |
| `frames_apply` | function | `gui/bui_nav.c:170` | `static void frames_apply(browser_window *w, const tab_page *page)` |
| `frames_drain` | function | `gui/bui_nav.c:156` | `void frames_drain(browser_window *w)` |
| `gui_frame_top_msg` | function | `gui/bui_nav.c:143` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/bui_nav.c:417` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/bui_nav.c:425` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_navigate` | function | `gui/bui_nav.c:305` | `browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_port_hook` | function | `gui/bui_nav.c:452` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_ws_emit` | function | `gui/bui_nav.c:112` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `has_live_popup` | function | `gui/bui_nav.c:630` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `history_step` | function | `gui/bui_nav.c:246` | `void history_step(browser_window *w, int steps)` |
| `input_at_point` | function | `gui/bui_nav.c:1025` | `const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_default` | function | `gui/bui_nav.c:830` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_post` | function | `gui/bui_nav.c:820` | `void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/bui_nav.c:810` | `void input_pump(browser_window *w)` |
| `key_wait_step` | function | `gui/bui_nav.c:873` | `int key_wait_step(browser_window *w, uint64_t now)` |
| `load` | function | `gui/bui_nav.c:58` | `* without a load (spec/anchor.md);` |
| `more` | function | `gui/bui_nav.c:657` | `* more (a reply, a close);` |
| `on_tab_async` | function | `gui/bui_nav.c:889` | `void on_tab_async(browser_window *w)` |
| `open_link_background` | function | `gui/bui_nav.c:82` | `void open_link_background(browser_window *w, const char *href)` |
| `page_render_caps` | function | `gui/bui_nav.c:313` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `popup_open` | function | `gui/bui_nav.c:352` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:288` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:105` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:929` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:204` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:471` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:319` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_new_from_page` | function | `gui/bui_nav.c:38` | `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` |
| `tab_top_url` | function | `gui/bui_nav.c:329` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `vcl_layout` | function | `gui/bui_nav.c:947` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_apply_ops` | function | `gui/bui_nav.c:388` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:502` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:639` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:658` | `void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:335` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,                    ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:486` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:368` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:193` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `OUTER` | function | `gui/bui_oof.c:754` | `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:1035` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |
| `band_common_box` | function | `gui/bui_oof.c:174` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:149` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_is_one_float` | function | `gui/bui_oof.c:789` | `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` |
| `band_parent_box` | function | `gui/bui_oof.c:142` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `box_path_of` | function | `gui/bui_oof.c:19` | `static int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:910` | `* chain (the box that left the normal flow at this pen position);` |
| `context` | function | `gui/bui_oof.c:236` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `first` | function | `gui/bui_oof.c:1214` | `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);` |
| `flex_container_of` | function | `gui/bui_oof.c:75` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)` |
| `float_goes_under` | function | `gui/bui_oof.c:799` | `static int float_goes_under(const rc_state *s, const rd_block *b)` |
| `float_leads_with_child` | function | `gui/bui_oof.c:246` | `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` |
| `flow` | function | `gui/bui_oof.c:659` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1177` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1134` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `it` | function | `gui/bui_oof.c:678` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1132` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:844` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:252` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `line` | function | `gui/bui_oof.c:1272` | `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...` |
| `oof_static_note` | function | `gui/bui_oof.c:83` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y)` |
| `oof_static_shift` | function | `gui/bui_oof.c:91` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)` |
| `oof_static_xy` | function | `gui/bui_oof.c:39` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,                      ...` |
| `opens_bfc` | function | `gui/bui_oof.c:809` | `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` |
| `opens_inline_block` | function | `gui/bui_oof.c:130` | `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` |
| `rc_box_is_open` | function | `gui/bui_oof.c:69` | `int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:240` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `several` | function | `gui/bui_oof.c:741` | `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */     if ...` |
| `standalone` | function | `gui/bui_oof.c:1218` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `trim_trailing_oof` | function | `gui/bui_oof.c:117` | `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` |
| `whole` | function | `gui/bui_oof.c:459` | `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...` |
| `yet` | function | `gui/bui_oof.c:773` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ int runs_share_float(const rd_doc *doc, si...` |
| `PMU_CHECK_W` | macro | `gui/bui_pagemenu.c:16` | `#define PMU_CHECK_W` |
| `PMU_EXT_ROWS` | macro | `gui/bui_pagemenu.c:20` | `#define PMU_EXT_ROWS` |
| `PMU_FONT` | macro | `gui/bui_pagemenu.c:14` | `#define PMU_FONT` |
| `PMU_INDENT` | macro | `gui/bui_pagemenu.c:17` | `#define PMU_INDENT` |
| `PMU_MAX_W` | macro | `gui/bui_pagemenu.c:19` | `#define PMU_MAX_W` |
| `PMU_MIN_W` | macro | `gui/bui_pagemenu.c:18` | `#define PMU_MIN_W` |
| `PMU_PAD` | macro | `gui/bui_pagemenu.c:15` | `#define PMU_PAD` |
| `_GNU_SOURCE` | macro | `gui/bui_pagemenu.c:5` | `#define _GNU_SOURCE` |
| `click_of` | function | `gui/bui_pagemenu.c:45` | `static xu_ctx click_of(const struct page_menu *m)` |
| `fetchable` | function | `gui/bui_pagemenu.c:102` | `static int fetchable(const char *url)` |
| `field_focus` | function | `gui/bui_pagemenu.c:104` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)` |
| `fill` | function | `gui/bui_pagemenu.c:50` | `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` |
| `image_address` | function | `gui/bui_pagemenu.c:95` | `static char *image_address(const browser_window *w, const char *src)` |
| `link_address` | function | `gui/bui_pagemenu.c:86` | `static char *link_address(const browser_window *w, const char *href)` |
| `open_chrome` | function | `gui/bui_pagemenu.c:130` | `static void open_chrome(browser_window *w, struct page_menu *m)` |
| `page_hears` | function | `gui/bui_pagemenu.c:127` | `static int page_hears(const browser_window *w)` |
| `page_menu` | struct | `gui/bui_pagemenu.c:22` | `` |
| `pagemenu_allowed` | function | `gui/bui_pagemenu.c:223` | `void pagemenu_allowed(browser_window *w, int prevented)` |
| `pagemenu_close` | function | `gui/bui_pagemenu.c:34` | `void pagemenu_close(browser_window *w)` |
| `pagemenu_key` | function | `gui/bui_pagemenu.c:310` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym)` |
| `pagemenu_motion` | function | `gui/bui_pagemenu.c:300` | `int pagemenu_motion(browser_window *w, double x, double y)` |
| `pagemenu_open` | function | `gui/bui_pagemenu.c:156` | `void pagemenu_open(browser_window *w, double x, double y, int force)` |
| `pagemenu_paint` | function | `gui/bui_pagemenu.c:328` | `void pagemenu_paint(cairo_t *cr, browser_window *w)` |
| `pagemenu_press` | function | `gui/bui_pagemenu.c:287` | `int pagemenu_press(browser_window *w, double x, double y)` |
| `pagemenu_release` | function | `gui/bui_pagemenu.c:216` | `void pagemenu_release(browser_window *w, double x, double y)` |
| `pagemenu_shown` | function | `gui/bui_pagemenu.c:285` | `int pagemenu_shown(const browser_window *w)` |
| `pagemenu_step` | function | `gui/bui_pagemenu.c:230` | `int pagemenu_step(browser_window *w, uint64_t now)` |
| `place` | function | `gui/bui_pagemenu.c:80` | `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)` |
| `search_for` | function | `gui/bui_pagemenu.c:237` | `static void search_for(browser_window *w, const char *text)` |
| `take` | function | `gui/bui_pagemenu.c:246` | `static void take(browser_window *w, int row)` |
| `tell_page` | function | `gui/bui_pagemenu.c:115` | `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:36` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `atom_hosts_offset` | function | `gui/bui_paint.c:24` | `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` |
| `bg` | function | `gui/bui_paint.c:952` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:106` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:119` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:331` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:634` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:637` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:707` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:709` | `cairo_set_dash(cr, (double[])` |
| `cr_mask_cache` | function | `gui/bui_paint.c:143` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:730` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:792` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:809` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:803` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:760` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:771` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:881` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:831` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:316` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:598` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1119` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:395` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:529` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:221` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:891` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:897` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:673` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:441` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:488` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:719` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:285` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:181` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `snap_to_device` | function | `gui/bui_paint.c:517` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` |
| `spaced` | function | `gui/bui_paint.c:362` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:289` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:78` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `_GNU_SOURCE` | macro | `gui/bui_pane.c:5` | `#define _GNU_SOURCE` |
| `doc_pane` | struct | `gui/bui_pane.c:12` | `` |
| `drop_layout` | function | `gui/bui_pane.c:37` | `static void drop_layout(doc_pane *p)` |
| `focused_field` | function | `gui/bui_pane.c:100` | `static tf_field *focused_field(doc_pane *p)` |
| `follow_focus` | function | `gui/bui_pane.c:87` | `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)` |
| `lay_out` | function | `gui/bui_pane.c:66` | `static void lay_out(doc_pane *p)` |
| `paint_thumb` | function | `gui/bui_pane.c:143` | `static void paint_thumb(cairo_t *cr, const doc_pane *p)` |
| `pane_caret` | function | `gui/bui_pane.c:129` | `void pane_caret(doc_pane *p, int delta, int edge)` |
| `pane_focus` | function | `gui/bui_pane.c:126` | `void pane_focus(doc_pane *p, dom_node_id focus)` |
| `pane_focused` | function | `gui/bui_pane.c:127` | `dom_node_id pane_focused(const doc_pane *p)` |
| `pane_free` | function | `gui/bui_pane.c:44` | `void pane_free(doc_pane *p)` |
| `pane_geometry` | function | `gui/bui_pane.c:212` | `void pane_geometry(const doc_pane *p, jg_table *g)` |
| `pane_height` | function | `gui/bui_pane.c:137` | `int pane_height(const doc_pane *p)` |
| `pane_hit` | function | `gui/bui_pane.c:168` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)` |
| `pane_new` | function | `gui/bui_pane.c:22` | `doc_pane *pane_new(int view_w, int view_h)` |
| `pane_paint` | function | `gui/bui_pane.c:151` | `cairo_surface_t *pane_paint(doc_pane *p)` |
| `pane_ready` | function | `gui/bui_pane.c:64` | `int pane_ready(const doc_pane *p)` |
| `pane_select` | function | `gui/bui_pane.c:180` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...` |
| `pane_set` | function | `gui/bui_pane.c:105` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...` |
| `pane_set_fonts` | function | `gui/bui_pane.c:55` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f)` |
| `pane_wheel` | function | `gui/bui_pane.c:195` | `int pane_wheel(doc_pane *p, double x, double y, double delta)` |
| `_GNU_SOURCE` | macro | `gui/bui_popup.c:7` | `#define _GNU_SOURCE` |
| `action_ext` | function | `gui/bui_popup.c:39` | `size_t action_ext(const browser_window *w, int k)` |
| `ext_action_count` | function | `gui/bui_popup.c:49` | `int ext_action_count(const browser_window *w)` |
| `ext_action_name` | function | `gui/bui_popup.c:55` | `const char *ext_action_name(const browser_window *w, int k)` |
| `ext_panel` | struct | `gui/bui_popup.c:15` | `` |
| `ext_panel_action` | function | `gui/bui_popup.c:60` | `int ext_panel_action(const browser_window *w)` |
| `ext_panel_async` | function | `gui/bui_popup.c:348` | `void ext_panel_async(browser_window *w)` |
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
| `paint_svg_at` | function | `gui/bui_replaced.c:151` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:178` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
