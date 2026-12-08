# API (page 2 of 16)
Previous: [API.md](API.md)

## gui/browser_ui.c
Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
- `now_ms` (function) `gui/browser_ui.c:178` `static uint64_t now_ms(void)` -- Largest text slice measured/drawn at once (one word, or one clipped label). * Words longer than this are still...
- `fields` (function) `gui/browser_ui.c:256` `* fields (so the 200+ render/event call sites stay unchanged);`
- `landed` (function) `gui/browser_ui.c:447` `* yet when the document landed (spec/anchor.md);`
- `delay` (function) `gui/browser_ui.c:464` `* timer delay (tab_page.next_timer_ms);`
- `main` (function) `gui/browser_ui.c:637` `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
- `do_submit_post` (function) `gui/browser_ui.c:758` `static void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char...`
- `gutter` (function) `gui/browser_ui.c:771` `* gutter (content_margin) is intentionally left unzoomed, like a browser's text
 * zoom. The PDF ...`
- `apply_zoom` (function) `gui/browser_ui.c:791` `static void apply_zoom(browser_window *w)` -- Applies a new zoom level: rebuild the theme and repaint.
- `buffer_release` (function) `gui/browser_ui.c:802` `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `fb_buffer_release` (function) `gui/browser_ui.c:813` `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` -- Freebug's window keeps its single buffer: its user data is the freebug window, not a * browser_window, so it must...
- `destroy_buffer` (function) `gui/browser_ui.c:816` `static void destroy_buffer(browser_window *w)`
- `make_slot` (function) `gui/browser_ui.c:826` `static int make_slot(browser_window *w, int i, size_t size, int stride)`
- `ensure_buffer` (function) `gui/browser_ui.c:851` `static int ensure_buffer(browser_window *w)` -- Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface) * at it.
- `read_file` (function) `gui/browser_ui.c:870` `static char *read_file(const char *path, size_t *out_len)`
- `build_file_origin` (function) `gui/browser_ui.c:909` `static int build_file_origin(const char *path_or_url, char *out, size_t outsz)` -- Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// URL's path)....
- `build_host_filter` (function) `gui/browser_ui.c:923` `static hb_set *build_host_filter(void)` -- Builds the host filter from the user's .conf lists.
- `build_js_filter` (function) `gui/browser_ui.c:939` `static hb_set *build_js_filter(void)`
- `build_impersonate_optin` (function) `gui/browser_ui.c:942` `static int build_impersonate_optin(void)` -- No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). * allow.conf AND js.conf AND this flag...
- `freedom_write_dir` (function) `gui/browser_ui.c:951` `static int freedom_write_dir(char *out, size_t cap)` -- The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absent).
- `list_append_host` (function) `gui/browser_ui.c:980` `static int list_append_host(const char *filename, const char *host)` -- Appends `host` to one of the user's .conf lists in the writable config dir, skipping a duplicate.
- `reload_host_list` (function) `gui/browser_ui.c:1014` `static void reload_host_list(browser_window *w, int sel)`
- `add_current_host_to_list` (function) `gui/browser_ui.c:1063` `static int add_current_host_to_list(browser_window *w, int sel)` -- Appends the current page's host to one of the user's .conf lists (block/allow/js), * then reloads the in-memory...
- `load_favorites` (function) `gui/browser_ui.c:1097` `static void load_favorites(browser_window *w)` -- Concatenates the allow.conf bodies along the same search path build_host_filter uses into one string: the omnibox...
- `omni_refresh` (function) `gui/browser_ui.c:1134` `static void omni_refresh(browser_window *w)` -- Recomputes the omnibox autocomplete suggestions for the current URL-bar text.
- `profile_sync` (function) `gui/browser_ui.c:1165` `static void profile_sync(browser_window *w)` -- Mirrors the session's persistable choices into w->prefs and seals them to disk.
- `remember_visit` (function) `gui/browser_ui.c:1182` `static void remember_visit(browser_window *w, const char *url)` -- Records a committed navigation in the persistent history (dedup + cap live in prefs).
- `bookmark_star_state` (function) `gui/browser_ui.c:1191` `static int bookmark_star_state(const browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `bookmark_toggle_current` (function) `gui/browser_ui.c:1198` `static void bookmark_toggle_current(browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `proxy_addr_from_env` (function) `gui/browser_ui.c:1222` `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...` -- Copies a proxy "host:port" into dst: if the env value is unset/empty the default is used; the literal "1" also means...
- `proxy` (function) `gui/browser_ui.c:1233` `* and enable each proxy ("1" => the default port);`
- `init_net_config` (function) `gui/browser_ui.c:1236` `static void init_net_config(browser_window *w)` -- Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off unless explicitly...
- `is_https_url` (function) `gui/browser_ui.c:1246` `static int is_https_url(const char *s)`
- `is_http_url` (function) `gui/browser_ui.c:1250` `static int is_http_url(const char *s)`
- `host_from_url` (function) `gui/browser_ui.c:1261` `static int host_from_url(const char *url, char *out, size_t outsz)` -- A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is * fetched over the network (through...
- `video_feeder_thread` (function) `gui/browser_ui.c:1292` `static void *video_feeder_thread(void *arg);`
- `video_pipeline_down` (function) `gui/browser_ui.c:1294` `static void video_pipeline_down(browser_window *w);`
- `toggle_fullscreen` (function) `gui/browser_ui.c:1299` `static void toggle_fullscreen(browser_window *w)` -- Fullscreen toggle: ALT+ENTER switches the window between windowed and * compositor-managed fullscreen.
- `input_is_interactive` (function) `gui/browser_ui.c:1314` `static int input_is_interactive(int input_type)` -- An editable control gets a live text field; submit/button/hidden do not.
- `input_is_editable` (function) `gui/browser_ui.c:1320` `static int input_is_editable(int input_type)`
- `free_inputs` (function) `gui/browser_ui.c:1326` `static void free_inputs(browser_window *w)` -- are not text-editable -- they are tracked via rebuild_inputs so clicks * dispatch to them, but they have no...
- `free_images` (function) `gui/browser_ui.c:1334` `static void free_images(browser_window *w)` -- static int input_is_editable(int input_type) { return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD ||...
- `find_bg_image` (function) `gui/browser_ui.c:1373` `static const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` -- The decoded background-image for url (a box's bg_image_url), or NULL when it has none (unset / blocked / failed...
- `box_pad_px` (function) `gui/browser_ui.c:1397` `static double box_pad_px(int px_val, int pct_pm, double cb_w);`
- `replaced_edges` (function) `gui/browser_ui.c:1399` `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_edges_x` (function) `gui/browser_ui.c:1423` `static double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/browser_ui.c:1427` `static double repl_edges_y(const repl_edges *e)`
- `set_packed_rgba` (function) `gui/browser_ui.c:1433` `static void set_packed_rgba(cairo_t *cr, int col)` -- Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7): * an opaque color is...
- `image_display_size` (function) `gui/browser_ui.c:1469` `static int image_display_size(const browser_window *w, const rd_block *blk,
                     ...`
- `placeholder_display_size` (function) `gui/browser_ui.c:1545` `static int placeholder_display_size(const rd_block *blk, double box_w,
                          ...`
- `rebuild_inputs` (function) `gui/browser_ui.c:1568` `static void rebuild_inputs(browser_window *w)` -- Builds the live editable state for the current doc: one entry per editable * control, seeded with its declared value.
- `refresh_inputs` (function) `gui/browser_ui.c:1596` `static void refresh_inputs(browser_window *w, const rd_doc *old_doc)` -- The controls of a document a script rebuilt.
- `find_input_state` (function) `gui/browser_ui.c:1626` `static ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` -- size_t o = (at + k) % nwas; at = o + 1; const char *v0 = was[o].blk->value, *v1 = st->blk->value; int same =...
- `set_doc` (function) `gui/browser_ui.c:1634` `static void set_doc(browser_window *w, rd_doc *d)` -- The ONE way the window's document changes: every reassignment advances doc_serial, which * the retained layout's key...
- `clear_doc` (function) `gui/browser_ui.c:1641` `static void clear_doc(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `load_requests_reset` (function) `gui/browser_ui.c:1651` `static void load_requests_reset(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `set_cache` (function) `gui/browser_ui.c:1659` `static void set_cache(browser_window *w, char *html, size_t len, const char *top)` -- if (w->doc != NULL) { rd_free(w->doc); set_doc(w, NULL); } w->hover_href = NULL; w->hover_cursor = CSS_CUR_UNSET; }...
- `img_css_w` (function) `gui/browser_ui.c:1675` `static uint32_t img_css_w(const tab_image *img)` -- Wraps decoded ARGB32 pixels in a Cairo surface the painter can blit.
- `img_css_h` (function) `gui/browser_ui.c:1676` `static uint32_t img_css_h(const tab_image *img)`
- `surface_from_pixels` (function) `gui/browser_ui.c:1678` `static cairo_surface_t *surface_from_pixels(const tab_image *img)`
- `fetch_follow_navigable` (function) `gui/browser_ui.c:1742` `static sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                        ...`
- `fetch_post_navigable` (function) `gui/browser_ui.c:1748` `static sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                          ...`
- `page_host_allowlisted` (function) `gui/browser_ui.c:1772` `static int page_host_allowlisted(const browser_window *w)`
- `ui_set_operator_insecure` (function) `gui/browser_ui.c:1781` `void ui_set_operator_insecure(int on)`
- `apply_operator_override` (function) `gui/browser_ui.c:1782` `static void apply_operator_override(sf_config *cfg)`
- `aa_note` (function) `gui/browser_ui.c:1799` `static void aa_note(browser_window *w, const char *abs, const char *host)` -- A fetch thread asks: should `host` (pulled by the page at `abs`) be auto-allowed?
- `page_trusted` (function) `gui/browser_ui.c:1826` `static int page_trusted(const browser_window *w);`
- `net_ctx_lock` (function) `gui/browser_ui.c:1833` `static void net_ctx_lock(browser_window *w)` -- Everything a subresource fetch decides from the window, taken BEFORE the network: the resolved URL, its policy and...
- `net_ctx_unlock` (function) `gui/browser_ui.c:1834` `static void net_ctx_unlock(browser_window *w)`
- `gui_sub_own` (function) `gui/browser_ui.c:1845` `static int gui_sub_own(gui_sub_prep *p)` -- static pthread_mutex_t g_net_mu = PTHREAD_MUTEX_INITIALIZER;   /* lists, identity, routes vs. fetch threads static...
- `gui_sub_prepare` (function) `gui/browser_ui.c:1858` `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
- `gui_sub_perform` (function) `gui/browser_ui.c:1899` `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` -- A page the user put on allow.conf also gets its own subresources (a CSS CDN with an RSA-2048 leaf) at the relaxed...
- `gui_subresource_fetch` (function) `gui/browser_ui.c:1929` `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,
               ...`
- `gui_net_ctx_free` (function) `gui/browser_ui.c:1953` `static void gui_net_ctx_free(void *p)`
- `gui_net_ctx_new` (function) `gui/browser_ui.c:1960` `static gui_net_ctx *gui_net_ctx_new(browser_window *w)`
- `gui_net_ctx_retire` (function) `gui/browser_ui.c:1974` `static void gui_net_ctx_retire(gui_net_ctx *c)` -- static gui_net_ctx *gui_net_ctx_new(browser_window *w) { if (w == NULL || w->cur_top == NULL) return NULL...
- `gui_async_fetch` (function) `gui/browser_ui.c:1981` `static int gui_async_fetch(void *vctx, const char *method, const char *url,
                     ...`
- `gui_image_fetch` (function) `gui/browser_ui.c:2029` `static int gui_image_fetch(void *vctx, const char *method, const char *url,
                     ...`
- `gui_image_fetch_bg` (function) `gui/browser_ui.c:2044` `static int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                  ...` -- The same fetch for the page's image_loader threads: a gui_net_ctx names the page.
- `proceed` (function) `gui/browser_ui.c:2076` `* may proceed (cfg and pr->allowlisted are then set);`
- `prepare_fetch` (function) `gui/browser_ui.c:2079` `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                    ...` -- Builds cfg for url and applies the pre-fetch gates.
- `hb_is_allowlisted` (function) `gui/browser_ui.c:2119` `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`
- `fetch_job_free` (function) `gui/browser_ui.c:2195` `static void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function) `gui/browser_ui.c:2220` `static int fetch_job_cancelled(void *ctx)` -- Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation, a tab switch)...
- `fetch_thread` (function) `gui/browser_ui.c:2228` `static void *fetch_thread(void *arg)` -- Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the event loop.
- `nav_supersede` (function) `gui/browser_ui.c:2285` `static void nav_supersede(browser_window *w)` -- Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its result is dropped)...
- `fetch_launch` (function) `gui/browser_ui.c:2293` `static int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
               ...` -- Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
- `secure_fetch` (function) `gui/browser_ui.c:2348` `* through secure_fetch (Zero Trust);`
- `loader` (function) `gui/browser_ui.c:2355` `* <img> loader (load_images) and the CSS background-image loader (load_bg_images, * 2026-07-16): from a trust...`
- `memo_surface_free` (function) `gui/browser_ui.c:2370` `static void memo_surface_free(void *v)`
- `fetch_decode_image` (function) `gui/browser_ui.c:2373` `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
- `fetch_decode_image_now` (function) `gui/browser_ui.c:2410` `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
- `is_frame_href` (function) `gui/browser_ui.c:2469` `static int is_frame_href(const char *href)` -- A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its "image" is a...
- `is_canvas_href` (function) `gui/browser_ui.c:2472` `static int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function) `gui/browser_ui.c:2476` `static void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` -- A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no decode.
- `page_images` (function) `gui/browser_ui.c:2496` `static il_loader *page_images(browser_window *w)`
- `frame_image_ask` (function) `gui/browser_ui.c:2503` `static void frame_image_ask(browser_window *w, const char *href)` -- slot->surface = s; slot->nat_w = (int)pc->w; slot->nat_h = (int)pc->h; } static void fill_frame_slot(browser_window...
- `image_ask` (function) `gui/browser_ui.c:2516` `static void image_ask(browser_window *w, const char *href, int *state)` -- Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.
- `load_images` (function) `gui/browser_ui.c:2529` `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
     ...`
- `string` (function) `gui/browser_ui.c:2617` `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
- `do_load` (function) `gui/browser_ui.c:2678` `static void do_load(browser_window *w, const char *url);`
- `scroll_to_url_fragment` (function) `gui/browser_ui.c:2680` `static void scroll_to_url_fragment(browser_window *w);`
- `js_same_doc_fragment` (function) `gui/browser_ui.c:2681` `static const char *js_same_doc_fragment(browser_window *w, const tab_page *p);`
- `tab_new` (function) `gui/browser_ui.c:2691` `static void tab_new(browser_window *w, const char *url);`
- `toggle` (function) `gui/browser_ui.c:2705` `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
- `page_js_host_allowlisted` (function) `gui/browser_ui.c:2716` `static int page_js_host_allowlisted(const browser_window *w)` -- Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host...
- `compute_page_js` (function) `gui/browser_ui.c:2722` `static int compute_page_js(const browser_window *w)`
- `page_wc` (function) `gui/browser_ui.c:2737` `static wc_caps page_wc(const browser_window *w)` -- The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, or the browser's own...
- `wc_derive` (function) `gui/browser_ui.c:2738` `return wc_derive((wc_input)`
- `seed_session_cookies` (function) `gui/browser_ui.c:2751` `static void seed_session_cookies(tab *t, int trusted, const char *url)` -- Seeds document.cookie for the next load from the ephemeral network jar (trusted host * only); reset to none...
- `seed_local_storage` (function) `gui/browser_ui.c:2775` `static void seed_local_storage(browser_window *w, tab *t, int trusted)` -- Seeds the next load's localStorage from the window's in-memory store (trusted host * only; cleared otherwise so a...
- `collect_local_storage` (function) `gui/browser_ui.c:2790` `static void collect_local_storage(browser_window *w, const tab_page *page)` -- Takes the page's changed localStorage (already validated by the tab reader) into * the window's store.
- `foldback_session_cookies` (function) `gui/browser_ui.c:2800` `static void foldback_session_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network jar * one pair at a time, so JS-set...
- `it` (function) `gui/browser_ui.c:2820` `* never outlive the document that opened it (spec/js_dom.md 7f). */ static void fonts_drop(pgl_fonts *f);`
- `live_close` (function) `gui/browser_ui.c:2822` `static void live_close(page_live *l)`
- `live_release` (function) `gui/browser_ui.c:2851` `static void live_release(page_live *l)` -- iq_item_free(&l->input_now); fonts_drop(l->fonts); l->fonts = NULL; il_close(l->imgs); l->imgs = NULL...
- `close_page_worker` (function) `gui/browser_ui.c:2858` `static void close_page_worker(browser_window *w)`
- `drop_repl_worker` (function) `gui/browser_ui.c:2863` `static void drop_repl_worker(browser_window *w)`
- `gui_viewport_w` (function) `gui/browser_ui.c:2875` `static int gui_viewport_w(const browser_window *w)` -- The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4...
- `schedule_js_tick` (function) `gui/browser_ui.c:2882` `static void schedule_js_tick(browser_window *w, int next_ms)` -- Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 =...
- `gui_load_free` (function) `gui/browser_ui.c:2901` `static void gui_load_free(gui_load *g)` -- int delay = (next_ms < 16) ?
- `gui_load_new` (function) `gui/browser_ui.c:2913` `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` -- Spawns and configures the worker for `html` as the document of `top`. html stays the caller's * until the load ran.
- `window` (function) `gui/browser_ui.c:2923` `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
- `stage_thread` (function) `gui/browser_ui.c:2958` `static void *stage_thread(void *arg)` -- g->l.html_len = len; g->l.url = g->url; g->l.run_js = g->wc.js; g->l.reader = w->reader; /* The dark theme makes the...
- `stage_launch` (function) `gui/browser_ui.c:2966` `static int stage_launch(browser_window *w, fetch_job *j)`
- `fonts_drop` (function) `gui/browser_ui.c:2977` `static void fonts_drop(pgl_fonts *f)`
- `fonts_sync` (function) `gui/browser_ui.c:2986` `static void fonts_sync(browser_window *w)` -- } /* The page whose faces the text shaper holds: the registry is one per process, the pages are many. static const...
- `show_images` (function) `gui/browser_ui.c:3032` `static void show_images(browser_window *w)` -- document is the same URL (a re-render). static void page_leave(browser_window *w) { clear_doc(w); pgl_fonts *fonts =...
- `ALIVE` (function) `gui/browser_ui.c:3135` `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
- `render_current_ex` (function) `gui/browser_ui.c:3163` `static void render_current_ex(browser_window *w, int allow_js_nav)` -- Renders the cached source here and now.
- `post_preview` (function) `gui/browser_ui.c:3176` `static void post_preview(void *ctx, char *title, pv_view *view)` -- lands before the call returns. static void render_current_ex(browser_window *w, int allow_js_nav) { if (w->cur_html...
- `render_current` (function) `gui/browser_ui.c:3226` `static void render_current(browser_window *w)` -- Re-renders the page on screen from its cached source (a toggle changed what it may show).
- `show_busy` (function) `gui/browser_ui.c:3259` `static void show_busy(browser_window *w)` -- Marks a request in flight and paints a frame so the spinner appears at once.
- `show_fetch_error` (function) `gui/browser_ui.c:3268` `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                  ...` -- Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint...
- `identity_load` (function) `gui/browser_ui.c:3335` `static void identity_load(browser_window *w)` -- worker.
- `forget_history` (function) `gui/browser_ui.c:3348` `static void forget_history(browser_window *w)` -- /* Loads the persisted identity into the window (startup).
- `apply_settings` (function) `gui/browser_ui.c:3356` `static void apply_settings(browser_window *w, const stp_changes *c)` -- _Static_assert((int)STP_THEME_LIGHT == (int)UI_THEME_LIGHT && (int)STP_THEME_DARK == (int)UI_THEME_DARK &&...
- `settings_state_of` (function) `gui/browser_ui.c:3378` `static void settings_state_of(const browser_window *w, stp_state *st)` -- w->net_cfg.tor_enabled = c->tor; w->net_cfg.torify_clearnet = c->tor; } if (c->set & STP_SET_I2P)...
- `load_settings_page` (function) `gui/browser_ui.c:3402` `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` -- Shows about:preferences, first applying a submission whose token matches. keep_scroll >= 0 * is the scroll of the...
- `arrives` (function) `gui/browser_ui.c:3449` `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
- `strcmp` (function) `gui/browser_ui.c:3536` `&& strcmp(auth_host_buf, w->auth_host) != 0)`
- `resolve` (function) `gui/browser_ui.c:3573` `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
- `tab_save` (function) `gui/browser_ui.c:3610` `static void tab_save(browser_window *w)` -- Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same...
- `tab_restore` (function) `gui/browser_ui.c:3637` `static void tab_restore(browser_window *w)` -- The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window * keeps none of it.
- `free_live_page` (function) `gui/browser_ui.c:3661` `static void free_live_page(browser_window *w)` -- w->cur_html = c->cur_html; w->cur_html_len = c->cur_html_len; w->cur_top = c->cur_top; w->conn_known =...
- `tab_ctx_release` (function) `gui/browser_ui.c:3672` `static void tab_ctx_release(tab_ctx *c)` -- } /* Frees the LIVE page's owned state (used when closing the foreground tab). static void...
- `tab_show_ready` (function) `gui/browser_ui.c:3703` `static void tab_show_ready(browser_window *w)` -- } free(c->bg_images); } free(c->inputs); if (c->doc != NULL) rd_free(c->doc); free(c->cur_html); free(c->cur_top)...
- `tab_switch` (function) `gui/browser_ui.c:3712` `static void tab_switch(browser_window *w, int idx)` -- } static void deliver_fetch_result(browser_window *w, fetch_job *j); /* The tab just brought to the foreground...
- `uitab_close` (function) `gui/browser_ui.c:3778` `static void uitab_close(browser_window *w, int idx)`
- `chrome_of` (function) `gui/browser_ui.c:3834` `static chl_layout chrome_of(const browser_window *w)` -- browser_set_url_bar(&w->bs, (u != NULL) ? u : ""); w->menu_open = 0; w->url_bar_focused = 0; tab_show_ready(w); }...
- `tab_move` (function) `gui/browser_ui.c:3845` `static void tab_move(browser_window *w, int from, int to)` -- Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping).
- `tab_title` (function) `gui/browser_ui.c:3872` `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` -- static void tab_drag_motion(browser_window *w) { if (!w->tab_dragging) { if (fabs(w->ptr_x - w->tab_press_x) <...
- `tabbar_top` (function) `gui/browser_ui.c:3892` `static double tabbar_top(const browser_window *w)` -- Top of the tab strip: directly under the client-side titlebar (or at the surface * top under server-side decorations).
- `toolbar_top` (function) `gui/browser_ui.c:3899` `static double toolbar_top(const browser_window *w)` -- Top of the toolbar: under the tab strip, which is always reserved.
- `page_gutter` (function) `gui/browser_ui.c:3906` `static double page_gutter(const browser_window *w);` -- The content area rectangle below the toolbar, in surface coordinates.
- `content_geometry` (function) `gui/browser_ui.c:3908` `static void content_geometry(const browser_window *w, double *top, double *height)`
- `page_side` (function) `gui/browser_ui.c:3938` `static double page_side(const browser_window *w, int side)`
- `content_margin_x` (function) `gui/browser_ui.c:3942` `static double content_margin_x(const browser_window *w)`
- `content_margins_x` (function) `gui/browser_ui.c:3953` `static double content_margins_x(const browser_window *w)` -- return (w->doc != NULL) ?
- `content_width` (function) `gui/browser_ui.c:3958` `static double content_width(const browser_window *w)`
- `html_center_offset` (function) `gui/browser_ui.c:3968` `static double html_center_offset(const browser_window *w)`
- `scrollbar_metrics` (function) `gui/browser_ui.c:3982` `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
         ...` -- Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.
- `scrollbar_drag_to` (function) `gui/browser_ui.c:4010` `static void scrollbar_drag_to(browser_window *w)` -- Maps the current pointer Y (less the grab offset) to a scroll offset while the * thumb is being dragged, then repaints.
- `draw_scrollbar` (function) `gui/browser_ui.c:4027` `static void draw_scrollbar(cairo_t *cr, const browser_window *w)` -- Paints the scrollbar track and thumb.
- `chrome_hot_at` (function) `gui/browser_ui.c:4066` `static ui_hot chrome_hot_at(const browser_window *w, double px, double py)` -- The chrome part under (px, py), packed with its tab (ui_hot).
- `hot_actionable` (function) `gui/browser_ui.c:4078` `static int hot_actionable(const browser_window *w, ui_hot hot)` -- A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would * do something: Back/Forward...
- `menu_layout_of` (function) `gui/browser_ui.c:4090` `static am_layout menu_layout_of(const browser_window *w)` -- The application menu's geometry (spec/app_menu.md): one am_layout for the painter, * the pointer and the keyboard...
- `smaller` (function) `gui/browser_ui.c:4229` `* size when the content is smaller (height) or wider (min-width);`
- `rc_float_bottom` (function) `gui/browser_ui.c:4546` `static double rc_float_bottom(const rc_state *s)` -- Width left for the line after both insets, in the CURRENT box context. rc_float_fit_line uses it to decide whether...
- `rc_float_clear` (function) `gui/browser_ui.c:4555` `static void rc_float_clear(rc_state *s)` -- Ends the float context: drops every exclusion and moves cur_top below the tallest one.
- `rc_float_refresh` (function) `gui/browser_ui.c:4568` `static void rc_float_refresh(rc_state *s, double line_h)` -- Recomputes the open line's float insets for its own cur_top, discarding exclusions the flow has already passed.
- `rc_float_fit_line` (function) `gui/browser_ui.c:4614` `static void rc_float_fit_line(rc_state *s, double line_h)` -- CSS 2.1 9.5: "if there is not enough horizontal room for the line box beside the float, it is shifted downward until...
- `line_limit` (function) `gui/browser_ui.c:4633` `static double line_limit(const rc_state *s, double content_w)` -- The right edge available to the open line: the block's content width minus what a float steals from the right at...
- `rc_free` (function) `gui/browser_ui.c:4641` `static void rc_free(rc_layout *L)`
- `rc_add_box` (function) `gui/browser_ui.c:4661` `static rc_box *rc_add_box(rc_layout *L)`
- `rc_add_frag` (function) `gui/browser_ui.c:4674` `static rc_frag *rc_add_frag(rc_layout *L)`
- `rc_add_row` (function) `gui/browser_ui.c:4689` `static rc_row *rc_add_row(rc_layout *L)`
- `family_face` (function) `gui/browser_ui.c:4701` `static const char *family_face(int family)` -- Maps an author font-family bucket (css_font_family) to a Cairo toy-font family. * The engine matches no exact...
- `HarfBuzz` (function) `gui/browser_ui.c:4712` `* descriptor via HarfBuzz (text_shape);`
- `content_font_ex` (function) `gui/browser_ui.c:4723` `static void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
         ...` -- Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers...
- `sites` (function) `gui/browser_ui.c:4736` `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
- `content_font` (function) `gui/browser_ui.c:4745` `static void content_font(cairo_t *cr, double size, int bold, int italic, int family,
            ...`
- `set_rgb_alpha` (function) `gui/browser_ui.c:4752` `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` -- Sets the source color, applying an author opacity (0..100) as an alpha when set * (-1 = fully opaque).
- `utf8_clen` (function) `gui/browser_ui.c:4761` `static size_t utf8_clen(const char *s, size_t n)` -- Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), * clamped to n.
- `draw_slice` (function) `gui/browser_ui.c:4794` `static void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` -- Draws a text slice at (x, baseline) in the current content font/source.
- `frag_styled` (function) `gui/browser_ui.c:4807` `static int frag_styled(const rc_frag *f)` -- True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).
- `styled_advance` (function) `gui/browser_ui.c:4814` `static double styled_advance(cairo_t *cr, const rc_frag *f)` -- Advance (px) of a fragment's text under its text-transform + letter-spacing.
- `styled_draw` (function) `gui/browser_ui.c:4836` `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` -- Draws a fragment's text starting at (x, baseline) under its text-transform + * letter-spacing.
- `block_style` (function) `gui/browser_ui.c:4859` `static void block_style(const ui_theme *th, const rd_block *b,
                        double *si...`
- `block_margins` (function) `gui/browser_ui.c:4887` `static void block_margins(const ui_theme *th, const rd_block *b,
                          double...` -- cb_w is the containing block's content width: a PERCENTAGE vertical margin * resolves against it, not against any...
- `area` (function) `gui/browser_ui.c:4924` `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
- `run` (function) `gui/browser_ui.c:4984` `* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that...`
- `leave_inline_box` (function) `gui/browser_ui.c:4990` `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
- `atoms_extend_line` (function) `gui/browser_ui.c:5012` `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...` -- A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold it, above the baseline for an...
- `align_inline_boxes` (function) `gui/browser_ui.c:5054` `static void align_inline_boxes(rc_layout *L, double content_w);`
- `flush_line` (function) `gui/browser_ui.c:5056` `static void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line_height` (function) `gui/browser_ui.c:5127` `static double open_line_height(const rc_state *s, const ui_theme *th)` -- Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static...
- `open_line` (function) `gui/browser_ui.c:5142` `static void open_line(rc_layout *L, rc_state *s)`
- `flow_emit_frag` (function) `gui/browser_ui.c:5199` `static void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                 ...`
- `flow_smallcaps_word` (function) `gui/browser_ui.c:5264` `static double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                       ...` -- One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of...
- `produced` (function) `gui/browser_ui.c:5298` `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
- `ibx_advance` (function) `gui/browser_ui.c:5319` `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` -- Advances the pen by the inter-word space `adv` before a word.
- `flow_text` (function) `gui/browser_ui.c:5328` `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
               ...`
- `line` (function) `gui/browser_ui.c:5398` `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
- `box_path4` (function) `gui/browser_ui.c:5635` `static void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);`
- `input_inline_eligible` (function) `gui/browser_ui.c:5643` `static int input_inline_eligible(const rd_block *b)` -- A native form control (no author box of its own -- one with a box goes through the box engine) is an inline-level...
- `input_inline_size` (function) `gui/browser_ui.c:5657` `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,
                ...` -- The size of a native control in its line: the same widths draw_input_row paints * and the field height the row path...
- `replaced_inline_size` (function) `gui/browser_ui.c:5679` `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
- `replaced_is_inline_level` (function) `gui/browser_ui.c:5711` `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)` -- True when a replaced block is INLINE-LEVEL content of the line already being built, rather than a block of its own.
- `block_leaves_flow` (function) `gui/browser_ui.c:5717` `static int block_leaves_flow(const rd_doc *doc, const rd_block *bk);`
- `inlines` (function) `gui/browser_ui.c:5724` `* next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`...`
- `place_inline_replaced` (function) `gui/browser_ui.c:5761` `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
    ...` -- Places an inline-level replaced element inside the open line as an atomic inline: it advances the pen like a word...
- `css_replaced_box` (function) `gui/browser_ui.c:5846` `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
               ...` -- The box an unavailable replaced element gets from its own CSS: a definite width plus an aspect-ratio (CSS Sizing 4...
- `emit_replaced_row` (function) `gui/browser_ui.c:5891` `static int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
- `block_text_style` (function) `gui/browser_ui.c:6004` `static void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
    ...` -- The text style a block's text is drawn in: the UA style of its kind, the author colour (unless the theme is forced)...
- `flow_text_block` (function) `gui/browser_ui.c:6015` `static void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                 ...`
- `run_is_content` (function) `gui/browser_ui.c:6172` `static int run_is_content(const rd_block *bk)` -- Whether a run is real content, as opposed to the empty or whitespace-only placeholder a decorated box with nothing...
- `item_root_box_pass` (function) `gui/browser_ui.c:6182` `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
- `them` (function) `gui/browser_ui.c:6235` `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
- `item_root_box` (function) `gui/browser_ui.c:6256` `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` -- Root box of a flex/grid item, bounded by the container box page_view stamped on the item's runs (pv_run.cont_box_id).
- `itself` (function) `gui/browser_ui.c:6264` `* STRETCH itself (box_tree fills the line with it). */
static int css_align_to_bt(int align_kw)`
- `box_edge_px` (function) `gui/browser_ui.c:6275` `static double box_edge_px(int wpx)` -- Maps a css_align_kw (align-items/align-self) to the box_tree cross-axis alignment it drives.
- `rc_box_copy_decoration` (function) `gui/browser_ui.c:6295` `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` -- Copies a box def's paint-time decoration (borders, radius, shadow, outline, background, gradient, background-image...
- `box_is_strict_descendant` (function) `gui/browser_ui.c:6388` `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` -- True iff box `id` is a STRICT descendant of `anc` in the box tree (or anc < 0, * which means "no container box"...
- `nested_wrap_outer` (function) `gui/browser_ui.c:6413` `static double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                 ...` -- The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex item's own box and the nested...
- `alone` (function) `gui/browser_ui.c:6432` `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
- `block_space_px` (function) `gui/browser_ui.c:6448` `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- The advance of one collapsed word space in the font of block `b`: what separates two inline-level atoms written with...
- `item_sides_at_level` (function) `gui/browser_ui.c:6468` `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
 ...` -- item_sides for one item of container `cid`, plus the word space that precedes an atom of a MIXED anonymous...
- `item_sides_at_level_raw` (function) `gui/browser_ui.c:6487` `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...` -- The sides proper.
- `container_box_of` (function) `gui/browser_ui.c:6554` `static int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
- `table` (function) `gui/browser_ui.c:6576` `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
- `container` (function) `gui/browser_ui.c:6586` `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
- `row` (function) `gui/browser_ui.c:6641` `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
- `way` (function) `gui/browser_ui.c:6686` `* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc...`
- `empty_atom_continues_line` (function) `gui/browser_ui.c:6689` `static int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);`
- `empty_atom_outer_w` (function) `gui/browser_ui.c:6693` `static double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` -- Outer width of a run that is an EMPTY inline-block with a declared width (an icon * atom), 0 otherwise -- the same...
- `sized_block_content_w` (function) `gui/browser_ui.c:6712` `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `inside` (function) `gui/browser_ui.c:6734` `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
- `measure_item_w_ex` (function) `gui/browser_ui.c:6753` `static double measure_item_w_ex(cairo_t *cr, const browser_window *w,
                           ...` -- inline_root: -2 = the measure does not spend inline boxes' padding/border (the callers add it through...
- `width` (function) `gui/browser_ui.c:6811` `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
- `measure_item_w_at` (function) `gui/browser_ui.c:6855` `static double measure_item_w_at(cairo_t *cr, const browser_window *w,
                           ...`
- `lines_at` (function) `gui/browser_ui.c:6863` `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...` -- Lines block b takes when flowed alone at width W (scratch layout, the real * flow_text_block -- so the count cannot...
- `balanced_wrap_width` (function) `gui/browser_ui.c:6881` `static double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
     ...` -- text-wrap: balance: the narrowest width (to 1px) that keeps the line count the block has at W, for...
- `item_inner_inset_ex` (function) `gui/browser_ui.c:6902` `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,
            ...` -- The horizontal padding+border of the boxes that sit INSIDE a flex/grid item, between its text and the item's own...
- `item_inner_inset` (function) `gui/browser_ui.c:6933` `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
- `measure_item_content_w` (function) `gui/browser_ui.c:6943` `static double measure_item_content_w(cairo_t *cr, const browser_window *w,
                      ...`
- `run_width_cap` (function) `gui/browser_ui.c:6976` `static double run_width_cap(const rd_block *b, double avail_w)` -- The used width cap of a run / a box: the tighter of its `width` and its * `max-width`, each its own...
- `def_width_cap` (function) `gui/browser_ui.c:6980` `static double def_width_cap(const pv_box_def *d, double avail_w)`
- `def_declared_width` (function) `gui/browser_ui.c:6986` `static double def_declared_width(const pv_box_def *d, double avail_w)` -- A DECLARED width (not a max-width alone), clamped by max-width: what an item's * flex base size is when the author...
- `cont_gap_px` (function) `gui/browser_ui.c:6995` `static double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...` -- The column gap of a container in px.
- `item_declared_basis` (function) `gui/browser_ui.c:7002` `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                      ...`
- `item_segments_basis` (function) `gui/browser_ui.c:7027` `static double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...`
- `nested_cont_basis` (function) `gui/browser_ui.c:7032` `static double nested_cont_basis(cairo_t *cr, const browser_window *w,
                           ...`
- `layout` (function) `gui/browser_ui.c:7100` `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
- `flex_item_basis` (function) `gui/browser_ui.c:7114` `static double flex_item_basis(cairo_t *cr, const browser_window *w,
                             ...`
- `flex_item_min_main` (function) `gui/browser_ui.c:7165` `static double flex_item_min_main(cairo_t *cr, const browser_window *w,
                          ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...
- `close_all_boxes` (function) `gui/browser_ui.c:7195` `static void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` -- Defined below with the flat-flow box machinery; a flex/grid item's interior uses the SAME box opening/closing code...
- `text_atom_continues_line` (function) `gui/browser_ui.c:7223` `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` -- An inline-block WITH TEXT that opens a line whose line goes on after it: the badge in `<span class=badge>972</span>...
- `deepest_open_on_path` (function) `gui/browser_ui.c:7250` `static int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);`
- `item_at_level` (function) `gui/browser_ui.c:7257` `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- Item index of run `bk` at container level `cid`: the run's own cont_item when it sits directly in cid, otherwise the...
- `child_cont_at_level` (function) `gui/browser_ui.c:7272` `static int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.
- `cont_in_view` (function) `gui/browser_ui.c:7291` `static int cont_in_view(const rd_doc *doc, int cid)` -- Whether container cid belongs to the layout being built: always on the page; in a Stage-2f sub-view only when its...
- `root_cont_of` (function) `gui/browser_ui.c:7305` `static int root_cont_of(const rd_doc *doc, int cid)`
- `box_under` (function) `gui/browser_ui.c:7316` `static int box_under(const rd_doc *doc, int child, int anc)` -- return 0; } static int root_cont_of(const rd_doc *doc, int cid) { int c = cid; for (int guard = 0; c >= 0 && guard <...
- `root_cont_in` (function) `gui/browser_ui.c:7333` `static int root_cont_in(const rd_doc *doc, int cid, int float_box)` -- root_cont_of, but never climbing OUT of the float founder whose box is float_box: a container laid out inside a...
- `TABLE` (function) `gui/browser_ui.c:7365` `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
- `block_is_oof` (function) `gui/browser_ui.c:7377` `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` -- True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2 positions it separately, so the...
- `item_vmargins` (function) `gui/browser_ui.c:7456` `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...` -- A flex/grid item's vertical margins: its root box's own (author, else the UA sheet's for its element).
- `container_inner_h` (function) `gui/browser_ui.c:7477` `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` -- A flex/grid container's definite inner (content-box) height: a declared height, or a min-height floor, of its OWN box.
- `band_shared_box` (function) `gui/browser_ui.c:7509` `static int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);`
- `cont_next_item` (function) `gui/browser_ui.c:7520` `static int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` -- The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.
- `table_item_slot` (function) `gui/browser_ui.c:7537` `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` -- The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not * stamped).
- `table_solve` (function) `gui/browser_ui.c:7559` `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...` -- Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).
- `layout_container` (function) `gui/browser_ui.c:7784` `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                ...`
- `axis` (function) `gui/browser_ui.c:7928` `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
- `slot` (function) `gui/browser_ui.c:7996` `* layout slot (item 0 → rightmost, last item → leftmost). */
    if (use_flex && cdv.direction ==...`
- `struct` (function) `gui/browser_ui.c:8150` `* struct (0 = auto);`
- `descriptor` (function) `gui/browser_ui.c:8159` `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
- `builds` (function) `gui/browser_ui.c:8412` `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
- `flow` (function) `gui/browser_ui.c:8508` `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
- `own` (function) `gui/browser_ui.c:8556` `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
- `items` (function) `gui/browser_ui.c:8640` `* items (Flexbox 4.2);`
- `multicol_fragment` (function) `gui/browser_ui.c:8841` `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` -- True iff a border/outline style paints a line (solid..outset); none/hidden/unset * paint nothing.
- `box_line_visible` (function) `gui/browser_ui.c:8844` `static int box_line_visible(int style)`
- `col_spend_free_space` (function) `gui/browser_ui.c:8858` `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)` -- The free space of a flex column that flows as block (spec/flex_layout.md, tanda 44), spent when its box closes: the...
- `close_top_box` (function) `gui/browser_ui.c:8911` `static void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
- `wins` (function) `gui/browser_ui.c:8979` `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
- `rc_box_context` (function) `gui/browser_ui.c:9086` `static void rc_box_context(const rc_state *s, double content_w,
                           double...` -- Content rect (left, width) the current run/box is laid out in: the innermost open * box's, or the page content box...
- `box_margin_top` (function) `gui/browser_ui.c:9113` `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `box_margin_bottom` (function) `gui/browser_ui.c:9120` `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `children` (function) `gui/browser_ui.c:9130` `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
- `behind` (function) `gui/browser_ui.c:9139` `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
- `column` (function) `gui/browser_ui.c:9381` `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
- `box_path_has` (function) `gui/browser_ui.c:9475` `static int box_path_has(const rd_doc *doc, int block_id, int want)` -- Reconciles the open-box stack so it equals block b's box path (root..b->block_id), derived from the box-def...
- `columns` (function) `gui/browser_ui.c:9489` `* each card made 1080px columns (huggingface, github). */
static int deepest_open_on_path(const r...`
- `float_item_stop` (function) `gui/browser_ui.c:9506` `static int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` -- The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it)...
- `nested_stop` (function) `gui/browser_ui.c:9525` `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` -- The cut for a nested flow's reconcile: the caller's stop box, or -- when the * enclosing state already holds a...
- `table_box_shrink_width` (function) `gui/browser_ui.c:9536` `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...` -- The used width of an auto-width table whose own box is `box`: its solved columns, the spacing between them and the...
- `run_out_of_flow_below` (function) `gui/browser_ui.c:9587` `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` -- Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such * content sizes its own...
- `box_shrink_width` (function) `gui/browser_ui.c:9597` `static double box_shrink_width(cairo_t *cr, const browser_window *w,
                            ...`
- `reconcile_boxes_below` (function) `gui/browser_ui.c:9706` `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                         ...`
- `picture` (function) `gui/browser_ui.c:9713` `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
- `treatment` (function) `gui/browser_ui.c:9777` `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
- `reconcile_boxes` (function) `gui/browser_ui.c:9869` `static void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_...`
- `box_path_of` (function) `gui/browser_ui.c:9897` `static int box_path_of(const rd_doc *doc, int block_id, int *out)` -- Box path root..block_id via the box-def parent_id chain (root first), written into * out (bounded by RC_BOX_STACK_MAX).
- `oof_static_xy` (function) `gui/browser_ui.c:9917` `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
              ...` -- Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would...
- `rc_box_is_open` (function) `gui/browser_ui.c:9944` `static int rc_box_is_open(const rc_state *s, int bid)` -- (the padded heading the text before it belongs to) is a sibling, not its * container. for (int k = s->box_depth - 1...
- `band_parent_box` (function) `gui/browser_ui.c:9957` `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` -- The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the * founder carries no box of its own...
- `band_common_box_ex` (function) `gui/browser_ui.c:9964` `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
- `band_common_box` (function) `gui/browser_ui.c:9989` `static int band_common_box(const rd_doc *doc, size_t start, size_t end)`
- `context` (function) `gui/browser_ui.c:10048` `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
- `block_in_table_caption` (function) `gui/browser_ui.c:10059` `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` -- True when a block sits inside a `display: table-caption` box.
- `path` (function) `gui/browser_ui.c:10080` `* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no...`
- `defer_key_block` (function) `gui/browser_ui.c:10125` `static int defer_key_block(const rd_block *bk)` -- The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).
- `beside` (function) `gui/browser_ui.c:10279` `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
- `defer_append` (function) `gui/browser_ui.c:10325` `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
- `float_founder_edges` (function) `gui/browser_ui.c:10390` `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` -- The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER...
- `defer_col_shrink_w` (function) `gui/browser_ui.c:10405` `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Shrink-to-fit width of an outer float whose content is ONLY floats (a `ul{float:right}` holding `li{float:left}`...
- `defer_flush` (function) `gui/browser_ui.c:10460` `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...` -- Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked...
- `x` (function) `gui/browser_ui.c:10542` `* reported x is already the BORDER x (the §7c.2 rule);`
- `layout_float_band` (function) `gui/browser_ui.c:10763` `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
               ...`
- `yet` (function) `gui/browser_ui.c:11249` `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
- `layout_doc` (function) `gui/browser_ui.c:11264` `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                  ...`
- `chain` (function) `gui/browser_ui.c:11320` `* chain (the box that left the normal flow at this pen position);`
- `first` (function) `gui/browser_ui.c:11406` `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
- `anchor` (function) `gui/browser_ui.c:11439` `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
- `key` (function) `gui/browser_ui.c:11508` `* founders splits by key (stories, rail, footer nav each take * their column);`
- `inline` (function) `gui/browser_ui.c:11510` `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
- `have` (function) `gui/browser_ui.c:11545` `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
- `standalone` (function) `gui/browser_ui.c:11566` `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
- `count` (function) `gui/browser_ui.c:11818` `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
- `approximation` (function) `gui/browser_ui.c:11837` `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
- `margin` (function) `gui/browser_ui.c:12003` `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
- `page` (function) `gui/browser_ui.c:12061` `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
- `position_doc` (function) `gui/browser_ui.c:12080` `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                ...`
- `position_boxes` (function) `gui/browser_ui.c:12086` `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
- `one` (function) `gui/browser_ui.c:12178` `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
- `defer_root_of` (function) `gui/browser_ui.c:12268` `static int defer_root_of(const rc_layout *L, int bid)` -- An in-flow positioned subtree that follows an out-of-flow box in the tree paints * above it (CSS 2.1 App E step 8)...
- `defer_wants` (function) `gui/browser_ui.c:12276` `static int defer_wants(const rc_layout *L, int bid, int only_root)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `input_box_width` (function) `gui/browser_ui.c:12282` `static double input_box_width(double content_w)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `input_field_width` (function) `gui/browser_ui.c:12303` `static double input_field_width(const browser_window *w, const rd_block *b, double content_w)` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `select_box_width` (function) `gui/browser_ui.c:12307` `static double select_box_width(double content_w)`
- `button_box_width` (function) `gui/browser_ui.c:12312` `static double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
              ...` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `rd_build` (function) `gui/browser_ui.c:12738` `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`
- `blit_image_box` (function) `gui/browser_ui.c:12753` `static void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                 ...` -- Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.
- `v_read` (function) `gui/browser_ui.c:12954` `static int v_read(int fd, void *buf, size_t n)` -- EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- `dies` (function) `gui/browser_ui.c:12982` `* child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIP...`
- `audio_spawn` (function) `gui/browser_ui.c:12991` `static void audio_spawn(browser_window *w, int rate, int channels)`
- `descriptors` (function) `gui/browser_ui.c:13005` `* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection —...`
- `audio_mark_dead` (function) `gui/browser_ui.c:13045` `static void audio_mark_dead(browser_window *w)` -- Reaps a dead sink child and advances the rotation so the next spawn tries * the next player.
- `audio_write` (function) `gui/browser_ui.c:13062` `static void audio_write(browser_window *w, const uint8_t *data, size_t len)` -- Best-effort PCM write: whatever does not fit in the pipe is dropped (with PTS pacing the producer runs at ~real...
- `audio_stop` (function) `gui/browser_ui.c:13077` `static void audio_stop(browser_window *w)`
- `again` (function) `gui/browser_ui.c:13086` `* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one...`
- `video_stop` (function) `gui/browser_ui.c:13133` `static void video_stop(browser_window *w)`
- `video_feed_cancelled` (function) `gui/browser_ui.c:13287` `static int video_feed_cancelled(void *ctx)` -- Fetches a single resource (m3u8 or TS segment) under the full policy gates: impersonation, routing, auth...
- `video_fetch_ex` (function) `gui/browser_ui.c:13293` `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...` -- cancellable: the feeder's fetches stop as soon as the pipeline is torn down (seek, stop), * so the join never waits...
- `video_fetch` (function) `gui/browser_ui.c:13308` `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
- `video_play` (function) `gui/browser_ui.c:13318` `static int video_play(browser_window *w, const char *m3u8_url)` -- Starts video playback from an m3u8 playlist URL.
- `video_pipeline_up` (function) `gui/browser_ui.c:13392` `static int video_pipeline_up(browser_window *w, size_t start_seg)` -- Spawns the decoder and the feeder thread starting at segment start_seg of the playlist already held in w->video_pl...
- `blocking` (function) `gui/browser_ui.c:13415` `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
- `video_seek_to` (function) `gui/browser_ui.c:13431` `static void video_seek_to(browser_window *w, double t)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_position_s` (function) `gui/browser_ui.c:13439` `static double video_position_s(const browser_window *w)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_toggle_pause` (function) `gui/browser_ui.c:13446` `static void video_toggle_pause(browser_window *w)` -- Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the * audio sink; resume...
- `video_stop` (function) `gui/browser_ui.c:13461` `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
- `video_draw_rect` (function) `gui/browser_ui.c:13538` `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...` -- In fullscreen mode the video occupies the entire viewport (titlebar excluded * when CSD is active); otherwise the...
- `blit_video_frame` (function) `gui/browser_ui.c:13577` `static int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x,...`
- `paint_video_row` (function) `gui/browser_ui.c:13605` `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                ...`
- `row_line_slack` (function) `gui/browser_ui.c:13676` `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` -- Free space left on a row's LINE BOX after its last fragment, or a negative/zero value when the line is full.
- `row_align_offset` (function) `gui/browser_ui.c:13688` `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `centred` (function) `gui/browser_ui.c:13698` `* label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */
#define RC_IBOX...`
- `upstream` (function) `gui/browser_ui.c:13737` `* upstream (see spec/css.md). */
static void box_path4(cairo_t *cr, double x, double y, double w,...`
- `box_path` (function) `gui/browser_ui.c:13765` `static void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/browser_ui.c:13778` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/browser_ui.c:13802` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/browser_ui.c:13840` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/browser_ui.c:13880` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/browser_ui.c:13953` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/browser_ui.c:13957` `* fill and gradient text (2026-07-19). */
static cairo_pattern_t *bui_linear_grad(double x, doubl...`
- `grad_stop` (function) `gui/browser_ui.c:13984` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/browser_ui.c:13999` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `spaced` (function) `gui/browser_ui.c:14032` `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
- `paint_bg_layer` (function) `gui/browser_ui.c:14065` `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/browser_ui.c:14111` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/browser_ui.c:14158` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `paint_box_decoration` (function) `gui/browser_ui.c:14185` `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
           ...`
- `layer` (function) `gui/browser_ui.c:14255` `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
- `widths` (function) `gui/browser_ui.c:14303` `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-sid...`
- `cairo_set_dash` (function) `gui/browser_ui.c:14339` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/browser_ui.c:14342` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/browser_ui.c:14388` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/browser_ui.c:14391` `cairo_set_dash(cr, (double[])`

Next: [API_p3.md](API_p3.md)
