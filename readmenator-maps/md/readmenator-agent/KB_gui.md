# Subsystem: gui (page 1 of 3)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md)

## gui/browser_ui.c
- Doc: ui_input_state: Live editable state for one form text control, aliasing a block of the current...
- Layer: presentation
- Language: c
- Symbols:
  - `ui_input_state` (struct, line 197)
  - `ui_image` (struct, line 222)
  - `ui_bg_image` (struct, line 236)
  - `page_live` (struct, line 259)
  - `tab_ctx` (struct, line 295)
  - `browser_window` (struct, line 318)
  - `sub_defer_item` (struct, line 473)
  - `win_act` (struct, line 611)
  - `fip_hit` (struct, line 729)
  - `tab_page` (struct, line 762)
  - `repl_edges` (struct, line 1394)
  - `gui_sub_prep` (struct, line 1812)
  - `gui_net_ctx` (struct, line 1906)
  - `fetch_prep` (struct, line 2166)
  - `fetch_job` (struct, line 2247)
  - `rc_frag` (struct, line 4020)
  - `rc_row` (struct, line 4087)
  - `rc_box` (struct, line 4110)
  - `rc_oof_sub` (struct, line 4174)
  - `rc_table_ctx` (struct, line 4178)
  - `rc_layout` (struct, line 4187)
  - `rc_oof_sub` (struct, line 4245)
  - `rc_open_box` (struct, line 4255)
  - `rc_ibox` (struct, line 4308)
  - `rc_state` (struct, line 4353)
  - `rc_ext` (struct, line 5068)
  - `item_sides` (struct, line 6190)
  - `rc_defer_col` (struct, line 9779)
  - `rc_defer` (struct, line 9786)
  - `bui_mask_ctx` (struct, line 15104)
  - `screen_flow_ctx` (struct, line 16352)
  - `frame_undo` (struct, line 16849)
  - `png_flow_ctx` (struct, line 17214)
  - `frag_hit` (struct, line 18113)
  - `frame_tgt` (struct, line 18241)
  - `freebug_window` (struct, line 20421)
  - `rc_rowkind` (enum, line 4085)
  - `ui_hot` (type_alias, line 189) `typedef int ui_hot;`
  - `bs` (type_alias, line 294) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 728) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 738) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 1394) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 1812) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 2166) `typedef struct fetch_prep { int allowlisted;`
  - `font_size` (type_alias, line 4019) `typedef struct rc_frag { double x, width, font_size;`
  - `kind` (type_alias, line 4086) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 4110) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 4178) `typedef struct rc_table_ctx { int cid;`
  - `block_id` (type_alias, line 4255) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 4352) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 5068) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 6190) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 9779) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 9786) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 18112) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 18241) `typedef struct frame_tgt { uint32_t uid;`
  - `now_ms` (function, line 175) `static uint64_t now_ms(void)`
  - `gutter` (function, line 771) `* gutter (content_margin) is intentionally left unzoomed, like a browser's text
 * zoom. The PDF ...`
  - `apply_zoom` (function, line 791) `static void apply_zoom(browser_window *w)`
  - `buffer_release` (function, line 802) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `fb_buffer_release` (function, line 813) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 816) `static void destroy_buffer(browser_window *w)`
  - `make_slot` (function, line 826) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
  - `ensure_buffer` (function, line 851) `static int ensure_buffer(browser_window *w)`
  - `read_file` (function, line 870) `static char *read_file(const char *path, size_t *out_len)`
  - `build_file_origin` (function, line 909) `static int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 923) `static hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 939) `static hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 942) `static int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 951) `static int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 980) `static int list_append_host(const char *filename, const char *host)`
  - `reload_host_list` (function, line 1014) `static void reload_host_list(browser_window *w, int sel)`
  - `add_current_host_to_list` (function, line 1064) `static int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 1099) `static void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 1136) `static void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 1167) `static void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 1184) `static void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 1193) `static int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 1200) `static void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 1224) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 1238) `static void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 1248) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 1252) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 1263) `static int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 1301) `static void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 1316) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 1322) `static int input_is_editable(int input_type)`
  - `free_inputs` (function, line 1328) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 1336) `static void free_images(browser_window *w)`
  - `find_bg_image` (function, line 1375) `static const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `replaced_edges` (function, line 1401) `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_edges_x` (function, line 1425) `static double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 1429) `static double repl_edges_y(const repl_edges *e)`
  - `set_packed_rgba` (function, line 1435) `static void set_packed_rgba(cairo_t *cr, int col)`
  - `image_display_size` (function, line 1471) `static int image_display_size(const browser_window *w, const rd_block *blk,
                     ...`
  - `placeholder_display_size` (function, line 1547) `static int placeholder_display_size(const rd_block *blk, double box_w,
                          ...`
  - `rebuild_inputs` (function, line 1570) `static void rebuild_inputs(browser_window *w)`
  - `find_input_state` (function, line 1596) `static ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 1604) `static void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 1611) `static void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 1621) `static void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 1629) `static void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 1646) `static uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 1647) `static uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 1649) `static cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 1713) `static sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                        ...`
  - `fetch_get_cached` (function, line 1721) `static sf_status fetch_get_cached(const browser_window *w, const char *url, sf_config *cfg,
     ...`
  - `fetch_post_navigable` (function, line 1729) `static sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                          ...`
  - `page_host_allowlisted` (function, line 1753) `static int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 1762) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 1763) `static void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 1780) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `gui_sub_prepare` (function, line 1819) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 1860) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1889) `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,
               ...`
  - `gui_net_ctx_free` (function, line 1914) `static void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1922) `static gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `net_ctx_lock` (function, line 1935) `static void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 1936) `static void net_ctx_unlock(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1939) `static void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1946) `static int gui_async_fetch(void *vctx, const char *method, const char *url,
                     ...`
  - `gui_css_sink` (function, line 1993) `static void gui_css_sink(void *vctx, const char *url,
                         const char *body, ...`
  - `first` (function, line 2061) `* Navigation: clear the registry first (faces are per document). Untrusted:
 * no-op (fetch NULL)...`
  - `prepare_fetch` (function, line 2175) `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                    ...`
  - `fetch_job_free` (function, line 2282) `static void fetch_job_free(fetch_job *j)`
  - `stream_progress_cb` (function, line 2304) `static void stream_progress_cb(const uint8_t *body, size_t body_len, void *userdata)`
  - `fetch_job_cancelled` (function, line 2329) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_thread` (function, line 2337) `static void *fetch_thread(void *arg)`
  - `stream_discard` (function, line 2392) `static void stream_discard(browser_window *w)`
  - `nav_supersede` (function, line 2403) `static void nav_supersede(browser_window *w)`
  - `fetch_launch` (function, line 2411) `static int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
               ...`
  - `memo_surface_free` (function, line 2489) `static void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 2491) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 2519) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 2578) `static int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 2581) `static int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 2585) `static void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `load_images` (function, line 2605) `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
     ...`
  - `page_js_host_allowlisted` (function, line 2788) `static int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 2794) `static int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 2809) `static wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 2810) `return wc_derive((wc_input)`
  - `seed_session_cookies` (function, line 2823) `static void seed_session_cookies(tab *t, int trusted, const char *url)`
  - `seed_local_storage` (function, line 2847) `static void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 2862) `static void collect_local_storage(browser_window *w, const tab_page *page)`
  - `foldback_session_cookies` (function, line 2872) `static void foldback_session_cookies(const char *url, const char *jar)`
  - `live_release` (function, line 2912) `static void live_release(page_live *l)`
  - `close_page_worker` (function, line 2919) `static void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 2924) `static void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 2936) `static int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 2943) `static void schedule_js_tick(browser_window *w, int next_ms)`
  - `render_current_ex` (function, line 2953) `static void render_current_ex(browser_window *w, int allow_js_nav)`
  - `render_current` (function, line 3152) `static void render_current(browser_window *w)`
  - `show_busy` (function, line 3159) `static void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 3168) `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                  ...`
  - `identity_load` (function, line 3235) `static void identity_load(browser_window *w)`
  - `forget_history` (function, line 3248) `static void forget_history(browser_window *w)`
  - `apply_settings` (function, line 3256) `static void apply_settings(browser_window *w, const stp_changes *c)`
  - `settings_state_of` (function, line 3278) `static void settings_state_of(const browser_window *w, stp_state *st)`
  - `load_settings_page` (function, line 3302) `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)`
  - `arrives` (function, line 3349) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 3437) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 3511) `static void tab_save(browser_window *w)`
  - `tab_restore` (function, line 3539) `static void tab_restore(browser_window *w)`
  - `free_live_page` (function, line 3564) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 3578) `static void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 3609) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 3618) `static void tab_switch(browser_window *w, int idx)`
  - `uitab_close` (function, line 3688) `static void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 3745) `static chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 3756) `static void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 3783) `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 3803) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 3810) `static double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 3819) `static void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 3849) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 3853) `static double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 3864) `static double content_margins_x(const browser_window *w)`
  - `content_width` (function, line 3869) `static double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 3879) `static double html_center_offset(const browser_window *w)`
  - `scrollbar_metrics` (function, line 3893) `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
         ...`
  - `scrollbar_drag_to` (function, line 3921) `static void scrollbar_drag_to(browser_window *w)`
  - `draw_scrollbar` (function, line 3938) `static void draw_scrollbar(cairo_t *cr, const browser_window *w)`
  - `chrome_hot_at` (function, line 3977) `static ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 3989) `static int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 4001) `static am_layout menu_layout_of(const browser_window *w)`
  - `rc_float_bottom` (function, line 4452) `static double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 4461) `static void rc_float_clear(rc_state *s)`
  - `rc_float_refresh` (function, line 4474) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 4520) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 4539) `static double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 4547) `static void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 4567) `static rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 4579) `static rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 4594) `static rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 4606) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 4628) `static void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
         ...`
  - `sites` (function, line 4641) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 4650) `static void content_font(cairo_t *cr, double size, int bold, int italic, int family,
            ...`
  - `set_rgb_alpha` (function, line 4657) `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 4666) `static size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 4699) `static void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 4712) `static int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 4719) `static double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 4741) `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 4764) `static void block_style(const ui_theme *th, const rd_block *b,
                        double *si...`
  - `block_margins` (function, line 4792) `static void block_margins(const ui_theme *th, const rd_block *b,
                          double...`
  - `area` (function, line 4829) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 4895) `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 4917) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `flush_line` (function, line 4961) `static void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 5032) `static double open_line_height(const rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 5047) `static void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 5101) `static void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                 ...`
  - `flow_smallcaps_word` (function, line 5166) `static double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                       ...`
  - `ibx_advance` (function, line 5221) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `flow_text` (function, line 5230) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `input_inline_eligible` (function, line 5514) `static int input_inline_eligible(const rd_block *b)`
  - `input_inline_size` (function, line 5528) `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,
                ...`
  - `replaced_inline_size` (function, line 5550) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 5582) `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `inlines` (function, line 5595) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `place_inline_replaced` (function, line 5632) `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
    ...`
  - `css_replaced_box` (function, line 5717) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row` (function, line 5726) `static int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `block_text_style` (function, line 5839) `static void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
    ...`
  - `flow_text_block` (function, line 5850) `static void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                 ...`
  - `run_is_content` (function, line 6007) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 6017) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 6070) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 6091) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 6099) `* STRETCH itself (box_tree fills the line with it). */
