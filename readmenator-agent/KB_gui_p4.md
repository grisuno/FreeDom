# Subsystem: gui (page 4 of 9)
Previous: [KB_gui_p3.md](KB_gui_p3.md)

## gui/bui_keys.c
- Doc: mime_is_text: bar control (spec/find_text.md).  #define _GNU_SOURCE #include "bui_shared.h"...
- Layer: utility
- Language: c
- Symbols:
  - `paste_job` (struct, line 105)
  - `fd` (type_alias, line 105) `typedef struct paste_job { int fd;`
  - `mime_is_text` (function, line 17) `static int mime_is_text(const char *mime)`
  - `data_offer_source_actions` (function, line 35) `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_offer_action` (function, line 38) `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_device_data_offer` (function, line 48) `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...`
  - `data_device_selection` (function, line 60) `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...`
  - `data_device_enter` (function, line 79) `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...`
  - `data_device_leave` (function, line 84) `static void data_device_leave(void *d, struct wl_data_device *dev)`
  - `data_device_motion` (function, line 85) `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
  - `data_device_drop` (function, line 89) `static void data_device_drop(void *d, struct wl_data_device *dev)`
  - `data_source_cancelled` (function, line 100) `static void data_source_cancelled(void *data, struct wl_data_source *src)`
  - `paste_write` (function, line 107) `static void *paste_write(void *arg)`
  - `data_source_send` (function, line 122) `static void data_source_send(void *data, struct wl_data_source *src,
                            ...`
  - `data_source_target` (function, line 139) `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
  - `drop_copied_image` (function, line 148) `static void drop_copied_image(browser_window *w)`
  - `offer_copy` (function, line 155) `static void offer_copy(browser_window *w)`
  - `freebug_copy_console` (function, line 171) `void freebug_copy_console(browser_window *w)`
  - `insert_pasted_text` (function, line 243) `static void insert_pasted_text(browser_window *w, const char *text, size_t len)`
  - `clipboard_copy` (function, line 341) `void clipboard_copy(browser_window *w)`
  - `clipboard_set` (function, line 371) `void clipboard_set(browser_window *w, const char *text)`
  - `clipboard_set_image` (function, line 383) `void clipboard_set_image(browser_window *w, cairo_surface_t *img)`
  - `clipboard_from_page` (function, line 402) `void clipboard_from_page(browser_window *w, const tab_page *page)`
  - `clipboard_cut` (function, line 412) `void clipboard_cut(browser_window *w)`
  - `keyboard_keymap` (function, line 421) `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
  - `keyboard_enter` (function, line 442) `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
  - `keyboard_leave` (function, line 449) `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
  - `key_sym_to_js_key` (function, line 457) `const char *key_sym_to_js_key(xkb_keysym_t sym)`
  - `key_sym_to_keycode` (function, line 484) `int key_sym_to_keycode(xkb_keysym_t sym)`
  - `dispatch_js_event` (function, line 514) `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...`
  - `mouse_item` (function, line 531) `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...`
  - `dispatch_mouse_release` (function, line 555) `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)`
  - `fip_focus` (function, line 565) `static void fip_focus(browser_window *w)`
  - `fip_open_bar` (function, line 574) `void fip_open_bar(browser_window *w)`
  - `fip_close_bar` (function, line 585) `void fip_close_bar(browser_window *w)`
  - `fip_step` (function, line 596) `static void fip_step(browser_window *w, int dir)`
  - `fip_edited` (function, line 605) `static void fip_edited(browser_window *w)`
  - `fip_type` (function, line 611) `static void fip_type(browser_window *w, const char *s, size_t n)`
  - `fip_key` (function, line 622) `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...`
  - `fip_click` (function, line 655) `int fip_click(browser_window *w, double x, double y)`
  - `fip_hot_at` (function, line 670) `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
  - `page_key_default` (function, line 678) `void page_key_default(browser_window *w, xkb_keysym_t sym)`
  - `key_mark_sent` (function, line 722) `static void key_mark_sent(browser_window *w)`
  - `key_released` (function, line 726) `static void key_released(browser_window *w, uint32_t key)`
  - `dispatch_key` (function, line 751) `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...`
  - `focus_next_field` (function, line 765) `static void focus_next_field(browser_window *w, int dir)`
  - `handle_key_press` (function, line 783) `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...`
  - `key_is_repeatable` (function, line 1219) `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)`
  - `key_repeat_arm` (function, line 1235) `static void key_repeat_arm(browser_window *w, uint32_t key)`
  - `key_repeat_stop` (function, line 1248) `static void key_repeat_stop(browser_window *w)`
  - `key_repeat_fire` (function, line 1259) `void key_repeat_fire(browser_window *w)`
  - `keyboard_key` (function, line 1273) `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
  - `keyboard_modifiers` (function, line 1315) `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
  - `keyboard_repeat_info` (function, line 1324) `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
  - `control` (function, line 3) `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
  - `loop` (function, line 226) `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `COPY_PNG` (macro, line 14) `#define COPY_PNG`
