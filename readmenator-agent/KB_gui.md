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
  - `tab_page` (struct, line 762)
  - `repl_edges` (struct, line 1392)
  - `gui_sub_prep` (struct, line 1836)
  - `gui_net_ctx` (struct, line 1946)
  - `fetch_prep` (struct, line 2070)
  - `gui_load` (struct, line 2150)
  - `fetch_job` (struct, line 2153)
  - `gui_load` (struct, line 2893)
  - `rc_frag` (struct, line 4109)
  - `rc_row` (struct, line 4177)
  - `rc_box` (struct, line 4200)
  - `rc_oof_sub` (struct, line 4264)
  - `rc_table_ctx` (struct, line 4268)
  - `rc_layout` (struct, line 4277)
  - `rc_oof_sub` (struct, line 4335)
  - `rc_open_box` (struct, line 4345)
  - `rc_ibox` (struct, line 4398)
  - `rc_state` (struct, line 4443)
  - `rc_ext` (struct, line 5158)
  - `item_sides` (struct, line 6316)
  - `rc_defer_col` (struct, line 9903)
  - `rc_defer` (struct, line 9910)
  - `bui_mask_ctx` (struct, line 15227)
  - `screen_flow_ctx` (struct, line 16476)
  - `frame_undo` (struct, line 16952)
  - `png_flow_ctx` (struct, line 17312)
  - `frag_hit` (struct, line 18312)
  - `frame_tgt` (struct, line 18440)
  - `freebug_window` (struct, line 20851)
  - `rc_rowkind` (enum, line 4175)
  - `ui_hot` (type_alias, line 192) `typedef int ui_hot;`
  - `bs` (type_alias, line 307) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 726) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 736) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 1392) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 1835) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 2070) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 2152) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 2893) `typedef struct gui_load { pgl_load l;`
  - `font_size` (type_alias, line 4108) `typedef struct rc_frag { double x, width, font_size;`
  - `kind` (type_alias, line 4176) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 4200) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 4268) `typedef struct rc_table_ctx { int cid;`
  - `block_id` (type_alias, line 4345) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 4442) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 5158) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 6316) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 9903) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 9910) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 18311) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 18440) `typedef struct frame_tgt { uint32_t uid;`
  - `now_ms` (function, line 178) `static uint64_t now_ms(void)`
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
  - `add_current_host_to_list` (function, line 1063) `static int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 1097) `static void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 1134) `static void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 1165) `static void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 1182) `static void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 1191) `static int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 1198) `static void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 1222) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 1236) `static void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 1246) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 1250) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 1261) `static int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 1299) `static void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 1314) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 1320) `static int input_is_editable(int input_type)`
  - `free_inputs` (function, line 1326) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 1334) `static void free_images(browser_window *w)`
  - `find_bg_image` (function, line 1373) `static const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `replaced_edges` (function, line 1399) `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_edges_x` (function, line 1423) `static double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 1427) `static double repl_edges_y(const repl_edges *e)`
  - `set_packed_rgba` (function, line 1433) `static void set_packed_rgba(cairo_t *cr, int col)`
  - `image_display_size` (function, line 1469) `static int image_display_size(const browser_window *w, const rd_block *blk,
                     ...`
  - `placeholder_display_size` (function, line 1545) `static int placeholder_display_size(const rd_block *blk, double box_w,
                          ...`
  - `rebuild_inputs` (function, line 1568) `static void rebuild_inputs(browser_window *w)`
  - `refresh_inputs` (function, line 1596) `static void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 1626) `static ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 1634) `static void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 1641) `static void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 1651) `static void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 1659) `static void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 1675) `static uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 1676) `static uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 1678) `static cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 1742) `static sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                        ...`
  - `fetch_post_navigable` (function, line 1748) `static sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                          ...`
  - `page_host_allowlisted` (function, line 1772) `static int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 1781) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 1782) `static void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 1799) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 1833) `static void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 1834) `static void net_ctx_unlock(browser_window *w)`
  - `gui_sub_own` (function, line 1845) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1858) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 1899) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1929) `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,
               ...`
  - `gui_net_ctx_free` (function, line 1953) `static void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1960) `static gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1974) `static void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1981) `static int gui_async_fetch(void *vctx, const char *method, const char *url,
                     ...`
  - `gui_image_fetch` (function, line 2029) `static int gui_image_fetch(void *vctx, const char *method, const char *url,
                     ...`
  - `gui_image_fetch_bg` (function, line 2044) `static int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                  ...`
  - `prepare_fetch` (function, line 2079) `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                    ...`
  - `fetch_job_free` (function, line 2195) `static void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 2220) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_thread` (function, line 2228) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 2285) `static void nav_supersede(browser_window *w)`
  - `fetch_launch` (function, line 2293) `static int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
               ...`
  - `memo_surface_free` (function, line 2370) `static void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 2373) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 2410) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 2469) `static int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 2472) `static int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 2476) `static void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 2496) `static il_loader *page_images(browser_window *w)`
  - `frame_image_ask` (function, line 2503) `static void frame_image_ask(browser_window *w, const char *href)`
  - `image_ask` (function, line 2516) `static void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 2529) `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
     ...`
  - `page_js_host_allowlisted` (function, line 2716) `static int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 2722) `static int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 2737) `static wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 2738) `return wc_derive((wc_input)`
  - `seed_session_cookies` (function, line 2751) `static void seed_session_cookies(tab *t, int trusted, const char *url)`
  - `seed_local_storage` (function, line 2775) `static void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 2790) `static void collect_local_storage(browser_window *w, const tab_page *page)`
  - `foldback_session_cookies` (function, line 2800) `static void foldback_session_cookies(const char *url, const char *jar)`
  - `live_close` (function, line 2822) `static void live_close(page_live *l)`
  - `live_release` (function, line 2851) `static void live_release(page_live *l)`
  - `close_page_worker` (function, line 2858) `static void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 2863) `static void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 2875) `static int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 2882) `static void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 2901) `static void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 2913) `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)`
  - `stage_thread` (function, line 2958) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 2966) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `fonts_drop` (function, line 2977) `static void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 2986) `static void fonts_sync(browser_window *w)`
  - `show_images` (function, line 3032) `static void show_images(browser_window *w)`
  - `render_current_ex` (function, line 3163) `static void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 3176) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `render_current` (function, line 3226) `static void render_current(browser_window *w)`
  - `show_busy` (function, line 3259) `static void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 3268) `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                  ...`
  - `identity_load` (function, line 3335) `static void identity_load(browser_window *w)`
  - `forget_history` (function, line 3348) `static void forget_history(browser_window *w)`
  - `apply_settings` (function, line 3356) `static void apply_settings(browser_window *w, const stp_changes *c)`
  - `settings_state_of` (function, line 3378) `static void settings_state_of(const browser_window *w, stp_state *st)`
  - `load_settings_page` (function, line 3402) `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)`
  - `arrives` (function, line 3449) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 3536) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 3610) `static void tab_save(browser_window *w)`
  - `tab_restore` (function, line 3637) `static void tab_restore(browser_window *w)`
  - `free_live_page` (function, line 3661) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 3672) `static void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 3703) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 3712) `static void tab_switch(browser_window *w, int idx)`
  - `uitab_close` (function, line 3778) `static void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 3834) `static chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 3845) `static void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 3872) `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 3892) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 3899) `static double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 3908) `static void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 3938) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 3942) `static double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 3953) `static double content_margins_x(const browser_window *w)`
  - `content_width` (function, line 3958) `static double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 3968) `static double html_center_offset(const browser_window *w)`
  - `scrollbar_metrics` (function, line 3982) `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
         ...`
  - `scrollbar_drag_to` (function, line 4010) `static void scrollbar_drag_to(browser_window *w)`
  - `draw_scrollbar` (function, line 4027) `static void draw_scrollbar(cairo_t *cr, const browser_window *w)`
  - `chrome_hot_at` (function, line 4066) `static ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 4078) `static int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 4090) `static am_layout menu_layout_of(const browser_window *w)`
  - `rc_float_bottom` (function, line 4542) `static double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 4551) `static void rc_float_clear(rc_state *s)`
  - `rc_float_refresh` (function, line 4564) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 4610) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 4629) `static double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 4637) `static void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 4657) `static rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 4669) `static rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 4684) `static rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 4696) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 4718) `static void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
         ...`
  - `sites` (function, line 4731) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 4740) `static void content_font(cairo_t *cr, double size, int bold, int italic, int family,
            ...`
  - `set_rgb_alpha` (function, line 4747) `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 4756) `static size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 4789) `static void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 4802) `static int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 4809) `static double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 4831) `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 4854) `static void block_style(const ui_theme *th, const rd_block *b,
                        double *si...`
  - `block_margins` (function, line 4882) `static void block_margins(const ui_theme *th, const rd_block *b,
                          double...`
  - `area` (function, line 4919) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 4985) `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 5007) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `flush_line` (function, line 5051) `static void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 5122) `static double open_line_height(const rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 5137) `static void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 5191) `static void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                 ...`
  - `flow_smallcaps_word` (function, line 5256) `static double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                       ...`
  - `ibx_advance` (function, line 5311) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `flow_text` (function, line 5320) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `input_inline_eligible` (function, line 5604) `static int input_inline_eligible(const rd_block *b)`
  - `input_inline_size` (function, line 5618) `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,
                ...`
  - `replaced_inline_size` (function, line 5640) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 5672) `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `inlines` (function, line 5685) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `place_inline_replaced` (function, line 5722) `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
    ...`
  - `css_replaced_box` (function, line 5807) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row` (function, line 5852) `static int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `block_text_style` (function, line 5965) `static void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
    ...`
  - `flow_text_block` (function, line 5976) `static void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                 ...`
  - `run_is_content` (function, line 6133) `static int run_is_content(const rd_block *bk)`
  - `item_root_box_pass` (function, line 6143) `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
  - `them` (function, line 6196) `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
  - `item_root_box` (function, line 6217) `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)`
  - `itself` (function, line 6225) `* STRETCH itself (box_tree fills the line with it). */
static int css_align_to_bt(int align_kw)`
  - `box_edge_px` (function, line 6236) `static double box_edge_px(int wpx)`
  - `rc_box_copy_decoration` (function, line 6256) `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)`
  - `box_is_strict_descendant` (function, line 6349) `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)`
  - `nested_wrap_inset` (function, line 6373) `static double nested_wrap_inset(const rd_doc *doc, int child_cid, int item_box)`
  - `block_space_px` (function, line 6393) `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `item_sides_at_level` (function, line 6413) `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
 ...`
  - `item_sides_at_level_raw` (function, line 6432) `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...`
  - `container_box_of` (function, line 6499) `static int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
  - `table` (function, line 6521) `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
  - `row` (function, line 6586) `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
  - `empty_atom_outer_w` (function, line 6638) `static double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
  - `sized_block_content_w` (function, line 6657) `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)`
  - `inside` (function, line 6674) `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
  - `measure_item_w_at` (function, line 6690) `static double measure_item_w_at(cairo_t *cr, const browser_window *w,
                           ...`
  - `lines_at` (function, line 6783) `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...`
  - `balanced_wrap_width` (function, line 6801) `static double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
     ...`
  - `item_inner_inset` (function, line 6822) `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
  - `measure_item_content_w` (function, line 6849) `static double measure_item_content_w(cairo_t *cr, const browser_window *w,
                      ...`
  - `run_width_cap` (function, line 6882) `static double run_width_cap(const rd_block *b, double avail_w)`
  - `def_width_cap` (function, line 6886) `static double def_width_cap(const pv_box_def *d, double avail_w)`
  - `def_declared_width` (function, line 6892) `static double def_declared_width(const pv_box_def *d, double avail_w)`
  - `cont_gap_px` (function, line 6901) `static double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `item_declared_basis` (function, line 6908) `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                      ...`
  - `nested_cont_basis` (function, line 6927) `static double nested_cont_basis(cairo_t *cr, const browser_window *w,
                           ...`
  - `flex_item_basis` (function, line 7009) `static double flex_item_basis(cairo_t *cr, const browser_window *w,
                             ...`
  - `flex_item_min_main` (function, line 7057) `static double flex_item_min_main(cairo_t *cr, const browser_window *w,
                          ...`
  - `text_atom_continues_line` (function, line 7115) `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
  - `item_at_level` (function, line 7149) `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `child_cont_at_level` (function, line 7164) `static int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
  - `cont_in_view` (function, line 7183) `static int cont_in_view(const rd_doc *doc, int cid)`
  - `root_cont_of` (function, line 7197) `static int root_cont_of(const rd_doc *doc, int cid)`
  - `box_under` (function, line 7208) `static int box_under(const rd_doc *doc, int child, int anc)`
  - `root_cont_in` (function, line 7225) `static int root_cont_in(const rd_doc *doc, int cid, int float_box)`
  - `block_is_oof` (function, line 7269) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 7314) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 7335) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `cont_next_item` (function, line 7378) `static int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 7395) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `table_solve` (function, line 7417) `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `layout_container` (function, line 7642) `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
  - `slot` (function, line 7839) `* layout slot (item 0 → rightmost, last item → leftmost). */
    if (use_flex && cdv.direction ==...`
  - `box_line_visible` (function, line 8660) `static int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 8674) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `close_top_box` (function, line 8719) `static void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 8787) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 8894) `static void rc_box_context(const rc_state *s, double content_w,
                           double...`
  - `box_margin_top` (function, line 8921) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 8928) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `children` (function, line 8938) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 9189) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 9283) `static int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 9297) `* each card made 1080px columns (huggingface, github). */
