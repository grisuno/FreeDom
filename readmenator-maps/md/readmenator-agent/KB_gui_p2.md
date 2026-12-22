# Subsystem: gui (page 2 of 7)
Previous: [KB_gui.md](KB_gui.md)

## gui/bui_events.c
- Doc: ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort...
- Layer: infrastructure
- Language: c
- Symbols:
  - `ensure_download_dir` (function, line 19) `static int ensure_download_dir(char *out, size_t outsz)`
  - `write_file_atomic` (function, line 34) `static int write_file_atomic(const char *path, const void *bytes, size_t len)`
  - `save_download` (function, line 56) `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...`
  - `save_current_page` (function, line 89) `void save_current_page(browser_window *w)`
  - `adopt_document` (function, line 105) `static void adopt_document(browser_window *w, fetch_job *j)`
  - `show_preview` (function, line 126) `static void show_preview(browser_window *w, fetch_job *j)`
  - `preview_drop` (function, line 140) `void preview_drop(browser_window *w)`
  - `preview_step` (function, line 146) `int preview_step(browser_window *w, uint64_t now)`
  - `ext_navigation_stopped` (function, line 181) `static void ext_navigation_stopped(browser_window *w, fetch_job *j)`
  - `deliver_fetch_result` (function, line 214) `void deliver_fetch_result(browser_window *w, fetch_job *j)`
  - `save_deliver` (function, line 315) `static int save_deliver(browser_window *w, const fetch_job *j)`
  - `drain_fetch_results` (function, line 332) `void drain_fetch_results(browser_window *w)`
  - `toggle_choice` (function, line 380) `void toggle_choice(browser_window *w, const rd_block *ctl)`
  - `submit_form_now` (function, line 413) `void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 480) `void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 491) `void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 498) `void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 506) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 518) `void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 548) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_hover_url` (function, line 566) `static double draw_hover_url(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 578) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 604) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 610) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 630) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 638) `void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 645) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...`
  - `paint_chrome` (function, line 678) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 690) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 725) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 740) `static void paint(browser_window *w)`
  - `redraw` (function, line 852) `void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 906) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 912) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 920) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 936) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 942) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 951) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `it` (function, line 310) `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
  - `resizes` (function, line 928) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_export.c
- Doc: write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`...
- Layer: utility
- Language: c
- Symbols:
  - `write_doc_pdf` (function, line 26) `static long write_doc_pdf(browser_window *w, const char *path)`
  - `export_pdf` (function, line 140) `void export_pdf(browser_window *w)`
  - `ui_persisted_prefs` (function, line 178) `int ui_persisted_prefs(prefs_state *out)`
  - `ui_render_viewport_w` (function, line 189) `int ui_render_viewport_w(void)`
  - `paint_png_inflow` (function, line 195) `static void paint_png_inflow(const png_flow_ctx *c, int only_root)`
  - `paint_png_deferred` (function, line 242) `static void paint_png_deferred(void *ctx, int root)`
  - `paint_doc_layout` (function, line 274) `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
 ...`
  - `paint_doc_surface` (function, line 307) `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
  - `write_doc_png` (function, line 363) `static long write_doc_png(browser_window *w, const char *path)`
  - `render_frame_surface` (function, line 375) `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...`
  - `live_frame_view` (function, line 430) `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...`
  - `frame_view_size` (function, line 446) `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)`
  - `blit_frame_box` (function, line 457) `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)`
  - `fill_frame_slot` (function, line 474) `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
  - `refresh_canvas_slots` (function, line 502) `void refresh_canvas_slots(browser_window *w)`
  - `ensure_image_slots` (function, line 520) `static int ensure_image_slots(browser_window *w)`
  - `ensure_bg_slots` (function, line 550) `static void ensure_bg_slots(browser_window *w)`
  - `image_fill` (function, line 581) `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...`
  - `frame_image_land` (function, line 607) `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)`
  - `images_land` (function, line 619) `void images_land(browser_window *w)`
  - `repaint_frames_of` (function, line 646) `void repaint_frames_of(browser_window *w, const void *engine)`
  - `refresh_frame_images` (function, line 659) `void refresh_frame_images(browser_window *w)`
  - `export_png` (function, line 676) `void export_png(browser_window *w)`
  - `caller` (function, line 710) `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
  - `ui_render_png` (function, line 733) `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)`
  - `render_doc_images` (function, line 793) `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...`
  - `ui_render_png_images` (function, line 826) `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_png_frames` (function, line 832) `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_pdf_images` (function, line 838) `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `print_layout` (function, line 854) `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)`
  - `ui_dump_layout` (function, line 899) `ui_status ui_dump_layout(const rd_doc *doc)`
  - `first` (function, line 193) `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
  - `origin` (function, line 789) `* top_url is the page origin (https or file://);`
  - `in` (function, line 859) `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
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
  - `deliver` (function, line 361) `static void deliver(browser_window *w, xm_delivery *d)`
  - `notices` (function, line 375) `static void notices(browser_window *w, const xm_req *g, size_t n)`
  - `ext_route_page` (function, line 382) `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
  - `ext_from_bg` (function, line 409) `void ext_from_bg(browser_window *w)`
  - `ext_grant_active` (function, line 431) `void ext_grant_active(browser_window *w, size_t ext)`
  - `ext_window_gone` (function, line 438) `void ext_window_gone(browser_window *w, uint32_t uid)`
- Depends on: `gui/bui_shared.h`, `include/ext_persist.h`

## gui/bui_fetch.c
- Doc: fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was...
- Layer: utility
- Language: c
- Symbols:
  - `fetch_job_free` (function, line 19) `void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 49) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_thread` (function, line 57) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 180) `void nav_supersede(browser_window *w)`
  - `launch` (function, line 188) `static int launch(browser_window *w, const char *url, const sf_config *cfg,
                     ...`
  - `fetch_launch` (function, line 255) `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
  - `save_url_as` (function, line 261) `void save_url_as(browser_window *w, const char *url)`
  - `memo_surface_free` (function, line 271) `void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 272) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 309) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 368) `int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 371) `int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 375) `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 393) `static il_loader *page_images(browser_window *w)`
  - `frame_image_ask` (function, line 400) `static void frame_image_ask(browser_window *w, const char *href)`
  - `image_ask` (function, line 413) `void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 427) `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
  - `page_js_host_allowlisted` (function, line 589) `int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 595) `int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 609) `wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 610) `return wc_derive((wc_input)`
  - `ext_page_index` (function, line 622) `size_t ext_page_index(const browser_window *w, const char *url)`
  - `gui_seed_extensions` (function, line 628) `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)`
  - `seed_session_cookies` (function, line 639) `void seed_session_cookies(tab *t, int trusted, const char *url)`
  - `seed_local_storage` (function, line 663) `void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 678) `void collect_local_storage(browser_window *w, const tab_page *page)`
  - `foldback_session_cookies` (function, line 688) `static void foldback_session_cookies(const char *url, const char *jar)`
  - `live_close` (function, line 703) `static void live_close(page_live *l)`
  - `live_release` (function, line 736) `void live_release(page_live *l)`
  - `close_page_worker` (function, line 743) `void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 749) `void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 761) `int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 775) `void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 786) `void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 800) `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)`
  - `stage_thread` (function, line 854) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 867) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `panel_launch` (function, line 875) `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...`
  - `fonts_drop` (function, line 903) `void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 912) `void fonts_sync(browser_window *w)`
  - `show_images` (function, line 957) `void show_images(browser_window *w)`
  - `render_current_ex` (function, line 1093) `void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 1106) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `render_current` (function, line 1156) `void render_current(browser_window *w)`
  - `show_busy` (function, line 1189) `void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 1198) `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...`
  - `identity_load` (function, line 1265) `void identity_load(browser_window *w)`
  - `records` (function, line 3) `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
  - `string` (function, line 515) `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
  - `toggle` (function, line 578) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
  - `window` (function, line 813) `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
  - `ALIVE` (function, line 1063) `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_field.c
- Doc: fit: } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i...
- Layer: utility
- Language: c
- Symbols:
  - `field_state_free` (function, line 23) `void field_state_free(ui_input_state *st)`
  - `field_states_free` (function, line 30) `void field_states_free(ui_input_state *st, size_t n)`
  - `field_focused` (function, line 35) `ui_input_state *field_focused(const browser_window *w)`
  - `fit` (function, line 42) `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)`
  - `next_row` (function, line 65) `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)`
  - `break_rows` (function, line 79) `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)`
  - `em_of` (function, line 99) `static double em_of(cairo_t *cr)`
  - `rows_ready` (function, line 105) `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)`
  - `row_of` (function, line 116) `static size_t row_of(const ui_input_state *st, size_t pos)`
  - `row_end` (function, line 127) `static size_t row_end(const ui_input_state *st, size_t i)`
  - `byte_at` (function, line 135) `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)`
  - `mask_of` (function, line 145) `static char *mask_of(const char *t, size_t len)`
  - `mask_pos` (function, line 155) `static size_t mask_pos(const char *t, size_t len, size_t pos)`
  - `unmask_pos` (function, line 161) `static size_t unmask_pos(const char *t, size_t len, size_t shown)`
  - `set_text_color` (function, line 175) `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)`
  - `set_placeholder_color` (function, line 181) `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...`
  - `paint_selection` (function, line 188) `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...`
  - `paint_caret` (function, line 195) `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...`
  - `in_view` (function, line 202) `static double in_view(double scroll, double at, double size, double view, double total)`
  - `paint_area` (function, line 209) `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_line` (function, line 246) `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_placeholder` (function, line 273) `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...`
  - `field_paint` (function, line 295) `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...`
  - `pos_under` (function, line 319) `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)`
  - `utf16_units` (function, line 344) `static int utf16_units(const char *s, size_t n)`
  - `tell` (function, line 355) `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)`
  - `edited` (function, line 366) `static void edited(browser_window *w, ui_input_state *st, const char *what)`
  - `field_paste` (function, line 372) `int field_paste(browser_window *w, const char *text, size_t len)`
  - `field_selected` (function, line 381) `char *field_selected(const browser_window *w)`
  - `field_cut` (function, line 388) `void field_cut(browser_window *w)`
  - `field_select_all` (function, line 399) `void field_select_all(browser_window *w)`
  - `vertical` (function, line 408) `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)`
  - `row_edge` (function, line 429) `static void row_edge(ui_input_state *st, int dir, int extend)`
  - `field_key` (function, line 438) `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
  - `pick` (function, line 498) `static void pick(tf_field *f, int unit, size_t pos)`
  - `drag_to` (function, line 506) `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)`
  - `field_press` (function, line 517) `void field_press(browser_window *w, double x, double y, int shift)`
  - `field_motion` (function, line 545) `int field_motion(browser_window *w, double x, double y)`
  - `field_release` (function, line 555) `void field_release(browser_window *w)`
  - `field_wheel` (function, line 561) `int field_wheel(browser_window *w, double x, double y, double dy)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLD_CARET_W` (macro, line 16) `#define FLD_CARET_W`
  - `FLD_SLOP` (macro, line 17) `#define FLD_SLOP`
  - `FLD_GUESS` (macro, line 18) `#define FLD_GUESS`
  - `FLD_MASK` (macro, line 19) `#define FLD_MASK`
  - `FLD_MASK_LEN` (macro, line 20) `#define FLD_MASK_LEN`
  - `FLD_SEL_ALPHA` (macro, line 21) `#define FLD_SEL_ALPHA`