static int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 6110) `static double box_edge_px(int wpx)`
  - `rc_box_copy_decoration` (function, line 6130) `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 6223) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_inset` (function, line 6247) `static double nested_wrap_inset(const rd_doc *doc, int child_cid, int item_box)`
  - `block_space_px` (function, line 6267) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 6287) `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
 ...`
  - `item_sides_at_level_raw` (function, line 6306) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 6373) `static int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 6395) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 6460) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `empty_atom_outer_w` (function, line 6512) `static double empty_atom_outer_w(const rd_doc *doc, size_t k, const rd_block *bk)`
  - `sized_block_content_w` (function, line 6532) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `inside` (function, line 6549) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `measure_item_w_at` (function, line 6565) `static double measure_item_w_at(cairo_t *cr, const browser_window *w,
                           ...`
  - `lines_at` (function, line 6658) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 6676) `static double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
     ...`
  - `item_inner_inset` (function, line 6697) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_item_content_w` (function, line 6724) `static double measure_item_content_w(cairo_t *cr, const browser_window *w,
                      ...`
  - `run_width_cap` (function, line 6757) `static double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 6761) `static double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 6767) `static double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 6776) `static double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `item_declared_basis` (function, line 6783) `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                      ...`
  - `nested_cont_basis` (function, line 6802) `static double nested_cont_basis(cairo_t *cr, const browser_window *w,
                           ...`
  - `flex_item_basis` (function, line 6884) `static double flex_item_basis(cairo_t *cr, const browser_window *w,
                             ...`
  - `flex_item_min_main` (function, line 6932) `static double flex_item_min_main(cairo_t *cr, const browser_window *w,
                          ...`
  - `text_atom_continues_line` (function, line 6990) `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `item_at_level` (function, line 7024) `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `child_cont_at_level` (function, line 7039) `static int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 7058) `static int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 7072) `static int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 7083) `static int box_under(const rd_doc *doc, int child, int anc)`
  - `root_cont_in` (function, line 7100) `static int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `block_is_oof` (function, line 7144) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 7189) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 7210) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `cont_next_item` (function, line 7253) `static int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 7270) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `table_solve` (function, line 7292) `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `layout_container` (function, line 7517) `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `slot` (function, line 7714) `* layout slot (item 0 → rightmost, last item → leftmost). */
    if (use_flex && cdv.direction ==...`
  - `box_line_visible` (function, line 8535) `static int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 8549) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `close_top_box` (function, line 8594) `static void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 8662) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 8769) `static void rc_box_context(const rc_state *s, double content_w,
                           double...`
  - `box_margin_top` (function, line 8796) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 8803) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `children` (function, line 8813) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 9065) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 9159) `static int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 9173) `* each card made 1080px columns (huggingface, github). */
static int deepest_open_on_path(const r...`
  - `float_item_stop` (function, line 9190) `static int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 9209) `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 9220) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 9271) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `box_shrink_width` (function, line 9281) `static double box_shrink_width(cairo_t *cr, const browser_window *w,
                            ...`
  - `reconcile_boxes_below` (function, line 9390) `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                         ...`
  - `reconcile_boxes` (function, line 9553) `static void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_...`
  - `box_path_of` (function, line 9581) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 9601) `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
              ...`
  - `rc_box_is_open` (function, line 9628) `static int rc_box_is_open(const rc_state *s, int bid)`
  - `band_parent_box` (function, line 9641) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 9648) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 9673) `static int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `block_in_table_caption` (function, line 9743) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 9809) `static int defer_key_block(const rd_block *bk)`
  - `defer_append` (function, line 10009) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 10074) `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `defer_col_shrink_w` (function, line 10089) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `defer_flush` (function, line 10144) `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...`
  - `layout_float_band` (function, line 10443) `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
               ...`
  - `yet` (function, line 10929) `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
  - `layout_doc` (function, line 10944) `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                  ...`
  - `count` (function, line 11497) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 11516) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 11746) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 11765) `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                ...`
  - `position_boxes` (function, line 11771) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 11953) `static int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 11961) `static int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `input_box_width` (function, line 11967) `static double input_box_width(double content_w)`
  - `select_box_width` (function, line 11971) `static double select_box_width(double content_w)`
  - `button_box_width` (function, line 11976) `static double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
              ...`
  - `blit_image_box` (function, line 12425) `static void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                 ...`
  - `v_read` (function, line 12626) `static int v_read(int fd, void *buf, size_t n)`
  - `dies` (function, line 12654) `* child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIP...`
  - `audio_spawn` (function, line 12663) `static void audio_spawn(browser_window *w, int rate, int channels)`
  - `audio_mark_dead` (function, line 12717) `static void audio_mark_dead(browser_window *w)`
  - `audio_write` (function, line 12734) `static void audio_write(browser_window *w, const uint8_t *data, size_t len)`
  - `audio_stop` (function, line 12749) `static void audio_stop(browser_window *w)`
  - `video_stop` (function, line 12805) `static void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 12959) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 12965) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 12980) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 12990) `static int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 13064) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 13103) `static void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 13111) `static double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 13118) `static void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 13133) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 13210) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 13249) `static int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x,...`
  - `paint_video_row` (function, line 13277) `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                ...`
  - `row_line_slack` (function, line 13348) `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `row_align_offset` (function, line 13360) `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `centred` (function, line 13370) `* label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */
#define RC_IBOX...`
  - `upstream` (function, line 13409) `* upstream (see spec/css.md). */
static void box_path4(cairo_t *cr, double x, double y, double w,...`
  - `box_path` (function, line 13437) `static void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 13450) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 13474) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 13512) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 13552) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 13629) `* fill and gradient text (2026-07-19). */