- Depends on: `gui/bui_shared.h`

## gui/bui_layout.h
- Doc: rc_view: on the baseline instead of glyphs, and text/len are unused.
- Layer: presentation
- Language: h
- Symbols:
  - `rc_frag` (struct, line 25)
  - `rc_view` (struct, line 101)
  - `rc_row` (struct, line 103)
  - `rc_box` (struct, line 135)
  - `rc_oof_sub` (struct, line 212)
  - `rc_table_ctx` (struct, line 216)
  - `rc_grow_item` (struct, line 227)
  - `rc_grow_cont` (struct, line 239)
  - `rc_layout` (struct, line 249)
  - `rc_oof_sub` (struct, line 331)
  - `rc_open_box` (struct, line 341)
  - `rc_ibox` (struct, line 405)
  - `rc_state` (struct, line 464)
  - `rc_ext` (struct, line 589)
  - `item_sides` (struct, line 632)
  - `rc_defer_col` (struct, line 697)
  - `rc_defer` (struct, line 704)
  - `bui_mask_ctx` (struct, line 754)
  - `screen_flow_ctx` (struct, line 768)
  - `png_flow_ctx` (struct, line 807)
  - `frag_hit` (struct, line 822)
  - `frame_tgt` (struct, line 831)
  - `freebug_window` (struct, line 860)
  - `rc_rowkind` (enum, line 98)
  - `bullet` (type_alias, line 24) `typedef struct rc_frag { int bullet;`
  - `on` (type_alias, line 101) `typedef struct rc_view { int on;`
  - `kind` (type_alias, line 102) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 135) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 216) `typedef struct rc_table_ctx { int cid;`
  - `noof` (type_alias, line 227) `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;`
  - `cont_id` (type_alias, line 239) `typedef struct rc_grow_cont { int cont_id;`
  - `block_id` (type_alias, line 341) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 463) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 589) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 632) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 697) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 704) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 821) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 831) `typedef struct frame_tgt { uint32_t uid;`
  - `rc_layout_reset` (function, line 326) `static inline void rc_layout_reset(rc_layout *L, int measure)`
  - `rc_state_reset` (function, line 585) `static inline void rc_state_reset(rc_state *s)`
  - `smaller` (function, line 169) `* size when the content is smaller (height) or wider (min-width);`
  - `it` (function, line 656) `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`
  - `FREEDOM_BUI_LAYOUT_H` (macro, line 7) `#define FREEDOM_BUI_LAYOUT_H`
  - `RC_TABLE_SOLVED_N` (macro, line 224) `#define RC_TABLE_SOLVED_N`
  - `RC_IBOX_MAX` (macro, line 448) `#define RC_IBOX_MAX`
  - `RC_BOX_STACK_MAX` (macro, line 450) `#define RC_BOX_STACK_MAX`
  - `RC_FLOAT_MAX` (macro, line 454) `#define RC_FLOAT_MAX`
  - `RC_FLOAT_FIT_MIN` (macro, line 461) `#define RC_FLOAT_FIT_MIN`
  - `RC_FLOAT_STRUT` (macro, line 462) `#define RC_FLOAT_STRUT`
  - `RC_GLUE_TAIL_MAX` (macro, line 626) `#define RC_GLUE_TAIL_MAX`
  - `FLEX_MEASURE_W` (macro, line 642) `#define FLEX_MEASURE_W`
  - `FLEX_MIN_MEASURE_W` (macro, line 647) `#define FLEX_MIN_MEASURE_W`
  - `BALANCE_MAX_LINES` (macro, line 652) `#define BALANCE_MAX_LINES`
  - `RC_ATOM_SCAN` (macro, line 660) `#define RC_ATOM_SCAN`
  - `RC_COL_FREE_MAX` (macro, line 671) `#define RC_COL_FREE_MAX`
  - `RC_MAX_OUT_OF_FLOW` (macro, line 676) `#define RC_MAX_OUT_OF_FLOW`
  - `RC_OOF_PENDING` (macro, line 681) `#define RC_OOF_PENDING`
  - `RC_DEFER_COLS` (macro, line 695) `#define RC_DEFER_COLS`
  - `RC_DEFER_RANGES` (macro, line 696) `#define RC_DEFER_RANGES`
  - `RC_DEFER_BAND_RUNS` (macro, line 729) `#define RC_DEFER_BAND_RUNS`
  - `RC_IBOX_ALIGN_SLACK` (macro, line 735) `#define RC_IBOX_ALIGN_SLACK`
  - `BUI_CONIC_LUT` (macro, line 737) `#define BUI_CONIC_LUT`
  - `ROW_PAINT_ALL` (macro, line 739) `#define ROW_PAINT_ALL`
  - `ROW_PAINT_BAND` (macro, line 740) `#define ROW_PAINT_BAND`
  - `ROW_PAINT_CONTENT` (macro, line 741) `#define ROW_PAINT_CONTENT`
  - `OV_MAX_DEPTH` (macro, line 744) `#define OV_MAX_DEPTH`
  - `PDF_PAGE_W` (macro, line 783) `#define PDF_PAGE_W`
  - `PDF_PAGE_H` (macro, line 784) `#define PDF_PAGE_H`
  - `PDF_MARGIN` (macro, line 785) `#define PDF_MARGIN`
  - `PNG_PAGE_W` (macro, line 791) `#define PNG_PAGE_W`
  - `PNG_MARGIN` (macro, line 802) `#define PNG_MARGIN`
  - `PNG_MAX_H` (macro, line 803) `#define PNG_MAX_H`
  - `FRAME_BOX_MAX` (macro, line 816) `#define FRAME_BOX_MAX`
  - `BOX_HIT_MAX` (macro, line 827) `#define BOX_HIT_MAX`
  - `FBW_W` (macro, line 846) `#define FBW_W`
  - `FBW_H` (macro, line 847) `#define FBW_H`
  - `FBW_HEADER` (macro, line 848) `#define FBW_HEADER`
  - `FBW_TABBAR` (macro, line 849) `#define FBW_TABBAR`
  - `FBW_TOP` (macro, line 850) `#define FBW_TOP`
  - `FBW_TAB_PAD` (macro, line 851) `#define FBW_TAB_PAD`
  - `FBW_PAD` (macro, line 852) `#define FBW_PAD`
  - `FBW_LINE` (macro, line 853) `#define FBW_LINE`
  - `FBW_GUTTER` (macro, line 854) `#define FBW_GUTTER`
  - `FBW_MIN_SPLIT` (macro, line 855) `#define FBW_MIN_SPLIT`
  - `FBW_MAX_SPLIT` (macro, line 856) `#define FBW_MAX_SPLIT`
  - `FBW_COPY_BTN_W` (macro, line 857) `#define FBW_COPY_BTN_W`
  - `FBW_COPY_BTN_H` (macro, line 858) `#define FBW_COPY_BTN_H`
  - `TIMING_QUIET_MS` (macro, line 896) `#define TIMING_QUIET_MS`
  - `GUI_EVAL_DEFAULT_AFTER_MS` (macro, line 904) `#define GUI_EVAL_DEFAULT_AFTER_MS`