- Depends on: `gui/bui_shared.h`, `include/inner_scroll.h`, `include/utf8_step.h`

## gui/bui_flow.c
- Doc: ibx_advance: Advances the pen by the inter-word space `adv` before a word.
- Layer: utility
- Language: c
- Symbols:
  - `ibx_advance` (function, line 40) `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)`
  - `closing_side` (function, line 50) `static double closing_side(const rc_state *s, int block_id)`
  - `tail_word_start` (function, line 58) `static size_t tail_word_start(const rc_layout *L, const rc_state *s)`
  - `fit_piece` (function, line 79) `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...`
  - `split_tail` (function, line 103) `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)`
  - `flow_piece` (function, line 121) `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...`
  - `tab_columns` (function, line 141) `static int tab_columns(const rc_ext *x)`
  - `shown_bytes` (function, line 148) `static size_t shown_bytes(char c, int tab_n, size_t *col)`
  - `map_tab_frags` (function, line 158) `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)`
  - `flow_text` (function, line 177) `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
  - `svg_auto_height` (function, line 530) `static int svg_auto_height(const rd_block *b)`
  - `svg_pct_height` (function, line 543) `int svg_pct_height(const rd_doc *doc, const rd_block *b)`
  - `svg_display_size` (function, line 565) `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)`
  - `input_inline_eligible` (function, line 583) `static int input_inline_eligible(const rd_block *b)`
  - `bare_tick` (function, line 596) `static int bare_tick(const rd_block *b)`
  - `control_height` (function, line 601) `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...`
  - `input_inline_size` (function, line 614) `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...`
  - `replaced_inline_size` (function, line 629) `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `replaced_is_inline_level` (function, line 660) `int replaced_is_inline_level(const rc_state *s, const rd_block *b)`
  - `line_mate_box` (function, line 669) `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)`
  - `run_in_atom` (function, line 682) `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)`
  - `inlines` (function, line 698) `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
  - `place_inline_replaced` (function, line 737) `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...`
  - `css_replaced_box` (function, line 845) `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...`
  - `emit_replaced_row_at` (function, line 890) `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
  - `lone_strut` (function, line 996) `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double *above, double *...`
  - `emit_replaced_row` (function, line 1014) `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...`
  - `block_text_style` (function, line 1040) `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...`
  - `hang_marker` (function, line 1053) `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...`
  - `flow_text_block` (function, line 1077) `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`
  - `produced` (function, line 19) `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
  - `line` (function, line 245) `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
  - `nothing` (function, line 487) `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...`
  - `time` (function, line 927) `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);`
  - `box` (function, line 944) `* declared intrinsic size reserves that box (broken-image parity);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLOW_WHOLE_MAX` (macro, line 139) `#define FLOW_WHOLE_MAX`