static cairo_pattern_t *bui_linear_grad(double x, doubl...`
  - `grad_stop` (function, line 13656) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 13671) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 13704) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 13737) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 13783) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 13830) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `paint_box_decoration` (function, line 13857) `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
           ...`
  - `widths` (function, line 13975) `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-sid...`
  - `cairo_set_dash` (function, line 14011) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14014) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14060) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14063) `cairo_set_dash(cr, (double[])`
  - `set_rgb` (function, line 14097) `set_rgb(cr, (ui_rgb)`
  - `cairo_set_dash` (function, line 14121) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14124) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 14182) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 14216) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14218) `cairo_set_dash(cr, (double[])`
  - `paint_svg_at` (function, line 14237) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 14257) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_inline_replaced` (function, line 14266) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 14305) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 14316) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 14337) `static void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 14348) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 14354) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 14376) `static void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 14426) `static void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 14444) `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
               ...`
  - `paint_content_row_ex` (function, line 14450) `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
            ...`
  - `ov_box_clips` (function, line 14664) `static int ov_box_clips(const pv_box_def *d)`
  - `ov_collect_chain` (function, line 14671) `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)`
  - `ov_box_bounds` (function, line 14697) `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)`
  - `ov_content_rect` (function, line 14723) `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...`
  - `fragment` (function, line 14739) `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using

Next: [KB_gui_p2.md](KB_gui_p2.md)
