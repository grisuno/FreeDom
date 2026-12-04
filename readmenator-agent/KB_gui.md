# Subsystem: gui (page 1 of 3)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md)

## gui/browser_ui.c
- Doc: ui_input_state: Live editable state for one form text control, aliasing a block of the current...
- Layer: presentation
- Language: c
- Symbols:
  - `ui_input_state` (struct, line 200)
  - `ui_image` (struct, line 227)
  - `ui_bg_image` (struct, line 241)
  - `page_live` (struct, line 264)
  - `tab_ctx` (struct, line 308)
  - `browser_window` (struct, line 331)
  - `sub_defer_item` (struct, line 487)
  - `win_act` (struct, line 609)
  - `fip_hit` (struct, line 727)
  - `tab_page` (struct, line 759)
  - `repl_edges` (struct, line 1389)
  - `gui_sub_prep` (struct, line 1833)
  - `gui_net_ctx` (struct, line 1942)
  - `fetch_prep` (struct, line 2066)
  - `gui_load` (struct, line 2146)
  - `fetch_job` (struct, line 2149)
  - `gui_load` (struct, line 2879)
  - `rc_frag` (struct, line 4094)
  - `rc_row` (struct, line 4161)
  - `rc_box` (struct, line 4184)
  - `rc_oof_sub` (struct, line 4248)
  - `rc_table_ctx` (struct, line 4252)
  - `rc_layout` (struct, line 4261)
  - `rc_oof_sub` (struct, line 4319)
  - `rc_open_box` (struct, line 4329)
  - `rc_ibox` (struct, line 4382)
  - `rc_state` (struct, line 4427)
  - `rc_ext` (struct, line 5142)
  - `item_sides` (struct, line 6264)
  - `rc_defer_col` (struct, line 9853)
  - `rc_defer` (struct, line 9860)
  - `bui_mask_ctx` (struct, line 15172)
  - `screen_flow_ctx` (struct, line 16420)
  - `frame_undo` (struct, line 16896)
  - `png_flow_ctx` (struct, line 17256)
  - `frag_hit` (struct, line 18256)
  - `frame_tgt` (struct, line 18384)
  - `freebug_window` (struct, line 20732)
  - `rc_rowkind` (enum, line 4159)
  - `ui_hot` (type_alias, line 192) `typedef int ui_hot;`
  - `bs` (type_alias, line 307) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 726) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 736) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 1389) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 1832) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 2066) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 2148) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 2879) `typedef struct gui_load { pgl_load l;`
  - `font_size` (type_alias, line 4093) `typedef struct rc_frag { double x, width, font_size;`
  - `kind` (type_alias, line 4160) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 4184) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 4252) `typedef struct rc_table_ctx { int cid;`
  - `block_id` (type_alias, line 4329) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 4426) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 5142) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 6264) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 9853) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 9860) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 18255) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 18384) `typedef struct frame_tgt { uint32_t uid;`
  - `now_ms` (function, line 178) `static uint64_t now_ms(void)`
  - `gutter` (function, line 768) `* gutter (content_margin) is intentionally left unzoomed, like a browser's text
 * zoom. The PDF ...`
  - `apply_zoom` (function, line 788) `static void apply_zoom(browser_window *w)`
  - `buffer_release` (function, line 799) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `fb_buffer_release` (function, line 810) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 813) `static void destroy_buffer(browser_window *w)`
  - `make_slot` (function, line 823) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
  - `ensure_buffer` (function, line 848) `static int ensure_buffer(browser_window *w)`
  - `read_file` (function, line 867) `static char *read_file(const char *path, size_t *out_len)`
  - `build_file_origin` (function, line 906) `static int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 920) `static hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 936) `static hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 939) `static int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 948) `static int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 977) `static int list_append_host(const char *filename, const char *host)`
  - `reload_host_list` (function, line 1011) `static void reload_host_list(browser_window *w, int sel)`
  - `add_current_host_to_list` (function, line 1060) `static int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 1094) `static void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 1131) `static void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 1162) `static void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 1179) `static void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 1188) `static int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 1195) `static void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 1219) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 1233) `static void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 1243) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 1247) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 1258) `static int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 1296) `static void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 1311) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 1317) `static int input_is_editable(int input_type)`
  - `free_inputs` (function, line 1323) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 1331) `static void free_images(browser_window *w)`
  - `find_bg_image` (function, line 1370) `static const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `replaced_edges` (function, line 1396) `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_edges_x` (function, line 1420) `static double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 1424) `static double repl_edges_y(const repl_edges *e)`
  - `set_packed_rgba` (function, line 1430) `static void set_packed_rgba(cairo_t *cr, int col)`
  - `image_display_size` (function, line 1466) `static int image_display_size(const browser_window *w, const rd_block *blk,
                     ...`
  - `placeholder_display_size` (function, line 1542) `static int placeholder_display_size(const rd_block *blk, double box_w,
                          ...`
  - `rebuild_inputs` (function, line 1565) `static void rebuild_inputs(browser_window *w)`
  - `refresh_inputs` (function, line 1593) `static void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 1623) `static ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 1631) `static void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 1638) `static void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 1648) `static void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 1656) `static void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 1672) `static uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 1673) `static uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 1675) `static cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 1739) `static sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                        ...`
  - `fetch_post_navigable` (function, line 1745) `static sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                          ...`
  - `page_host_allowlisted` (function, line 1769) `static int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 1778) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 1779) `static void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 1796) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 1830) `static void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 1831) `static void net_ctx_unlock(browser_window *w)`
  - `gui_sub_own` (function, line 1842) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1855) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 1896) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1925) `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,
               ...`
  - `gui_net_ctx_free` (function, line 1949) `static void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1956) `static gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1970) `static void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1977) `static int gui_async_fetch(void *vctx, const char *method, const char *url,
                     ...`
  - `gui_image_fetch` (function, line 2025) `static int gui_image_fetch(void *vctx, const char *method, const char *url,
                     ...`
  - `gui_image_fetch_bg` (function, line 2040) `static int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                  ...`
  - `prepare_fetch` (function, line 2075) `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                    ...`
  - `fetch_job_free` (function, line 2190) `static void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 2215) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_thread` (function, line 2223) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 2271) `static void nav_supersede(browser_window *w)`
  - `fetch_launch` (function, line 2279) `static int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
               ...`
  - `memo_surface_free` (function, line 2356) `static void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 2359) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 2396) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 2455) `static int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 2458) `static int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 2462) `static void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 2482) `static il_loader *page_images(browser_window *w)`
  - `frame_image_ask` (function, line 2489) `static void frame_image_ask(browser_window *w, const char *href)`
  - `image_ask` (function, line 2502) `static void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 2515) `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
     ...`
  - `page_js_host_allowlisted` (function, line 2702) `static int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 2708) `static int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 2723) `static wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 2724) `return wc_derive((wc_input)`
  - `seed_session_cookies` (function, line 2737) `static void seed_session_cookies(tab *t, int trusted, const char *url)`
  - `seed_local_storage` (function, line 2761) `static void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 2776) `static void collect_local_storage(browser_window *w, const tab_page *page)`
  - `foldback_session_cookies` (function, line 2786) `static void foldback_session_cookies(const char *url, const char *jar)`
  - `live_close` (function, line 2808) `static void live_close(page_live *l)`
  - `live_release` (function, line 2837) `static void live_release(page_live *l)`
  - `close_page_worker` (function, line 2844) `static void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 2849) `static void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 2861) `static int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 2868) `static void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 2887) `static void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 2899) `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)`
  - `stage_thread` (function, line 2944) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 2952) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `fonts_drop` (function, line 2963) `static void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 2972) `static void fonts_sync(browser_window *w)`
  - `show_images` (function, line 3018) `static void show_images(browser_window *w)`
  - `render_current_ex` (function, line 3149) `static void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 3162) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `render_current` (function, line 3211) `static void render_current(browser_window *w)`
  - `show_busy` (function, line 3244) `static void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 3253) `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                  ...`
  - `identity_load` (function, line 3320) `static void identity_load(browser_window *w)`
  - `forget_history` (function, line 3333) `static void forget_history(browser_window *w)`
  - `apply_settings` (function, line 3341) `static void apply_settings(browser_window *w, const stp_changes *c)`
  - `settings_state_of` (function, line 3363) `static void settings_state_of(const browser_window *w, stp_state *st)`
  - `load_settings_page` (function, line 3387) `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)`
  - `arrives` (function, line 3434) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 3521) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 3595) `static void tab_save(browser_window *w)`
  - `tab_restore` (function, line 3622) `static void tab_restore(browser_window *w)`
  - `free_live_page` (function, line 3646) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 3657) `static void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 3688) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 3697) `static void tab_switch(browser_window *w, int idx)`
  - `uitab_close` (function, line 3763) `static void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 3819) `static chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 3830) `static void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 3857) `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 3877) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 3884) `static double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 3893) `static void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 3923) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 3927) `static double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 3938) `static double content_margins_x(const browser_window *w)`
  - `content_width` (function, line 3943) `static double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 3953) `static double html_center_offset(const browser_window *w)`
  - `scrollbar_metrics` (function, line 3967) `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
         ...`
  - `scrollbar_drag_to` (function, line 3995) `static void scrollbar_drag_to(browser_window *w)`
  - `draw_scrollbar` (function, line 4012) `static void draw_scrollbar(cairo_t *cr, const browser_window *w)`
  - `chrome_hot_at` (function, line 4051) `static ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 4063) `static int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 4075) `static am_layout menu_layout_of(const browser_window *w)`
  - `rc_float_bottom` (function, line 4526) `static double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 4535) `static void rc_float_clear(rc_state *s)`
  - `rc_float_refresh` (function, line 4548) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 4594) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 4613) `static double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 4621) `static void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 4641) `static rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 4653) `static rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 4668) `static rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 4680) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 4702) `static void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
         ...`
  - `sites` (function, line 4715) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 4724) `static void content_font(cairo_t *cr, double size, int bold, int italic, int family,
            ...`
  - `set_rgb_alpha` (function, line 4731) `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 4740) `static size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 4773) `static void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 4786) `static int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 4793) `static double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 4815) `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 4838) `static void block_style(const ui_theme *th, const rd_block *b,
                        double *si...`
  - `block_margins` (function, line 4866) `static void block_margins(const ui_theme *th, const rd_block *b,
                          double...`
  - `area` (function, line 4903) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 4969) `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 4991) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `flush_line` (function, line 5035) `static void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 5106) `static double open_line_height(const rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 5121) `static void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 5175) `static void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                 ...`
  - `flow_smallcaps_word` (function, line 5240) `static double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                       ...`
  - `ibx_advance` (function, line 5295) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `flow_text` (function, line 5304) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `input_inline_eligible` (function, line 5588) `static int input_inline_eligible(const rd_block *b)`
  - `input_inline_size` (function, line 5602) `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,
                ...`
  - `replaced_inline_size` (function, line 5624) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 5656) `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `inlines` (function, line 5669) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `place_inline_replaced` (function, line 5706) `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
    ...`
  - `css_replaced_box` (function, line 5791) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row` (function, line 5800) `static int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `block_text_style` (function, line 5913) `static void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
    ...`
  - `flow_text_block` (function, line 5924) `static void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                 ...`
  - `run_is_content` (function, line 6081) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 6091) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 6144) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 6165) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 6173) `* STRETCH itself (box_tree fills the line with it). */
