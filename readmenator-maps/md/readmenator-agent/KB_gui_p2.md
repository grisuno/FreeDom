# Subsystem: gui (page 2 of 8)
Previous: [KB_gui.md](KB_gui.md)

## gui/bui_defer.c
- Doc: block_in_table_caption: True when a block sits inside a `display: table-caption` box.
- Layer: utility
- Language: c
- Symbols:
  - `block_in_table_caption` (function, line 16) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 31) `int defer_key_block(const rd_block *bk)`
  - `defer_split` (function, line 63) `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       ...`
  - `defer_append` (function, line 218) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 282) `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `float_content_w` (function, line 303) `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)`
  - `runs_take_room` (function, line 310) `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)`
  - `defer_col_shrink_w` (function, line 324) `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `run_width_in_float` (function, line 371) `int run_width_in_float(const rd_doc *doc, const rd_block *b)`
  - `box_floats` (function, line 396) `static int box_floats(const rd_doc *doc, int bid)`
  - `defer_flush` (function, line 436) `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...`
  - `beside` (function, line 172) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 466) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 521) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_docflow.c
- Doc: defer_root_of: An in-flow positioned subtree that follows an out-of-flow box in the tree paints...
- Layer: utility
- Language: c
- Symbols:
  - `count` (function, line 17) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 39) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 312) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 328) `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
  - `position_boxes` (function, line 346) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 542) `int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 550) `int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `blit_image_box` (function, line 559) `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...`
  - `paint_image_row` (function, line 658) `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `it` (function, line 210) `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
  - `margin` (function, line 258) `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
  - `one` (function, line 441) `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_events.c
- Doc: ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort...
- Layer: infrastructure
- Language: c
- Symbols:
  - `ensure_download_dir` (function, line 24) `static int ensure_download_dir(char *out, size_t outsz)`
  - `write_file_atomic` (function, line 39) `static int write_file_atomic(const char *path, const void *bytes, size_t len)`
  - `save_download` (function, line 61) `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...`
  - `save_current_page` (function, line 94) `void save_current_page(browser_window *w)`
  - `adopt_document` (function, line 110) `static void adopt_document(browser_window *w, fetch_job *j)`
  - `show_preview` (function, line 131) `static void show_preview(browser_window *w, fetch_job *j)`
  - `preview_drop` (function, line 145) `void preview_drop(browser_window *w)`
  - `preview_step` (function, line 151) `int preview_step(browser_window *w, uint64_t now)`
  - `ext_navigation_stopped` (function, line 193) `static void ext_navigation_stopped(browser_window *w, fetch_job *j)`
  - `deliver_fetch_result` (function, line 222) `void deliver_fetch_result(browser_window *w, fetch_job *j)`
  - `save_deliver` (function, line 320) `static int save_deliver(browser_window *w, const fetch_job *j)`
  - `drain_fetch_results` (function, line 337) `void drain_fetch_results(browser_window *w)`
  - `toggle_choice` (function, line 385) `void toggle_choice(browser_window *w, const rd_block *ctl)`
  - `form_fields` (function, line 419) `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const...`
  - `submit_form_now` (function, line 456) `void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 506) `void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 517) `void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 524) `void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 532) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 544) `void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 575) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_load_bar` (function, line 590) `static void draw_load_bar(cairo_t *cr, browser_window *w)`
  - `draw_hover_url` (function, line 617) `static double draw_hover_url(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 637) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 663) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 669) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 689) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 697) `void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 704) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...`
  - `paint_chrome` (function, line 738) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 750) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 785) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 800) `static void paint(browser_window *w)`
  - `redraw` (function, line 916) `void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 971) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 977) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 985) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 1001) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 1007) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 1016) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `over` (function, line 211) `* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block !=...`
  - `it` (function, line 315) `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
  - `resizes` (function, line 993) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `LOAD_BAR_H` (macro, line 10) `#define LOAD_BAR_H`
  - `LOAD_SHIMMER_W` (macro, line 11) `#define LOAD_SHIMMER_W`
  - `LOAD_SHIMMER_MS` (macro, line 12) `#define LOAD_SHIMMER_MS`
  - `LOAD_TEXT_AFTER_MS` (macro, line 13) `#define LOAD_TEXT_AFTER_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_export.c
- Doc: write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`...
- Layer: utility
- Language: c
- Symbols:
  - `write_doc_pdf` (function, line 26) `static long write_doc_pdf(browser_window *w, const char *path)`
  - `export_pdf` (function, line 142) `void export_pdf(browser_window *w)`
  - `ui_persisted_prefs` (function, line 180) `int ui_persisted_prefs(prefs_state *out)`
  - `ui_render_viewport_w` (function, line 191) `int ui_render_viewport_w(void)`
  - `paint_png_inflow` (function, line 197) `static void paint_png_inflow(const png_flow_ctx *c, int only_root)`
  - `paint_png_deferred` (function, line 241) `static void paint_png_deferred(void *ctx, int root)`
  - `paint_doc_layout` (function, line 273) `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
 ...`
  - `paint_doc_surface` (function, line 306) `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
  - `write_doc_png` (function, line 362) `static long write_doc_png(browser_window *w, const char *path)`
  - `render_frame_surface` (function, line 374) `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...`
  - `live_frame_view` (function, line 429) `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...`
  - `frame_view_size` (function, line 445) `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)`
  - `blit_frame_box` (function, line 456) `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)`
  - `fill_frame_slot` (function, line 473) `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
  - `refresh_canvas_slots` (function, line 501) `void refresh_canvas_slots(browser_window *w)`
  - `ensure_image_slots` (function, line 519) `static int ensure_image_slots(browser_window *w)`
  - `ensure_bg_slots` (function, line 549) `static void ensure_bg_slots(browser_window *w)`
  - `image_fill` (function, line 580) `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...`
  - `frame_image_land` (function, line 606) `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)`
  - `images_land` (function, line 618) `void images_land(browser_window *w)`
  - `repaint_frames_of` (function, line 645) `void repaint_frames_of(browser_window *w, const void *engine)`
  - `refresh_frame_images` (function, line 658) `void refresh_frame_images(browser_window *w)`
  - `export_png` (function, line 675) `void export_png(browser_window *w)`
  - `caller` (function, line 709) `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
  - `ui_render_png` (function, line 732) `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)`
  - `render_doc_images` (function, line 792) `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...`
  - `ui_render_png_images` (function, line 825) `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_png_frames` (function, line 831) `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_pdf_images` (function, line 837) `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `print_layout` (function, line 853) `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)`
  - `ui_dump_layout` (function, line 898) `ui_status ui_dump_layout(const rd_doc *doc)`
  - `first` (function, line 195) `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
  - `origin` (function, line 788) `* top_url is the page origin (https or file://);`
  - `in` (function, line 858) `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_ext.c
- Doc: storage_restore: storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b).
- Layer: utility
- Language: c
- Symbols:
  - `storage_restore` (function, line 16) `static void storage_restore(browser_window *w, size_t i)`
  - `ext_storage_flush` (function, line 30) `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
  - `ext_bg_start` (function, line 48) `void ext_bg_start(browser_window *w)`
  - `ext_bg_stop` (function, line 84) `void ext_bg_stop(browser_window *w)`
  - `inject_answer` (function, line 101) `static void inject_answer(browser_window *w, xj_done *d)`
  - `inject_gone` (function, line 111) `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)`
  - `ext_inject_drop` (function, line 162) `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)`
  - `ext_inject_lost` (function, line 171) `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)`
  - `trace` (function, line 179) `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)`
  - `post_own_pages` (function, line 185) `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)`
  - `ext_tabs_sync` (function, line 200) `void ext_tabs_sync(browser_window *w)`
  - `ext_action_clicked` (function, line 234) `void ext_action_clicked(browser_window *w, size_t ext)`
  - `ext_menu_clicked` (function, line 243) `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)`
  - `is_tabs_call` (function, line 256) `static int is_tabs_call(const char *d, size_t len)`
  - `tab_action` (function, line 281) `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)`
  - `deliver` (function, line 375) `static void deliver(browser_window *w, xm_delivery *d)`
  - `notices` (function, line 389) `static void notices(browser_window *w, const xm_req *g, size_t n)`
  - `ext_route_page` (function, line 396) `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
  - `ext_from_bg` (function, line 423) `void ext_from_bg(browser_window *w)`
  - `ext_grant_active` (function, line 445) `void ext_grant_active(browser_window *w, size_t ext)`
  - `ext_window_gone` (function, line 452) `void ext_window_gone(browser_window *w, uint32_t uid)`
- Depends on: `gui/bui_shared.h`, `include/ext_persist.h`

## gui/bui_fade.c
- Doc: box_alpha_now: bui_fade -- the compositing groups the window's painter opens (spec/compositor.md...
- Layer: utility
- Language: c
- Symbols:
  - `box_alpha_now` (function, line 11) `double box_alpha_now(const pv_box_def *def)`
  - `doc_blends` (function, line 22) `static int doc_blends(browser_window *w)`
  - `box_filters` (function, line 33) `static int box_filters(const pv_box_def *def)`
  - `bui_group_begin` (function, line 43) `int bui_group_begin(cairo_t *cr, browser_window *w, int bid)`
  - `bui_group_end` (function, line 54) `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,
                  ...`
  - `fade_chain` (function, line 65) `static double fade_chain(browser_window *w, int box, int stop)`
  - `fade_open` (function, line 82) `static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)`
  - `flow_group_open` (function, line 91) `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)`
  - `flow_group_open_self` (function, line 97) `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)`
  - `flow_root_open` (function, line 104) `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)`
  - `flow_row_open` (function, line 114) `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, ...`
  - `flow_group_close` (function, line 129) `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)`
  - `flow_row_close` (function, line 136) `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)`
- Depends on: `gui/bui_shared.h`

## gui/bui_fetch.c
- Doc: fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was...
- Layer: utility
- Language: c
- Symbols:
  - `fetch_job_free` (function, line 19) `void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 49) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_job_phase` (function, line 55) `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total)`
  - `fetch_thread` (function, line 63) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 188) `void nav_supersede(browser_window *w)`
  - `launch` (function, line 196) `static int launch(browser_window *w, const char *url, const sf_config *cfg,
                     ...`
  - `fetch_launch` (function, line 267) `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
  - `save_url_as` (function, line 273) `void save_url_as(browser_window *w, const char *url)`
  - `addon_launch` (function, line 284) `nt_token *addon_launch(browser_window *w, const char *url)`
  - `memo_surface_free` (function, line 295) `void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 296) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 333) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 392) `int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 395) `int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 399) `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 417) `static il_loader *page_images(browser_window *w)`
  - `frame_image_ask` (function, line 424) `static void frame_image_ask(browser_window *w, const char *href)`
  - `image_ask` (function, line 437) `void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 451) `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
  - `page_js_host_allowlisted` (function, line 613) `int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 619) `int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 633) `wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 634) `return wc_derive((wc_input)`
  - `ext_page_index` (function, line 646) `size_t ext_page_index(const browser_window *w, const char *url)`
  - `gui_seed_extensions` (function, line 652) `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)`
  - `seed_local_storage` (function, line 674) `void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 689) `void collect_local_storage(browser_window *w, const tab_page *page)`
  - `live_close` (function, line 697) `static void live_close(page_live *l)`
  - `live_release` (function, line 730) `void live_release(page_live *l)`
  - `close_page_worker` (function, line 737) `void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 743) `void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 755) `int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 769) `void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 780) `void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 794) `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)`
  - `stage_thread` (function, line 849) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 862) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `panel_launch` (function, line 870) `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...`
  - `fonts_drop` (function, line 898) `void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 907) `void fonts_sync(browser_window *w)`
  - `show_images` (function, line 952) `void show_images(browser_window *w)`
  - `render_current_ex` (function, line 1073) `void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 1086) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `render_current` (function, line 1137) `void render_current(browser_window *w)`
  - `show_busy` (function, line 1170) `void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 1179) `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...`
  - `identity_load` (function, line 1246) `void identity_load(browser_window *w)`
  - `records` (function, line 3) `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
  - `string` (function, line 539) `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
  - `toggle` (function, line 602) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
  - `window` (function, line 807) `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
  - `ALIVE` (function, line 1043) `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_field.c