static int deepest_open_on_path(const r...`
  - `float_item_stop` (function, line 9314) `static int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 9333) `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 9344) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 9395) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `box_shrink_width` (function, line 9405) `static double box_shrink_width(cairo_t *cr, const browser_window *w,
                            ...`
  - `reconcile_boxes_below` (function, line 9514) `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                         ...`
  - `reconcile_boxes` (function, line 9677) `static void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_...`
  - `box_path_of` (function, line 9705) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 9725) `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
              ...`
  - `rc_box_is_open` (function, line 9752) `static int rc_box_is_open(const rc_state *s, int bid)`
  - `band_parent_box` (function, line 9765) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 9772) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 9797) `static int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `block_in_table_caption` (function, line 9867) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 9933) `static int defer_key_block(const rd_block *bk)`
  - `defer_append` (function, line 10133) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 10198) `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `defer_col_shrink_w` (function, line 10213) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `defer_flush` (function, line 10268) `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...`
  - `layout_float_band` (function, line 10571) `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
               ...`
  - `yet` (function, line 11057) `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
  - `layout_doc` (function, line 11072) `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                  ...`
  - `count` (function, line 11626) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 11645) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 11869) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 11888) `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                ...`
  - `position_boxes` (function, line 11894) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 12076) `static int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 12084) `static int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `input_box_width` (function, line 12090) `static double input_box_width(double content_w)`
  - `select_box_width` (function, line 12094) `static double select_box_width(double content_w)`
  - `button_box_width` (function, line 12099) `static double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
              ...`
  - `blit_image_box` (function, line 12548) `static void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                 ...`
  - `v_read` (function, line 12749) `static int v_read(int fd, void *buf, size_t n)`
  - `dies` (function, line 12777) `* child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIP...`
  - `audio_spawn` (function, line 12786) `static void audio_spawn(browser_window *w, int rate, int channels)`
  - `audio_mark_dead` (function, line 12840) `static void audio_mark_dead(browser_window *w)`
  - `audio_write` (function, line 12857) `static void audio_write(browser_window *w, const uint8_t *data, size_t len)`
  - `audio_stop` (function, line 12872) `static void audio_stop(browser_window *w)`
  - `video_stop` (function, line 12928) `static void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 13082) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 13088) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 13103) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 13113) `static int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 13187) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 13226) `static void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 13234) `static double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 13241) `static void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 13256) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 13333) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 13372) `static int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x,...`
  - `paint_video_row` (function, line 13400) `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                ...`
  - `row_line_slack` (function, line 13471) `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `row_align_offset` (function, line 13483) `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `centred` (function, line 13493) `* label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */
#define RC_IBOX...`
  - `upstream` (function, line 13532) `* upstream (see spec/css.md). */
static void box_path4(cairo_t *cr, double x, double y, double w,...`
  - `box_path` (function, line 13560) `static void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 13573) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 13597) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 13635) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 13675) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 13752) `* fill and gradient text (2026-07-19). */
static cairo_pattern_t *bui_linear_grad(double x, doubl...`
  - `grad_stop` (function, line 13779) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 13794) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 13827) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 13860) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 13906) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 13953) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `paint_box_decoration` (function, line 13980) `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
           ...`
  - `widths` (function, line 14098) `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-sid...`
  - `cairo_set_dash` (function, line 14134) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14137) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14183) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14186) `cairo_set_dash(cr, (double[])`
  - `set_rgb` (function, line 14220) `set_rgb(cr, (ui_rgb)`
  - `cairo_set_dash` (function, line 14244) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14247) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 14305) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 14339) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 14341) `cairo_set_dash(cr, (double[])`
  - `paint_svg_at` (function, line 14360) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 14380) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_inline_replaced` (function, line 14389) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 14428) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 14439) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 14460) `static void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 14471) `static int fip_hit_cmp(const void *a, const void *b)`

Next: [KB_gui_p2.md](KB_gui_p2.md)