- Depends on: `gui/bui_window.h`
- Imported by: `gui/bui_measure.c`, `gui/bui_shared.h`

## gui/bui_load.c
- Doc: build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or...
- Layer: utility
- Language: c
- Symbols:
  - `build_file_origin` (function, line 53) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 67) `hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 83) `hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 86) `int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 95) `int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 117) `static int list_append_host(const char *filename, const char *host)`
  - `list_text` (function, line 148) `static char *list_text(const char *path)`
  - `list_replace` (function, line 162) `static int list_replace(const char *path, const char *txt)`
  - `reload_host_list` (function, line 184) `static void reload_host_list(browser_window *w, int sel)`
  - `rewrite_list` (function, line 198) `static int rewrite_list(const char *file, const char *host, he_edit op)`
  - `host_list_edit` (function, line 217) `int host_list_edit(browser_window *w, int sel, const char *host, int add)`
  - `host_list_ensure` (function, line 236) `int host_list_ensure(browser_window *w, int sel, const char *host, int *added)`
  - `site_trusted` (function, line 243) `int site_trusted(const browser_window *w, const char *host)`
  - `host_list_uncover` (function, line 248) `static int host_list_uncover(browser_window *w, int sel, const char *host)`
  - `site_trust` (function, line 258) `int site_trust(browser_window *w, const char *host, int on)`
  - `page_listable_host` (function, line 274) `int page_listable_host(const browser_window *w, char *host, size_t cap)`
  - `add_current_host_to_list` (function, line 315) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 348) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 385) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 423) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 440) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 449) `int bookmark_star_state(const browser_window *w)`
  - `proxy_addr_from_env` (function, line 458) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 472) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 482) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 486) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 497) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `input_is_interactive` (function, line 517) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 524) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 530) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 538) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 577) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `set_packed_rgba` (function, line 590) `void set_packed_rgba(cairo_t *cr, int col)`
  - `frame_auto_height` (function, line 598) `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...`
  - `image_min_width` (function, line 605) `double image_min_width(const rd_doc *doc, const rd_block *blk)`
  - `image_floor_height` (function, line 611) `static void image_floor_height(const rd_doc *doc, const rd_block *blk, double *dw, double *dh)`
  - `image_display_size` (function, line 618) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 709) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 743) `void rebuild_inputs(browser_window *w)`
  - `select_opts_of` (function, line 770) `static const char *select_opts_of(const rd_block *b)`
  - `refresh_inputs` (function, line 775) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 813) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 821) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 829) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 843) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 851) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 871) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 872) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 877) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `bui_picture_ratio_only` (function, line 904) `int bui_picture_ratio_only(cairo_surface_t *s)`
  - `fetch_follow_navigable` (function, line 941) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 947) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 971) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 980) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 981) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 991) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 1023) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 1024) `void net_ctx_unlock(browser_window *w)`
  - `net_host_refused` (function, line 1026) `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
  - `gui_sub_own` (function, line 1037) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 1052) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 1069) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `ext_net_prepare` (function, line 1084) `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1112) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_deliver` (function, line 1159) `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...`
  - `ext_net_perform` (function, line 1175) `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `ext_sub_redirected` (function, line 1203) `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...`
  - `gui_sub_perform` (function, line 1221) `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...`
  - `gui_sub_fetch` (function, line 1332) `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...`
  - `gui_subresource_fetch` (function, line 1367) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_ext_fetch` (function, line 1378) `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...`
  - `gui_net_ctx_free` (function, line 1390) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1397) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1412) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1419) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1472) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1485) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1505) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 469) `* and enable each proxy ("1" => the default port);`
  - `gui_image_prepare` (function, line 1327) `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
  - `hb_is_allowlisted` (function, line 1456) `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
  - `proceed` (function, line 1502) `* may proceed (cfg and pr->allowlisted are then set);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_INITIATOR` (macro, line 1080) `#define EXT_INITIATOR`
  - `SUB_REDIRECT` (macro, line 1199) `#define SUB_REDIRECT`