- Doc: fit: } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i...
- Layer: utility
- Language: c
- Symbols:
  - `field_state_free` (function, line 23) `void field_state_free(ui_input_state *st)`
  - `field_states_free` (function, line 31) `void field_states_free(ui_input_state *st, size_t n)`
  - `field_focused` (function, line 36) `ui_input_state *field_focused(const browser_window *w)`
  - `fit` (function, line 43) `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)`
  - `next_row` (function, line 66) `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)`
  - `break_rows` (function, line 80) `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)`
  - `em_of` (function, line 100) `static double em_of(cairo_t *cr)`
  - `rows_ready` (function, line 106) `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)`
  - `row_of` (function, line 117) `static size_t row_of(const ui_input_state *st, size_t pos)`
  - `row_end` (function, line 128) `static size_t row_end(const ui_input_state *st, size_t i)`
  - `byte_at` (function, line 136) `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)`
  - `mask_of` (function, line 146) `static char *mask_of(const char *t, size_t len)`
  - `mask_pos` (function, line 156) `static size_t mask_pos(const char *t, size_t len, size_t pos)`
  - `unmask_pos` (function, line 162) `static size_t unmask_pos(const char *t, size_t len, size_t shown)`
  - `set_text_color` (function, line 176) `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)`
  - `set_placeholder_color` (function, line 182) `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...`
  - `paint_selection` (function, line 189) `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...`
  - `paint_caret` (function, line 196) `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...`
  - `in_view` (function, line 204) `static double in_view(double scroll, double at, double size, double view, double total)`
  - `paint_area` (function, line 211) `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_line` (function, line 248) `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_placeholder` (function, line 275) `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...`
  - `field_paint` (function, line 297) `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...`
  - `pos_under` (function, line 321) `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)`
  - `utf16_units` (function, line 346) `static int utf16_units(const char *s, size_t n)`
  - `tell` (function, line 357) `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)`
  - `edited` (function, line 368) `static void edited(browser_window *w, ui_input_state *st, const char *what)`
  - `field_paste` (function, line 374) `int field_paste(browser_window *w, const char *text, size_t len)`
  - `field_selected` (function, line 383) `char *field_selected(const browser_window *w)`
  - `field_cut` (function, line 390) `void field_cut(browser_window *w)`
  - `field_select_all` (function, line 401) `void field_select_all(browser_window *w)`
  - `vertical` (function, line 410) `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)`
  - `row_edge` (function, line 431) `static void row_edge(ui_input_state *st, int dir, int extend)`
  - `field_key` (function, line 440) `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
  - `pick` (function, line 500) `static void pick(tf_field *f, int unit, size_t pos)`
  - `drag_to` (function, line 508) `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)`
  - `field_press` (function, line 519) `void field_press(browser_window *w, double x, double y, int shift)`
  - `field_motion` (function, line 547) `int field_motion(browser_window *w, double x, double y)`
  - `field_release` (function, line 557) `void field_release(browser_window *w)`
  - `field_wheel` (function, line 563) `int field_wheel(browser_window *w, double x, double y, double dy)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLD_CARET_W` (macro, line 16) `#define FLD_CARET_W`
  - `FLD_SLOP` (macro, line 17) `#define FLD_SLOP`
  - `FLD_GUESS` (macro, line 18) `#define FLD_GUESS`
  - `FLD_MASK` (macro, line 19) `#define FLD_MASK`
  - `FLD_MASK_LEN` (macro, line 20) `#define FLD_MASK_LEN`
  - `FLD_SEL_ALPHA` (macro, line 21) `#define FLD_SEL_ALPHA`
