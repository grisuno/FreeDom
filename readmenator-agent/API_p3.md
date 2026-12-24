# API (page 3 of 28)
Previous: [API_p2.md](API_p2.md)

## gui/bui_export.c
Depends on: `gui/bui_shared.h`
- `write_doc_pdf` (function) `gui/bui_export.c:26` `static long write_doc_pdf(browser_window *w, const char *path)` -- Writes the window's current laid-out document to a vector PDF at `path`, paginated to US Letter.
- `export_pdf` (function) `gui/bui_export.c:142` `void export_pdf(browser_window *w)`
- `ui_persisted_prefs` (function) `gui/bui_export.c:180` `int ui_persisted_prefs(prefs_state *out)`
- `ui_render_viewport_w` (function) `gui/bui_export.c:191` `int ui_render_viewport_w(void)`
- `first` (function) `gui/bui_export.c:195` `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
- `paint_png_inflow` (function) `gui/bui_export.c:197` `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): -1 = everything that is not...
- `paint_png_deferred` (function) `gui/bui_export.c:241` `static void paint_png_deferred(void *ctx, int root)`
- `paint_doc_layout` (function) `gui/bui_export.c:273` `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
 ...` -- double cw = page_w - 2.0 * png_margin - ((w->doc != NULL) ?
- `paint_doc_surface` (function) `gui/bui_export.c:306` `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
- `write_doc_png` (function) `gui/bui_export.c:362` `static long write_doc_png(browser_window *w, const char *path)`
- `render_frame_surface` (function) `gui/bui_export.c:374` `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...` -- Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at * that width from the...
- `live_frame_view` (function) `gui/bui_export.c:429` `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...` -- The live frame document a freedom-frame: block names (NULL when none is loaded): its src * resolves against the top...
- `frame_view_size` (function) `gui/bui_export.c:445` `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` -- The viewport of the live frame in block b: the box it was last painted in, or the size it * declares before that.
- `blit_frame_box` (function) `gui/bui_export.c:456` `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` -- Blits a live frame over its box dw x dh; a box of another size than its picture asks for a new * one at that size on...
- `fill_frame_slot` (function) `gui/bui_export.c:473` `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
- `refresh_canvas_slots` (function) `gui/bui_export.c:501` `void refresh_canvas_slots(browser_window *w)`
- `ensure_image_slots` (function) `gui/bui_export.c:519` `static int ensure_image_slots(browser_window *w)` -- The document changed after the load that sized w->images: a script inserted an image, or a live frame was marked by...
- `ensure_bg_slots` (function) `gui/bui_export.c:549` `static void ensure_bg_slots(browser_window *w)` -- The same for CSS backgrounds: a class a script set can name an image nothing asked for yet.
- `image_fill` (function) `gui/bui_export.c:580` `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...` -- ui_bg_image *g = (ui_bg_image *)realloc(w->bg_images, (w->bg_image_count + 1) * sizeof *g); if (g == NULL) return...
- `frame_image_land` (function) `gui/bui_export.c:606` `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` -- if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue; bg[i].deferred = IMG_SETTLED; if (surf...
- `images_land` (function) `gui/bui_export.c:618` `void images_land(browser_window *w)` -- /* Keeps an image a frame of this page is waiting for.
- `repaint_frames_of` (function) `gui/bui_export.c:645` `void repaint_frames_of(browser_window *w, const void *engine)` -- tab_ctx *c = &w->tab_slots[i]; if (i == w->active_tab || c->live.imgs == NULL || il_uid(c->live.imgs) != r->uid)...
- `refresh_frame_images` (function) `gui/bui_export.c:658` `void refresh_frame_images(browser_window *w)`
- `export_png` (function) `gui/bui_export.c:675` `void export_png(browser_window *w)`
- `caller` (function) `gui/bui_export.c:709` `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
- `ui_render_png` (function) `gui/bui_export.c:732` `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` -- Headless PNG export (no Wayland; see include/ui.h).
- `origin` (function) `gui/bui_export.c:788` `* top_url is the page origin (https or file://);`
- `render_doc_images` (function) `gui/bui_export.c:792` `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...` -- Headless PNG/PDF export WITH image decoding (see include/ui.h).
- `ui_render_png_images` (function) `gui/bui_export.c:825` `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_png_frames` (function) `gui/bui_export.c:831` `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_pdf_images` (function) `gui/bui_export.c:837` `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `print_layout` (function) `gui/bui_export.c:853` `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` -- Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the...
- `in` (function) `gui/bui_export.c:858` `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
- `ui_dump_layout` (function) `gui/bui_export.c:898` `ui_status ui_dump_layout(const rd_doc *doc)`

## gui/bui_ext.c
Depends on: `gui/bui_shared.h`, `include/ext_persist.h`
- `storage_restore` (function) `gui/bui_ext.c:16` `static void storage_restore(browser_window *w, size_t i)` -- storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b).
- `ext_storage_flush` (function) `gui/bui_ext.c:30` `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
- `ext_bg_start` (function) `gui/bui_ext.c:48` `void ext_bg_start(browser_window *w)`
- `ext_bg_stop` (function) `gui/bui_ext.c:84` `void ext_bg_stop(browser_window *w)`
- `inject_answer` (function) `gui/bui_ext.c:101` `static void inject_answer(browser_window *w, xj_done *d)` -- ext_icons_free(w); xh_group_free(w->xhosts); w->xhosts = NULL; free(w->xmr); w->xmr = NULL; xj_free(w->xinj)...
- `inject_gone` (function) `gui/bui_ext.c:111` `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` -- static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len); /* A finished...
- `ext_inject_drop` (function) `gui/bui_ext.c:162` `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)` -- Delivery (win_drain): the tab may have navigated since the call was checked.
- `ext_inject_lost` (function) `gui/bui_ext.c:171` `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` -- Delivery (win_drain): the tab may have navigated since the call was checked.
- `trace` (function) `gui/bui_ext.c:179` `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)` -- if (ext >= 0 && ext <= 0xffff && xa_may_inject(w->xapi, (uint16_t)ext, uid)) return 0; ext_inject_lost(w, uid, d...
- `post_own_pages` (function) `gui/bui_ext.c:185` `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)` -- void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len) { uint64_t id = 0; if (d == NULL ||...
- `ext_tabs_sync` (function) `gui/bui_ext.c:200` `void ext_tabs_sync(browser_window *w)` -- The window's tabs as the extensions see them, and what changed since the last look as events *...
- `ext_action_clicked` (function) `gui/bui_ext.c:234` `void ext_action_clicked(browser_window *w, size_t ext)`
- `ext_menu_clicked` (function) `gui/bui_ext.c:243` `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)`
- `is_tabs_call` (function) `gui/bui_ext.c:256` `static int is_tabs_call(const char *d, size_t len)` -- void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c) { if (w->xapi == NULL || ext >...
- `tab_action` (function) `gui/bui_ext.c:281` `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` -- tabs.reload/update/create/remove, runtime.openOptionsPage (spec/ext_pages.md 8): queued for the loop, never run...
- `deliver` (function) `gui/bui_ext.c:375` `static void deliver(browser_window *w, xm_delivery *d)` -- Hands one delivery to its end: a window through the cross-window queue (it may be parked or a * frame), a background...
- `notices` (function) `gui/bui_ext.c:389` `static void notices(browser_window *w, const xm_req *g, size_t n)`
- `ext_route_page` (function) `gui/bui_ext.c:396` `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
- `ext_from_bg` (function) `gui/bui_ext.c:423` `void ext_from_bg(browser_window *w)`
- `ext_grant_active` (function) `gui/bui_ext.c:445` `void ext_grant_active(browser_window *w, size_t ext)`
- `ext_window_gone` (function) `gui/bui_ext.c:452` `void ext_window_gone(browser_window *w, uint32_t uid)`

## gui/bui_fade.c
Depends on: `gui/bui_shared.h`
- `box_alpha_now` (function) `gui/bui_fade.c:11` `double box_alpha_now(const pv_box_def *def)` -- bui_fade -- the compositing groups the window's painter opens (spec/compositor.md "Grupos abiertos").
- `doc_blends` (function) `gui/bui_fade.c:22` `static int doc_blends(browser_window *w)` -- Whether any box of the document blends with what is behind it: then a stacking context has to * stay a group, or the...
- `box_filters` (function) `gui/bui_fade.c:33` `static int box_filters(const pv_box_def *def)`
- `bui_group_begin` (function) `gui/bui_fade.c:43` `int bui_group_begin(cairo_t *cr, browser_window *w, int bid)` -- Opens the group the stacking context `def` composes in, only if composing it as a unit can change a pixel: painted...
- `bui_group_end` (function) `gui/bui_fade.c:54` `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,
                  ...`
- `fade_chain` (function) `gui/bui_fade.c:65` `static double fade_chain(browser_window *w, int box, int stop)` -- The product of the opacities of `box` and the boxes around it, up to `stop` (excluded; -1 = the root), without those...
- `fade_open` (function) `gui/bui_fade.c:82` `static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)`
- `flow_group_open` (function) `gui/bui_fade.c:91` `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)` -- box = d->parent_id; } return alpha; } static int fade_open(cairo_t *cr, browser_window *w, int box, int stop...
- `flow_group_open_self` (function) `gui/bui_fade.c:97` `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)` -- f->mark = w->nfade_open; f->alpha = fade_chain(w, box, stop); if (f->alpha <= 0.0) { w->nfade_open = f->mark; return...
- `flow_root_open` (function) `gui/bui_fade.c:104` `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)` -- The group of a whole deferred subtree (bt_defer_roots; root < 0: none).
- `flow_row_open` (function) `gui/bui_fade.c:114` `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, ...` -- For a row at ry of `box`: its own box counts, unless it is the picture's, whose effects are * repl_fx_begin's.
- `flow_group_close` (function) `gui/bui_fade.c:129` `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)`
- `flow_row_close` (function) `gui/bui_fade.c:136` `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)`

## gui/bui_fetch.c
Depends on: `gui/bui_shared.h`
- `records` (function) `gui/bui_fetch.c:3` `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
- `fetch_job_free` (function) `gui/bui_fetch.c:19` `void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function) `gui/bui_fetch.c:49` `static int fetch_job_cancelled(void *ctx)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_job_phase` (function) `gui/bui_fetch.c:55` `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_thread` (function) `gui/bui_fetch.c:63` `static void *fetch_thread(void *arg)` -- Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the event loop.
- `nav_supersede` (function) `gui/bui_fetch.c:188` `void nav_supersede(browser_window *w)` -- Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its result is dropped)...
- `launch` (function) `gui/bui_fetch.c:196` `static int launch(browser_window *w, const char *url, const sf_config *cfg,
                     ...` -- Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
- `fetch_launch` (function) `gui/bui_fetch.c:267` `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
- `save_url_as` (function) `gui/bui_fetch.c:273` `void save_url_as(browser_window *w, const char *url)`
- `addon_launch` (function) `gui/bui_fetch.c:284` `nt_token *addon_launch(browser_window *w, const char *url)`
- `memo_surface_free` (function) `gui/bui_fetch.c:295` `void memo_surface_free(void *v)`
- `fetch_decode_image` (function) `gui/bui_fetch.c:296` `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
- `fetch_decode_image_now` (function) `gui/bui_fetch.c:333` `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
- `is_frame_href` (function) `gui/bui_fetch.c:392` `int is_frame_href(const char *href)` -- A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its "image" is a...
- `is_canvas_href` (function) `gui/bui_fetch.c:395` `int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function) `gui/bui_fetch.c:399` `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` -- A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no decode.
- `page_images` (function) `gui/bui_fetch.c:417` `static il_loader *page_images(browser_window *w)`
- `frame_image_ask` (function) `gui/bui_fetch.c:424` `static void frame_image_ask(browser_window *w, const char *href)` -- memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u)...
- `image_ask` (function) `gui/bui_fetch.c:437` `void image_ask(browser_window *w, const char *href, int *state)` -- Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.
- `load_images` (function) `gui/bui_fetch.c:451` `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
- `string` (function) `gui/bui_fetch.c:539` `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
- `toggle` (function) `gui/bui_fetch.c:602` `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
- `page_js_host_allowlisted` (function) `gui/bui_fetch.c:613` `int page_js_host_allowlisted(const browser_window *w)` -- Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host...
- `compute_page_js` (function) `gui/bui_fetch.c:619` `int compute_page_js(const browser_window *w)`
- `page_wc` (function) `gui/bui_fetch.c:633` `wc_caps page_wc(const browser_window *w)` -- The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, * or an extension's own page.
- `wc_derive` (function) `gui/bui_fetch.c:634` `return wc_derive((wc_input)`
- `ext_page_index` (function) `gui/bui_fetch.c:646` `size_t ext_page_index(const browser_window *w, const char *url)`
- `gui_seed_extensions` (function) `gui/bui_fetch.c:652` `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)`
- `seed_local_storage` (function) `gui/bui_fetch.c:674` `void seed_local_storage(browser_window *w, tab *t, int trusted)` -- Seeds the next load's localStorage from the window's in-memory store (trusted host * only; cleared otherwise so a...
- `collect_local_storage` (function) `gui/bui_fetch.c:689` `void collect_local_storage(browser_window *w, const tab_page *page)` -- Takes the page's changed localStorage (already validated by the tab reader) into * the window's store.
- `live_close` (function) `gui/bui_fetch.c:697` `static void live_close(page_live *l)`
- `live_release` (function) `gui/bui_fetch.c:730` `void live_release(page_live *l)` -- l->imgs = NULL; l->imgs_pending = 0; gui_net_ctx_retire(l->net_ctx);   /* in-flight requests never touch the window...
- `close_page_worker` (function) `gui/bui_fetch.c:737` `void close_page_worker(browser_window *w)`
- `drop_repl_worker` (function) `gui/bui_fetch.c:743` `void drop_repl_worker(browser_window *w)`
- `gui_viewport_w` (function) `gui/bui_fetch.c:755` `int gui_viewport_w(const browser_window *w)` -- The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4...
- `schedule_js_tick` (function) `gui/bui_fetch.c:769` `void schedule_js_tick(browser_window *w, int next_ms)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_free` (function) `gui/bui_fetch.c:780` `void gui_load_free(gui_load *g)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_new` (function) `gui/bui_fetch.c:794` `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)` -- Spawns and configures the worker for `html` as the document of `top`. html stays the caller's * until the load ran.
- `window` (function) `gui/bui_fetch.c:807` `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
- `stage_thread` (function) `gui/bui_fetch.c:849` `static void *stage_thread(void *arg)` -- g->l.html_len = len; g->l.url = g->url; g->l.run_js = g->wc.js; g->l.reader = w->reader; /* The dark theme makes the...
- `stage_launch` (function) `gui/bui_fetch.c:862` `static int stage_launch(browser_window *w, fetch_job *j)`
- `panel_launch` (function) `gui/bui_fetch.c:870` `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...`
- `fonts_drop` (function) `gui/bui_fetch.c:898` `void fonts_drop(pgl_fonts *f)`
- `fonts_sync` (function) `gui/bui_fetch.c:907` `void fonts_sync(browser_window *w)` -- } /* The page whose faces the text shaper holds: the registry is one per process, the pages are many. static const...
- `show_images` (function) `gui/bui_fetch.c:952` `void show_images(browser_window *w)` -- The document on screen ends here: its controls, images and JS realm.
- `ALIVE` (function) `gui/bui_fetch.c:1043` `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
- `render_current_ex` (function) `gui/bui_fetch.c:1073` `void render_current_ex(browser_window *w, int allow_js_nav)` -- Renders the cached source here and now.
- `post_preview` (function) `gui/bui_fetch.c:1086` `static void post_preview(void *ctx, char *title, pv_view *view)` -- lands before the call returns. void render_current_ex(browser_window *w, int allow_js_nav) { if (w->cur_html ==...
- `render_current` (function) `gui/bui_fetch.c:1137` `void render_current(browser_window *w)` -- Re-renders the page on screen from its cached source (a toggle changed what it may show).
- `show_busy` (function) `gui/bui_fetch.c:1170` `void show_busy(browser_window *w)` -- Marks a request in flight and paints a frame so the spinner appears at once.
- `show_fetch_error` (function) `gui/bui_fetch.c:1179` `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...` -- Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint...
- `identity_load` (function) `gui/bui_fetch.c:1246` `void identity_load(browser_window *w)` -- worker.

## gui/bui_field.c
Depends on: `gui/bui_shared.h`, `include/inner_scroll.h`, `include/utf8_step.h`
- `field_state_free` (function) `gui/bui_field.c:23` `void field_state_free(ui_input_state *st)`
- `field_states_free` (function) `gui/bui_field.c:31` `void field_states_free(ui_input_state *st, size_t n)`
- `field_focused` (function) `gui/bui_field.c:36` `ui_input_state *field_focused(const browser_window *w)`
- `fit` (function) `gui/bui_field.c:43` `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)` -- } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i < n; ++i)...
- `next_row` (function) `gui/bui_field.c:66` `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)` -- while (hi - lo > 1) {                       /* t[0, lo) fits, t[0, hi) does not size_t mid = lo + (hi - lo) / 2u...
- `break_rows` (function) `gui/bui_field.c:80` `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)` -- static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw) { const char *nl = memchr(t...
- `em_of` (function) `gui/bui_field.c:100` `static double em_of(cairo_t *cr)`
- `rows_ready` (function) `gui/bui_field.c:106` `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)`
- `row_of` (function) `gui/bui_field.c:117` `static size_t row_of(const ui_input_state *st, size_t pos)`
- `row_end` (function) `gui/bui_field.c:128` `static size_t row_end(const ui_input_state *st, size_t i)` -- return st->rows != NULL; } static size_t row_of(const ui_input_state *st, size_t pos) { size_t lo = 0, hi =...
- `byte_at` (function) `gui/bui_field.c:136` `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)` -- else hi = mid; } return lo; } /* The end of row i as the caret sees it: before its newline, or before the space it...
- `mask_of` (function) `gui/bui_field.c:146` `static char *mask_of(const char *t, size_t len)` -- return e > st->rows[i] && (t[e - 1] == '\n' || t[e - 1] == ' ') ? e - 1 : e; } /* The byte of t[0, n) nearest to x....
- `mask_pos` (function) `gui/bui_field.c:156` `static size_t mask_pos(const char *t, size_t len, size_t pos)`
- `unmask_pos` (function) `gui/bui_field.c:162` `static size_t unmask_pos(const char *t, size_t len, size_t shown)`
- `set_text_color` (function) `gui/bui_field.c:176` `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)` -- Text colour with its alpha (7-bit transparency in the top byte): `color: transparent` paints * nothing (Brave Search...
- `set_placeholder_color` (function) `gui/bui_field.c:182` `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...` -- Text colour with its alpha (7-bit transparency in the top byte): `color: transparent` paints * nothing (Brave Search...
- `paint_selection` (function) `gui/bui_field.c:189` `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...`
- `paint_caret` (function) `gui/bui_field.c:196` `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...`
- `in_view` (function) `gui/bui_field.c:204` `static double in_view(double scroll, double at, double size, double view, double total)` -- ui_rgb c = w->theme.select_bg; cairo_set_source_rgba(cr, c.r, c.g, c.b, FLD_SEL_ALPHA); cairo_rectangle(cr, x0, y...
- `paint_area` (function) `gui/bui_field.c:211` `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
- `paint_line` (function) `gui/bui_field.c:248` `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
- `paint_placeholder` (function) `gui/bui_field.c:275` `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...`
- `field_paint` (function) `gui/bui_field.c:297` `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...` -- else if (slack > 0.0 && b->text_align == CSS_ALIGN_RIGHT) x += slack; draw_slice(cr, x, f->y + f->asc, b->text...
- `pos_under` (function) `gui/bui_field.c:321` `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)` -- if (focused && b->input_type == PV_IN_TEXTAREA) paint_caret(cr, w, b, f.x, f.y, f.lh); } if (tf_len(&st->field) > 0...
- `utf16_units` (function) `gui/bui_field.c:346` `static int utf16_units(const char *s, size_t n)` -- } } else if (st->blk->input_type == PV_IN_PASSWORD) { char *m = mask_of(t, len); if (m != NULL) pos = unmask_pos(t...
- `tell` (function) `gui/bui_field.c:357` `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)` -- Tells the page of a key in a field the window edits, with the caret it left; edited: with the * text too.
- `edited` (function) `gui/bui_field.c:368` `static void edited(browser_window *w, ui_input_state *st, const char *what)` -- Tells the page of a key in a field the window edits, with the caret it left; edited: with the * text too.
- `field_paste` (function) `gui/bui_field.c:374` `int field_paste(browser_window *w, const char *text, size_t len)`
- `field_selected` (function) `gui/bui_field.c:383` `char *field_selected(const browser_window *w)`
- `field_cut` (function) `gui/bui_field.c:390` `void field_cut(browser_window *w)`
- `field_select_all` (function) `gui/bui_field.c:401` `void field_select_all(browser_window *w)`
- `vertical` (function) `gui/bui_field.c:410` `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)` -- edited(w, st, "Cut"); } free(t); } void field_select_all(browser_window *w) { ui_input_state *st = field_focused(w)...
- `row_edge` (function) `gui/bui_field.c:431` `static void row_edge(ui_input_state *st, int dir, int extend)` -- if (st->goal < 0.0) st->goal = measure_slice(cr, t + st->rows[i], cur - st->rows[i]); long to = (long)i + lines; if...
- `field_key` (function) `gui/bui_field.c:440` `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
- `pick` (function) `gui/bui_field.c:500` `static void pick(tf_field *f, int unit, size_t pos)` -- break; default: if (ctrl || n <= 0 || (unsigned char)utf8[0] < 0x20 || utf8[0] == 0x7f) return 0; if (!locked) for...
- `drag_to` (function) `gui/bui_field.c:508` `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)` -- if (name != NULL) tell(w, st, name, key_sym_to_keycode(sym), f->gen != gen); redraw(w); return 1; } /* Selects the...
- `field_press` (function) `gui/bui_field.c:519` `void field_press(browser_window *w, double x, double y, int shift)`
- `field_motion` (function) `gui/bui_field.c:547` `int field_motion(browser_window *w, double x, double y)`
- `field_release` (function) `gui/bui_field.c:557` `void field_release(browser_window *w)`
- `field_wheel` (function) `gui/bui_field.c:563` `int field_wheel(browser_window *w, double x, double y, double dy)`

## gui/bui_files.c
Depends on: `gui/bui_shared.h`, `include/form.h`, `include/page_view.h`
- `files_forget` (function) `gui/bui_files.c:21` `void files_forget(ui_input_state *st)`
- `files_move` (function) `gui/bui_files.c:30` `void files_move(ui_input_state *to, ui_input_state *from)`
- `state_of` (function) `gui/bui_files.c:40` `static ui_input_state *state_of(browser_window *w, dom_node_id node, const rd_block *b)`
- `keep` (function) `gui/bui_files.c:49` `static void keep(ui_input_state *st, char **paths, size_t n)`
- `page_picked` (function) `gui/bui_files.c:61` `static void page_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` -- } static void keep(ui_input_state *st, char **paths, size_t n) { char l[FPK_LABEL_MAX]; files_forget(st); st->files...
- `window_picked` (function) `gui/bui_files.c:78` `static void window_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` -- tab *t = mine ? w->live.tab_worker : fh_window_tab(w->live.frames, who->uid); if (t == NULL) return; ui_input_state...
- `open_panel` (function) `gui/bui_files.c:84` `static void open_panel(browser_window *w, int many, const char *accept, picker_done done, uint32_...`
- `files_press` (function) `gui/bui_files.c:89` `void files_press(browser_window *w, const rd_block *b)`
- `files_from_page` (function) `gui/bui_files.c:96` `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page)`
- `files_form_multipart` (function) `gui/bui_files.c:118` `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len)`
- `button_w` (function) `gui/bui_files.c:160` `static double button_w(cairo_t *cr)`
- `files_width` (function) `gui/bui_files.c:162` `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail)`
- `files_paint` (function) `gui/bui_files.c:170` `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double wi...`

## gui/bui_flow.c
Depends on: `gui/bui_shared.h`
- `atom_line_edge` (function) `gui/bui_flow.c:20` `static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge)` -- The right edge of an inline-block of declared width that opens at the pen, or `edge` when none does: * text that...
- `produced` (function) `gui/bui_flow.c:32` `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
- `ibx_advance` (function) `gui/bui_flow.c:53` `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` -- Advances the pen by the inter-word space `adv` before a word.
- `closing_side` (function) `gui/bui_flow.c:63` `static double closing_side(const rc_state *s, int block_id)` -- Advances the pen by the inter-word space `adv` before a word.
- `tail_word_start` (function) `gui/bui_flow.c:71` `static size_t tail_word_start(const rc_layout *L, const rc_state *s)` -- Index of the first fragment of the word the open line ends with: fragments that touch, with no space * between them...
- `fit_piece` (function) `gui/bui_flow.c:92` `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...` -- The longest piece of the word w that ends at a wrap opportunity (spec/line_break.md) and fits in budget, *width...
- `split_tail` (function) `gui/bui_flow.c:116` `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)` -- Cuts the word that ends the open line at the last wrap opportunity inside its first fragment: what * goes before it...
- `flow_piece` (function) `gui/bui_flow.c:134` `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...` -- rc_frag *a = &L->frags[c], *b = &L->frags[c + 1]; cairo_save(cr); content_font_ex(cr, a->font_size, a->bold...
- `tab_columns` (function) `gui/bui_flow.c:154` `static int tab_columns(const rc_ext *x)`
- `shown_bytes` (function) `gui/bui_flow.c:161` `static size_t shown_bytes(char c, int tab_n, size_t *col)` -- Columns the character c takes: a tab reaches the next stop (CSS Text 3 4.2), counted from the * start of the run....
- `map_tab_frags` (function) `gui/bui_flow.c:171` `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)` -- The fragments from `first` on that show the tab-expanded copy of text remember which bytes of text * they are: a...
- `flow_text` (function) `gui/bui_flow.c:190` `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
- `line` (function) `gui/bui_flow.c:258` `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
- `nothing` (function) `gui/bui_flow.c:510` `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...`
- `svg_auto_height` (function) `gui/bui_flow.c:553` `static int svg_auto_height(const rd_block *b)` -- `height: auto` of an <svg>: the viewBox ratio derives it (-1 leaves that to svg_display_size), and * without one it...
- `svg_pct_height` (function) `gui/bui_flow.c:566` `int svg_pct_height(const rd_doc *doc, const rd_block *b)` -- The px height of an <svg> whose `height` is a percentage (PV_SVG_H_IS_PCT), against the content height of the...
- `svg_display_size` (function) `gui/bui_flow.c:588` `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` -- The size an inline <svg> takes in a column of avail_w px: a percentage width IS the used width (CSS 2.1 10.3.2) and...
- `input_inline_eligible` (function) `gui/bui_flow.c:606` `static int input_inline_eligible(const rd_block *b)` -- A native form control (no author box of its own -- one with a box goes through the box engine) is an inline-level...
- `bare_tick` (function) `gui/bui_flow.c:619` `static int bare_tick(const rd_block *b)` -- (hidden, the submit proxy of a <button>) never are. static int input_inline_eligible(const rd_block *b) { if...
- `control_height` (function) `gui/bui_flow.c:624` `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...`
- `input_inline_size` (function) `gui/bui_flow.c:637` `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` -- The size of a native control in its line: the same widths draw_input_row paints * and the field height the row path...
- `replaced_inline_size` (function) `gui/bui_flow.c:652` `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
- `replaced_is_inline_level` (function) `gui/bui_flow.c:683` `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` -- True when a replaced block is INLINE-LEVEL content of the line already being built, rather than a block of its own.
- `line_mate_box` (function) `gui/bui_flow.c:692` `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` -- The box a line-opening replaced element shares with the run that follows it on the line: the mate's, or the one...
- `run_in_atom` (function) `gui/bui_flow.c:705` `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` -- after the field, not around it). *align gets the line's text-align. int line_mate_box(const rd_doc *doc, const...
- `inlines` (function) `gui/bui_flow.c:733` `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
- `line_mate_of` (function) `gui/bui_flow.c:752` `static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end)`
- `place_inline_replaced` (function) `gui/bui_flow.c:788` `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
           ...` -- Places an inline-level replaced element inside the open line as an atomic inline: it advances the pen like a word...
- `css_replaced_box` (function) `gui/bui_flow.c:897` `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...` -- The box an unavailable replaced element gets from its own CSS: a definite width plus an aspect-ratio (CSS Sizing 4...
- `emit_replaced_row_at` (function) `gui/bui_flow.c:942` `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
             ...`
- `time` (function) `gui/bui_flow.c:979` `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);`
- `box` (function) `gui/bui_flow.c:996` `* declared intrinsic size reserves that box (broken-image parity);`
- `lone_strut` (function) `gui/bui_flow.c:1048` `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double *above, double *...` -- The strut of the line a lone inline picture sits on (CSS 2.1 10.8.1): how far its block's font and * line-height...
- `emit_replaced_row` (function) `gui/bui_flow.c:1066` `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      r...` -- Lays a replaced element out as a row of its own.
- `block_text_style` (function) `gui/bui_flow.c:1092` `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
           ...` -- The text style a block's text is drawn in: the UA style of its kind, the author colour (unless the theme is forced)...
- `hang_marker` (function) `gui/bui_flow.c:1105` `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...` -- The marker of an outside list item: a fragment ending where the item's first line starts, that the inline * boxes...
- `run_inline_opacity` (function) `gui/bui_flow.c:1131` `static int run_inline_opacity(const rd_doc *doc, const rd_block *b)` -- The opacity an inline element without a box puts on a run.
- `flow_text_block` (function) `gui/bui_flow.c:1138` `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                        ...`

## gui/bui_frame.c
Depends on: `gui/bui_shared.h`
- `geom_map_range` (function) `gui/bui_frame.c:23` `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m)` -- A getBoundingClientRect is the box AFTER its transforms and its ancestors' (CSSOM View 6.1): the rects added from...
- `geom_flow_range` (function) `gui/bui_frame.c:45` `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...` -- The flow transforms around box `id` up to the subtree's anchor, on what was added from `first` on.
- `geom_add_row` (function) `gui/bui_frame.c:53` `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...` -- The flow transforms around box `id` up to the subtree's anchor, on what was added from `first` on.
- `geom_add_layout` (function) `gui/bui_frame.c:95` `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
           ...` -- The rows and boxes of one layout (the page's or an out-of-flow subtree's own), shifted to document coordinates.
- `geom_from_layout` (function) `gui/bui_frame.c:122` `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                 ...` -- One rect per element from a final layout, in document coordinates (spec/js_geom.md): every text fragment under its...
- `publish_geometry` (function) `gui/bui_frame.c:153` `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...` -- Hands the window's final layout to a TRUSTED page's JS.
- `defer_root_z` (function) `gui/bui_frame.c:217` `static int defer_root_z(const rd_doc *doc, const rc_layout *L, size_t root)` -- if (!bx->canvas_bg || bx->bg_rgb < 0 || bx->canvas_done) continue; double a = (bx->bg_alpha != PV_LEN_UNSET) ?
- `root_at_cmp` (function) `gui/bui_frame.c:224` `static int root_at_cmp(const void *pa, const void *pb)`
- `pass_close_clips` (function) `gui/bui_frame.c:248` `static void pass_close_clips(positioned_pass *p)`
- `pass_paint_one` (function) `gui/bui_frame.c:301` `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)`
- `pass_next_root` (function) `gui/bui_frame.c:314` `static size_t pass_next_root(const positioned_pass *p)` -- static void pass_paint_one(positioned_pass *p, const bt_positioned *pb) { if (p->w->nsub_defer > 0) {...
- `pass_sort_roots` (function) `gui/bui_frame.c:320` `static void pass_sort_roots(positioned_pass *p)` -- Paint order is settled once: looking for the least root before every positioned box was * quadratic, on every frame.
- `pass_paint_root` (function) `gui/bui_frame.c:336` `static void pass_paint_root(positioned_pass *p, size_t root)` -- p->root_done = (char *)calloc(L->ndefer, 1); p->roots = (root_at *)calloc(L->ndefer, sizeof *p->roots); if...
- `paint_positioned_layer` (function) `gui/bui_frame.c:348` `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                 ...`
- `flow_box_of` (function) `gui/bui_frame.c:397` `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` -- pass_paint_one(&p, pb); } pass_close_clips(&p); flush_sub_defer(&p, NULL); for (size_t root; (root =...
- `flow_index_build` (function) `gui/bui_frame.c:411` `static void flow_index_build(screen_flow_ctx *c, void **blob)` -- Builds the frame index into c (spec/group_index.md); on any allocation failure the * index stays NULL and the passes...
- `flow_index_free` (function) `gui/bui_frame.c:475` `static void flow_index_free(void **blob)`
- `paint_screen_inflow` (function) `gui/bui_frame.c:484` `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): * -1 = everything that is not...
- `bui_group_end` (function) `gui/bui_frame.c:555` `bui_group_end(cr, w, group, bx, left, origin,
                                    &(bui_mask_ctx)`
- `height` (function) `gui/bui_frame.c:572` `* and a declared height (including 0px);`
- `lazy_slot` (function) `gui/bui_frame.c:609` `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
- `once` (function) `gui/bui_frame.c:661` `* box the layout never placed loads at once (fail open);`
- `load_lazy_bg_images` (function) `gui/bui_frame.c:662` `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...` -- Fetches the deferred CSS background-images whose box is near the viewport (spec/lazy_load.md).
- `paint_screen_deferred` (function) `gui/bui_frame.c:694` `static void paint_screen_deferred(void *ctx, int root)`
- `gui_prof_now_ms` (function) `gui/bui_frame.c:699` `double gui_prof_now_ms(void)` -- if (twin != NULL) { slot->surface = cairo_surface_reference(twin->surface); slot->nat_w = twin->nat_w; slot->nat_h =...
- `gui_prof_log` (function) `gui/bui_frame.c:704` `void gui_prof_log(const char *what, double ms)`
- `layout_key_build` (function) `gui/bui_frame.c:715` `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...` -- Every input layout_doc + position_doc read, observed into k: the document and its serial, the sizes, the whole theme...
- `same_y` (function) `gui/bui_frame.c:762` `static int same_y(double a, double b)` -- First difference between two layouts of the same inputs, or NULL when they are the same * geometry: the differential...
- `layout_diff` (function) `gui/bui_frame.c:764` `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
- `layout_for_frame` (function) `gui/bui_frame.c:804` `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                   ...` -- Lays the document out for this frame and returns the layout to paint: the retained one when every observed input is...
- `layout_cache_free` (function) `gui/bui_frame.c:850` `void layout_cache_free(browser_window *w)` -- rc_free(L); ++w->lc_gen; double prof_t0 = gui_prof_now_ms(); layout_doc(cr, w, content_w, L); double prof_t1 =...
- `paint_structured` (function) `gui/bui_frame.c:860` `void paint_structured(cairo_t *cr, browser_window *w, double content_top,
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
- `freebug_owns_surface` (function) `gui/bui_freebug.c:487` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
- `freebug_is_open` (function) `gui/bui_freebug.c:491` `int freebug_is_open(const browser_window *w)`
- `freebug_repl_worker` (function) `gui/bui_freebug.c:498` `static tab *freebug_repl_worker(browser_window *w)` -- Returns the live page worker for the REPL, lazily (re)opening one bound to the active page's cache if none is kept...
- `sees` (function) `gui/bui_freebug.c:505` `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
- `freebug_pane_refresh` (function) `gui/bui_freebug.c:537` `static void freebug_pane_refresh(browser_window *w)` -- Runs the active panel's expression (fb_panes) in the page's REPL worker and stores the text it returns.
- `freebug_set_tab` (function) `gui/bui_freebug.c:574` `static void freebug_set_tab(browser_window *w, int which)` -- Activates `tab`: each tab keeps its own editor text and scroll, so switching back finds the * argument and position...
- `freebug_panes_invalidate` (function) `gui/bui_freebug.c:592` `void freebug_panes_invalidate(browser_window *w)` -- A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the * window shows one...
- `freebug_eval` (function) `gui/bui_freebug.c:599` `static void freebug_eval(browser_window *w)`
- `freebug_set_editor` (function) `gui/bui_freebug.c:642` `static void freebug_set_editor(freebug_window *fb, const char *s)` -- char out[1100]; int m = snprintf(out, sizeof out, "%s %.1000s", r.is_exception ? "x" : "=", r.value ? r.value...
- `freebug_complete` (function) `gui/bui_freebug.c:650` `static void freebug_complete(browser_window *w)` -- Tab in the console: completes the property path before the cursor.
- `freebug_handle_key` (function) `gui/bui_freebug.c:680` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const...`
- `freebug_pointer_button` (function) `gui/bui_freebug.c:733` `void freebug_pointer_button(browser_window *w, uint32_t serial,
                                 ...`
- `freebug_pointer_motion` (function) `gui/bui_freebug.c:762` `void freebug_pointer_motion(browser_window *w)`
- `freebug_pointer_axis` (function) `gui/bui_freebug.c:784` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`

## gui/bui_grow.c
Depends on: `gui/bui_shared.h`
- `grow_reserve` (function) `gui/bui_grow.c:8` `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)`
- `grow_record` (function) `gui/bui_grow.c:20` `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)`
- `shift_content` (function) `gui/bui_grow.c:32` `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)`
- `shift_item` (function) `gui/bui_grow.c:39` `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)`
- `record_of` (function) `gui/bui_grow.c:45` `static rc_grow_cont *record_of(rc_layout *L, int cont_id)` -- static void shift_content(rc_layout *L, const rc_grow_item *it, double dy) { for (size_t r = it->row0; r < it->row0...
- `grow_container` (function) `gui/bui_grow.c:51` `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)`
- `item_resize` (function) `gui/bui_grow.c:87` `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)` -- shift_item(L, it, extra / 2.0); } else if (it->align == BT_ALIGN_END) { shift_item(L, it, extra); } else if...
- `least_h` (function) `gui/bui_grow.c:100` `static double least_h(const rc_grow_item *it)`
- `fit_column` (function) `gui/bui_grow.c:104` `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
- `fit_row` (function) `gui/bui_grow.c:135` `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)`
- `fit_container` (function) `gui/bui_grow.c:152` `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)`

## gui/bui_hit.c
Depends on: `gui/bui_shared.h`
- `scrolling` (function) `gui/bui_hit.c:3` `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...`
- `hit_layout` (function) `gui/bui_hit.c:16` `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                   ...`
- `hit_layout_done` (function) `gui/bui_hit.c:26` `void hit_layout_done(rc_layout *own, int owned)`
- `hit_scroll` (function) `gui/bui_hit.c:32` `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` -- The scroll the last frame was painted at: w->scroll clamped to the page, exactly as * paint_structured clamps it, so...
- `hit_layout_rows` (function) `gui/bui_hit.c:41` `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,
   ...` -- Text rows of one layout (the page flow or a positioned box's sub-layout) under (px, py), with the same alignment and...
- `row_picture_rect` (function) `gui/bui_hit.c:74` `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,
  ...` -- if (moved == FLOW_NOT_RENDERED) continue; if (moved == FLOW_MOVED && cairo_matrix_invert(&fm) ==...
- `box_paints_surface` (function) `gui/bui_hit.c:86` `static int box_paints_surface(const pv_box_def *d)`
- `surface_at` (function) `gui/bui_hit.c:91` `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...` -- int pending; if (r->blk == NULL) return 0; if (r->kind == RC_IMAGE) return !is_frame_href(r->blk->href) &&...
- `paint_level` (function) `gui/bui_hit.c:106` `static long paint_level(const rd_doc *doc, int id, int other)` -- Paint level of box id among the boxes beside `other` (CSS 2.1 App E): 0 in flow, above it for a * positioned one by...
- `hit_layout_pictures` (function) `gui/bui_hit.c:123` `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...` -- The pictures of one layout under the point, asked after its text: rows of their own and the * ones that flow in a...
- `hit_layout_content` (function) `gui/bui_hit.c:159` `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py,
...` -- } if (b == NULL || b->node_id == DOM_NODE_NONE || box_pointer_events_none(w->doc, b->block_id) || (root >= 0 &&...
- `sublayout_occludes` (function) `gui/bui_hit.c:169` `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy,
...` -- The boxes of a positioned box's own layout do the same: a card in a transparent full-page wrapper hides the page's...
- `walk_frags` (function) `gui/bui_hit.c:191` `static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,
        ...` -- The text fragment under (px, py) in paint order, topmost first: positioned boxes with z >= 0 (their sub-layouts, a...
- `box_rect_at` (function) `gui/bui_hit.c:219` `static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py, double origin, double...`
- `hit_text_frags` (function) `gui/bui_hit.c:250` `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
- `hit_href` (function) `gui/bui_hit.c:257` `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
- `link_at_point` (function) `gui/bui_hit.c:264` `const char *link_at_point(browser_window *w, double px, double py)`
- `hit_image` (function) `gui/bui_hit.c:292` `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)`
- `image_at_point` (function) `gui/bui_hit.c:298` `const rd_block *image_at_point(browser_window *w, double px, double py)`
- `box` (function) `gui/bui_hit.c:332` `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...`
- `video_at_point` (function) `gui/bui_hit.c:335` `const char *video_at_point(browser_window *w, double px, double py,
                             ...` -- The video a click at (px,py) plays, or NULL: a <video> row under the cursor, or a live frame box (an embedded...
- `resolve_box_cursor` (function) `gui/bui_hit.c:384` `static int resolve_box_cursor(const rd_doc *doc, int block_id)` -- First non-unset author `cursor` on block_id's box or an ancestor (nearest wins, like the rest of the box-decoration...
- `box_pointer_events_none` (function) `gui/bui_hit.c:398` `static int box_pointer_events_none(const rd_doc *doc, int block_id)` -- True when author `pointer-events: none` removes block_id's content from hit-testing (2026-07-10): the nearest box in...
- `fragment` (function) `gui/bui_hit.c:410` `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...`
- `hit_cursor` (function) `gui/bui_hit.c:414` `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` -- Returns the resolved author `cursor` (css_cursor) at (px, py), or CSS_CUR_UNSET when outside content / no box sets one.
- `cursor_at_point` (function) `gui/bui_hit.c:419` `int cursor_at_point(browser_window *w, double px, double py)`
- `node_at_point` (function) `gui/bui_hit.c:456` `dom_node_id node_at_point(browser_window *w, double px, double py)`
- `Firefox` (function) `gui/bui_hit.c:464` `* on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_...`
- `hit_node` (function) `gui/bui_hit.c:483` `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
- `frag_at_point` (function) `gui/bui_hit.c:492` `dom_node_id frag_at_point(browser_window *w, double px, double py,
                              ...`
- `rect_through` (function) `gui/bui_hit.c:526` `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)` -- Collects the placed boxes of one layout (flow boxes, then positioned ones with their own * sub-layouts) as bh_rects...
- `box_rects` (function) `gui/bui_hit.c:542` `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...` -- xf: the transform the painter puts on the whole of L (the sub-layout of positioned box `anchor`, -1 * for the page)...
- `box_node_at` (function) `gui/bui_hit.c:613` `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...`
- `box_at_point` (function) `gui/bui_hit.c:619` `int box_at_point(browser_window *w, double px, double py)` -- } const bh_rect *hit = bh_pick_rect(r, n, px, py, parent, (parent != NULL) ? nbox : 0); if (hit != NULL) none =...
- `doc_hit_at` (function) `gui/bui_hit.c:629` `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
   ...`
- `frame_node_at` (function) `gui/bui_hit.c:648` `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
                 ...`
- `frame_row_hit` (function) `gui/bui_hit.c:679` `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...` -- rc_layout L; layout_doc(mcr, &fw, content_w, &L); position_doc(mcr, &fw, content_w, (double)bh, &L); doc_hit at...
- `frame_box_above` (function) `gui/bui_hit.c:707` `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` -- Whether the frame in box `fbox` paints above box `occ` that covers it: their order inside the stacking context they...
- `frame_target_at` (function) `gui/bui_hit.c:729` `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` -- Same walk as hit_text_frags: the positioned layer top-down (an absolutely positioned * challenge overlay is an...
- `frames_after_input` (function) `gui/bui_hit.c:769` `void frames_after_input(browser_window *w)` -- After a worker call into a frame: its timers may be armed (hCaptcha: setTimeout(send, 1)), its * posts are queued...
- `frame_press` (function) `gui/bui_hit.c:776` `int frame_press(browser_window *w, double px, double py)`
- `frame_capture_move` (function) `gui/bui_hit.c:803` `int frame_capture_move(browser_window *w, double px, double py)` -- A move while a frame holds the pointer: frame-local, to the pressed node (it bubbles to the * document and window...
- `frame_hover` (function) `gui/bui_hit.c:817` `void frame_hover(browser_window *w, double px, double py)` -- The pointer over a frame without a press (spec/frame_broker.md 9): pointerover/mouseover and pointerout/mouseout...
- `frame_capture_release` (function) `gui/bui_hit.c:845` `int frame_capture_release(browser_window *w, double px, double py)` -- The release ends the capture: pointerup/mouseup, then a click when the pointer did not travel * (a drag is not a click).
- `SRQ_SMOOTH` (function) `gui/bui_hit.c:862` `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
- `started` (function) `gui/bui_hit.c:914` `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
- `scroll_to_fragment` (function) `gui/bui_hit.c:947` `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
- `url_fragment` (function) `gui/bui_hit.c:953` `const char *url_fragment(const char *url)` -- } if (scroll_apply_request(w, &later, later_h, 1)) moved = 1; } free(later_h); tab_anchor_free(&a); if (!moved &&...
- `scroll_to_url_fragment_inner` (function) `gui/bui_hit.c:972` `static void scroll_to_url_fragment_inner(browser_window *w)`
- `frag_hold_check` (function) `gui/bui_hit.c:1010` `void frag_hold_check(browser_window *w)` -- Called after every frame: re-applies a held fragment when the document height moved * under it, drops the hold once...
- `navigate_fragment_ex` (function) `gui/bui_hit.c:1034` `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` -- Same-document fragment navigation (spec/anchor.md 3): the entry being left keeps its * scroll, a new entry is pushed...
- `navigate_fragment` (function) `gui/bui_hit.c:1060` `void navigate_fragment(browser_window *w, const char *fragment)`

## gui/bui_iscroll.c
Depends on: `gui/bui_shared.h`
- `iscroll_container` (function) `gui/bui_iscroll.c:14` `int iscroll_container(const pv_box_def *d)` -- bui_iscroll — scroll containers inside the page (spec/inner_scroll.md): their offset moves what they hold in the...
- `iscroll_out_of_view` (function) `gui/bui_iscroll.c:20` `int iscroll_out_of_view(const rc_view *v, double top, double h)`
- `iscroll_misses` (function) `gui/bui_iscroll.c:24` `int iscroll_misses(const rc_view *v, double y)`
- `carried` (function) `gui/bui_iscroll.c:39` `static double carried(const apply_ctx *a, int bid, int self, rc_view *view)` -- The containers that scroll box `bid` (itself too with `self`): how far they move it, and the part * of the page they...
- `page_layout_at` (function) `gui/bui_iscroll.c:57` `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy)` -- for (int i = 0; i < n; ++i) { if (chain[i] < 0 || (size_t)chain[i] >= a->n || !a->of[chain[i]].on) continue; if...
- `page_layout_count` (function) `gui/bui_iscroll.c:67` `size_t page_layout_count(const rc_layout *L)`
- `gather` (function) `gui/bui_iscroll.c:70` `static int gather(const browser_window *w, rc_layout *L, apply_ctx *a, int *any)` -- /* Every layout of the page: its own (i = 0) and the ones of its out-of-flow boxes. rc_layout...
- `shift` (function) `gui/bui_iscroll.c:91` `static void shift(const apply_ctx *a, rc_layout *L)`
- `view_in` (function) `gui/bui_iscroll.c:108` `static void view_in(rc_view *v, const apply_ctx *a, int bid, int self, double dy)`
- `limit_views` (function) `gui/bui_iscroll.c:115` `static void limit_views(const apply_ctx *a, rc_layout *L)`
- `iscroll_apply` (function) `gui/bui_iscroll.c:143` `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh)` -- } for (size_t i = 0; i < page_layout_count(L); ++i) { int anchor; double dy; rc_layout *S = page_layout_at(L, i...
- `iscroll_views` (function) `gui/bui_iscroll.c:154` `void iscroll_views(const browser_window *w, rc_layout *L)`
- `scroller_box` (function) `gui/bui_iscroll.c:164` `static const rc_box *scroller_box(rc_layout *L, int bid, double *dy)` -- free(a.of); return moved; } void iscroll_views(const browser_window *w, rc_layout *L) { apply_ctx a = { w->doc...
- `scroller_around` (function) `gui/bui_iscroll.c:175` `static const rc_box *scroller_around(const browser_window *w, rc_layout *L, int bid, double delta...` -- } /* The box of container `bid`, in page coordinates. static const rc_box *scroller_box(rc_layout *L, int bid...
- `iscroll_by` (function) `gui/bui_iscroll.c:189` `int iscroll_by(browser_window *w, double px, double py, double delta, int animate)`
- `iscroll_move` (function) `gui/bui_iscroll.c:206` `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta)`
- `iscroll_step` (function) `gui/bui_iscroll.c:214` `void iscroll_step(browser_window *w)`
- `iscroll_page` (function) `gui/bui_iscroll.c:219` `void iscroll_page(browser_window *w)`
- `iscroll_settle` (function) `gui/bui_iscroll.c:226` `void iscroll_settle(browser_window *w, const rc_layout *L)`
- `iscroll_request` (function) `gui/bui_iscroll.c:244` `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n)`
- `names` (function) `gui/bui_iscroll.c:255` `static int names(const dom_node_id *h, size_t n, dom_node_id node)`
- `box_of_nodes` (function) `gui/bui_iscroll.c:261` `static int box_of_nodes(const browser_window *w, rc_layout *L, const dom_node_id *h, size_t n)` -- for (size_t i = 0; i < n; ++i) { dom_node_id node = pairs[2 * i]; if (sms_active(&w->iscroll_anim) &&...
- `iscroll_reveal` (function) `gui/bui_iscroll.c:274` `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,
     ...`
- `thumb_rect` (function) `gui/bui_iscroll.c:296` `static int thumb_rect(const rc_box *bx, double left, double origin, double *x, double *y, double *h)` -- if (bx == NULL) continue; double t = box_edge_px(bx->bord_tw), at = gutter + dy + bx->top + t - bx->scroll_y...
- `box_anchor` (function) `gui/bui_iscroll.c:306` `static int box_anchor(rc_layout *L, const rc_box *bx)` -- return moved; } /* The thumb of the container under the pointer: an overlay, so it takes no room from the content....
- `thumb_on_screen` (function) `gui/bui_iscroll.c:318` `static int thumb_on_screen(browser_window *w, const rc_layout *L, int anchor, double left, double...` -- Moves a thumb laid out in the out-of-flow box `anchor` to where that box is painted: pinned to the * window, and...
- `anything_scrolls` (function) `gui/bui_iscroll.c:340` `static int anything_scrolls(rc_layout *L)` -- Whether any box scrolls at all: most pages have none, and finding the box under the pointer to * learn it was a...
- `thumb_now` (function) `gui/bui_iscroll.c:353` `static int thumb_now(browser_window *w, held_thumb *t)` -- learn it was a fifteenth of every frame. static int anything_scrolls(rc_layout *L) { for (size_t i = 0; i <...
- `iscroll_press` (function) `gui/bui_iscroll.c:371` `int iscroll_press(browser_window *w)`
- `iscroll_drag_to` (function) `gui/bui_iscroll.c:381` `void iscroll_drag_to(browser_window *w)`
- `iscroll_paint_thumb` (function) `gui/bui_iscroll.c:391` `void iscroll_paint_thumb(cairo_t *cr, browser_window *w)`


Next: [API_p4.md](API_p4.md)