- Depends on: `gui/bui_shared.h`, `include/header_ops.h`

## gui/bui_mask_img.c
- Doc: bui_mask_img -- paints a mask-image: url() layer into a mask surface.
- Layer: utility
- Language: c
- Symbols:
  - `bui_paint_mask_image` (function, line 17) `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`
- Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`

## gui/bui_measure.c
- Doc: measure_doc: static void ask_settle(layout_ask *a, int state) { pthread_mutex_lock(&a->mu); if...
- Layer: utility
- Language: c
- Symbols:
  - `layout_ask` (struct, line 18)
  - `refs` (type_alias, line 17) `typedef struct layout_ask { atomic_int refs;`
  - `ask_unref` (function, line 28) `static void ask_unref(layout_ask *a)`
  - `ask_settle` (function, line 38) `static void ask_settle(layout_ask *a, int state)`
  - `measure_drop` (function, line 45) `void measure_drop(layout_ask *a)`
  - `measure_doc` (function, line 52) `static int measure_doc(browser_window *w, rd_doc *doc, jg_table *out)`
  - `frame_block` (function, line 79) `static const rd_block *frame_block(const rd_doc *doc, int token)`
  - `inner_frame_box` (function, line 88) `static int inner_frame_box(const browser_window *w, const char *name, int token, int *bw, int *bh)`
  - `frame_box` (function, line 110) `static int frame_box(browser_window *w, const char *name, int *bw, int *bh)`
  - `measure_in_frame` (function, line 129) `static int measure_in_frame(browser_window *w, layout_ask *a)`
  - `measure_wanted` (function, line 137) `int measure_wanted(const fetch_job *j)`
  - `measure_answer` (function, line 139) `void measure_answer(browser_window *w, layout_ask *a)`
  - `measure_here` (function, line 143) `int measure_here(void *ctx, const pv_view *view, jg_table *out)`
  - `ask_new` (function, line 153) `static layout_ask *ask_new(fetch_job **job)`
  - `ask_window` (function, line 167) `static int ask_window(layout_ask *a, fetch_job *j, int ready, int fd, const nt_token *nav, jg_tab...`
  - `measure_page` (function, line 191) `int measure_page(void *ctx, const pv_view *view, jg_table *out)`
  - `measure_frame` (function, line 202) `int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out)`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
  - `MEASURE_POLL_MS` (macro, line 16) `#define MEASURE_POLL_MS`
- Depends on: `gui/browser_ui_internal.h`, `gui/bui_layout.h`, `gui/bui_shared.h`

## gui/bui_media.c
- Doc: v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- Layer: utility
- Language: c
- Symbols:
  - `v_read` (function, line 34) `static int v_read(int fd, void *buf, size_t n)`
  - `video_stop` (function, line 90) `void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 246) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 252) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 267) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 277) `int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 353) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 392) `void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 400) `double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 407) `void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 422) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 498) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 538) `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
  - `paint_video_row` (function, line 566) `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `row_line_slack` (function, line 642) `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `bar` (function, line 3) `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
  - `video_feeder_thread` (function, line 11) `static void *video_feeder_thread(void *arg);`
  - `hb_is_allowlisted` (function, line 238) `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
  - `blocking` (function, line 376) `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_menu.c
- Layer: utility
- Language: c
- Symbols:
  - `text_baseline` (function, line 31) `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
  - `zoom_button` (function, line 37) `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
  - `paint_zoom_row` (function, line 43) `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
  - `bui_paint_menu` (function, line 79) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`
  - `BUI_MENU_RADIUS` (macro, line 12) `#define BUI_MENU_RADIUS`
  - `BUI_MENU_ROW_RADIUS` (macro, line 13) `#define BUI_MENU_ROW_RADIUS`
  - `BUI_MENU_CHECK_W` (macro, line 14) `#define BUI_MENU_CHECK_W`
  - `BUI_MENU_TEXT_PAD` (macro, line 15) `#define BUI_MENU_TEXT_PAD`
  - `BUI_MENU_SHADOW` (macro, line 16) `#define BUI_MENU_SHADOW`
  - `BUI_MENU_SHADOW_A` (macro, line 17) `#define BUI_MENU_SHADOW_A`
  - `BUI_MENU_DIM` (macro, line 18) `#define BUI_MENU_DIM`
  - `BUI_MENU_GLYPH` (macro, line 19) `#define BUI_MENU_GLYPH`