- Depends on: `gui/bui_shared.h`, `include/inner_scroll.h`, `include/utf8_step.h`

## gui/bui_files.c
- Doc: page_picked: } static void keep(ui_input_state *st, char **paths, size_t n) { char...
- Layer: utility
- Language: c
- Symbols:
  - `files_forget` (function, line 21) `void files_forget(ui_input_state *st)`
  - `files_move` (function, line 30) `void files_move(ui_input_state *to, ui_input_state *from)`
  - `state_of` (function, line 40) `static ui_input_state *state_of(browser_window *w, dom_node_id node, const rd_block *b)`
  - `keep` (function, line 49) `static void keep(ui_input_state *st, char **paths, size_t n)`
  - `page_picked` (function, line 61) `static void page_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `window_picked` (function, line 78) `static void window_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `open_panel` (function, line 84) `static void open_panel(browser_window *w, int many, const char *accept, picker_done done, uint32_...`
  - `files_press` (function, line 89) `void files_press(browser_window *w, const rd_block *b)`
  - `files_from_page` (function, line 96) `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page)`
  - `files_form_multipart` (function, line 118) `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len)`
  - `button_w` (function, line 160) `static double button_w(cairo_t *cr)`
  - `files_width` (function, line 162) `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail)`
  - `files_paint` (function, line 170) `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double wi...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FILES_EMPTY` (macro, line 14) `#define FILES_EMPTY`
  - `FILES_EMPTYS` (macro, line 15) `#define FILES_EMPTYS`
  - `FILES_BROWSE` (macro, line 16) `#define FILES_BROWSE`
  - `FILES_GAP` (macro, line 17) `#define FILES_GAP`
  - `FILES_LABEL_EM` (macro, line 18) `#define FILES_LABEL_EM`
  - `FILES_BTN_PX` (macro, line 19) `#define FILES_BTN_PX`
- Depends on: `gui/bui_shared.h`, `include/form.h`, `include/page_view.h`

## gui/bui_flow.c
- Doc: atom_line_edge: The right edge of an inline-block of declared width that opens at the pen, or...
- Layer: utility
- Language: c
- Symbols:
  - `atom_line_edge` (function, line 20) `static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge)`
  - `ibx_advance` (function, line 53) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `closing_side` (function, line 63) `static double closing_side(const rc_state *s, int block_id)`
  - `tail_word_start` (function, line 71) `static size_t tail_word_start(const rc_layout *L, const rc_state *s)`
  - `fit_piece` (function, line 92) `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...`
  - `split_tail` (function, line 116) `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)`
  - `flow_piece` (function, line 134) `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...`
  - `tab_columns` (function, line 154) `static int tab_columns(const rc_ext *x)`
  - `shown_bytes` (function, line 161) `static size_t shown_bytes(char c, int tab_n, size_t *col)`
  - `map_tab_frags` (function, line 171) `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)`
  - `flow_text` (function, line 190) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `svg_auto_height` (function, line 553) `static int svg_auto_height(const rd_block *b)`
  - `svg_pct_height` (function, line 566) `int svg_pct_height(const rd_doc *doc, const rd_block *b)`
  - `svg_display_size` (function, line 588) `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)`
  - `input_inline_eligible` (function, line 606) `static int input_inline_eligible(const rd_block *b)`
  - `bare_tick` (function, line 619) `static int bare_tick(const rd_block *b)`
  - `control_height` (function, line 624) `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...`
  - `input_inline_size` (function, line 637) `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...`
  - `replaced_inline_size` (function, line 652) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 683) `int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `line_mate_box` (function, line 692) `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)`
  - `run_in_atom` (function, line 705) `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)`
  - `inlines` (function, line 733) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `line_mate_of` (function, line 752) `static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end)`
  - `place_inline_replaced` (function, line 788) `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...`
  - `css_replaced_box` (function, line 897) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row_at` (function, line 942) `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
  - `lone_strut` (function, line 1048) `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double *above, double *...`
  - `emit_replaced_row` (function, line 1066) `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...`
  - `block_text_style` (function, line 1092) `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...`
  - `hang_marker` (function, line 1105) `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...`
  - `run_inline_opacity` (function, line 1131) `static int run_inline_opacity(const rd_doc *doc, const rd_block *b)`
  - `flow_text_block` (function, line 1138) `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`
  - `produced` (function, line 32) `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
  - `line` (function, line 258) `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
  - `nothing` (function, line 510) `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...`
  - `time` (function, line 979) `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);`
  - `box` (function, line 996) `* declared intrinsic size reserves that box (broken-image parity);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLOW_WHOLE_MAX` (macro, line 152) `#define FLOW_WHOLE_MAX`
