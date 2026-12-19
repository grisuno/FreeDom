# Symbols (page 2 of 28)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `first` | function | `gui/bui_export.c:193` | `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);` |
| `frame_image_land` | function | `gui/bui_export.c:626` | `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` |
| `frame_view_size` | function | `gui/bui_export.c:465` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` |
| `image_fill` | function | `gui/bui_export.c:600` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/bui_export.c:638` | `void images_land(browser_window *w)` |
| `in` | function | `gui/bui_export.c:877` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `live_frame_view` | function | `gui/bui_export.c:449` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,              ...` |
| `origin` | function | `gui/bui_export.c:807` | `* top_url is the page origin (https or file://);` |
| `paint_doc_surface` | function | `gui/bui_export.c:269` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_png_deferred` | function | `gui/bui_export.c:238` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/bui_export.c:195` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `print_layout` | function | `gui/bui_export.c:872` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` |
| `refresh_canvas_slots` | function | `gui/bui_export.c:521` | `void refresh_canvas_slots(browser_window *w)` |
| `refresh_frame_images` | function | `gui/bui_export.c:677` | `void refresh_frame_images(browser_window *w)` |
| `render_doc_images` | function | `gui/bui_export.c:811` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/bui_export.c:398` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `repaint_frames_of` | function | `gui/bui_export.c:664` | `void repaint_frames_of(browser_window *w, const void *engine)` |
| `ui_dump_layout` | function | `gui/bui_export.c:917` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_persisted_prefs` | function | `gui/bui_export.c:178` | `int ui_persisted_prefs(prefs_state *out)` |
| `ui_render_pdf_images` | function | `gui/bui_export.c:856` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/bui_export.c:751` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/bui_export.c:850` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/bui_export.c:844` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/bui_export.c:189` | `int ui_render_viewport_w(void)` |
| `write_doc_pdf` | function | `gui/bui_export.c:26` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/bui_export.c:358` | `static long write_doc_png(browser_window *w, const char *path)` |
| `deliver` | function | `gui/bui_ext.c:207` | `static void deliver(browser_window *w, xm_delivery *d)` |
| `ext_bg_start` | function | `gui/bui_ext.c:48` | `void ext_bg_start(browser_window *w)` |
| `ext_bg_stop` | function | `gui/bui_ext.c:62` | `void ext_bg_stop(browser_window *w)` |
| `ext_from_bg` | function | `gui/bui_ext.c:243` | `void ext_from_bg(browser_window *w)` |
| `ext_grant_active` | function | `gui/bui_ext.c:263` | `void ext_grant_active(browser_window *w, size_t ext)` |
| `ext_route_page` | function | `gui/bui_ext.c:227` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,          ...` |
| `ext_storage_flush` | function | `gui/bui_ext.c:30` | `int ext_storage_flush(browser_window *w, uint64_t now, int force)` |
| `ext_window_gone` | function | `gui/bui_ext.c:270` | `void ext_window_gone(browser_window *w, uint32_t uid)` |
| `is_tabs_call` | function | `gui/bui_ext.c:122` | `static int is_tabs_call(const char *d, size_t len)` |
| `notices` | function | `gui/bui_ext.c:220` | `static void notices(browser_window *w, const xm_req *g, size_t n)` |
| `storage_restore` | function | `gui/bui_ext.c:16` | `static void storage_restore(browser_window *w, size_t i)` |
| `tab_action` | function | `gui/bui_ext.c:146` | `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` |
| `tabs_to_api` | function | `gui/bui_ext.c:109` | `static void tabs_to_api(browser_window *w)` |
| `ALIVE` | function | `gui/bui_fetch.c:938` | `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...` |
| `_GNU_SOURCE` | macro | `gui/bui_fetch.c:6` | `#define _GNU_SOURCE` |
| `close_page_worker` | function | `gui/bui_fetch.c:654` | `void close_page_worker(browser_window *w)` |
| `collect_local_storage` | function | `gui/bui_fetch.c:589` | `void collect_local_storage(browser_window *w, const tab_page *page)` |
| `compute_page_js` | function | `gui/bui_fetch.c:506` | `int compute_page_js(const browser_window *w)` |
| `drop_repl_worker` | function | `gui/bui_fetch.c:660` | `void drop_repl_worker(browser_window *w)` |
| `ext_page_index` | function | `gui/bui_fetch.c:533` | `size_t ext_page_index(const browser_window *w, const char *url)` |
| `fetch_decode_image` | function | `gui/bui_fetch.c:185` | `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,     ...` |
| `fetch_decode_image_now` | function | `gui/bui_fetch.c:222` | `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch, ...` |
| `fetch_job_cancelled` | function | `gui/bui_fetch.c:46` | `static int fetch_job_cancelled(void *ctx)` |
| `fetch_job_free` | function | `gui/bui_fetch.c:19` | `void fetch_job_free(fetch_job *j)` |
| `fetch_launch` | function | `gui/bui_fetch.c:124` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,                       ...` |
| `fetch_thread` | function | `gui/bui_fetch.c:54` | `static void *fetch_thread(void *arg)` |
| `fill_canvas_slot` | function | `gui/bui_fetch.c:288` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` |
| `foldback_session_cookies` | function | `gui/bui_fetch.c:599` | `static void foldback_session_cookies(const char *url, const char *jar)` |
| `fonts_drop` | function | `gui/bui_fetch.c:779` | `void fonts_drop(pgl_fonts *f)` |
| `fonts_sync` | function | `gui/bui_fetch.c:788` | `void fonts_sync(browser_window *w)` |
| `frame_image_ask` | function | `gui/bui_fetch.c:313` | `static void frame_image_ask(browser_window *w, const char *href)` |
| `gui_load_free` | function | `gui/bui_fetch.c:697` | `static void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/bui_fetch.c:711` | `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` |
| `gui_seed_extensions` | function | `gui/bui_fetch.c:539` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url)` |
| `gui_viewport_w` | function | `gui/bui_fetch.c:672` | `int gui_viewport_w(const browser_window *w)` |
| `identity_load` | function | `gui/bui_fetch.c:1140` | `void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/bui_fetch.c:326` | `void image_ask(browser_window *w, const char *href, int *state)` |
| `is_canvas_href` | function | `gui/bui_fetch.c:284` | `int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/bui_fetch.c:281` | `int is_frame_href(const char *href)` |
| `live_close` | function | `gui/bui_fetch.c:614` | `static void live_close(page_live *l)` |
| `live_release` | function | `gui/bui_fetch.c:647` | `void live_release(page_live *l)` |
| `load_images` | function | `gui/bui_fetch.c:339` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,             ...` |
| `memo_surface_free` | function | `gui/bui_fetch.c:184` | `void memo_surface_free(void *v)` |
| `nav_supersede` | function | `gui/bui_fetch.c:116` | `void nav_supersede(browser_window *w)` |
| `page_images` | function | `gui/bui_fetch.c:306` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/bui_fetch.c:500` | `int page_js_host_allowlisted(const browser_window *w)` |
| `page_wc` | function | `gui/bui_fetch.c:520` | `wc_caps page_wc(const browser_window *w)` |
| `post_preview` | function | `gui/bui_fetch.c:981` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `records` | function | `gui/bui_fetch.c:3` | `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...` |
| `render_current` | function | `gui/bui_fetch.c:1031` | `void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/bui_fetch.c:968` | `void render_current_ex(browser_window *w, int allow_js_nav)` |
| `schedule_js_tick` | function | `gui/bui_fetch.c:686` | `void schedule_js_tick(browser_window *w, int next_ms)` |
| `seed_local_storage` | function | `gui/bui_fetch.c:574` | `void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/bui_fetch.c:550` | `void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `show_busy` | function | `gui/bui_fetch.c:1064` | `void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/bui_fetch.c:1073` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss,                          ...` |
| `show_images` | function | `gui/bui_fetch.c:832` | `void show_images(browser_window *w)` |
| `stage_launch` | function | `gui/bui_fetch.c:768` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/bui_fetch.c:760` | `static void *stage_thread(void *arg)` |
| `string` | function | `gui/bui_fetch.c:427` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `toggle` | function | `gui/bui_fetch.c:489` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `wc_derive` | function | `gui/bui_fetch.c:521` | `return wc_derive((wc_input)` |
| `window` | function | `gui/bui_fetch.c:721` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `_GNU_SOURCE` | macro | `gui/bui_flow.c:6` | `#define _GNU_SOURCE` |
| `bare_tick` | function | `gui/bui_flow.c:384` | `static int bare_tick(const rd_block *b)` |
| `block_text_style` | function | `gui/bui_flow.c:791` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,            ...` |
| `box` | function | `gui/bui_flow.c:717` | `* declared intrinsic size reserves that box (broken-image parity);` |
| `control_height` | function | `gui/bui_flow.c:389` | `static double control_height(const rd_block *b, const cairo_font_extents_t *fe, double pad_y)` |
| `css_replaced_box` | function | `gui/bui_flow.c:621` | `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,                ...` |
| `emit_replaced_row` | function | `gui/bui_flow.c:771` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,                       r...` |
| `emit_replaced_row_at` | function | `gui/bui_flow.c:666` | `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,              ...` |
| `flow_text` | function | `gui/bui_flow.c:49` | `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,                ...` |
| `flow_text_block` | function | `gui/bui_flow.c:802` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,                         ...` |
| `ibx_advance` | function | `gui/bui_flow.c:40` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `inlines` | function | `gui/bui_flow.c:479` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_inline_eligible` | function | `gui/bui_flow.c:371` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/bui_flow.c:395` | `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` |
| `line` | function | `gui/bui_flow.c:120` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_mate_box` | function | `gui/bui_flow.c:450` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` |
| `place_inline_replaced` | function | `gui/bui_flow.c:518` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,            ...` |
| `produced` | function | `gui/bui_flow.c:19` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `replaced_inline_size` | function | `gui/bui_flow.c:410` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/bui_flow.c:441` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `run_in_atom` | function | `gui/bui_flow.c:463` | `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` |
| `svg_display_size` | function | `gui/bui_flow.c:355` | `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` |
| `time` | function | `gui/bui_flow.c:700` | `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);` |
| `_GNU_SOURCE` | macro | `gui/bui_frame.c:6` | `#define _GNU_SOURCE` |
| `bui_pop_group_composite` | function | `gui/bui_frame.c:466` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `defer_root_before` | function | `gui/bui_frame.c:161` | `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` |
| `defer_root_z` | function | `gui/bui_frame.c:155` | `static int defer_root_z(const rd_doc *doc, size_t root)` |
| `flow_box_of` | function | `gui/bui_frame.c:292` | `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` |
| `flow_index_build` | function | `gui/bui_frame.c:306` | `static void flow_index_build(screen_flow_ctx *c, void **blob)` |
| `flow_index_free` | function | `gui/bui_frame.c:370` | `static void flow_index_free(void **blob)` |
| `frame_undo_restore` | function | `gui/bui_frame.c:756` | `static void frame_undo_restore(rc_layout *L, frame_undo *u)` |
| `geom_add_layout` | function | `gui/bui_frame.c:22` | `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,            ...` |
| `geom_from_layout` | function | `gui/bui_frame.c:73` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,                  ...` |
| `gui_prof_log` | function | `gui/bui_frame.c:608` | `void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/bui_frame.c:603` | `double gui_prof_now_ms(void)` |
| `layout_cache_free` | function | `gui/bui_frame.c:746` | `void layout_cache_free(browser_window *w)` |
| `layout_diff` | function | `gui/bui_frame.c:665` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_for_frame` | function | `gui/bui_frame.c:705` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `layout_key_build` | function | `gui/bui_frame.c:619` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/bui_frame.c:513` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `load_lazy_bg_images` | function | `gui/bui_frame.c:566` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `once` | function | `gui/bui_frame.c:565` | `* box the layout never placed loads at once (fail open);` |
| `paint_positioned_layer` | function | `gui/bui_frame.c:245` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,                  ...` |
| `paint_screen_deferred` | function | `gui/bui_frame.c:598` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/bui_frame.c:379` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/bui_frame.c:767` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top,                        ...` |
| `pass_close_clips` | function | `gui/bui_frame.c:208` | `static void pass_close_clips(positioned_pass *p)` |
| `pass_next_root` | function | `gui/bui_frame.c:224` | `static size_t pass_next_root(const positioned_pass *p)` |
| `pass_paint_one` | function | `gui/bui_frame.c:212` | `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)` |
| `pass_paint_root` | function | `gui/bui_frame.c:234` | `static void pass_paint_root(positioned_pass *p, size_t root)` |
| `positioned_pass` | struct | `gui/bui_frame.c:194` | `` |
| `publish_geometry` | function | `gui/bui_frame.c:97` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `_GNU_SOURCE` | macro | `gui/bui_freebug.c:5` | `#define _GNU_SOURCE` |
| `con_at` | function | `gui/bui_freebug.c:63` | `const fb_entry *con_at(const browser_window *w, size_t i)` |
| `con_count` | function | `gui/bui_freebug.c:59` | `size_t con_count(const browser_window *w)` |
| `con_overflow` | function | `gui/bui_freebug.c:68` | `int con_overflow(const browser_window *w)` |
| `fbw_arg_hint` | function | `gui/bui_freebug.c:99` | `static const char *fbw_arg_hint(int which)` |
| `fbw_cell_w` | function | `gui/bui_freebug.c:86` | `static double fbw_cell_w(cairo_t *cr)` |
| `fbw_console_lines` | function | `gui/bui_freebug.c:74` | `static size_t fbw_console_lines(const browser_window *w, int filter)` |
| `fbw_level_rgb` | function | `gui/bui_freebug.c:47` | `static void fbw_level_rgb(int level, double *r, double *g, double *b)` |
| `fbw_paint_pane` | function | `gui/bui_freebug.c:143` | `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` |
| `fbw_paint_tabs` | function | `gui/bui_freebug.c:110` | `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` |
| `fbw_split_y` | function | `gui/bui_freebug.c:11` | `static double fbw_split_y(const freebug_window *fb)` |
| `fbw_text_lines` | function | `gui/bui_freebug.c:92` | `static size_t fbw_text_lines(const char *t)` |
| `fbw_toplevel_close` | function | `gui/bui_freebug.c:432` | `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)` |
| `fbw_toplevel_configure` | function | `gui/bui_freebug.c:423` | `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,                           ...` |
| `fbw_xdg_surface_configure` | function | `gui/bui_freebug.c:415` | `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `freebug_complete` | function | `gui/bui_freebug.c:648` | `static void freebug_complete(browser_window *w)` |
| `freebug_destroy` | function | `gui/bui_freebug.c:477` | `void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/bui_freebug.c:20` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/bui_freebug.c:597` | `static void freebug_eval(browser_window *w)` |
| `freebug_handle_key` | function | `gui/bui_freebug.c:678` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                                const...` |
| `freebug_hide` | function | `gui/bui_freebug.c:399` | `static void freebug_hide(browser_window *w)` |
| `freebug_is_open` | function | `gui/bui_freebug.c:490` | `int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/bui_freebug.c:486` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/bui_freebug.c:174` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/bui_freebug.c:535` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/bui_freebug.c:590` | `void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/bui_freebug.c:782` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/bui_freebug.c:731` | `void freebug_pointer_button(browser_window *w, uint32_t serial,                                  ...` |
| `freebug_pointer_motion` | function | `gui/bui_freebug.c:760` | `void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/bui_freebug.c:395` | `void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/bui_freebug.c:386` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/bui_freebug.c:497` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/bui_freebug.c:640` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/bui_freebug.c:572` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/bui_freebug.c:442` | `void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/bui_freebug.c:472` | `void freebug_toggle(browser_window *w)` |
| `sees` | function | `gui/bui_freebug.c:504` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `grow_container` | function | `gui/bui_grow.c:42` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)` |
| `grow_record` | function | `gui/bui_grow.c:18` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)` |
| `grow_reserve` | function | `gui/bui_grow.c:6` | `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)` |
| `shift_content` | function | `gui/bui_grow.c:30` | `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)` |
| `shift_item` | function | `gui/bui_grow.c:37` | `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)` |
| `Firefox` | function | `gui/bui_hit.c:346` | `* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...` |
| `SRQ_SMOOTH` | function | `gui/bui_hit.c:667` | `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when  * the...` |
| `_GNU_SOURCE` | macro | `gui/bui_hit.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_hit.c:214` | `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...` |
| `box_node_at` | function | `gui/bui_hit.c:11` | `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...` |
| `box_pointer_events_none` | function | `gui/bui_hit.c:280` | `static int box_pointer_events_none(const rd_doc *doc, int block_id)` |
| `box_rects` | function | `gui/bui_hit.c:407` | `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left, ...` |
| `cursor_at_point` | function | `gui/bui_hit.c:301` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `frag_at_point` | function | `gui/bui_hit.c:374` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:813` | `void frag_hold_check(browser_window *w)` |
| `fragment` | function | `gui/bui_hit.c:292` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:516` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:609` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:651` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:623` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_node_at` | function | `gui/bui_hit.c:454` | `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,                  ...` |
| `frame_press` | function | `gui/bui_hit.c:583` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_row_hit` | function | `gui/bui_hit.c:488` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:538` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:576` | `void frames_after_input(browser_window *w)` |
| `hit_cursor` | function | `gui/bui_hit.c:296` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:162` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:16` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_content` | function | `gui/bui_hit.c:113` | `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py, ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:26` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_pictures` | function | `gui/bui_hit.c:79` | `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double px, double py,...` |
| `hit_layout_rows` | function | `gui/bui_hit.c:40` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,    ...` |
| `hit_node` | function | `gui/bui_hit.c:365` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:32` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/bui_hit.c:135` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `link_at_point` | function | `gui/bui_hit.c:169` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:863` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:837` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:338` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:266` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `row_picture_rect` | function | `gui/bui_hit.c:65` | `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,   ...` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:750` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:775` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `started` | function | `gui/bui_hit.c:717` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `url_fragment` | function | `gui/bui_hit.c:756` | `const char *url_fragment(const char *url)` |
| `video_at_point` | function | `gui/bui_hit.c:217` | `const char *video_at_point(browser_window *w, double px, double py,                              ...` |
| `_GNU_SOURCE` | macro | `gui/bui_items.c:6` | `#define _GNU_SOURCE` |
| `alone` | function | `gui/bui_items.c:285` | `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...` |
| `balanced_wrap_width` | function | `gui/bui_items.c:724` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,             ...` |
| `blank_row` | function | `gui/bui_items.c:570` | `static int blank_row(const rc_layout *M, const rc_row *r)` |
| `block_space_px` | function | `gui/bui_items.c:301` | `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `box_declared_content_w` | function | `gui/bui_items.c:533` | `double box_declared_content_w(const pv_box_def *d)` |
| `box_edge_px` | function | `gui/bui_items.c:140` | `double box_edge_px(int wpx)` |
| `box_inside_item` | function | `gui/bui_items.c:1120` | `int box_inside_item(const rd_doc *doc, int bid, int cbox)` |
| `box_is_strict_descendant` | function | `gui/bui_items.c:243` | `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` |
| `box_under` | function | `gui/bui_items.c:1109` | `int box_under(const rd_doc *doc, int child, int anc)` |
| `child_cont_at_level` | function | `gui/bui_items.c:1065` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `cont_gap_px` | function | `gui/bui_items.c:837` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `cont_in_view` | function | `gui/bui_items.c:1084` | `int cont_in_view(const rd_doc *doc, int cid)` |
| `container` | function | `gui/bui_items.c:421` | `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);` |
| `container_box_of` | function | `gui/bui_items.c:389` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)` |
| `def_declared_width` | function | `gui/bui_items.c:828` | `double def_declared_width(const pv_box_def *d, double avail_w)` |
| `def_width_cap` | function | `gui/bui_items.c:822` | `double def_width_cap(const pv_box_def *d, double avail_w)` |
| `empty_atom_outer_w` | function | `gui/bui_items.c:507` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` |
| `flex_item_basis` | function | `gui/bui_items.c:946` | `double flex_item_basis(cairo_t *cr, const browser_window *w,                               const ...` |
| `icon_atom_box` | function | `gui/bui_items.c:1011` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` |
| `inside` | function | `gui/bui_items.c:553` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `item_at_level` | function | `gui/bui_items.c:1050` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_declared_basis` | function | `gui/bui_items.c:850` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd,                              ...` |
| `item_inner_inset` | function | `gui/bui_items.c:778` | `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `item_inner_inset_ex` | function | `gui/bui_items.c:745` | `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,             ...` |
| `item_least_w` | function | `gui/bui_items.c:845` | `double item_least_w(const item_sides *sd)` |
| `item_root_box` | function | `gui/bui_items.c:121` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/bui_items.c:47` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_sides_at_level` | function | `gui/bui_items.c:318` | `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,         ...` |
| `item_sides_at_level_raw` | function | `gui/bui_items.c:337` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `itself` | function | `gui/bui_items.c:129` | `* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)` |
| `layout` | function | `gui/bui_items.c:932` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `lines_at` | function | `gui/bui_items.c:711` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `measure_cell_w` | function | `gui/bui_items.c:698` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` |
| `measure_item_content_w` | function | `gui/bui_items.c:788` | `double measure_item_content_w(cairo_t *cr, const browser_window *w,                              ...` |
| `measure_item_w_at` | function | `gui/bui_items.c:703` | `double measure_item_w_at(cairo_t *cr, const browser_window *w,                                 co...` |
| `measure_item_w_ex` | function | `gui/bui_items.c:691` | `double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *...` |
| `measure_runs_w` | function | `gui/bui_items.c:582` | `static double measure_runs_w(cairo_t *cr, const browser_window *w,                               ...` |
| `nested_cont_basis` | function | `gui/bui_items.c:864` | `double nested_cont_basis(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_wrap_outer` | function | `gui/bui_items.c:266` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                         ...` |
| `rc_box_copy_decoration` | function | `gui/bui_items.c:160` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `root_cont_in` | function | `gui/bui_items.c:1130` | `int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/bui_items.c:1098` | `int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/bui_items.c:466` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `run_cap_in_box` | function | `gui/bui_items.c:808` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)` |
| `run_is_content` | function | `gui/bui_items.c:37` | `static int run_is_content(const rd_block *bk)` |
| `run_width_cap` | function | `gui/bui_items.c:818` | `double run_width_cap(const rd_block *b, double avail_w)` |
| `sized_block_content_w` | function | `gui/bui_items.c:527` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `table` | function | `gui/bui_items.c:411` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `text_atom_continues_line` | function | `gui/bui_items.c:1025` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `them` | function | `gui/bui_items.c:100` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `width` | function | `gui/bui_items.c:640` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `_GNU_SOURCE` | macro | `gui/bui_keys.c:6` | `#define _GNU_SOURCE` |
| `clipboard_copy` | function | `gui/bui_keys.c:265` | `static void clipboard_copy(browser_window *w)` |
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
| `dispatch_js_event` | function | `gui/bui_keys.c:407` | `void dispatch_js_event(browser_window *w, dom_node_id node_id,                               cons...` |
| `dispatch_key` | function | `gui/bui_keys.c:642` | `static void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code,      ...` |
| `dispatch_mouse_release` | function | `gui/bui_keys.c:448` | `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)` |
| `fip_click` | function | `gui/bui_keys.c:548` | `int fip_click(browser_window *w, double x, double y)` |
| `fip_close_bar` | function | `gui/bui_keys.c:478` | `void fip_close_bar(browser_window *w)` |
| `fip_edited` | function | `gui/bui_keys.c:498` | `static void fip_edited(browser_window *w)` |
| `fip_focus` | function | `gui/bui_keys.c:458` | `static void fip_focus(browser_window *w)` |
| `fip_hot_at` | function | `gui/bui_keys.c:563` | `chl_find_part fip_hot_at(const browser_window *w, double x, double y)` |
| `fip_key` | function | `gui/bui_keys.c:515` | `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,       ...` |
| `fip_open_bar` | function | `gui/bui_keys.c:467` | `void fip_open_bar(browser_window *w)` |
| `fip_step` | function | `gui/bui_keys.c:489` | `static void fip_step(browser_window *w, int dir)` |
| `fip_type` | function | `gui/bui_keys.c:504` | `static void fip_type(browser_window *w, const char *s, size_t n)` |
| `focus_next_field` | function | `gui/bui_keys.c:657` | `static void focus_next_field(browser_window *w, int dir)` |
| `freebug_copy_console` | function | `gui/bui_keys.c:130` | `void freebug_copy_console(browser_window *w)` |
| `handle_key_press` | function | `gui/bui_keys.c:675` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `insert_pasted_text` | function | `gui/bui_keys.c:198` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `key_is_repeatable` | function | `gui/bui_keys.c:1102` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_mark_sent` | function | `gui/bui_keys.c:614` | `static void key_mark_sent(browser_window *w)` |
| `key_released` | function | `gui/bui_keys.c:618` | `static void key_released(browser_window *w, uint32_t key)` |
| `key_repeat_arm` | function | `gui/bui_keys.c:1118` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/bui_keys.c:1142` | `void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/bui_keys.c:1131` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/bui_keys.c:351` | `static const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/bui_keys.c:377` | `static int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/bui_keys.c:336` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/bui_keys.c:1156` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/bui_keys.c:315` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/bui_keys.c:343` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/bui_keys.c:1198` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/bui_keys.c:1207` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `loop` | function | `gui/bui_keys.c:189` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `mime_is_text` | function | `gui/bui_keys.c:16` | `static int mime_is_text(const char *mime)` |
| `mouse_item` | function | `gui/bui_keys.c:424` | `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...` |
| `page_key_default` | function | `gui/bui_keys.c:571` | `void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `BALANCE_MAX_LINES` | macro | `gui/bui_layout.h:578` | `#define BALANCE_MAX_LINES` |
| `BOX_HIT_MAX` | macro | `gui/bui_layout.h:762` | `#define BOX_HIT_MAX` |
| `BUI_CONIC_SLICES` | macro | `gui/bui_layout.h:663` | `#define BUI_CONIC_SLICES` |
| `FBW_COPY_BTN_H` | macro | `gui/bui_layout.h:793` | `#define FBW_COPY_BTN_H` |
| `FBW_COPY_BTN_W` | macro | `gui/bui_layout.h:792` | `#define FBW_COPY_BTN_W` |
| `FBW_GUTTER` | macro | `gui/bui_layout.h:789` | `#define FBW_GUTTER` |
| `FBW_H` | macro | `gui/bui_layout.h:782` | `#define FBW_H` |
| `FBW_HEADER` | macro | `gui/bui_layout.h:783` | `#define FBW_HEADER` |
| `FBW_LINE` | macro | `gui/bui_layout.h:788` | `#define FBW_LINE` |
| `FBW_MAX_SPLIT` | macro | `gui/bui_layout.h:791` | `#define FBW_MAX_SPLIT` |
| `FBW_MIN_SPLIT` | macro | `gui/bui_layout.h:790` | `#define FBW_MIN_SPLIT` |
| `FBW_PAD` | macro | `gui/bui_layout.h:787` | `#define FBW_PAD` |
| `FBW_TABBAR` | macro | `gui/bui_layout.h:784` | `#define FBW_TABBAR` |
| `FBW_TAB_PAD` | macro | `gui/bui_layout.h:786` | `#define FBW_TAB_PAD` |
| `FBW_TOP` | macro | `gui/bui_layout.h:785` | `#define FBW_TOP` |
| `FBW_W` | macro | `gui/bui_layout.h:781` | `#define FBW_W` |
| `FLEX_MEASURE_W` | macro | `gui/bui_layout.h:568` | `#define FLEX_MEASURE_W` |
| `FLEX_MIN_MEASURE_W` | macro | `gui/bui_layout.h:573` | `#define FLEX_MIN_MEASURE_W` |
| `FRAME_BOX_MAX` | macro | `gui/bui_layout.h:751` | `#define FRAME_BOX_MAX` |
| `FREEDOM_BUI_LAYOUT_H` | macro | `gui/bui_layout.h:7` | `#define FREEDOM_BUI_LAYOUT_H` |
| `GUI_EVAL_DEFAULT_AFTER_MS` | macro | `gui/bui_layout.h:834` | `#define GUI_EVAL_DEFAULT_AFTER_MS` |
| `OV_MAX_DEPTH` | macro | `gui/bui_layout.h:670` | `#define OV_MAX_DEPTH` |
| `PDF_MARGIN` | macro | `gui/bui_layout.h:720` | `#define PDF_MARGIN` |
| `PDF_PAGE_H` | macro | `gui/bui_layout.h:719` | `#define PDF_PAGE_H` |
| `PDF_PAGE_W` | macro | `gui/bui_layout.h:718` | `#define PDF_PAGE_W` |
| `PNG_MARGIN` | macro | `gui/bui_layout.h:737` | `#define PNG_MARGIN` |
| `PNG_MAX_H` | macro | `gui/bui_layout.h:738` | `#define PNG_MAX_H` |
| `PNG_PAGE_W` | macro | `gui/bui_layout.h:726` | `#define PNG_PAGE_W` |
| `RC_ATOM_SCAN` | macro | `gui/bui_layout.h:586` | `#define RC_ATOM_SCAN` |
| `RC_BOX_STACK_MAX` | macro | `gui/bui_layout.h:397` | `#define RC_BOX_STACK_MAX` |
| `RC_COL_FREE_MAX` | macro | `gui/bui_layout.h:597` | `#define RC_COL_FREE_MAX` |
| `RC_DEFER_BAND_RUNS` | macro | `gui/bui_layout.h:655` | `#define RC_DEFER_BAND_RUNS` |
| `RC_DEFER_COLS` | macro | `gui/bui_layout.h:621` | `#define RC_DEFER_COLS` |
| `RC_DEFER_RANGES` | macro | `gui/bui_layout.h:622` | `#define RC_DEFER_RANGES` |
| `RC_FLOAT_FIT_MIN` | macro | `gui/bui_layout.h:408` | `#define RC_FLOAT_FIT_MIN` |
| `RC_FLOAT_MAX` | macro | `gui/bui_layout.h:401` | `#define RC_FLOAT_MAX` |
| `RC_GLUE_TAIL_MAX` | macro | `gui/bui_layout.h:552` | `#define RC_GLUE_TAIL_MAX` |
| `RC_IBOX_ALIGN_SLACK` | macro | `gui/bui_layout.h:661` | `#define RC_IBOX_ALIGN_SLACK` |
| `RC_IBOX_MAX` | macro | `gui/bui_layout.h:395` | `#define RC_IBOX_MAX` |
| `RC_MAX_OUT_OF_FLOW` | macro | `gui/bui_layout.h:602` | `#define RC_MAX_OUT_OF_FLOW` |
| `RC_OOF_PENDING` | macro | `gui/bui_layout.h:607` | `#define RC_OOF_PENDING` |
| `RC_TABLE_SOLVED_N` | macro | `gui/bui_layout.h:204` | `#define RC_TABLE_SOLVED_N` |
| `ROW_PAINT_ALL` | macro | `gui/bui_layout.h:665` | `#define ROW_PAINT_ALL` |
| `ROW_PAINT_BAND` | macro | `gui/bui_layout.h:666` | `#define ROW_PAINT_BAND` |
| `ROW_PAINT_CONTENT` | macro | `gui/bui_layout.h:667` | `#define ROW_PAINT_CONTENT` |
| `TIMING_QUIET_MS` | macro | `gui/bui_layout.h:826` | `#define TIMING_QUIET_MS` |
| `block_id` | type_alias | `gui/bui_layout.h:298` | `typedef struct rc_open_box { int block_id;` |
| `bui_mask_ctx` | struct | `gui/bui_layout.h:680` | `` |
| `cid` | type_alias | `gui/bui_layout.h:197` | `typedef struct rc_table_ctx { int cid;` |
| `col` | type_alias | `gui/bui_layout.h:630` | `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];` |
| `col_founder_box` | type_alias | `gui/bui_layout.h:409` | `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...` |
| `cont_id` | type_alias | `gui/bui_layout.h:214` | `typedef struct rc_grow_cont { int cont_id;` |
| `family` | type_alias | `gui/bui_layout.h:516` | `typedef struct rc_ext { int family;` |
| `font_size` | type_alias | `gui/bui_layout.h:22` | `typedef struct rc_frag { double x, width, font_size;` |
| `frag_hit` | struct | `gui/bui_layout.h:757` | `` |
| `frame_tgt` | struct | `gui/bui_layout.h:766` | `` |
| `frame_undo` | struct | `gui/bui_layout.h:710` | `` |
| `freebug_window` | struct | `gui/bui_layout.h:795` | `` |
| `h` | type_alias | `gui/bui_layout.h:124` | `typedef struct rc_box { double x, top, w, h;` |
| `it` | function | `gui/bui_layout.h:582` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_sides` | struct | `gui/bui_layout.h:558` | `` |
| `key` | type_alias | `gui/bui_layout.h:623` | `typedef struct rc_defer_col { int key;` |
| `kind` | type_alias | `gui/bui_layout.h:93` | `typedef struct rc_row { rc_rowkind kind;` |
| `mr` | type_alias | `gui/bui_layout.h:558` | `typedef struct item_sides { double ml, mr;` |
| `node` | type_alias | `gui/bui_layout.h:756` | `typedef struct frag_hit { dom_node_id node;` |
| `noof` | type_alias | `gui/bui_layout.h:207` | `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;` |
| `png_flow_ctx` | struct | `gui/bui_layout.h:742` | `` |
| `rc_box` | struct | `gui/bui_layout.h:124` | `` |
| `rc_defer` | struct | `gui/bui_layout.h:630` | `` |
| `rc_defer_col` | struct | `gui/bui_layout.h:623` | `` |
| `rc_ext` | struct | `gui/bui_layout.h:516` | `` |
| `rc_frag` | struct | `gui/bui_layout.h:23` | `` |
| `rc_grow_cont` | struct | `gui/bui_layout.h:214` | `` |
| `rc_grow_item` | struct | `gui/bui_layout.h:207` | `` |
| `rc_ibox` | struct | `gui/bui_layout.h:354` | `` |
| `rc_layout` | struct | `gui/bui_layout.h:222` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:193` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:288` | `` |
| `rc_open_box` | struct | `gui/bui_layout.h:298` | `` |
| `rc_row` | struct | `gui/bui_layout.h:94` | `` |
| `rc_rowkind` | enum | `gui/bui_layout.h:92` | `` |
| `rc_state` | struct | `gui/bui_layout.h:410` | `` |
| `rc_table_ctx` | struct | `gui/bui_layout.h:197` | `` |
| `screen_flow_ctx` | struct | `gui/bui_layout.h:693` | `` |
| `smaller` | function | `gui/bui_layout.h:153` | `* size when the content is smaller (height) or wider (min-width);` |
| `uid` | type_alias | `gui/bui_layout.h:766` | `typedef struct frame_tgt { uint32_t uid;` |
| `_GNU_SOURCE` | macro | `gui/bui_load.c:6` | `#define _GNU_SOURCE` |
| `aa_note` | function | `gui/bui_load.c:916` | `static void aa_note(browser_window *w, const char *abs, const char *host)` |
| `add_current_host_to_list` | function | `gui/bui_load.c:270` | `int add_current_host_to_list(browser_window *w, int sel)` |
| `apply_operator_override` | function | `gui/bui_load.c:906` | `void apply_operator_override(sf_config *cfg)` |
| `bookmark_star_state` | function | `gui/bui_load.c:397` | `int bookmark_star_state(const browser_window *w)` |
| `bookmark_toggle_current` | function | `gui/bui_load.c:404` | `void bookmark_toggle_current(browser_window *w)` |
| `build_file_origin` | function | `gui/bui_load.c:52` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` |
| `build_host_filter` | function | `gui/bui_load.c:66` | `hb_set *build_host_filter(void)` |
| `build_impersonate_optin` | function | `gui/bui_load.c:85` | `int build_impersonate_optin(void)` |
| `build_js_filter` | function | `gui/bui_load.c:82` | `hb_set *build_js_filter(void)` |
| `clear_doc` | function | `gui/bui_load.c:769` | `void clear_doc(browser_window *w)` |
| `ext_page_prepare` | function | `gui/bui_load.c:982` | `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `fetch_follow_navigable` | function | `gui/bui_load.c:866` | `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,                                ...` |
| `fetch_post_navigable` | function | `gui/bui_load.c:872` | `sf_status fetch_post_navigable(const char *url, sf_config *cfg,                                  ...` |
| `find_bg_image` | function | `gui/bui_load.c:559` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` |
| `find_input_state` | function | `gui/bui_load.c:754` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` |
| `frame_auto_height` | function | `gui/bui_load.c:580` | `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` |
| `free_images` | function | `gui/bui_load.c:520` | `void free_images(browser_window *w)` |
| `free_inputs` | function | `gui/bui_load.c:512` | `static void free_inputs(browser_window *w)` |
| `freedom_write_dir` | function | `gui/bui_load.c:94` | `int freedom_write_dir(char *out, size_t cap)` |
| `gui_async_fetch` | function | `gui/bui_load.c:1142` | `int gui_async_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch` | function | `gui/bui_load.c:1196` | `int gui_image_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch_bg` | function | `gui/bui_load.c:1211` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                          ...` |
| `gui_net_ctx_free` | function | `gui/bui_load.c:1114` | `void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/bui_load.c:1121` | `gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/bui_load.c:1135` | `void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_sub_from` | function | `gui/bui_load.c:967` | `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` |
| `gui_sub_own` | function | `gui/bui_load.c:952` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/bui_load.c:1035` | `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `gui_sub_prepare` | function | `gui/bui_load.c:991` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/bui_load.c:1100` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url,                       ...` |
| `hb_is_allowlisted` | function | `gui/bui_load.c:1291` | `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);` |
| `host_from_url` | function | `gui/bui_load.c:467` | `int host_from_url(const char *url, char *out, size_t outsz)` |
| `host_list_edit` | function | `gui/bui_load.c:215` | `int host_list_edit(browser_window *w, int sel, const char *host, int add)` |
| `image_display_size` | function | `gui/bui_load.c:587` | `int image_display_size(const browser_window *w, const rd_block *blk,                             ...` |
| `img_css_h` | function | `gui/bui_load.c:805` | `uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/bui_load.c:804` | `uint32_t img_css_w(const tab_image *img)` |
| `init_net_config` | function | `gui/bui_load.c:442` | `void init_net_config(browser_window *w)` |
| `input_is_editable` | function | `gui/bui_load.c:506` | `int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/bui_load.c:500` | `static int input_is_interactive(int input_type)` |
| `is_http_url` | function | `gui/bui_load.c:456` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/bui_load.c:452` | `int is_https_url(const char *s)` |
| `list_append_host` | function | `gui/bui_load.c:116` | `static int list_append_host(const char *filename, const char *host)` |
| `list_replace` | function | `gui/bui_load.c:161` | `static int list_replace(const char *path, const char *txt)` |
| `list_text` | function | `gui/bui_load.c:147` | `static char *list_text(const char *path)` |
| `load_favorites` | function | `gui/bui_load.c:303` | `void load_favorites(browser_window *w)` |
| `load_requests_reset` | function | `gui/bui_load.c:779` | `void load_requests_reset(browser_window *w)` |
| `net_ctx_lock` | function | `gui/bui_load.c:948` | `void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/bui_load.c:949` | `void net_ctx_unlock(browser_window *w)` |
| `omni_refresh` | function | `gui/bui_load.c:340` | `void omni_refresh(browser_window *w)` |
| `page_host_allowlisted` | function | `gui/bui_load.c:896` | `int page_host_allowlisted(const browser_window *w)` |
| `placeholder_display_size` | function | `gui/bui_load.c:664` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,               ...` |
| `prepare_fetch` | function | `gui/bui_load.c:1237` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                          fe...` |
| `proceed` | function | `gui/bui_load.c:1234` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `profile_sync` | function | `gui/bui_load.c:371` | `void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/bui_load.c:439` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/bui_load.c:428` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `rebuild_inputs` | function | `gui/bui_load.c:696` | `void rebuild_inputs(browser_window *w)` |
| `refresh_inputs` | function | `gui/bui_load.c:724` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `reload_host_list` | function | `gui/bui_load.c:183` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/bui_load.c:388` | `void remember_visit(browser_window *w, const char *url)` |
| `rewrite_list` | function | `gui/bui_load.c:196` | `static int rewrite_list(const char *file, const char *host, he_edit op)` |
| `set_cache` | function | `gui/bui_load.c:787` | `void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_doc` | function | `gui/bui_load.c:762` | `void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/bui_load.c:572` | `void set_packed_rgba(cairo_t *cr, int col)` |
| `surface_from_pixels` | function | `gui/bui_load.c:807` | `cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `toggle_fullscreen` | function | `gui/bui_load.c:485` | `void toggle_fullscreen(browser_window *w)` |
| `ui_set_operator_insecure` | function | `gui/bui_load.c:905` | `void ui_set_operator_insecure(int on)` |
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

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