- Depends on: `gui/browser_ui_internal.h`

## gui/bui_minsize.c
- Doc: Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5...
- Layer: utility
- Language: c
- Symbols:
  - `box_edges_x` (function, line 6) `static double box_edges_x(const pv_box_def *d)`
  - `sized_box_below` (function, line 13) `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)`
  - `run_compressible` (function, line 27) `static int run_compressible(const rd_doc *doc, const rd_block *bk)`
  - `flow_min_content_w` (function, line 34) `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_max_content_outer` (function, line 85) `double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th,
         ...`
  - `item_min_contribution` (function, line 95) `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `cont_min_content_w` (function, line 120) `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_content_w` (function, line 145) `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `box_min_content_w` (function, line 165) `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
              ...`
  - `flex_item_min_main` (function, line 183) `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...`
  - `grid_item_cell` (function, line 229) `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
  - `grid_flow_columns` (function, line 243) `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
  - `grid_template` (function, line 255) `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)`
  - `grid_solve_columns` (function, line 264) `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
  - `grid_intrinsic_w` (function, line 301) `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`
  - `float_under` (function, line 326) `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)`
  - `measure_float_lines_w` (function, line 336) `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`

## gui/bui_motion.c
- Layer: utility
- Language: c
- Symbols:
  - `motion_document` (function, line 10) `void motion_document(browser_window *w)`
  - `motion_forget` (function, line 21) `void motion_forget(browser_window *w)`
  - `motion_frame` (function, line 27) `int motion_frame(browser_window *w)`
  - `motion_background` (function, line 34) `void motion_background(const pv_box_def *def, rc_box *bx)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_mse.c