- Depends on: `gui/bui_shared.h`

## gui/bui_frame.c
- Doc: root_at: cairo_set_source_rgba(cr, c.r, c.g, c.b, a); cairo_paint(cr); cairo_restore(cr)...
- Layer: utility
- Language: c
- Symbols:
  - `root_at` (struct, line 222)
  - `positioned_pass` (struct, line 231)
  - `z` (type_alias, line 222) `typedef struct root_at { int z;`
  - `geom_map_range` (function, line 23) `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m)`
  - `geom_flow_range` (function, line 45) `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...`
  - `geom_add_row` (function, line 53) `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...`
  - `geom_add_layout` (function, line 95) `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
           ...`
  - `geom_from_layout` (function, line 122) `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...`
  - `publish_geometry` (function, line 153) `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...`
  - `defer_root_z` (function, line 217) `static int defer_root_z(const rd_doc *doc, const rc_layout *L, size_t root)`
  - `root_at_cmp` (function, line 224) `static int root_at_cmp(const void *pa, const void *pb)`
  - `pass_close_clips` (function, line 248) `static void pass_close_clips(positioned_pass *p)`
  - `pass_paint_one` (function, line 301) `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)`
  - `pass_next_root` (function, line 314) `static size_t pass_next_root(const positioned_pass *p)`
  - `pass_sort_roots` (function, line 320) `static void pass_sort_roots(positioned_pass *p)`
  - `pass_paint_root` (function, line 336) `static void pass_paint_root(positioned_pass *p, size_t root)`
  - `paint_positioned_layer` (function, line 348) `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
  - `flow_box_of` (function, line 397) `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)`
  - `flow_index_build` (function, line 411) `static void flow_index_build(screen_flow_ctx *c, void **blob)`
  - `flow_index_free` (function, line 475) `static void flow_index_free(void **blob)`
  - `paint_screen_inflow` (function, line 484) `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)`
  - `bui_group_end` (function, line 555) `bui_group_end(cr, w, group, bx, left, origin,
                                    &(bui_mask_ctx)`
  - `lazy_slot` (function, line 609) `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
  - `load_lazy_bg_images` (function, line 662) `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...`
  - `paint_screen_deferred` (function, line 694) `static void paint_screen_deferred(void *ctx, int root)`
  - `gui_prof_now_ms` (function, line 699) `double gui_prof_now_ms(void)`
  - `gui_prof_log` (function, line 704) `void gui_prof_log(const char *what, double ms)`
  - `layout_key_build` (function, line 715) `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...`
  - `same_y` (function, line 762) `static int same_y(double a, double b)`
  - `layout_diff` (function, line 764) `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
  - `layout_for_frame` (function, line 804) `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `layout_cache_free` (function, line 850) `void layout_cache_free(browser_window *w)`
  - `paint_structured` (function, line 860) `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`
  - `height` (function, line 572) `* and a declared height (including 0px);`
  - `once` (function, line 661) `* box the layout never placed loads at once (fail open);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p3.md](KB_gui_p3.md)
