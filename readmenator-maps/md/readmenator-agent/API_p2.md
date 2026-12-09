# API (page 2 of 17)
Previous: [API.md](API.md)

## gui/bui_docflow.c
Depends on: `gui/bui_shared.h`
- `count` (function) `gui/bui_docflow.c:17` `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
- `approximation` (function) `gui/bui_docflow.c:36` `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
- `it` (function) `gui/bui_docflow.c:174` `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
- `margin` (function) `gui/bui_docflow.c:204` `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
- `page` (function) `gui/bui_docflow.c:254` `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
- `position_doc` (function) `gui/bui_docflow.c:270` `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
- `position_boxes` (function) `gui/bui_docflow.c:276` `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
- `one` (function) `gui/bui_docflow.c:368` `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
- `defer_root_of` (function) `gui/bui_docflow.c:458` `int defer_root_of(const rc_layout *L, int bid)` -- An in-flow positioned subtree that follows an out-of-flow box in the tree paints * above it (CSS 2.1 App E step 8)...
- `defer_wants` (function) `gui/bui_docflow.c:466` `int defer_wants(const rc_layout *L, int bid, int only_root)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `input_box_width` (function) `gui/bui_docflow.c:472` `double input_box_width(double content_w)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `input_field_width` (function) `gui/bui_docflow.c:493` `double input_field_width(const browser_window *w, const rd_block *b, double content_w)` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `select_box_width` (function) `gui/bui_docflow.c:497` `double select_box_width(double content_w)`
- `button_box_width` (function) `gui/bui_docflow.c:502` `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `rd_build` (function) `gui/bui_docflow.c:928` `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`
- `blit_image_box` (function) `gui/bui_docflow.c:943` `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...` -- Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.
- `paint_image_row` (function) `gui/bui_docflow.c:1035` `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`

## gui/bui_events.c
Depends on: `gui/bui_shared.h`
- `ensure_download_dir` (function) `gui/bui_events.c:19` `static int ensure_download_dir(char *out, size_t outsz)` -- Builds ~/Downloads/freedom into out and creates both levels (best effort; an existing directory is fine).
- `write_file_atomic` (function) `gui/bui_events.c:34` `static int write_file_atomic(const char *path, const void *bytes, size_t len)` -- Writes len bytes to path with 0600 perms via a temp file + atomic rename (the disk_store convention): a crash...
- `save_download` (function) `gui/bui_events.c:56` `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...` -- Saves a fetched resource to ~/Downloads/freedom instead of rendering it.
- `save_current_page` (function) `gui/bui_events.c:89` `void save_current_page(browser_window *w)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `adopt_document` (function) `gui/bui_events.c:100` `static void adopt_document(browser_window *w, fetch_job *j)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `show_preview` (function) `gui/bui_events.c:121` `static void show_preview(browser_window *w, fetch_job *j)` -- j->html = NULL; /* ownership moves into the page cache if (html == NULL) { html = strdup(""); len = 0; } /* Image...
- `preview_drop` (function) `gui/bui_events.c:135` `void preview_drop(browser_window *w)`
- `preview_step` (function) `gui/bui_events.c:141` `int preview_step(browser_window *w, uint64_t now)` -- rd_doc *doc = NULL; if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w...
- `deliver_fetch_result` (function) `gui/bui_events.c:174` `void deliver_fetch_result(browser_window *w, fetch_job *j)`
- `it` (function) `gui/bui_events.c:241` `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
- `drain_fetch_results` (function) `gui/bui_events.c:248` `void drain_fetch_results(browser_window *w)` -- Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are...
- `toggle_choice` (function) `gui/bui_events.c:295` `void toggle_choice(browser_window *w, const rd_block *ctl)`
- `submit_form_now` (function) `gui/bui_events.c:329` `void submit_form_now(browser_window *w, const rd_block *rep)`
- `toggle_reader` (function) `gui/bui_events.c:416` `void toggle_reader(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `reopen_closed_tab` (function) `gui/bui_events.c:427` `void reopen_closed_tab(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `open_site_panel` (function) `gui/bui_events.c:434` `void open_site_panel(browser_window *w)` -- ? "Distraction-free mode ON (boilerplate and author styles hidden)." : "Distraction-free mode OFF.", now_ms())...
- `menu_checked_bits` (function) `gui/bui_events.c:442` `static unsigned menu_checked_bits(const browser_window *w)` -- char u[BROWSER_URL_MAX]; if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u); else...
- `menu_activate` (function) `gui/bui_events.c:454` `void menu_activate(browser_window *w, int row, am_part part)` -- Runs a row of the application menu (spec/app_menu.md).
- `draw_menu` (function) `gui/bui_events.c:484` `static void draw_menu(cairo_t *cr, browser_window *w)` -- case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break; case AM_FIND:          fip_open_bar(w); break...
- `draw_toast` (function) `gui/bui_events.c:518` `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` -- Draws the transient status toast (a banner near the bottom of the window), * raised by bottom_offset so it stacks...
- `page_identity` (function) `gui/bui_events.c:544` `static chl_identity page_identity(const browser_window *w)` -- double bh = fe.height + 2.0 * UI_TOAST_PAD; double bw = te.width + 2.0 * UI_TOAST_PAD; double bx = 2.0 * UI_MARGIN...
- `site_panel_now` (function) `gui/bui_events.c:550` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` -- The site identity panel for the page on screen and where it sits (spec/site_panel.md). * Built from live state every...
- `draw_site_panel` (function) `gui/bui_events.c:570` `static void draw_site_panel(cairo_t *cr, browser_window *w)`
- `site_panel_act` (function) `gui/bui_events.c:578` `void site_panel_act(browser_window *w, sp_action a)` -- && he_make_line(host, line, sizeof line) == HE_OK; if (sp_build(&f, p) != SP_OK) return 0; chl_layout l =...
- `chrome_view_fill` (function) `gui/bui_events.c:585` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...` -- if (!w->site_panel_open) return; sp_panel p; sp_geom g; if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr...
- `paint_chrome` (function) `gui/bui_events.c:616` `static void paint_chrome(cairo_t *cr, browser_window *w)`
- `draw_omnibox` (function) `gui/bui_events.c:628` `static void draw_omnibox(cairo_t *cr, browser_window *w)` -- Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL bar, drawn as an overlay (on top...
- `draw_findbar` (function) `gui/bui_events.c:663` `static void draw_findbar(cairo_t *cr, browser_window *w)` -- double ry = top + UI_OMNI_ROW_H * (double)i; if (i == w->omni_sel) { set_rgb(cr, th->btn_hover_bg)...
- `paint` (function) `gui/bui_events.c:678` `static void paint(browser_window *w)`
- `redraw` (function) `gui/bui_events.c:783` `void redraw(browser_window *w)`
- `wm_base_ping` (function) `gui/bui_events.c:833` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/bui_events.c:839` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/bui_events.c:847` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `resizes` (function) `gui/bui_events.c:855` `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
- `wl_array_for_each` (function) `gui/bui_events.c:863` `wl_array_for_each(st, states)`
- `toplevel_close` (function) `gui/bui_events.c:869` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/bui_events.c:878` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`

## gui/bui_export.c
Depends on: `gui/bui_shared.h`
- `write_doc_pdf` (function) `gui/bui_export.c:26` `static long write_doc_pdf(browser_window *w, const char *path)` -- Writes the window's current laid-out document to a vector PDF at `path`, paginated to US Letter.
- `export_pdf` (function) `gui/bui_export.c:136` `void export_pdf(browser_window *w)`
- `ui_persisted_prefs` (function) `gui/bui_export.c:174` `int ui_persisted_prefs(prefs_state *out)`
- `ui_render_viewport_w` (function) `gui/bui_export.c:185` `int ui_render_viewport_w(void)`
- `first` (function) `gui/bui_export.c:189` `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
- `paint_png_inflow` (function) `gui/bui_export.c:191` `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): -1 = everything that is not...
- `paint_png_deferred` (function) `gui/bui_export.c:228` `static void paint_png_deferred(void *ctx, int root)`
- `paint_doc_surface` (function) `gui/bui_export.c:259` `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
- `write_doc_png` (function) `gui/bui_export.c:348` `static long write_doc_png(browser_window *w, const char *path)`
- `render_frame_surface` (function) `gui/bui_export.c:360` `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...` -- Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at * that width from the...
- `live_frame_view` (function) `gui/bui_export.c:409` `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...` -- The live frame document a freedom-frame: block names (NULL when none is loaded): its src * resolves against the top...
- `fill_frame_slot` (function) `gui/bui_export.c:423` `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
- `refresh_canvas_slots` (function) `gui/bui_export.c:452` `void refresh_canvas_slots(browser_window *w)`
- `ensure_image_slots` (function) `gui/bui_export.c:470` `static int ensure_image_slots(browser_window *w)` -- The document changed after the load that sized w->images: a script inserted an image, or a live frame was marked by...
- `ensure_bg_slots` (function) `gui/bui_export.c:500` `static void ensure_bg_slots(browser_window *w)` -- The same for CSS backgrounds: a class a script set can name an image nothing asked for yet.
- `image_fill` (function) `gui/bui_export.c:531` `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...` -- ui_bg_image *g = (ui_bg_image *)realloc(w->bg_images, (w->bg_image_count + 1) * sizeof *g); if (g == NULL) return...
- `frame_image_land` (function) `gui/bui_export.c:557` `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` -- if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue; bg[i].deferred = IMG_SETTLED; if (surf...
- `images_land` (function) `gui/bui_export.c:569` `void images_land(browser_window *w)` -- /* Keeps an image a frame of this page is waiting for.
- `refresh_frame_images` (function) `gui/bui_export.c:594` `void refresh_frame_images(browser_window *w)`
- `export_png` (function) `gui/bui_export.c:618` `void export_png(browser_window *w)`
- `caller` (function) `gui/bui_export.c:652` `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
- `ui_render_png` (function) `gui/bui_export.c:675` `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` -- Headless PNG export (no Wayland; see include/ui.h).
- `origin` (function) `gui/bui_export.c:731` `* top_url is the page origin (https or file://);`
- `render_doc_images` (function) `gui/bui_export.c:735` `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...` -- Headless PNG/PDF export WITH image decoding (see include/ui.h).
- `ui_render_png_images` (function) `gui/bui_export.c:768` `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_png_frames` (function) `gui/bui_export.c:774` `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_pdf_images` (function) `gui/bui_export.c:780` `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_dump_layout` (function) `gui/bui_export.c:795` `ui_status ui_dump_layout(const rd_doc *doc)` -- Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the...
- `in` (function) `gui/bui_export.c:817` `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`

## gui/bui_fetch.c
Depends on: `gui/bui_shared.h`
- `records` (function) `gui/bui_fetch.c:3` `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
- `fetch_job_free` (function) `gui/bui_fetch.c:19` `void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function) `gui/bui_fetch.c:44` `static int fetch_job_cancelled(void *ctx)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_thread` (function) `gui/bui_fetch.c:52` `static void *fetch_thread(void *arg)` -- Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the event loop.
- `nav_supersede` (function) `gui/bui_fetch.c:109` `void nav_supersede(browser_window *w)` -- Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its result is dropped)...
- `fetch_launch` (function) `gui/bui_fetch.c:117` `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...` -- Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
- `memo_surface_free` (function) `gui/bui_fetch.c:169` `void memo_surface_free(void *v)`
- `fetch_decode_image` (function) `gui/bui_fetch.c:170` `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
- `fetch_decode_image_now` (function) `gui/bui_fetch.c:207` `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
- `is_frame_href` (function) `gui/bui_fetch.c:266` `int is_frame_href(const char *href)` -- A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its "image" is a...
- `is_canvas_href` (function) `gui/bui_fetch.c:269` `int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function) `gui/bui_fetch.c:273` `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` -- A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no decode.
- `page_images` (function) `gui/bui_fetch.c:291` `static il_loader *page_images(browser_window *w)`
- `frame_image_ask` (function) `gui/bui_fetch.c:298` `static void frame_image_ask(browser_window *w, const char *href)` -- memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u)...
- `image_ask` (function) `gui/bui_fetch.c:311` `void image_ask(browser_window *w, const char *href, int *state)` -- Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.
- `load_images` (function) `gui/bui_fetch.c:324` `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
- `string` (function) `gui/bui_fetch.c:412` `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
- `toggle` (function) `gui/bui_fetch.c:474` `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
- `page_js_host_allowlisted` (function) `gui/bui_fetch.c:485` `int page_js_host_allowlisted(const browser_window *w)` -- Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host...
- `compute_page_js` (function) `gui/bui_fetch.c:491` `int compute_page_js(const browser_window *w)`
- `page_wc` (function) `gui/bui_fetch.c:506` `wc_caps page_wc(const browser_window *w)` -- The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, or the browser's own...
- `wc_derive` (function) `gui/bui_fetch.c:507` `return wc_derive((wc_input)`
- `seed_session_cookies` (function) `gui/bui_fetch.c:520` `void seed_session_cookies(tab *t, int trusted, const char *url)` -- Seeds document.cookie for the next load from the ephemeral network jar (trusted host * only); reset to none...
- `seed_local_storage` (function) `gui/bui_fetch.c:544` `void seed_local_storage(browser_window *w, tab *t, int trusted)` -- Seeds the next load's localStorage from the window's in-memory store (trusted host * only; cleared otherwise so a...
- `collect_local_storage` (function) `gui/bui_fetch.c:559` `void collect_local_storage(browser_window *w, const tab_page *page)` -- Takes the page's changed localStorage (already validated by the tab reader) into * the window's store.
- `foldback_session_cookies` (function) `gui/bui_fetch.c:569` `static void foldback_session_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network jar * one pair at a time, so JS-set...
- `live_close` (function) `gui/bui_fetch.c:584` `static void live_close(page_live *l)`
- `live_release` (function) `gui/bui_fetch.c:613` `void live_release(page_live *l)` -- iq_item_free(&l->input_now); fonts_drop(l->fonts); l->fonts = NULL; il_close(l->imgs); l->imgs = NULL...
- `close_page_worker` (function) `gui/bui_fetch.c:620` `void close_page_worker(browser_window *w)`
- `drop_repl_worker` (function) `gui/bui_fetch.c:625` `void drop_repl_worker(browser_window *w)`
- `gui_viewport_w` (function) `gui/bui_fetch.c:637` `int gui_viewport_w(const browser_window *w)` -- The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4...
- `schedule_js_tick` (function) `gui/bui_fetch.c:644` `void schedule_js_tick(browser_window *w, int next_ms)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_free` (function) `gui/bui_fetch.c:655` `static void gui_load_free(gui_load *g)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_new` (function) `gui/bui_fetch.c:667` `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` -- Spawns and configures the worker for `html` as the document of `top`. html stays the caller's * until the load ran.
- `window` (function) `gui/bui_fetch.c:677` `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
- `stage_thread` (function) `gui/bui_fetch.c:713` `static void *stage_thread(void *arg)` -- g->l.html_len = len; g->l.url = g->url; g->l.run_js = g->wc.js; g->l.reader = w->reader; /* The dark theme makes the...
- `stage_launch` (function) `gui/bui_fetch.c:721` `static int stage_launch(browser_window *w, fetch_job *j)`
- `fonts_drop` (function) `gui/bui_fetch.c:732` `void fonts_drop(pgl_fonts *f)`
- `fonts_sync` (function) `gui/bui_fetch.c:741` `void fonts_sync(browser_window *w)` -- } /* The page whose faces the text shaper holds: the registry is one per process, the pages are many. static const...
- `show_images` (function) `gui/bui_fetch.c:785` `void show_images(browser_window *w)` -- The document on screen ends here: its controls, images and JS realm.
- `ALIVE` (function) `gui/bui_fetch.c:888` `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
- `render_current_ex` (function) `gui/bui_fetch.c:916` `void render_current_ex(browser_window *w, int allow_js_nav)` -- Renders the cached source here and now.
- `post_preview` (function) `gui/bui_fetch.c:929` `static void post_preview(void *ctx, char *title, pv_view *view)` -- lands before the call returns. void render_current_ex(browser_window *w, int allow_js_nav) { if (w->cur_html ==...
- `render_current` (function) `gui/bui_fetch.c:979` `void render_current(browser_window *w)` -- Re-renders the page on screen from its cached source (a toggle changed what it may show).
- `show_busy` (function) `gui/bui_fetch.c:1012` `void show_busy(browser_window *w)` -- Marks a request in flight and paints a frame so the spinner appears at once.
- `show_fetch_error` (function) `gui/bui_fetch.c:1021` `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...` -- Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint...
- `identity_load` (function) `gui/bui_fetch.c:1088` `void identity_load(browser_window *w)` -- worker.

## gui/bui_flow.c
Depends on: `gui/bui_shared.h`
- `block` (function) `gui/bui_flow.c:3` `* style of a block (CSS 2.1 9.4.2, 10.8). */ #define _GNU_SOURCE #include "bui_shared.h" /* Places the words of text...`
- `ibx_advance` (function) `gui/bui_flow.c:33` `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` -- Advances the pen by the inter-word space `adv` before a word.
- `flow_text` (function) `gui/bui_flow.c:42` `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
- `line` (function) `gui/bui_flow.c:112` `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
- `input_inline_eligible` (function) `gui/bui_flow.c:348` `static int input_inline_eligible(const rd_block *b)` -- A native form control (no author box of its own -- one with a box goes through the box engine) is an inline-level...
- `input_inline_size` (function) `gui/bui_flow.c:362` `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,
                ...` -- The size of a native control in its line: the same widths draw_input_row paints * and the field height the row path...
- `replaced_inline_size` (function) `gui/bui_flow.c:384` `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
- `replaced_is_inline_level` (function) `gui/bui_flow.c:416` `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` -- True when a replaced block is INLINE-LEVEL content of the line already being built, rather than a block of its own.
- `inlines` (function) `gui/bui_flow.c:427` `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
- `place_inline_replaced` (function) `gui/bui_flow.c:464` `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...` -- Places an inline-level replaced element inside the open line as an atomic inline: it advances the pen like a word...
- `css_replaced_box` (function) `gui/bui_flow.c:549` `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...` -- The box an unavailable replaced element gets from its own CSS: a definite width plus an aspect-ratio (CSS Sizing 4...
- `emit_replaced_row` (function) `gui/bui_flow.c:594` `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
- `box` (function) `gui/bui_flow.c:640` `* declared intrinsic size reserves that box (broken-image parity);`
- `block_text_style` (function) `gui/bui_flow.c:707` `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...` -- The text style a block's text is drawn in: the UA style of its kind, the author colour (unless the theme is forced)...
- `flow_text_block` (function) `gui/bui_flow.c:718` `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`

## gui/bui_frame.c
Depends on: `gui/bui_shared.h`
- `publish_geometry` (function) `gui/bui_frame.c:57` `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...` -- Hands the window's final layout to a TRUSTED page's JS.
- `defer_root_z` (function) `gui/bui_frame.c:115` `static int defer_root_z(const rd_doc *doc, size_t root)` -- if (!bx->canvas_bg || bx->bg_rgb < 0 || bx->canvas_done) continue; double a = (bx->bg_alpha != PV_LEN_UNSET) ?
- `defer_root_before` (function) `gui/bui_frame.c:121` `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` -- cairo_paint(cr); cairo_restore(cr); bx->canvas_done = 1; return; } } /* The z-index a deferred root paints at (auto...
- `paint_positioned_layer` (function) `gui/bui_frame.c:154` `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
- `flow_box_of` (function) `gui/bui_frame.c:217` `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` -- size_t best = (size_t)-1; for (size_t q = 0; q < L->ndefer; ++q) { if (painted[q] || L->defer_root[q] != (int)q)...
- `flow_index_build` (function) `gui/bui_frame.c:231` `static void flow_index_build(screen_flow_ctx *c, void **blob)` -- Builds the frame index into c (spec/group_index.md); on any allocation failure the * index stays NULL and the passes...
- `flow_index_free` (function) `gui/bui_frame.c:295` `static void flow_index_free(void **blob)`
- `paint_screen_inflow` (function) `gui/bui_frame.c:304` `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): * -1 = everything that is not...
- `bui_pop_group_composite` (function) `gui/bui_frame.c:389` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `lazy_slot` (function) `gui/bui_frame.c:434` `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
- `once` (function) `gui/bui_frame.c:486` `* box the layout never placed loads at once (fail open);`
- `load_lazy_bg_images` (function) `gui/bui_frame.c:487` `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...` -- Fetches the deferred CSS background-images whose box is near the viewport (spec/lazy_load.md).
- `paint_screen_deferred` (function) `gui/bui_frame.c:519` `static void paint_screen_deferred(void *ctx, int root)`
- `gui_prof_now_ms` (function) `gui/bui_frame.c:524` `double gui_prof_now_ms(void)` -- if (twin != NULL) { slot->surface = cairo_surface_reference(twin->surface); slot->nat_w = twin->nat_w; slot->nat_h =...
- `gui_prof_log` (function) `gui/bui_frame.c:529` `void gui_prof_log(const char *what, double ms)`
- `layout_key_build` (function) `gui/bui_frame.c:540` `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...` -- Every input layout_doc + position_doc read, observed into k: the document and its serial, the sizes, the whole theme...
- `layout_diff` (function) `gui/bui_frame.c:584` `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` -- First difference between two layouts of the same inputs, or NULL when they are the same * geometry: the differential...
- `layout_for_frame` (function) `gui/bui_frame.c:624` `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...` -- Lays the document out for this frame and returns the layout to paint: the retained one when every observed input is...
- `layout_cache_free` (function) `gui/bui_frame.c:665` `void layout_cache_free(browser_window *w)` -- } rc_free(L); ++w->lc_gen; double prof_t0 = gui_prof_now_ms(); layout_doc(cr, w, content_w, L); double prof_t1 =...
- `frame_undo_restore` (function) `gui/bui_frame.c:675` `static void frame_undo_restore(rc_layout *L, frame_undo *u)`
- `paint_structured` (function) `gui/bui_frame.c:686` `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                       ...`

## gui/bui_freebug.c
Depends on: `gui/bui_shared.h`
- `fbw_split_y` (function) `gui/bui_freebug.c:11` `static double fbw_split_y(const freebug_window *fb)` -- bui_freebug — Freebug, the developer console in its own Wayland window (spec/freebug.md).  #define _GNU_SOURCE...
- `freebug_ensure_buffer` (function) `gui/bui_freebug.c:20` `static int freebug_ensure_buffer(freebug_window *fb)`
- `fbw_level_rgb` (function) `gui/bui_freebug.c:47` `static void fbw_level_rgb(int level, double *r, double *g, double *b)` -- struct wl_shm_pool *pool = wl_shm_create_pool(fb->owner->shm, fd, (int32_t)size); fb->buffer =...
- `con_count` (function) `gui/bui_freebug.c:59` `size_t con_count(const browser_window *w)` -- The console Freebug shows: the page's transcript, then its frames' (spec/frame_broker.md * section 7), one index space.
- `con_at` (function) `gui/bui_freebug.c:63` `const fb_entry *con_at(const browser_window *w, size_t i)`
- `con_overflow` (function) `gui/bui_freebug.c:68` `int con_overflow(const browser_window *w)`
- `fbw_console_lines` (function) `gui/bui_freebug.c:74` `static size_t fbw_console_lines(const browser_window *w, int filter)` -- return fb_buffer_count(&w->live.console) + fb_buffer_count(fh_console(w->live.frames)); } const fb_entry...
- `fbw_cell_w` (function) `gui/bui_freebug.c:86` `static double fbw_cell_w(cairo_t *cr)` -- /* Counts the visual lines the console occupies (entries split on '\n'). static size_t fbw_console_lines(const...
- `fbw_text_lines` (function) `gui/bui_freebug.c:92` `static size_t fbw_text_lines(const char *t)`
- `fbw_arg_hint` (function) `gui/bui_freebug.c:99` `static const char *fbw_arg_hint(int which)`
- `fbw_paint_tabs` (function) `gui/bui_freebug.c:110` `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` -- return n; } static const char *fbw_arg_hint(int which) { switch (which) { case FBP_HTML:   return "CSS selector...
- `fbw_paint_pane` (function) `gui/bui_freebug.c:143` `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` -- cairo_show_text(cr, fbp_tab_label(t)); } if (fb->tab == FBP_CONSOLE) { char flt[40]; snprintf(flt, sizeof flt...
- `freebug_paint` (function) `gui/bui_freebug.c:174` `static void freebug_paint(freebug_window *fb)`
- `freebug_redraw_fb` (function) `gui/bui_freebug.c:386` `static void freebug_redraw_fb(freebug_window *fb)`
- `freebug_redraw` (function) `gui/bui_freebug.c:395` `void freebug_redraw(browser_window *w)`
- `freebug_hide` (function) `gui/bui_freebug.c:399` `static void freebug_hide(browser_window *w)`
- `fbw_xdg_surface_configure` (function) `gui/bui_freebug.c:415` `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `fbw_toplevel_configure` (function) `gui/bui_freebug.c:423` `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
- `fbw_toplevel_close` (function) `gui/bui_freebug.c:432` `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
- `freebug_show` (function) `gui/bui_freebug.c:442` `void freebug_show(browser_window *w)`
- `freebug_toggle` (function) `gui/bui_freebug.c:472` `void freebug_toggle(browser_window *w)`
- `freebug_destroy` (function) `gui/bui_freebug.c:477` `void freebug_destroy(browser_window *w)`
- `freebug_owns_surface` (function) `gui/bui_freebug.c:486` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
- `freebug_is_open` (function) `gui/bui_freebug.c:490` `int freebug_is_open(const browser_window *w)`
- `freebug_repl_worker` (function) `gui/bui_freebug.c:497` `static tab *freebug_repl_worker(browser_window *w)` -- Returns the live page worker for the REPL, lazily (re)opening one bound to the active page's cache if none is kept...
- `sees` (function) `gui/bui_freebug.c:504` `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
- `freebug_pane_refresh` (function) `gui/bui_freebug.c:534` `static void freebug_pane_refresh(browser_window *w)` -- Runs the active panel's expression (fb_panes) in the page's REPL worker and stores the text it returns.
- `freebug_set_tab` (function) `gui/bui_freebug.c:571` `static void freebug_set_tab(browser_window *w, int which)` -- Activates `tab`: each tab keeps its own editor text and scroll, so switching back finds the * argument and position...
- `freebug_panes_invalidate` (function) `gui/bui_freebug.c:589` `void freebug_panes_invalidate(browser_window *w)` -- A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the * window shows one...
- `freebug_eval` (function) `gui/bui_freebug.c:596` `static void freebug_eval(browser_window *w)`
- `freebug_set_editor` (function) `gui/bui_freebug.c:639` `static void freebug_set_editor(freebug_window *fb, const char *s)` -- char out[1100]; int m = snprintf(out, sizeof out, "%s %.1000s", r.is_exception ? "x" : "=", r.value ? r.value...
- `freebug_complete` (function) `gui/bui_freebug.c:647` `static void freebug_complete(browser_window *w)` -- Tab in the console: completes the property path before the cursor.
- `freebug_handle_key` (function) `gui/bui_freebug.c:677` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
- `freebug_pointer_button` (function) `gui/bui_freebug.c:730` `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
- `freebug_pointer_motion` (function) `gui/bui_freebug.c:759` `void freebug_pointer_motion(browser_window *w)`
- `freebug_pointer_axis` (function) `gui/bui_freebug.c:781` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`

## gui/bui_hit.c
Depends on: `gui/bui_shared.h`
- `scrolling` (function) `gui/bui_hit.c:3` `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
- `box_node_at` (function) `gui/bui_hit.c:11` `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...`
- `hit_layout` (function) `gui/bui_hit.c:16` `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
- `hit_layout_done` (function) `gui/bui_hit.c:26` `void hit_layout_done(rc_layout *own, int owned)`
- `hit_scroll` (function) `gui/bui_hit.c:32` `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` -- The scroll the last frame was painted at: w->scroll clamped to the page, exactly as * paint_structured clamps it, so...
- `hit_layout_rows` (function) `gui/bui_hit.c:39` `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,
   ...` -- Text rows of one layout (the page flow or a positioned box's sub-layout) under * (px, py), with the same alignment...
- `hit_text_frags` (function) `gui/bui_hit.c:78` `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...` -- The text fragment under (px, py) in paint order, topmost first: positioned boxes with z >= 0 (their sub-layouts, a...
- `hit_href` (function) `gui/bui_hit.c:99` `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
- `link_at_point` (function) `gui/bui_hit.c:106` `const char *link_at_point(browser_window *w, double px, double py)`
- `box` (function) `gui/bui_hit.c:149` `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
- `video_at_point` (function) `gui/bui_hit.c:152` `const char *video_at_point(browser_window *w, double px, double py,
                             ...` -- The video a click at (px,py) plays, or NULL: a <video> row under the cursor, or a live frame box (an embedded...
- `resolve_box_cursor` (function) `gui/bui_hit.c:200` `static int resolve_box_cursor(const rd_doc *doc, int block_id)` -- First non-unset author `cursor` on block_id's box or an ancestor (nearest wins, like the rest of the box-decoration...
- `box_pointer_events_none` (function) `gui/bui_hit.c:214` `static int box_pointer_events_none(const rd_doc *doc, int block_id)` -- True when author `pointer-events: none` removes block_id's content from hit-testing (2026-07-10): the nearest box in...
- `fragment` (function) `gui/bui_hit.c:226` `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
- `hit_cursor` (function) `gui/bui_hit.c:230` `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` -- Returns the resolved author `cursor` (css_cursor) at (px, py), or CSS_CUR_UNSET when outside content / no box sets one.
- `cursor_at_point` (function) `gui/bui_hit.c:235` `int cursor_at_point(browser_window *w, double px, double py)`
- `node_at_point` (function) `gui/bui_hit.c:272` `dom_node_id node_at_point(browser_window *w, double px, double py)`
- `Firefox` (function) `gui/bui_hit.c:280` `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
- `hit_node` (function) `gui/bui_hit.c:299` `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
- `frag_at_point` (function) `gui/bui_hit.c:308` `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
- `box_rects` (function) `gui/bui_hit.c:341` `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...` -- Collects the placed boxes of one layout (flow boxes, then positioned ones with their own * sub-layouts) as bh_rects...
- `frame_node_at` (function) `gui/bui_hit.c:379` `static dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
          ...`
- `frame_row_hit` (function) `gui/bui_hit.c:413` `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...` -- frag_hit fh = { DOM_NODE_NONE, -1 }; const rd_block *ctl = input_in_layout(mcr, &fw, &L, lx, ly, 0.0, left...
- `frame_box_above` (function) `gui/bui_hit.c:443` `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` -- Whether the frame in box `fbox` paints above box `occ` that covers it: their order inside the stacking context they...
- `frame_target_at` (function) `gui/bui_hit.c:465` `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` -- Same walk as hit_text_frags: the positioned layer top-down (an absolutely positioned * challenge overlay is an...
- `frames_after_input` (function) `gui/bui_hit.c:503` `void frames_after_input(browser_window *w)` -- After a worker call into a frame: its timers may be armed (hCaptcha: setTimeout(send, 1)), its * posts are queued...
- `frame_press` (function) `gui/bui_hit.c:510` `int frame_press(browser_window *w, double px, double py)`
- `frame_capture_move` (function) `gui/bui_hit.c:536` `int frame_capture_move(browser_window *w, double px, double py)` -- A move while a frame holds the pointer: frame-local, to the pressed node (it bubbles to the * document and window...
- `frame_hover` (function) `gui/bui_hit.c:550` `void frame_hover(browser_window *w, double px, double py)` -- The pointer over a frame without a press (spec/frame_broker.md 9): pointerover/mouseover and pointerout/mouseout...
- `frame_capture_release` (function) `gui/bui_hit.c:578` `int frame_capture_release(browser_window *w, double px, double py)` -- The release ends the capture: pointerup/mouseup, then a click when the pointer did not travel * (a drag is not a click).
- `SRQ_SMOOTH` (function) `gui/bui_hit.c:594` `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
- `started` (function) `gui/bui_hit.c:644` `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
- `scroll_to_fragment` (function) `gui/bui_hit.c:677` `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
- `url_fragment` (function) `gui/bui_hit.c:683` `const char *url_fragment(const char *url)` -- } if (scroll_apply_request(w, &later, later_h, 1)) moved = 1; } free(later_h); tab_anchor_free(&a); if (!moved &&...
- `scroll_to_url_fragment_inner` (function) `gui/bui_hit.c:702` `static void scroll_to_url_fragment_inner(browser_window *w)`
- `frag_hold_check` (function) `gui/bui_hit.c:740` `void frag_hold_check(browser_window *w)` -- Called after every frame: re-applies a held fragment when the document height moved * under it, drops the hold once...
- `navigate_fragment_ex` (function) `gui/bui_hit.c:764` `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` -- Same-document fragment navigation (spec/anchor.md 3): the entry being left keeps its * scroll, a new entry is pushed...
- `navigate_fragment` (function) `gui/bui_hit.c:790` `void navigate_fragment(browser_window *w, const char *fragment)`

## gui/bui_items.c
Depends on: `gui/bui_shared.h`
- `run_is_content` (function) `gui/bui_items.c:37` `static int run_is_content(const rd_block *bk)` -- Whether a run is real content, as opposed to the empty or whitespace-only placeholder a decorated box with nothing...
- `item_root_box_pass` (function) `gui/bui_items.c:47` `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
- `them` (function) `gui/bui_items.c:100` `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
- `item_root_box` (function) `gui/bui_items.c:121` `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` -- Root box of a flex/grid item, bounded by the container box page_view stamped on the item's runs (pv_run.cont_box_id).
- `itself` (function) `gui/bui_items.c:129` `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
- `box_edge_px` (function) `gui/bui_items.c:140` `double box_edge_px(int wpx)` -- Maps a css_align_kw (align-items/align-self) to the box_tree cross-axis alignment it drives.
- `rc_box_copy_decoration` (function) `gui/bui_items.c:160` `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` -- Copies a box def's paint-time decoration (borders, radius, shadow, outline, background, gradient, background-image...
- `box_is_strict_descendant` (function) `gui/bui_items.c:242` `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` -- True iff box `id` is a STRICT descendant of `anc` in the box tree (or anc < 0, * which means "no container box"...
- `nested_wrap_outer` (function) `gui/bui_items.c:265` `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...` -- The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex item's own box and the nested...
- `alone` (function) `gui/bui_items.c:284` `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
- `block_space_px` (function) `gui/bui_items.c:300` `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- The advance of one collapsed word space in the font of block `b`: what separates two inline-level atoms written with...
- `item_sides_at_level` (function) `gui/bui_items.c:317` `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...` -- item_sides for one item of container `cid`, plus the word space that precedes an atom of a MIXED anonymous...
- `item_sides_at_level_raw` (function) `gui/bui_items.c:336` `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...` -- The sides proper.
- `container_box_of` (function) `gui/bui_items.c:388` `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
- `table` (function) `gui/bui_items.c:410` `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
- `container` (function) `gui/bui_items.c:420` `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
- `row` (function) `gui/bui_items.c:465` `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
- `empty_atom_outer_w` (function) `gui/bui_items.c:501` `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` -- Outer width of a run that is an EMPTY inline-block with a declared width (an icon * atom), 0 otherwise -- the same...
- `sized_block_content_w` (function) `gui/bui_items.c:520` `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `inside` (function) `gui/bui_items.c:542` `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
- `measure_item_w_ex` (function) `gui/bui_items.c:561` `double measure_item_w_ex(cairo_t *cr, const browser_window *w,
                                co...` -- inline_root: -2 = the measure does not spend inline boxes' padding/border (the callers add it through...
- `width` (function) `gui/bui_items.c:619` `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
- `measure_item_w_at` (function) `gui/bui_items.c:663` `double measure_item_w_at(cairo_t *cr, const browser_window *w,
                                co...`
- `lines_at` (function) `gui/bui_items.c:671` `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...` -- Lines block b takes when flowed alone at width W (scratch layout, the real * flow_text_block -- so the count cannot...
- `balanced_wrap_width` (function) `gui/bui_items.c:684` `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
- `item_inner_inset_ex` (function) `gui/bui_items.c:705` `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,
            ...` -- The horizontal padding+border of the boxes that sit INSIDE a flex/grid item, between its text and the item's own...
- `item_inner_inset` (function) `gui/bui_items.c:736` `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
- `measure_item_content_w` (function) `gui/bui_items.c:746` `double measure_item_content_w(cairo_t *cr, const browser_window *w,
                             ...`
- `run_width_cap` (function) `gui/bui_items.c:766` `double run_width_cap(const rd_block *b, double avail_w)` -- The used width cap of a run / a box: the tighter of its `width` and its * `max-width`, each its own...
- `def_width_cap` (function) `gui/bui_items.c:770` `double def_width_cap(const pv_box_def *d, double avail_w)`
- `def_declared_width` (function) `gui/bui_items.c:776` `double def_declared_width(const pv_box_def *d, double avail_w)` -- A DECLARED width (not a max-width alone), clamped by max-width: what an item's * flex base size is when the author...
- `cont_gap_px` (function) `gui/bui_items.c:785` `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- The column gap of a container in px.
- `item_declared_basis` (function) `gui/bui_items.c:792` `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
- `nested_cont_basis` (function) `gui/bui_items.c:806` `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
- `layout` (function) `gui/bui_items.c:874` `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
- `flex_item_basis` (function) `gui/bui_items.c:888` `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
- `flex_item_min_main` (function) `gui/bui_items.c:939` `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...
- `text_atom_continues_line` (function) `gui/bui_items.c:980` `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
- `item_at_level` (function) `gui/bui_items.c:1005` `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- Item index of run `bk` at container level `cid`: the run's own cont_item when it sits directly in cid, otherwise the...
- `child_cont_at_level` (function) `gui/bui_items.c:1020` `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.
- `cont_in_view` (function) `gui/bui_items.c:1039` `int cont_in_view(const rd_doc *doc, int cid)` -- Whether container cid belongs to the layout being built: always on the page; in a Stage-2f sub-view only when its...
- `root_cont_of` (function) `gui/bui_items.c:1053` `int root_cont_of(const rd_doc *doc, int cid)`
- `box_under` (function) `gui/bui_items.c:1064` `int box_under(const rd_doc *doc, int child, int anc)` -- return 0; } int root_cont_of(const rd_doc *doc, int cid) { int c = cid; for (int guard = 0; c >= 0 && guard <...
- `root_cont_in` (function) `gui/bui_items.c:1081` `int root_cont_in(const rd_doc *doc, int cid, int float_box)` -- root_cont_of, but never climbing OUT of the float founder whose box is float_box: a container laid out inside a...

## gui/bui_keys.c
Depends on: `gui/bui_shared.h`
- `control` (function) `gui/bui_keys.c:3` `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
- `mime_is_text` (function) `gui/bui_keys.c:16` `static int mime_is_text(const char *mime)` -- bui_keys — clipboard (wl_data_device), keyboard input through xkbcommon and the find bar control...
- `data_offer_source_actions` (function) `gui/bui_keys.c:34` `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_offer_action` (function) `gui/bui_keys.c:37` `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_device_data_offer` (function) `gui/bui_keys.c:47` `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...` -- } static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a) { (void)d; (void)o; (void)a; }...
- `data_device_selection` (function) `gui/bui_keys.c:59` `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...` -- The clipboard selection changed.
- `data_device_enter` (function) `gui/bui_keys.c:78` `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...` -- wl_data_offer_destroy(w->selection_offer); if (offer == NULL) { w->selection_offer = NULL...
- `data_device_leave` (function) `gui/bui_keys.c:83` `static void data_device_leave(void *d, struct wl_data_device *dev)`
- `data_device_motion` (function) `gui/bui_keys.c:84` `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
- `data_device_drop` (function) `gui/bui_keys.c:88` `static void data_device_drop(void *d, struct wl_data_device *dev)`
- `data_source_cancelled` (function) `gui/bui_keys.c:99` `static void data_source_cancelled(void *data, struct wl_data_source *src)` -- wl_fixed_t x, wl_fixed_t y) { (void)d; (void)dev; (void)t; (void)x; (void)y; } static void data_device_drop(void *d...
- `data_source_send` (function) `gui/bui_keys.c:105` `static void data_source_send(void *data, struct wl_data_source *src,
                            ...` -- .enter = data_device_enter, .leave = data_device_leave, .motion = data_device_motion, .drop = data_device_drop...
- `data_source_target` (function) `gui/bui_keys.c:118` `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
- `freebug_copy_console` (function) `gui/bui_keys.c:130` `void freebug_copy_console(browser_window *w)` -- Formats the entire Freebug console buffer and places it on the Wayland clipboard, so the user can paste the...
- `loop` (function) `gui/bui_keys.c:189` `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
- `insert_pasted_text` (function) `gui/bui_keys.c:198` `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` -- Inserts pasted bytes into whichever text target currently has focus (page input, User-Agent box, or the URL bar).
- `clipboard_copy` (function) `gui/bui_keys.c:262` `static void clipboard_copy(browser_window *w)` -- Ctrl+C: copy the focused field's text (or, with nothing focused, the page address) * to the clipboard by owning a...
- `keyboard_keymap` (function) `gui/bui_keys.c:310` `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
- `keyboard_enter` (function) `gui/bui_keys.c:331` `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
- `keyboard_leave` (function) `gui/bui_keys.c:338` `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
- `key_sym_to_js_key` (function) `gui/bui_keys.c:346` `static const char *key_sym_to_js_key(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS event.key string.
- `key_sym_to_keycode` (function) `gui/bui_keys.c:372` `static int key_sym_to_keycode(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS keyCode number.
- `dispatch_js_event` (function) `gui/bui_keys.c:393` `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...` -- case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return 9; case XKB_KEY_Left: return 37; case XKB_KEY_Right: return 39; case...
- `dispatch_mouse_event` (function) `gui/bui_keys.c:411` `void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                               ...` -- iq_item it; iq_item_init(&it, IQ_EVENT, (int)node_id); snprintf(it.type, sizeof it.type, "%s", event_type); if (key...
- `fip_focus` (function) `gui/bui_keys.c:428` `static void fip_focus(browser_window *w)`
- `fip_open_bar` (function) `gui/bui_keys.c:437` `void fip_open_bar(browser_window *w)` -- input_post(w, &it); } /* --- Find bar control (spec/find_text.md) --- static void fip_focus(browser_window *w) {...
- `fip_close_bar` (function) `gui/bui_keys.c:448` `void fip_close_bar(browser_window *w)`
- `fip_step` (function) `gui/bui_keys.c:459` `static void fip_step(browser_window *w, int dir)` -- redraw(w); } void fip_close_bar(browser_window *w) { if (!w->fip_open) return; w->fip_open = 0; w->fip_focused = 0...
- `fip_edited` (function) `gui/bui_keys.c:468` `static void fip_edited(browser_window *w)` -- fip_clear_hits(w); redraw(w); } /* Enter / F3 (dir > 0) and Shift+Enter / Shift+F3 (dir < 0). static void...
- `fip_type` (function) `gui/bui_keys.c:474` `static void fip_type(browser_window *w, const char *s, size_t n)`
- `fip_key` (function) `gui/bui_keys.c:485` `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...` -- redraw(w); } static void fip_type(browser_window *w, const char *s, size_t n) { if (w->fip_selected) {...
- `fip_click` (function) `gui/bui_keys.c:518` `int fip_click(browser_window *w, double x, double y)` -- case XKB_KEY_End:   w->fip_selected = 0; tf_end(&w->fip_field);      redraw(w); return 1; default: break; } if (ctrl...
- `fip_hot_at` (function) `gui/bui_keys.c:533` `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
- `page_key_default` (function) `gui/bui_keys.c:541` `void page_key_default(browser_window *w, xkb_keysym_t sym)` -- case CHL_FIND_CLOSE: fip_close_bar(w); return 1; case CHL_FIND_BAR:   return 1; } return 1; } chl_find_part...
- `handle_key_press` (function) `gui/bui_keys.c:586` `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...` -- Performs the effect of a single key press.
- `key_is_repeatable` (function) `gui/bui_keys.c:1002` `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` -- Keys whose held-down auto-repeat is safe and useful: text editing, cursor motion and scrolling.
- `key_repeat_arm` (function) `gui/bui_keys.c:1018` `static void key_repeat_arm(browser_window *w, uint32_t key)` -- Arms the repeat timer for key: first fire after repeat_delay ms, then every * 1/repeat_rate s.
- `key_repeat_stop` (function) `gui/bui_keys.c:1031` `static void key_repeat_stop(browser_window *w)` -- 1/repeat_rate s.
- `key_repeat_fire` (function) `gui/bui_keys.c:1042` `void key_repeat_fire(browser_window *w)` -- Re-fires the currently held key.
- `keyboard_key` (function) `gui/bui_keys.c:1056` `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
- `keyboard_modifiers` (function) `gui/bui_keys.c:1096` `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
- `keyboard_repeat_info` (function) `gui/bui_keys.c:1105` `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`

## gui/bui_layout.h
Depends on: `gui/bui_window.h`
Imported by: `gui/bui_shared.h`
- `smaller` (function) `gui/bui_layout.h:143` `* size when the content is smaller (height) or wider (min-width);`
- `it` (function) `gui/bui_layout.h:525` `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`


Next: [API_p3.md](API_p3.md)