- Doc: mse_for_tab: The player hub of a document about to load; the tab holds its own reference.
- Layer: utility
- Language: c
- Symbols:
  - `mse_answer` (function, line 14) `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)`
  - `mse_release` (function, line 15) `static void mse_release(void *ctx)`
  - `mse_for_tab` (function, line 19) `msp_hub *mse_for_tab(tab *t)`
  - `mse_for_frame` (function, line 26) `void *mse_for_frame(tab *t)`
  - `mse_close_frame` (function, line 27) `void mse_close_frame(void *engine)`
  - `paint_mse_frame` (function, line 33) `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    doub...`
  - `mse_gap` (function, line 61) `static uint64_t mse_gap(const browser_window *w)`
  - `mse_timeout` (function, line 67) `int mse_timeout(browser_window *w, uint64_t now)`
  - `paint_media_bar` (function, line 83) `void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, dou...`
  - `media_bars_stale` (function, line 116) `int media_bars_stale(browser_window *w)`
  - `media_bar_press` (function, line 129) `int media_bar_press(browser_window *w, double px, double py)`
  - `mse_step` (function, line 149) `void mse_step(browser_window *w)`
  - `video_display_size` (function, line 167) `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
             ...`
  - `video_row_rect` (function, line 194) `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
       ...`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `MSE_PAINT_SHARE` (macro, line 11) `#define MSE_PAINT_SHARE`
  - `MSE_MIN_GAP_MS` (macro, line 12) `#define MSE_MIN_GAP_MS`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p5.md](KB_gui_p5.md)