static int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 6184) `static double box_edge_px(int wpx)`
  - `rc_box_copy_decoration` (function, line 6204) `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 6297) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_inset` (function, line 6321) `static double nested_wrap_inset(const rd_doc *doc, int child_cid, int item_box)`
  - `block_space_px` (function, line 6341) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 6361) `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
 ...`
  - `item_sides_at_level_raw` (function, line 6380) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 6447) `static int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 6469) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 6534) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `empty_atom_outer_w` (function, line 6586) `static double empty_atom_outer_w(const rd_doc *doc, size_t k, const rd_block *bk)`
  - `sized_block_content_w` (function, line 6606) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `inside` (function, line 6623) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `measure_item_w_at` (function, line 6639) `static double measure_item_w_at(cairo_t *cr, const browser_window *w,
                           ...`
  - `lines_at` (function, line 6732) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 6750) `static double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
     ...`
  - `item_inner_inset` (function, line 6771) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_item_content_w` (function, line 6798) `static double measure_item_content_w(cairo_t *cr, const browser_window *w,
                      ...`
  - `run_width_cap` (function, line 6831) `static double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 6835) `static double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 6841) `static double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 6850) `static double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `item_declared_basis` (function, line 6857) `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                      ...`
  - `nested_cont_basis` (function, line 6876) `static double nested_cont_basis(cairo_t *cr, const browser_window *w,
                           ...`
  - `flex_item_basis` (function, line 6958) `static double flex_item_basis(cairo_t *cr, const browser_window *w,
                             ...`
  - `flex_item_min_main` (function, line 7006) `static double flex_item_min_main(cairo_t *cr, const browser_window *w,
                          ...`
  - `text_atom_continues_line` (function, line 7064) `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `item_at_level` (function, line 7098) `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `child_cont_at_level` (function, line 7113) `static int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 7132) `static int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 7146) `static int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 7157) `static int box_under(const rd_doc *doc, int child, int anc)`
  - `root_cont_in` (function, line 7174) `static int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `block_is_oof` (function, line 7218) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 7263) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 7284) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `cont_next_item` (function, line 7327) `static int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 7344) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `table_solve` (function, line 7366) `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `layout_container` (function, line 7591) `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `slot` (function, line 7788) `* layout slot (item 0 → rightmost, last item → leftmost). */
    if (use_flex && cdv.direction ==...`
  - `box_line_visible` (function, line 8609) `static int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 8623) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `close_top_box` (function, line 8668) `static void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 8736) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 8843) `static void rc_box_context(const rc_state *s, double content_w,
                           double...`
  - `box_margin_top` (function, line 8870) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 8877) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `children` (function, line 8887) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 9139) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 9233) `static int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 9247) `* each card made 1080px columns (huggingface, github). */
static int deepest_open_on_path(const r...`
  - `float_item_stop` (function, line 9264) `static int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 9283) `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 9294) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 9345) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `box_shrink_width` (function, line 9355) `static double box_shrink_width(cairo_t *cr, const browser_window *w,
                            ...`
  - `reconcile_boxes_below` (function, line 9464) `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                         ...`
  - `reconcile_boxes` (function, line 9627) `static void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_...`
  - `box_path_of` (function, line 9655) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 9675) `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
              ...`
  - `rc_box_is_open` (function, line 9702) `static int rc_box_is_open(const rc_state *s, int bid)`
  - `band_parent_box` (function, line 9715) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 9722) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 9747) `static int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `block_in_table_caption` (function, line 9817) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 9883) `static int defer_key_block(const rd_block *bk)`
  - `defer_append` (function, line 10083) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 10148) `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `defer_col_shrink_w` (function, line 10163) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `defer_flush` (function, line 10218) `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...`
  - `layout_float_band` (function, line 10517) `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
               ...`
  - `yet` (function, line 11003) `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
  - `layout_doc` (function, line 11018) `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                  ...`
  - `count` (function, line 11571) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 11590) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 11814) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 11833) `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                ...`
  - `position_boxes` (function, line 11839) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 12021) `static int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 12029) `static int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `input_box_width` (function, line 12035) `static double input_box_width(double content_w)`
  - `select_box_width` (function, line 12039) `static double select_box_width(double content_w)`
  - `button_box_width` (function, line 12044) `static double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
              ...`
  - `blit_image_box` (function, line 12493) `static void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                 ...`
  - `v_read` (function, line 12694) `static int v_read(int fd, void *buf, size_t n)`
  - `dies` (function, line 12722) `* child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIP...`
  - `audio_spawn` (function, line 12731) `static void audio_spawn(browser_window *w, int rate, int channels)`
  - `audio_mark_dead` (function, line 12785) `static void audio_mark_dead(browser_window *w)`
  - `audio_write` (function, line 12802) `static void audio_write(browser_window *w, const uint8_t *data, size_t len)`
  - `audio_stop` (function, line 12817) `static void audio_stop(browser_window *w)`
  - `video_stop` (function, line 12873) `static void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 13027) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 13033) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 13048) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 13058) `static int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 13132) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 13171) `static void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 13179) `static double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 13186) `static void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 13201) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 13278) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 13317) `static int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x,...`
  - `paint_video_row` (function, line 13345) `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                ...`
  - `row_line_slack` (function, line 13416) `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `row_align_offset` (function, line 13428) `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `centred` (function, line 13438) `* label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */
#define RC_IBOX...`
  - `upstream` (function, line 13477) `* upstream (see spec/css.md). */
static void box_path4(cairo_t *cr, double x, double y, double w,...`
  - `box_path` (function, line 13505) `static void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 13518) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 13542) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 13580) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 13620) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 13697) `* fill and gradient text (2026-07-19). */
static cairo_pattern_t *bui_linear_grad(double x, doubl...`
  - `grad_stop` (function, line 13724) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 13739) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 13772) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 13805) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 13851) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 13898) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `paint_box_decoration` (function, line 13925) `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
           ...`
  - `widths` (function, line 14043) `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-sid...`
  - `cairo_set_dash` (function, line 14079) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14082) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14128) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14131) `cairo_set_dash(cr, (double[])`
  - `set_rgb` (function, line 14165) `set_rgb(cr, (ui_rgb)`
  - `cairo_set_dash` (function, line 14189) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14192) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 14250) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 14284) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14286) `cairo_set_dash(cr, (double[])`
  - `paint_svg_at` (function, line 14305) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 14325) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_inline_replaced` (function, line 14334) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 14373) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 14384) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 14405) `static void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 14416) `static int fip_hit_cmp(const void *a, const void *b)`

Next: [KB_gui_p2.md](KB_gui_p2.md)
