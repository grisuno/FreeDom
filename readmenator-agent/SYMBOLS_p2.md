# Symbols (page 2 of 33)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `field_paint` | function | `gui/bui_control.c:534` | `field_paint(cr, w, b, focused, author_face,                 (field_box)` |
| `field_text_height` | function | `gui/bui_control.c:56` | `double field_text_height(const rd_block *b, double line_h)` |
| `input_box_width` | function | `gui/bui_control.c:11` | `double input_box_width(double content_w)` |
| `input_field_width` | function | `gui/bui_control.c:32` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,                ...` |
| `paint_button_face` | function | `gui/bui_control.c:198` | `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,          ...` |
| `paint_tick` | function | `gui/bui_control.c:159` | `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...` |
| `select_box_width` | function | `gui/bui_control.c:69` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` |
| `set_rgb` | function | `gui/bui_control.c:243` | `else set_rgb(cr, (ui_rgb)` |
| `set_rgb` | function | `gui/bui_control.c:296` | `else set_rgb(cr, (ui_rgb)` |
| `_GNU_SOURCE` | macro | `gui/bui_defer.c:6` | `#define _GNU_SOURCE` |
| `beside` | function | `gui/bui_defer.c:172` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_defer.c:16` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `box_floats` | function | `gui/bui_defer.c:396` | `static int box_floats(const rd_doc *doc, int bid)` |
| `defer_append` | function | `gui/bui_defer.c:218` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_defer.c:324` | `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `defer_flush` | function | `gui/bui_defer.c:436` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                         rc_s...` |
| `defer_key_block` | function | `gui/bui_defer.c:31` | `int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_defer.c:63` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                        ...` |
| `float_content_w` | function | `gui/bui_defer.c:303` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)` |
| `float_founder_edges` | function | `gui/bui_defer.c:282` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `run_width_in_float` | function | `gui/bui_defer.c:371` | `int run_width_in_float(const rd_doc *doc, const rd_block *b)` |
| `runs_take_room` | function | `gui/bui_defer.c:310` | `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` |
| `width` | function | `gui/bui_defer.c:466` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_defer.c:518` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `_GNU_SOURCE` | macro | `gui/bui_docflow.c:6` | `#define _GNU_SOURCE` |
| `approximation` | function | `gui/bui_docflow.c:39` | `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...` |
| `blit_image_box` | function | `gui/bui_docflow.c:546` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,                         ...` |
| `count` | function | `gui/bui_docflow.c:17` | `* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...` |
| `defer_root_of` | function | `gui/bui_docflow.c:529` | `int defer_root_of(const rc_layout *L, int bid)` |
| `defer_wants` | function | `gui/bui_docflow.c:537` | `int defer_wants(const rc_layout *L, int bid, int only_root)` |
| `it` | function | `gui/bui_docflow.c:197` | `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);` |
| `margin` | function | `gui/bui_docflow.c:245` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `one` | function | `gui/bui_docflow.c:428` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `page` | function | `gui/bui_docflow.c:299` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `paint_image_row` | function | `gui/bui_docflow.c:645` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `position_boxes` | function | `gui/bui_docflow.c:333` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/bui_docflow.c:315` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w,                        ...` |
| `_GNU_SOURCE` | macro | `gui/bui_events.c:6` | `#define _GNU_SOURCE` |
| `adopt_document` | function | `gui/bui_events.c:105` | `static void adopt_document(browser_window *w, fetch_job *j)` |
| `chrome_view_fill` | function | `gui/bui_events.c:645` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,               ...` |
| `deco_configure` | function | `gui/bui_events.c:951` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `deliver_fetch_result` | function | `gui/bui_events.c:214` | `void deliver_fetch_result(browser_window *w, fetch_job *j)` |
| `drain_fetch_results` | function | `gui/bui_events.c:332` | `void drain_fetch_results(browser_window *w)` |
| `draw_findbar` | function | `gui/bui_events.c:725` | `static void draw_findbar(cairo_t *cr, browser_window *w)` |
| `draw_hover_url` | function | `gui/bui_events.c:566` | `static double draw_hover_url(cairo_t *cr, browser_window *w)` |
| `draw_menu` | function | `gui/bui_events.c:548` | `static void draw_menu(cairo_t *cr, browser_window *w)` |
| `draw_omnibox` | function | `gui/bui_events.c:690` | `static void draw_omnibox(cairo_t *cr, browser_window *w)` |
| `draw_site_panel` | function | `gui/bui_events.c:630` | `static void draw_site_panel(cairo_t *cr, browser_window *w)` |
| `draw_toast` | function | `gui/bui_events.c:578` | `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` |
| `ensure_download_dir` | function | `gui/bui_events.c:19` | `static int ensure_download_dir(char *out, size_t outsz)` |
| `ext_navigation_stopped` | function | `gui/bui_events.c:181` | `static void ext_navigation_stopped(browser_window *w, fetch_job *j)` |
| `it` | function | `gui/bui_events.c:310` | `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);` |
| `menu_activate` | function | `gui/bui_events.c:518` | `void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/bui_events.c:506` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `open_site_panel` | function | `gui/bui_events.c:498` | `void open_site_panel(browser_window *w)` |
| `page_identity` | function | `gui/bui_events.c:604` | `static chl_identity page_identity(const browser_window *w)` |
| `paint` | function | `gui/bui_events.c:740` | `static void paint(browser_window *w)` |
| `paint_chrome` | function | `gui/bui_events.c:678` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `preview_drop` | function | `gui/bui_events.c:140` | `void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/bui_events.c:146` | `int preview_step(browser_window *w, uint64_t now)` |
| `redraw` | function | `gui/bui_events.c:852` | `void redraw(browser_window *w)` |
| `reopen_closed_tab` | function | `gui/bui_events.c:491` | `void reopen_closed_tab(browser_window *w)` |
| `resizes` | function | `gui/bui_events.c:928` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `save_current_page` | function | `gui/bui_events.c:89` | `void save_current_page(browser_window *w)` |
| `save_deliver` | function | `gui/bui_events.c:315` | `static int save_deliver(browser_window *w, const fetch_job *j)` |
| `save_download` | function | `gui/bui_events.c:56` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `show_preview` | function | `gui/bui_events.c:126` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/bui_events.c:638` | `void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/bui_events.c:610` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `submit_form_now` | function | `gui/bui_events.c:413` | `void submit_form_now(browser_window *w, const rd_block *rep)` |
| `toggle_choice` | function | `gui/bui_events.c:380` | `void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_reader` | function | `gui/bui_events.c:480` | `void toggle_reader(browser_window *w)` |
| `toplevel_close` | function | `gui/bui_events.c:942` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/bui_events.c:920` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `wl_array_for_each` | function | `gui/bui_events.c:936` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/bui_events.c:906` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_file_atomic` | function | `gui/bui_events.c:34` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `xdg_surface_configure` | function | `gui/bui_events.c:912` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `_GNU_SOURCE` | macro | `gui/bui_export.c:6` | `#define _GNU_SOURCE` |
| `blit_frame_box` | function | `gui/bui_export.c:457` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` |
| `caller` | function | `gui/bui_export.c:710` | `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the  * out_path ve...` |
| `ensure_bg_slots` | function | `gui/bui_export.c:550` | `static void ensure_bg_slots(browser_window *w)` |
| `ensure_image_slots` | function | `gui/bui_export.c:520` | `static int ensure_image_slots(browser_window *w)` |
| `export_pdf` | function | `gui/bui_export.c:140` | `void export_pdf(browser_window *w)` |
| `export_png` | function | `gui/bui_export.c:676` | `void export_png(browser_window *w)` |
| `fill_frame_slot` | function | `gui/bui_export.c:474` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,                       ...` |
| `first` | function | `gui/bui_export.c:193` | `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);` |
| `frame_image_land` | function | `gui/bui_export.c:607` | `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` |
| `frame_view_size` | function | `gui/bui_export.c:446` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` |
| `image_fill` | function | `gui/bui_export.c:581` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/bui_export.c:619` | `void images_land(browser_window *w)` |
| `in` | function | `gui/bui_export.c:859` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `live_frame_view` | function | `gui/bui_export.c:430` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,              ...` |
| `origin` | function | `gui/bui_export.c:789` | `* top_url is the page origin (https or file://);` |
| `paint_doc_layout` | function | `gui/bui_export.c:274` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,  ...` |
| `paint_doc_surface` | function | `gui/bui_export.c:307` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_png_deferred` | function | `gui/bui_export.c:242` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/bui_export.c:195` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `print_layout` | function | `gui/bui_export.c:854` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` |
| `refresh_canvas_slots` | function | `gui/bui_export.c:502` | `void refresh_canvas_slots(browser_window *w)` |
| `refresh_frame_images` | function | `gui/bui_export.c:659` | `void refresh_frame_images(browser_window *w)` |
| `render_doc_images` | function | `gui/bui_export.c:793` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/bui_export.c:375` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `repaint_frames_of` | function | `gui/bui_export.c:646` | `void repaint_frames_of(browser_window *w, const void *engine)` |
| `ui_dump_layout` | function | `gui/bui_export.c:899` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_persisted_prefs` | function | `gui/bui_export.c:178` | `int ui_persisted_prefs(prefs_state *out)` |
| `ui_render_pdf_images` | function | `gui/bui_export.c:838` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/bui_export.c:733` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/bui_export.c:832` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/bui_export.c:826` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/bui_export.c:189` | `int ui_render_viewport_w(void)` |
| `write_doc_pdf` | function | `gui/bui_export.c:26` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/bui_export.c:363` | `static long write_doc_png(browser_window *w, const char *path)` |
| `deliver` | function | `gui/bui_ext.c:361` | `static void deliver(browser_window *w, xm_delivery *d)` |
| `ext_action_clicked` | function | `gui/bui_ext.c:234` | `void ext_action_clicked(browser_window *w, size_t ext)` |
| `ext_bg_start` | function | `gui/bui_ext.c:48` | `void ext_bg_start(browser_window *w)` |
| `ext_bg_stop` | function | `gui/bui_ext.c:84` | `void ext_bg_stop(browser_window *w)` |
| `ext_from_bg` | function | `gui/bui_ext.c:409` | `void ext_from_bg(browser_window *w)` |
| `ext_grant_active` | function | `gui/bui_ext.c:431` | `void ext_grant_active(browser_window *w, size_t ext)` |
| `ext_inject_drop` | function | `gui/bui_ext.c:162` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)` |
| `ext_inject_lost` | function | `gui/bui_ext.c:171` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` |
| `ext_menu_clicked` | function | `gui/bui_ext.c:243` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)` |
| `ext_route_page` | function | `gui/bui_ext.c:382` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,          ...` |
| `ext_storage_flush` | function | `gui/bui_ext.c:30` | `int ext_storage_flush(browser_window *w, uint64_t now, int force)` |
| `ext_tabs_sync` | function | `gui/bui_ext.c:200` | `void ext_tabs_sync(browser_window *w)` |
| `ext_window_gone` | function | `gui/bui_ext.c:438` | `void ext_window_gone(browser_window *w, uint32_t uid)` |
| `inject_answer` | function | `gui/bui_ext.c:101` | `static void inject_answer(browser_window *w, xj_done *d)` |
| `inject_gone` | function | `gui/bui_ext.c:111` | `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` |
| `is_tabs_call` | function | `gui/bui_ext.c:256` | `static int is_tabs_call(const char *d, size_t len)` |
| `notices` | function | `gui/bui_ext.c:375` | `static void notices(browser_window *w, const xm_req *g, size_t n)` |
| `post_own_pages` | function | `gui/bui_ext.c:185` | `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)` |
| `storage_restore` | function | `gui/bui_ext.c:16` | `static void storage_restore(browser_window *w, size_t i)` |
| `tab_action` | function | `gui/bui_ext.c:281` | `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` |
| `trace` | function | `gui/bui_ext.c:179` | `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)` |
| `ALIVE` | function | `gui/bui_fetch.c:1063` | `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...` |
| `_GNU_SOURCE` | macro | `gui/bui_fetch.c:6` | `#define _GNU_SOURCE` |
| `close_page_worker` | function | `gui/bui_fetch.c:743` | `void close_page_worker(browser_window *w)` |
| `collect_local_storage` | function | `gui/bui_fetch.c:678` | `void collect_local_storage(browser_window *w, const tab_page *page)` |
| `compute_page_js` | function | `gui/bui_fetch.c:595` | `int compute_page_js(const browser_window *w)` |
| `drop_repl_worker` | function | `gui/bui_fetch.c:749` | `void drop_repl_worker(browser_window *w)` |
| `ext_page_index` | function | `gui/bui_fetch.c:622` | `size_t ext_page_index(const browser_window *w, const char *url)` |
| `fetch_decode_image` | function | `gui/bui_fetch.c:272` | `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,     ...` |
| `fetch_decode_image_now` | function | `gui/bui_fetch.c:309` | `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch, ...` |
| `fetch_job_cancelled` | function | `gui/bui_fetch.c:49` | `static int fetch_job_cancelled(void *ctx)` |
| `fetch_job_free` | function | `gui/bui_fetch.c:19` | `void fetch_job_free(fetch_job *j)` |
| `fetch_launch` | function | `gui/bui_fetch.c:255` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,                       ...` |
| `fetch_thread` | function | `gui/bui_fetch.c:57` | `static void *fetch_thread(void *arg)` |
| `fill_canvas_slot` | function | `gui/bui_fetch.c:375` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` |
| `foldback_session_cookies` | function | `gui/bui_fetch.c:688` | `static void foldback_session_cookies(const char *url, const char *jar)` |
| `fonts_drop` | function | `gui/bui_fetch.c:903` | `void fonts_drop(pgl_fonts *f)` |
| `fonts_sync` | function | `gui/bui_fetch.c:912` | `void fonts_sync(browser_window *w)` |
| `frame_image_ask` | function | `gui/bui_fetch.c:400` | `static void frame_image_ask(browser_window *w, const char *href)` |
| `gui_load_free` | function | `gui/bui_fetch.c:786` | `void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/bui_fetch.c:800` | `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)` |
| `gui_seed_extensions` | function | `gui/bui_fetch.c:628` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)` |
| `gui_viewport_w` | function | `gui/bui_fetch.c:761` | `int gui_viewport_w(const browser_window *w)` |
| `identity_load` | function | `gui/bui_fetch.c:1265` | `void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/bui_fetch.c:413` | `void image_ask(browser_window *w, const char *href, int *state)` |
| `is_canvas_href` | function | `gui/bui_fetch.c:371` | `int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/bui_fetch.c:368` | `int is_frame_href(const char *href)` |
| `launch` | function | `gui/bui_fetch.c:188` | `static int launch(browser_window *w, const char *url, const sf_config *cfg,                      ...` |
| `live_close` | function | `gui/bui_fetch.c:703` | `static void live_close(page_live *l)` |
| `live_release` | function | `gui/bui_fetch.c:736` | `void live_release(page_live *l)` |
| `load_images` | function | `gui/bui_fetch.c:427` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,             ...` |
| `memo_surface_free` | function | `gui/bui_fetch.c:271` | `void memo_surface_free(void *v)` |
| `nav_supersede` | function | `gui/bui_fetch.c:180` | `void nav_supersede(browser_window *w)` |
| `page_images` | function | `gui/bui_fetch.c:393` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/bui_fetch.c:589` | `int page_js_host_allowlisted(const browser_window *w)` |
| `page_wc` | function | `gui/bui_fetch.c:609` | `wc_caps page_wc(const browser_window *w)` |
| `panel_launch` | function | `gui/bui_fetch.c:875` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...` |
| `post_preview` | function | `gui/bui_fetch.c:1106` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `records` | function | `gui/bui_fetch.c:3` | `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...` |
| `render_current` | function | `gui/bui_fetch.c:1156` | `void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/bui_fetch.c:1093` | `void render_current_ex(browser_window *w, int allow_js_nav)` |
| `save_url_as` | function | `gui/bui_fetch.c:261` | `void save_url_as(browser_window *w, const char *url)` |
| `schedule_js_tick` | function | `gui/bui_fetch.c:775` | `void schedule_js_tick(browser_window *w, int next_ms)` |
| `seed_local_storage` | function | `gui/bui_fetch.c:663` | `void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/bui_fetch.c:639` | `void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `show_busy` | function | `gui/bui_fetch.c:1189` | `void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/bui_fetch.c:1198` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss,                          ...` |
| `show_images` | function | `gui/bui_fetch.c:957` | `void show_images(browser_window *w)` |
| `stage_launch` | function | `gui/bui_fetch.c:867` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/bui_fetch.c:854` | `static void *stage_thread(void *arg)` |
| `string` | function | `gui/bui_fetch.c:515` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `toggle` | function | `gui/bui_fetch.c:578` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `wc_derive` | function | `gui/bui_fetch.c:610` | `return wc_derive((wc_input)` |
| `window` | function | `gui/bui_fetch.c:813` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `FLD_CARET_W` | macro | `gui/bui_field.c:16` | `#define FLD_CARET_W` |
| `FLD_GUESS` | macro | `gui/bui_field.c:18` | `#define FLD_GUESS` |
| `FLD_MASK` | macro | `gui/bui_field.c:19` | `#define FLD_MASK` |
| `FLD_MASK_LEN` | macro | `gui/bui_field.c:20` | `#define FLD_MASK_LEN` |
| `FLD_SEL_ALPHA` | macro | `gui/bui_field.c:21` | `#define FLD_SEL_ALPHA` |
| `FLD_SLOP` | macro | `gui/bui_field.c:17` | `#define FLD_SLOP` |
| `_GNU_SOURCE` | macro | `gui/bui_field.c:6` | `#define _GNU_SOURCE` |
| `break_rows` | function | `gui/bui_field.c:79` | `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)` |
| `byte_at` | function | `gui/bui_field.c:135` | `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)` |
| `drag_to` | function | `gui/bui_field.c:506` | `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)` |
| `edited` | function | `gui/bui_field.c:366` | `static void edited(browser_window *w, ui_input_state *st, const char *what)` |
| `em_of` | function | `gui/bui_field.c:99` | `static double em_of(cairo_t *cr)` |
| `field_cut` | function | `gui/bui_field.c:388` | `void field_cut(browser_window *w)` |
| `field_focused` | function | `gui/bui_field.c:35` | `ui_input_state *field_focused(const browser_window *w)` |
| `field_key` | function | `gui/bui_field.c:438` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)` |
| `field_motion` | function | `gui/bui_field.c:545` | `int field_motion(browser_window *w, double x, double y)` |
| `field_paint` | function | `gui/bui_field.c:295` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...` |
| `field_paste` | function | `gui/bui_field.c:372` | `int field_paste(browser_window *w, const char *text, size_t len)` |
| `field_press` | function | `gui/bui_field.c:517` | `void field_press(browser_window *w, double x, double y, int shift)` |
| `field_release` | function | `gui/bui_field.c:555` | `void field_release(browser_window *w)` |
| `field_select_all` | function | `gui/bui_field.c:399` | `void field_select_all(browser_window *w)` |
| `field_selected` | function | `gui/bui_field.c:381` | `char *field_selected(const browser_window *w)` |
| `field_state_free` | function | `gui/bui_field.c:23` | `void field_state_free(ui_input_state *st)` |
| `field_states_free` | function | `gui/bui_field.c:30` | `void field_states_free(ui_input_state *st, size_t n)` |
| `field_wheel` | function | `gui/bui_field.c:561` | `int field_wheel(browser_window *w, double x, double y, double dy)` |
| `fit` | function | `gui/bui_field.c:42` | `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)` |
| `in_view` | function | `gui/bui_field.c:202` | `static double in_view(double scroll, double at, double size, double view, double total)` |
| `mask_of` | function | `gui/bui_field.c:145` | `static char *mask_of(const char *t, size_t len)` |
| `mask_pos` | function | `gui/bui_field.c:155` | `static size_t mask_pos(const char *t, size_t len, size_t pos)` |
| `next_row` | function | `gui/bui_field.c:65` | `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)` |
| `paint_area` | function | `gui/bui_field.c:209` | `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_caret` | function | `gui/bui_field.c:195` | `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...` |
| `paint_line` | function | `gui/bui_field.c:246` | `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_placeholder` | function | `gui/bui_field.c:273` | `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...` |
| `paint_selection` | function | `gui/bui_field.c:188` | `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...` |
| `pick` | function | `gui/bui_field.c:498` | `static void pick(tf_field *f, int unit, size_t pos)` |
| `pos_under` | function | `gui/bui_field.c:319` | `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)` |
| `row_edge` | function | `gui/bui_field.c:429` | `static void row_edge(ui_input_state *st, int dir, int extend)` |
| `row_end` | function | `gui/bui_field.c:127` | `static size_t row_end(const ui_input_state *st, size_t i)` |
| `row_of` | function | `gui/bui_field.c:116` | `static size_t row_of(const ui_input_state *st, size_t pos)` |
| `rows_ready` | function | `gui/bui_field.c:105` | `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)` |
| `set_placeholder_color` | function | `gui/bui_field.c:181` | `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...` |
| `set_text_color` | function | `gui/bui_field.c:175` | `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)` |
| `tell` | function | `gui/bui_field.c:355` | `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)` |
| `unmask_pos` | function | `gui/bui_field.c:161` | `static size_t unmask_pos(const char *t, size_t len, size_t shown)` |
| `utf16_units` | function | `gui/bui_field.c:344` | `static int utf16_units(const char *s, size_t n)` |
| `vertical` | function | `gui/bui_field.c:408` | `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)` |
| `FLOW_WHOLE_MAX` | macro | `gui/bui_flow.c:139` | `#define FLOW_WHOLE_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_flow.c:6` | `#define _GNU_SOURCE` |
| `bare_tick` | function | `gui/bui_flow.c:596` | `static int bare_tick(const rd_block *b)` |
| `block_text_style` | function | `gui/bui_flow.c:1040` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,            ...` |
| `box` | function | `gui/bui_flow.c:944` | `* declared intrinsic size reserves that box (broken-image parity);` |
| `closing_side` | function | `gui/bui_flow.c:50` | `static double closing_side(const rc_state *s, int block_id)` |
| `control_height` | function | `gui/bui_flow.c:601` | `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...` |
| `css_replaced_box` | function | `gui/bui_flow.c:845` | `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,                ...` |
| `emit_replaced_row` | function | `gui/bui_flow.c:1014` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,                       r...` |
| `emit_replaced_row_at` | function | `gui/bui_flow.c:890` | `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,              ...` |
| `fit_piece` | function | `gui/bui_flow.c:79` | `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...` |
| `flow_piece` | function | `gui/bui_flow.c:121` | `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...` |
| `flow_text` | function | `gui/bui_flow.c:177` | `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,                ...` |
| `flow_text_block` | function | `gui/bui_flow.c:1077` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,                         ...` |
| `hang_marker` | function | `gui/bui_flow.c:1053` | `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...` |
| `ibx_advance` | function | `gui/bui_flow.c:40` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `inlines` | function | `gui/bui_flow.c:698` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_inline_eligible` | function | `gui/bui_flow.c:583` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/bui_flow.c:614` | `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` |
| `line` | function | `gui/bui_flow.c:245` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_mate_box` | function | `gui/bui_flow.c:669` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` |
| `lone_strut` | function | `gui/bui_flow.c:996` | `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double *above, double *...` |
| `map_tab_frags` | function | `gui/bui_flow.c:158` | `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)` |
| `nothing` | function | `gui/bui_flow.c:487` | `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...` |
| `place_inline_replaced` | function | `gui/bui_flow.c:737` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,            ...` |
| `produced` | function | `gui/bui_flow.c:19` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `replaced_inline_size` | function | `gui/bui_flow.c:629` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/bui_flow.c:660` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `run_in_atom` | function | `gui/bui_flow.c:682` | `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` |
| `shown_bytes` | function | `gui/bui_flow.c:148` | `static size_t shown_bytes(char c, int tab_n, size_t *col)` |
| `split_tail` | function | `gui/bui_flow.c:103` | `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)` |
| `svg_auto_height` | function | `gui/bui_flow.c:530` | `static int svg_auto_height(const rd_block *b)` |
| `svg_display_size` | function | `gui/bui_flow.c:565` | `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` |
| `svg_pct_height` | function | `gui/bui_flow.c:543` | `int svg_pct_height(const rd_doc *doc, const rd_block *b)` |
| `tab_columns` | function | `gui/bui_flow.c:141` | `static int tab_columns(const rc_ext *x)` |
| `tail_word_start` | function | `gui/bui_flow.c:58` | `static size_t tail_word_start(const rc_layout *L, const rc_state *s)` |
| `time` | function | `gui/bui_flow.c:927` | `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);` |
| `_GNU_SOURCE` | macro | `gui/bui_frame.c:6` | `#define _GNU_SOURCE` |
| `bui_pop_group_composite` | function | `gui/bui_frame.c:505` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `defer_root_before` | function | `gui/bui_frame.c:217` | `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` |
| `defer_root_z` | function | `gui/bui_frame.c:211` | `static int defer_root_z(const rd_doc *doc, size_t root)` |
| `flow_box_of` | function | `gui/bui_frame.c:348` | `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` |
| `flow_index_build` | function | `gui/bui_frame.c:362` | `static void flow_index_build(screen_flow_ctx *c, void **blob)` |
| `flow_index_free` | function | `gui/bui_frame.c:426` | `static void flow_index_free(void **blob)` |
| `geom_add_layout` | function | `gui/bui_frame.c:95` | `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,            ...` |
| `geom_add_row` | function | `gui/bui_frame.c:53` | `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...` |
| `geom_flow_range` | function | `gui/bui_frame.c:45` | `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...` |
| `geom_from_layout` | function | `gui/bui_frame.c:122` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,                  ...` |
| `geom_map_range` | function | `gui/bui_frame.c:23` | `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m)` |
| `gui_prof_log` | function | `gui/bui_frame.c:651` | `void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/bui_frame.c:646` | `double gui_prof_now_ms(void)` |
| `layout_cache_free` | function | `gui/bui_frame.c:797` | `void layout_cache_free(browser_window *w)` |
| `layout_diff` | function | `gui/bui_frame.c:711` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_for_frame` | function | `gui/bui_frame.c:751` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `layout_key_build` | function | `gui/bui_frame.c:662` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/bui_frame.c:556` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `load_lazy_bg_images` | function | `gui/bui_frame.c:609` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `once` | function | `gui/bui_frame.c:608` | `* box the layout never placed loads at once (fail open);` |
| `paint_positioned_layer` | function | `gui/bui_frame.c:301` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,                  ...` |
| `paint_screen_deferred` | function | `gui/bui_frame.c:641` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/bui_frame.c:435` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/bui_frame.c:807` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top,                        ...` |
| `pass_close_clips` | function | `gui/bui_frame.c:264` | `static void pass_close_clips(positioned_pass *p)` |
| `pass_next_root` | function | `gui/bui_frame.c:280` | `static size_t pass_next_root(const positioned_pass *p)` |
| `pass_paint_one` | function | `gui/bui_frame.c:268` | `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)` |
| `pass_paint_root` | function | `gui/bui_frame.c:290` | `static void pass_paint_root(positioned_pass *p, size_t root)` |
| `positioned_pass` | struct | `gui/bui_frame.c:250` | `` |
| `publish_geometry` | function | `gui/bui_frame.c:153` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `same_y` | function | `gui/bui_frame.c:709` | `static int same_y(double a, double b)` |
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
| `freebug_complete` | function | `gui/bui_freebug.c:649` | `static void freebug_complete(browser_window *w)` |
| `freebug_destroy` | function | `gui/bui_freebug.c:477` | `void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/bui_freebug.c:20` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/bui_freebug.c:598` | `static void freebug_eval(browser_window *w)` |
| `freebug_handle_key` | function | `gui/bui_freebug.c:679` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                                const...` |
| `freebug_hide` | function | `gui/bui_freebug.c:399` | `static void freebug_hide(browser_window *w)` |
| `freebug_is_open` | function | `gui/bui_freebug.c:491` | `int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/bui_freebug.c:487` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/bui_freebug.c:174` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/bui_freebug.c:536` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/bui_freebug.c:591` | `void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/bui_freebug.c:783` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/bui_freebug.c:732` | `void freebug_pointer_button(browser_window *w, uint32_t serial,                                  ...` |
| `freebug_pointer_motion` | function | `gui/bui_freebug.c:761` | `void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/bui_freebug.c:395` | `void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/bui_freebug.c:386` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/bui_freebug.c:498` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/bui_freebug.c:641` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/bui_freebug.c:573` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/bui_freebug.c:442` | `void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/bui_freebug.c:472` | `void freebug_toggle(browser_window *w)` |
| `sees` | function | `gui/bui_freebug.c:505` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `fit_column` | function | `gui/bui_grow.c:104` | `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `fit_container` | function | `gui/bui_grow.c:152` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)` |
| `fit_row` | function | `gui/bui_grow.c:135` | `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `grow_container` | function | `gui/bui_grow.c:51` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)` |
| `grow_record` | function | `gui/bui_grow.c:20` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)` |
| `grow_reserve` | function | `gui/bui_grow.c:8` | `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)` |
| `item_resize` | function | `gui/bui_grow.c:87` | `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)` |
| `least_h` | function | `gui/bui_grow.c:100` | `static double least_h(const rc_grow_item *it)` |
| `record_of` | function | `gui/bui_grow.c:45` | `static rc_grow_cont *record_of(rc_layout *L, int cont_id)` |
| `shift_content` | function | `gui/bui_grow.c:32` | `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)` |
| `shift_item` | function | `gui/bui_grow.c:39` | `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)` |
| `Firefox` | function | `gui/bui_hit.c:382` | `* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...` |
| `SRQ_SMOOTH` | function | `gui/bui_hit.c:780` | `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when  * the...` |
| `_GNU_SOURCE` | macro | `gui/bui_hit.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_hit.c:250` | `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...` |
| `box_at_point` | function | `gui/bui_hit.c:537` | `int box_at_point(browser_window *w, double px, double py)` |
| `box_node_at` | function | `gui/bui_hit.c:531` | `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...` |
| `box_pointer_events_none` | function | `gui/bui_hit.c:316` | `static int box_pointer_events_none(const rd_doc *doc, int block_id)` |
| `box_rects` | function | `gui/bui_hit.c:460` | `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left, ...` |
| `cursor_at_point` | function | `gui/bui_hit.c:337` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `doc_hit_at` | function | `gui/bui_hit.c:547` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,    ...` |
| `frag_at_point` | function | `gui/bui_hit.c:410` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:928` | `void frag_hold_check(browser_window *w)` |
| `fragment` | function | `gui/bui_hit.c:328` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:625` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:721` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:763` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:735` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_node_at` | function | `gui/bui_hit.c:566` | `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,                  ...` |
| `frame_press` | function | `gui/bui_hit.c:694` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_row_hit` | function | `gui/bui_hit.c:597` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:647` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:687` | `void frames_after_input(browser_window *w)` |
| `hit_cursor` | function | `gui/bui_hit.c:332` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:175` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_image` | function | `gui/bui_hit.c:210` | `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:16` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_content` | function | `gui/bui_hit.c:124` | `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py, ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:26` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_pictures` | function | `gui/bui_hit.c:88` | `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...` |
| `hit_layout_rows` | function | `gui/bui_hit.c:41` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,    ...` |
| `hit_node` | function | `gui/bui_hit.c:401` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:32` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/bui_hit.c:146` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `image_at_point` | function | `gui/bui_hit.c:216` | `const rd_block *image_at_point(browser_window *w, double px, double py)` |
| `link_at_point` | function | `gui/bui_hit.c:182` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:978` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:952` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:374` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `rect_through` | function | `gui/bui_hit.c:444` | `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:302` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `row_picture_rect` | function | `gui/bui_hit.c:74` | `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,   ...` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:865` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:890` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `started` | function | `gui/bui_hit.c:832` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `url_fragment` | function | `gui/bui_hit.c:871` | `const char *url_fragment(const char *url)` |
| `video_at_point` | function | `gui/bui_hit.c:253` | `const char *video_at_point(browser_window *w, double px, double py,                              ...` |
| `_GNU_SOURCE` | macro | `gui/bui_iscroll.c:6` | `#define _GNU_SOURCE` |
| `apply_ctx` | struct | `gui/bui_iscroll.c:31` | `` |
| `bottom` | type_alias | `gui/bui_iscroll.c:29` | `typedef struct scroller { double move, top, bottom;` |
| `box_of_nodes` | function | `gui/bui_iscroll.c:261` | `static int box_of_nodes(const browser_window *w, rc_layout *L, const dom_node_id *h, size_t n)` |
| `carried` | function | `gui/bui_iscroll.c:39` | `static double carried(const apply_ctx *a, int bid, int self, rc_view *view)` |
| `gather` | function | `gui/bui_iscroll.c:70` | `static int gather(const browser_window *w, rc_layout *L, apply_ctx *a, int *any)` |
| `held_thumb` | struct | `gui/bui_iscroll.c:305` | `` |
| `iscroll_apply` | function | `gui/bui_iscroll.c:143` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh)` |
| `iscroll_by` | function | `gui/bui_iscroll.c:189` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate)` |
| `iscroll_container` | function | `gui/bui_iscroll.c:14` | `int iscroll_container(const pv_box_def *d)` |
| `iscroll_drag_to` | function | `gui/bui_iscroll.c:333` | `void iscroll_drag_to(browser_window *w)` |
| `iscroll_misses` | function | `gui/bui_iscroll.c:24` | `int iscroll_misses(const rc_view *v, double y)` |
| `iscroll_move` | function | `gui/bui_iscroll.c:206` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta)` |
| `iscroll_out_of_view` | function | `gui/bui_iscroll.c:20` | `int iscroll_out_of_view(const rc_view *v, double top, double h)` |
| `iscroll_page` | function | `gui/bui_iscroll.c:219` | `void iscroll_page(browser_window *w)` |
| `iscroll_paint_thumb` | function | `gui/bui_iscroll.c:343` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w)` |
| `iscroll_press` | function | `gui/bui_iscroll.c:323` | `int iscroll_press(browser_window *w)` |
| `iscroll_request` | function | `gui/bui_iscroll.c:244` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n)` |
| `iscroll_reveal` | function | `gui/bui_iscroll.c:274` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,      ...` |
| `iscroll_settle` | function | `gui/bui_iscroll.c:226` | `void iscroll_settle(browser_window *w, const rc_layout *L)` |
| `iscroll_step` | function | `gui/bui_iscroll.c:214` | `void iscroll_step(browser_window *w)` |
| `iscroll_views` | function | `gui/bui_iscroll.c:154` | `void iscroll_views(const browser_window *w, rc_layout *L)` |
| `limit_views` | function | `gui/bui_iscroll.c:115` | `static void limit_views(const apply_ctx *a, rc_layout *L)` |
| `names` | function | `gui/bui_iscroll.c:255` | `static int names(const dom_node_id *h, size_t n, dom_node_id node)` |
| `page_layout_at` | function | `gui/bui_iscroll.c:57` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy)` |
| `page_layout_count` | function | `gui/bui_iscroll.c:67` | `size_t page_layout_count(const rc_layout *L)` |
| `scroller` | struct | `gui/bui_iscroll.c:29` | `` |
| `scroller_around` | function | `gui/bui_iscroll.c:175` | `static const rc_box *scroller_around(const browser_window *w, rc_layout *L, int bid, double delta...` |
| `scroller_box` | function | `gui/bui_iscroll.c:164` | `static const rc_box *scroller_box(rc_layout *L, int bid, double *dy)` |
| `shift` | function | `gui/bui_iscroll.c:91` | `static void shift(const apply_ctx *a, rc_layout *L)` |
| `thumb_now` | function | `gui/bui_iscroll.c:308` | `static int thumb_now(browser_window *w, held_thumb *t)` |
| `thumb_rect` | function | `gui/bui_iscroll.c:296` | `static int thumb_rect(const rc_box *bx, double left, double origin, double *x, double *y, double *h)` |
| `view_in` | function | `gui/bui_iscroll.c:108` | `static void view_in(rc_view *v, const apply_ctx *a, int bid, int self, double dy)` |
| `_GNU_SOURCE` | macro | `gui/bui_items.c:6` | `#define _GNU_SOURCE` |
| `alone` | function | `gui/bui_items.c:286` | `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...` |
| `atom_is_one_line` | function | `gui/bui_items.c:594` | `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)` |
| `balanced_wrap_width` | function | `gui/bui_items.c:832` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,             ...` |
| `blank_row` | function | `gui/bui_items.c:582` | `static int blank_row(const rc_layout *M, const rc_row *r)` |
| `block_space_px` | function | `gui/bui_items.c:302` | `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `box_declared_content_w` | function | `gui/bui_items.c:545` | `double box_declared_content_w(const pv_box_def *d)` |
| `box_edge_px` | function | `gui/bui_items.c:141` | `double box_edge_px(int wpx)` |
| `box_inside_item` | function | `gui/bui_items.c:1234` | `int box_inside_item(const rd_doc *doc, int bid, int cbox)` |
| `box_is_strict_descendant` | function | `gui/bui_items.c:244` | `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` |
| `box_under` | function | `gui/bui_items.c:1223` | `int box_under(const rd_doc *doc, int child, int anc)` |
| `chain_has` | function | `gui/bui_items.c:626` | `static int chain_has(const int *chain, int n, int id)` |
| `child_cont_at_level` | function | `gui/bui_items.c:1179` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `cont_bound_box` | function | `gui/bui_items.c:919` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)` |
| `cont_element_box` | function | `gui/bui_items.c:1240` | `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)` |
| `cont_gap_px` | function | `gui/bui_items.c:889` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `cont_in_view` | function | `gui/bui_items.c:1198` | `int cont_in_view(const rd_doc *doc, int cid)` |
| `container` | function | `gui/bui_items.c:422` | `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);` |
| `container_box_of` | function | `gui/bui_items.c:390` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)` |
| `def_declared_width` | function | `gui/bui_items.c:880` | `double def_declared_width(const pv_box_def *d, double avail_w)` |
| `def_width_cap` | function | `gui/bui_items.c:874` | `double def_width_cap(const pv_box_def *d, double avail_w)` |
| `empty_atom_outer_w` | function | `gui/bui_items.c:525` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` |
| `flex_item_basis` | function | `gui/bui_items.c:1053` | `double flex_item_basis(cairo_t *cr, const browser_window *w,                               const ...` |
| `icon_atom_box` | function | `gui/bui_items.c:1117` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` |
| `inline_chain` | function | `gui/bui_items.c:607` | `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,  ...` |
| `inline_side_w` | function | `gui/bui_items.c:632` | `static double inline_side_w(const pv_box_def *d, int right)` |
| `inside` | function | `gui/bui_items.c:565` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `item_at_level` | function | `gui/bui_items.c:1158` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_child_cont` | function | `gui/bui_items.c:1173` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)` |
| `item_contribution` | function | `gui/bui_items.c:934` | `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `item_declared_basis` | function | `gui/bui_items.c:902` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd,                              ...` |
| `item_inner_inset` | function | `gui/bui_items.c:778` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms)` |
| `item_least_w` | function | `gui/bui_items.c:897` | `double item_least_w(const item_sides *sd)` |
| `item_max_contribution` | function | `gui/bui_items.c:982` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `item_root_box` | function | `gui/bui_items.c:122` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/bui_items.c:48` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_sides_at_level` | function | `gui/bui_items.c:319` | `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,         ...` |
| `item_sides_at_level_raw` | function | `gui/bui_items.c:338` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `itself` | function | `gui/bui_items.c:130` | `* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)` |
| `layout` | function | `gui/bui_items.c:974` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `lines_at` | function | `gui/bui_items.c:819` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `measure_cell_w` | function | `gui/bui_items.c:810` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` |
| `measure_flow` | function | `gui/bui_items.c:647` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `measure_inner_w` | function | `gui/bui_items.c:801` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...` |
| `measure_root` | function | `gui/bui_items.c:639` | `static int measure_root(const rd_doc *doc, size_t k, int root)` |
| `measure_runs_w` | function | `gui/bui_items.c:653` | `static double measure_runs_w(cairo_t *cr, const browser_window *w,                               ...` |
| `nested_cont_basis` | function | `gui/bui_items.c:1000` | `double nested_cont_basis(cairo_t *cr, const browser_window *w,                                 co...` |
| `nested_wrap_outer` | function | `gui/bui_items.c:267` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                         ...` |
| `rc_box_copy_decoration` | function | `gui/bui_items.c:161` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `root_cont_in` | function | `gui/bui_items.c:1253` | `int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/bui_items.c:1212` | `int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/bui_items.c:469` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `run_cap_in_box` | function | `gui/bui_items.c:860` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)` |
| `run_is_content` | function | `gui/bui_items.c:38` | `static int run_is_content(const rd_block *bk)` |
| `run_width_cap` | function | `gui/bui_items.c:870` | `double run_width_cap(const rd_block *b, double avail_w)` |
| `runs_flow` | function | `gui/bui_items.c:990` | `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)` |
| `sized_atom_outer_w` | function | `gui/bui_items.c:512` | `static double sized_atom_outer_w(const pv_box_def *d)` |
| `sized_block_content_w` | function | `gui/bui_items.c:536` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `table` | function | `gui/bui_items.c:412` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `text` | function | `gui/bui_items.c:941` | `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...` |
| `text_atom_continues_line` | function | `gui/bui_items.c:1131` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `them` | function | `gui/bui_items.c:101` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