- Depends on: `gui/bui_shared.h`

## gui/bui_frame.c
- Doc: geom_map_range: A getBoundingClientRect is the box AFTER its transforms and its ancestors'...
- Layer: utility
- Language: c
- Symbols:
  - `positioned_pass` (struct, line 250)
  - `geom_map_range` (function, line 23) `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m)`
  - `geom_flow_range` (function, line 45) `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...`
  - `geom_add_row` (function, line 53) `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...`
  - `geom_add_layout` (function, line 95) `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
           ...`
  - `geom_from_layout` (function, line 122) `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...`
  - `publish_geometry` (function, line 153) `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...`
  - `defer_root_z` (function, line 211) `static int defer_root_z(const rd_doc *doc, size_t root)`
  - `defer_root_before` (function, line 217) `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)`
  - `pass_close_clips` (function, line 264) `static void pass_close_clips(positioned_pass *p)`
  - `pass_paint_one` (function, line 268) `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)`
  - `pass_next_root` (function, line 280) `static size_t pass_next_root(const positioned_pass *p)`
  - `pass_paint_root` (function, line 290) `static void pass_paint_root(positioned_pass *p, size_t root)`
  - `paint_positioned_layer` (function, line 301) `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
  - `flow_box_of` (function, line 348) `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)`
  - `flow_index_build` (function, line 362) `static void flow_index_build(screen_flow_ctx *c, void **blob)`
  - `flow_index_free` (function, line 426) `static void flow_index_free(void **blob)`
  - `paint_screen_inflow` (function, line 435) `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)`
  - `bui_pop_group_composite` (function, line 505) `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
  - `lazy_slot` (function, line 556) `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
  - `load_lazy_bg_images` (function, line 609) `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...`
  - `paint_screen_deferred` (function, line 641) `static void paint_screen_deferred(void *ctx, int root)`
  - `gui_prof_now_ms` (function, line 646) `double gui_prof_now_ms(void)`
  - `gui_prof_log` (function, line 651) `void gui_prof_log(const char *what, double ms)`
  - `layout_key_build` (function, line 662) `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...`
  - `same_y` (function, line 709) `static int same_y(double a, double b)`
  - `layout_diff` (function, line 711) `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
  - `layout_for_frame` (function, line 751) `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `layout_cache_free` (function, line 797) `void layout_cache_free(browser_window *w)`
  - `paint_structured` (function, line 807) `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`
  - `once` (function, line 608) `* box the layout never placed loads at once (fail open);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_freebug.c
- Doc: fbw_split_y: bui_freebug — Freebug, the developer console in its own Wayland window...
- Layer: utility
- Language: c
- Symbols:
  - `fbw_split_y` (function, line 11) `static double fbw_split_y(const freebug_window *fb)`
  - `freebug_ensure_buffer` (function, line 20) `static int freebug_ensure_buffer(freebug_window *fb)`
  - `fbw_level_rgb` (function, line 47) `static void fbw_level_rgb(int level, double *r, double *g, double *b)`
  - `con_count` (function, line 59) `size_t con_count(const browser_window *w)`
  - `con_at` (function, line 63) `const fb_entry *con_at(const browser_window *w, size_t i)`
  - `con_overflow` (function, line 68) `int con_overflow(const browser_window *w)`
  - `fbw_console_lines` (function, line 74) `static size_t fbw_console_lines(const browser_window *w, int filter)`
  - `fbw_cell_w` (function, line 86) `static double fbw_cell_w(cairo_t *cr)`
  - `fbw_text_lines` (function, line 92) `static size_t fbw_text_lines(const char *t)`
  - `fbw_arg_hint` (function, line 99) `static const char *fbw_arg_hint(int which)`
  - `fbw_paint_tabs` (function, line 110) `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)`
  - `fbw_paint_pane` (function, line 143) `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)`
  - `freebug_paint` (function, line 174) `static void freebug_paint(freebug_window *fb)`
  - `freebug_redraw_fb` (function, line 386) `static void freebug_redraw_fb(freebug_window *fb)`
  - `freebug_redraw` (function, line 395) `void freebug_redraw(browser_window *w)`
  - `freebug_hide` (function, line 399) `static void freebug_hide(browser_window *w)`
  - `fbw_xdg_surface_configure` (function, line 415) `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `fbw_toplevel_configure` (function, line 423) `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
  - `fbw_toplevel_close` (function, line 432) `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
  - `freebug_show` (function, line 442) `void freebug_show(browser_window *w)`
  - `freebug_toggle` (function, line 472) `void freebug_toggle(browser_window *w)`
  - `freebug_destroy` (function, line 477) `void freebug_destroy(browser_window *w)`
  - `freebug_owns_surface` (function, line 487) `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
  - `freebug_is_open` (function, line 491) `int freebug_is_open(const browser_window *w)`
  - `freebug_repl_worker` (function, line 498) `static tab *freebug_repl_worker(browser_window *w)`
  - `freebug_pane_refresh` (function, line 536) `static void freebug_pane_refresh(browser_window *w)`
  - `freebug_set_tab` (function, line 573) `static void freebug_set_tab(browser_window *w, int which)`
  - `freebug_panes_invalidate` (function, line 591) `void freebug_panes_invalidate(browser_window *w)`
  - `freebug_eval` (function, line 598) `static void freebug_eval(browser_window *w)`
  - `freebug_set_editor` (function, line 641) `static void freebug_set_editor(freebug_window *fb, const char *s)`
  - `freebug_complete` (function, line 649) `static void freebug_complete(browser_window *w)`
  - `freebug_handle_key` (function, line 679) `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
  - `freebug_pointer_button` (function, line 732) `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
  - `freebug_pointer_motion` (function, line 761) `void freebug_pointer_motion(browser_window *w)`
  - `freebug_pointer_axis` (function, line 783) `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`
  - `sees` (function, line 505) `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_grow.c
- Doc: A nested flex container is laid out before the line it sits on has a height.
- Layer: utility
- Language: c
- Symbols:
  - `grow_reserve` (function, line 8) `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)`
  - `grow_record` (function, line 20) `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)`
  - `shift_content` (function, line 32) `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)`
  - `shift_item` (function, line 39) `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)`
  - `record_of` (function, line 45) `static rc_grow_cont *record_of(rc_layout *L, int cont_id)`
  - `grow_container` (function, line 51) `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)`
  - `item_resize` (function, line 87) `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)`
  - `least_h` (function, line 100) `static double least_h(const rc_grow_item *it)`
  - `fit_column` (function, line 104) `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
  - `fit_row` (function, line 135) `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
  - `fit_container` (function, line 152) `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)`
- Depends on: `gui/bui_shared.h`

## gui/bui_hit.c
- Doc: hit_scroll: The scroll the last frame was painted at: w->scroll clamped to the page, exactly as...
- Layer: utility
- Language: c
- Symbols:
  - `hit_layout` (function, line 16) `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
  - `hit_layout_done` (function, line 26) `void hit_layout_done(rc_layout *own, int owned)`
  - `hit_scroll` (function, line 32) `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)`
  - `hit_layout_rows` (function, line 41) `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,
   ...`
  - `row_picture_rect` (function, line 74) `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,
  ...`
  - `hit_layout_pictures` (function, line 88) `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...`
  - `hit_layout_content` (function, line 124) `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py,
...`
  - `hit_text_frags` (function, line 146) `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
  - `hit_href` (function, line 175) `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
  - `link_at_point` (function, line 182) `const char *link_at_point(browser_window *w, double px, double py)`
  - `hit_image` (function, line 210) `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)`
  - `image_at_point` (function, line 216) `const rd_block *image_at_point(browser_window *w, double px, double py)`
  - `video_at_point` (function, line 253) `const char *video_at_point(browser_window *w, double px, double py,
                             ...`
  - `resolve_box_cursor` (function, line 302) `static int resolve_box_cursor(const rd_doc *doc, int block_id)`
  - `box_pointer_events_none` (function, line 316) `static int box_pointer_events_none(const rd_doc *doc, int block_id)`
  - `hit_cursor` (function, line 332) `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)`
  - `cursor_at_point` (function, line 337) `int cursor_at_point(browser_window *w, double px, double py)`
  - `node_at_point` (function, line 374) `dom_node_id node_at_point(browser_window *w, double px, double py)`
  - `Firefox` (function, line 382) `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
  - `hit_node` (function, line 401) `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
  - `frag_at_point` (function, line 410) `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
  - `rect_through` (function, line 444) `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)`
  - `box_rects` (function, line 460) `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...`
  - `box_node_at` (function, line 531) `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...`
  - `box_at_point` (function, line 537) `int box_at_point(browser_window *w, double px, double py)`
  - `doc_hit_at` (function, line 547) `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
   ...`
  - `frame_node_at` (function, line 566) `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
                 ...`
  - `frame_row_hit` (function, line 597) `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...`
  - `frame_box_above` (function, line 625) `static int frame_box_above(const rd_doc *doc, int fbox, int occ)`
  - `frame_target_at` (function, line 647) `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)`
  - `frames_after_input` (function, line 687) `void frames_after_input(browser_window *w)`
  - `frame_press` (function, line 694) `int frame_press(browser_window *w, double px, double py)`
  - `frame_capture_move` (function, line 721) `int frame_capture_move(browser_window *w, double px, double py)`
  - `frame_hover` (function, line 735) `void frame_hover(browser_window *w, double px, double py)`
  - `frame_capture_release` (function, line 763) `int frame_capture_release(browser_window *w, double px, double py)`
  - `SRQ_SMOOTH` (function, line 780) `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
  - `started` (function, line 832) `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
  - `scroll_to_fragment` (function, line 865) `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
  - `url_fragment` (function, line 871) `const char *url_fragment(const char *url)`
  - `scroll_to_url_fragment_inner` (function, line 890) `static void scroll_to_url_fragment_inner(browser_window *w)`
  - `frag_hold_check` (function, line 928) `void frag_hold_check(browser_window *w)`
  - `navigate_fragment_ex` (function, line 952) `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)`
  - `navigate_fragment` (function, line 978) `void navigate_fragment(browser_window *w, const char *fragment)`
  - `scrolling` (function, line 3) `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
  - `box` (function, line 250) `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
  - `fragment` (function, line 328) `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p3.md](KB_gui_p3.md)
