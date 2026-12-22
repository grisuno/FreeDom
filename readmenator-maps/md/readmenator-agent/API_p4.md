# API (page 4 of 25)
Previous: [API_p3.md](API_p3.md)

## gui/bui_load.c
Depends on: `gui/bui_shared.h`, `include/header_ops.h`
- `build_file_origin` (function) `gui/bui_load.c:53` `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` -- Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// URL's path)....
- `build_host_filter` (function) `gui/bui_load.c:67` `hb_set *build_host_filter(void)` -- Builds the host filter from the user's .conf lists.
- `build_js_filter` (function) `gui/bui_load.c:83` `hb_set *build_js_filter(void)`
- `build_impersonate_optin` (function) `gui/bui_load.c:86` `int build_impersonate_optin(void)` -- No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). * allow.conf AND js.conf AND this flag...
- `freedom_write_dir` (function) `gui/bui_load.c:95` `int freedom_write_dir(char *out, size_t cap)` -- The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absent).
- `list_append_host` (function) `gui/bui_load.c:117` `static int list_append_host(const char *filename, const char *host)` -- Appends `host` to one of the user's .conf lists in the writable config dir, skipping a duplicate.
- `list_text` (function) `gui/bui_load.c:148` `static char *list_text(const char *path)` -- } free(cur); if (dup) return LIST_DUPLICATE; } int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0600); if (fd < 0...
- `list_replace` (function) `gui/bui_load.c:162` `static int list_replace(const char *path, const char *txt)` -- static char *list_text(const char *path) { size_t len = 0; uint8_t *raw = read_file_bounded(path...
- `reload_host_list` (function) `gui/bui_load.c:184` `static void reload_host_list(browser_window *w, int sel)`
- `rewrite_list` (function) `gui/bui_load.c:197` `static int rewrite_list(const char *file, const char *host, he_edit op)`
- `host_list_edit` (function) `gui/bui_load.c:216` `int host_list_edit(browser_window *w, int sel, const char *host, int add)` -- Adds host to one of the lists, or takes it out of it, and reloads the filter.
- `add_current_host_to_list` (function) `gui/bui_load.c:271` `int add_current_host_to_list(browser_window *w, int sel)` -- Appends the current page's host to one of the user's .conf lists (block/allow/js), * then reloads the in-memory...
- `load_favorites` (function) `gui/bui_load.c:304` `void load_favorites(browser_window *w)` -- Concatenates the allow.conf bodies along the same search path build_host_filter uses into one string: the omnibox...
- `omni_refresh` (function) `gui/bui_load.c:341` `void omni_refresh(browser_window *w)` -- Recomputes the omnibox autocomplete suggestions for the current URL-bar text.
- `profile_sync` (function) `gui/bui_load.c:372` `void profile_sync(browser_window *w)` -- Mirrors the session's persistable choices into w->prefs and seals them to disk.
- `remember_visit` (function) `gui/bui_load.c:389` `void remember_visit(browser_window *w, const char *url)` -- Records a committed navigation in the persistent history (dedup + cap live in prefs).
- `bookmark_star_state` (function) `gui/bui_load.c:398` `int bookmark_star_state(const browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `bookmark_toggle_current` (function) `gui/bui_load.c:405` `void bookmark_toggle_current(browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `proxy_addr_from_env` (function) `gui/bui_load.c:429` `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...` -- Copies a proxy "host:port" into dst: if the env value is unset/empty the default is used; the literal "1" also means...
- `proxy` (function) `gui/bui_load.c:440` `* and enable each proxy ("1" => the default port);`
- `init_net_config` (function) `gui/bui_load.c:443` `void init_net_config(browser_window *w)` -- Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off unless explicitly...
- `is_https_url` (function) `gui/bui_load.c:453` `int is_https_url(const char *s)`
- `is_http_url` (function) `gui/bui_load.c:457` `static int is_http_url(const char *s)`
- `host_from_url` (function) `gui/bui_load.c:468` `int host_from_url(const char *url, char *out, size_t outsz)` -- A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is * fetched over the network (through...
- `toggle_fullscreen` (function) `gui/bui_load.c:486` `void toggle_fullscreen(browser_window *w)` -- Fullscreen toggle: ALT+ENTER switches the window between windowed and * compositor-managed fullscreen.
- `input_is_interactive` (function) `gui/bui_load.c:501` `static int input_is_interactive(int input_type)` -- An editable control gets a live text field; submit/button/hidden do not.
- `input_is_editable` (function) `gui/bui_load.c:507` `int input_is_editable(int input_type)`
- `free_inputs` (function) `gui/bui_load.c:513` `static void free_inputs(browser_window *w)` -- are not text-editable -- they are tracked via rebuild_inputs so clicks * dispatch to them, but they have no...
- `free_images` (function) `gui/bui_load.c:521` `void free_images(browser_window *w)` -- int input_is_editable(int input_type) { return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD ||...
- `find_bg_image` (function) `gui/bui_load.c:560` `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` -- The decoded background-image for url (a box's bg_image_url), or NULL when it has none (unset / blocked / failed...
- `set_packed_rgba` (function) `gui/bui_load.c:573` `void set_packed_rgba(cairo_t *cr, int col)` -- Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7): * an opaque color is...
- `frame_auto_height` (function) `gui/bui_load.c:581` `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` -- An <iframe> has no natural ratio (HTML 4.8.5): its height is the declared one, or what its * aspect-ratio gives the...
- `image_display_size` (function) `gui/bui_load.c:588` `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
- `placeholder_display_size` (function) `gui/bui_load.c:669` `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
- `rebuild_inputs` (function) `gui/bui_load.c:701` `void rebuild_inputs(browser_window *w)` -- Builds the live editable state for the current doc: one entry per editable * control, seeded with its declared value.
- `select_opts_of` (function) `gui/bui_load.c:728` `static const char *select_opts_of(const rd_block *b)`
- `refresh_inputs` (function) `gui/bui_load.c:733` `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` -- The controls of a document a script rebuilt.
- `find_input_state` (function) `gui/bui_load.c:770` `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` -- st->at = was[o].at; st->sx = was[o].sx; st->sy = was[o].sy; st->goal = was[o].goal; st->seen = was[o].seen...
- `set_doc` (function) `gui/bui_load.c:778` `void set_doc(browser_window *w, rd_doc *d)` -- The ONE way the window's document changes: every reassignment advances doc_serial, which * the retained layout's key...
- `clear_doc` (function) `gui/bui_load.c:785` `void clear_doc(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `load_requests_reset` (function) `gui/bui_load.c:798` `void load_requests_reset(browser_window *w)` -- hovered link and the live form controls alias the doc, so they are cleared too. void clear_doc(browser_window *w) {...
- `set_cache` (function) `gui/bui_load.c:806` `void set_cache(browser_window *w, char *html, size_t len, const char *top)` -- if (w->doc != NULL) { rd_free(w->doc); set_doc(w, NULL); } w->hover_href = NULL; w->hover_cursor = CSS_CUR_UNSET; }...
- `img_css_w` (function) `gui/bui_load.c:823` `uint32_t img_css_w(const tab_image *img)` -- Wraps decoded ARGB32 pixels in a Cairo surface the painter can blit.
- `img_css_h` (function) `gui/bui_load.c:824` `uint32_t img_css_h(const tab_image *img)`
- `surface_from_pixels` (function) `gui/bui_load.c:826` `cairo_surface_t *surface_from_pixels(const tab_image *img)`
- `fetch_follow_navigable` (function) `gui/bui_load.c:885` `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
- `fetch_post_navigable` (function) `gui/bui_load.c:891` `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
- `page_host_allowlisted` (function) `gui/bui_load.c:915` `int page_host_allowlisted(const browser_window *w)`
- `ui_set_operator_insecure` (function) `gui/bui_load.c:924` `void ui_set_operator_insecure(int on)`
- `apply_operator_override` (function) `gui/bui_load.c:925` `void apply_operator_override(sf_config *cfg)`
- `aa_note` (function) `gui/bui_load.c:935` `static void aa_note(browser_window *w, const char *abs, const char *host)` -- A fetch thread asks: should `host` (pulled by the page at `abs`) be auto-allowed?
- `net_ctx_lock` (function) `gui/bui_load.c:967` `void net_ctx_lock(browser_window *w)` -- Everything a subresource fetch decides from the window, taken BEFORE the network: the resolved URL, its policy and...
- `net_ctx_unlock` (function) `gui/bui_load.c:968` `void net_ctx_unlock(browser_window *w)`
- `net_host_refused` (function) `gui/bui_load.c:970` `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
- `gui_sub_own` (function) `gui/bui_load.c:981` `static int gui_sub_own(gui_sub_prep *p)` -- void net_ctx_lock(browser_window *w)   { (void)w; pthread_mutex_lock(&g_net_mu); } void...
- `gui_sub_from` (function) `gui/bui_load.c:996` `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` -- Who asks: the document the caller published (an iframe's, spec/req_meta.md) or the page itself. * One that does not...
- `ext_page_prepare` (function) `gui/bui_load.c:1011` `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` -- An extension's own page asks (spec/ext_pages.md): gui_sub_perform serves its package, never * the network.
- `ext_net_prepare` (function) `gui/bui_load.c:1026` `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` -- An extension's background or page asks the network (spec/ext_background.md "Red"): only the hosts * its manifest...
- `gui_sub_prepare` (function) `gui/bui_load.c:1048` `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
- `gui_sub_deliver` (function) `gui/bui_load.c:1095` `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...` -- RSA-2048 leaf) at the relaxed strength: without it the page loads unstyled while * the user's explicit sovereignty...
- `ext_net_perform` (function) `gui/bui_load.c:1111` `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` -- if (rb == NULL) { sf_response_free(resp); return -1; } if (resp->body_len != 0) memcpy(rb, resp->body...
- `ext_sub_redirected` (function) `gui/bui_load.c:1134` `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...` -- An extension's webRequest sends a subresource elsewhere: a file of its own package, served here, or an * https...
- `gui_sub_perform` (function) `gui/bui_load.c:1152` `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...` -- The network half: touches no window state (the cache is module-level and locked). id links the * webRequest events...
- `gui_image_prepare` (function) `gui/bui_load.c:1252` `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
- `gui_sub_fetch` (function) `gui/bui_load.c:1257` `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...` -- One subresource, prepared and performed, following the redirects of extensions: each hop goes through the whole...
- `gui_subresource_fetch` (function) `gui/bui_load.c:1292` `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
- `gui_ext_fetch` (function) `gui/bui_load.c:1303` `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...` -- return -1; } int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t...
- `gui_net_ctx_free` (function) `gui/bui_load.c:1315` `void gui_net_ctx_free(void *p)`
- `gui_net_ctx_new` (function) `gui/bui_load.c:1322` `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
- `gui_net_ctx_retire` (function) `gui/bui_load.c:1337` `void gui_net_ctx_retire(gui_net_ctx *c)` -- if (w == NULL || w->cur_top == NULL) return NULL; gui_net_ctx *c = (gui_net_ctx *)calloc(1, sizeof *c); if (c ==...
- `gui_async_fetch` (function) `gui/bui_load.c:1344` `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `hb_is_allowlisted` (function) `gui/bui_load.c:1381` `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
- `gui_image_fetch` (function) `gui/bui_load.c:1397` `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `gui_image_fetch_bg` (function) `gui/bui_load.c:1410` `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...` -- The same fetch for the page's image_loader threads: a gui_net_ctx names the page.
- `proceed` (function) `gui/bui_load.c:1427` `* may proceed (cfg and pr->allowlisted are then set);`
- `prepare_fetch` (function) `gui/bui_load.c:1430` `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...` -- Builds cfg for url and applies the pre-fetch gates.

## gui/bui_mask_img.c
Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`
- `bui_paint_mask_image` (function) `gui/bui_mask_img.c:17` `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`

## gui/bui_media.c
Depends on: `gui/bui_shared.h`
- `bar` (function) `gui/bui_media.c:3` `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
- `video_feeder_thread` (function) `gui/bui_media.c:11` `static void *video_feeder_thread(void *arg);`
- `v_read` (function) `gui/bui_media.c:34` `static int v_read(int fd, void *buf, size_t n)` -- EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- `video_stop` (function) `gui/bui_media.c:90` `void video_stop(browser_window *w)`
- `hb_is_allowlisted` (function) `gui/bui_media.c:236` `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
- `video_feed_cancelled` (function) `gui/bui_media.c:244` `static int video_feed_cancelled(void *ctx)` -- Fetches a single resource (m3u8 or TS segment) under the full policy gates: impersonation, routing, auth...
- `video_fetch_ex` (function) `gui/bui_media.c:250` `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...` -- cancellable: the feeder's fetches stop as soon as the pipeline is torn down (seek, stop), * so the join never waits...
- `video_fetch` (function) `gui/bui_media.c:265` `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
- `video_play` (function) `gui/bui_media.c:275` `int video_play(browser_window *w, const char *m3u8_url)` -- Starts video playback from an m3u8 playlist URL.
- `video_pipeline_up` (function) `gui/bui_media.c:351` `static int video_pipeline_up(browser_window *w, size_t start_seg)` -- Spawns the decoder and the feeder thread starting at segment start_seg of the playlist already held in w->video_pl...
- `blocking` (function) `gui/bui_media.c:374` `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
- `video_seek_to` (function) `gui/bui_media.c:390` `void video_seek_to(browser_window *w, double t)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_position_s` (function) `gui/bui_media.c:398` `double video_position_s(const browser_window *w)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_toggle_pause` (function) `gui/bui_media.c:405` `void video_toggle_pause(browser_window *w)` -- Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the * audio sink; resume...
- `video_stop` (function) `gui/bui_media.c:420` `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
- `video_draw_rect` (function) `gui/bui_media.c:497` `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...` -- In fullscreen mode the video occupies the entire viewport (titlebar excluded * when CSD is active); otherwise the...
- `blit_video_frame` (function) `gui/bui_media.c:536` `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
- `paint_video_row` (function) `gui/bui_media.c:564` `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
- `row_line_slack` (function) `gui/bui_media.c:636` `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` -- Free space left on a row's LINE BOX after its last fragment, or a negative/zero value when the line is full.

## gui/bui_menu.c
Depends on: `gui/browser_ui_internal.h`
- `text_baseline` (function) `gui/bui_menu.c:31` `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
- `zoom_button` (function) `gui/bui_menu.c:37` `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
- `paint_zoom_row` (function) `gui/bui_menu.c:43` `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
- `bui_paint_menu` (function) `gui/bui_menu.c:79` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`

## gui/bui_minsize.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `box_edges_x` (function) `gui/bui_minsize.c:6` `static double box_edges_x(const pv_box_def *d)`
- `sized_box_below` (function) `gui/bui_minsize.c:13` `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` -- The outermost box strictly between run `bk` and the item's root box that declares a px width, * or -1: whatever it...
- `run_compressible` (function) `gui/bui_minsize.c:27` `static int run_compressible(const rd_block *bk)` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `flow_min_content_w` (function) `gui/bui_minsize.c:32` `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `item_min_contribution` (function) `gui/bui_minsize.c:75` `static double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
   ...` -- +e; v = measure_inner_w(cr, w, th, doc, k, e, FLEX_MIN_MEASURE_W, root); } if (v > best) best = v; k = e; } return...
- `cont_min_content_w` (function) `gui/bui_minsize.c:96` `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all of its items side by...
- `item_min_content_w` (function) `gui/bui_minsize.c:121` `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of the CONTENT of an item of container cid, its root box's edges out.
- `flex_item_min_main` (function) `gui/bui_minsize.c:147` `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...
- `grid_item_cell` (function) `gui/bui_minsize.c:176` `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
- `grid_flow_columns` (function) `gui/bui_minsize.c:190` `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
- `grid_template` (function) `gui/bui_minsize.c:202` `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` -- The template of container cd over ncols columns.
- `grid_solve_columns` (function) `gui/bui_minsize.c:211` `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
- `grid_intrinsic_w` (function) `gui/bui_minsize.c:248` `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`

## gui/bui_mse.c
Depends on: `gui/bui_shared.h`
- `mse_answer` (function) `gui/bui_mse.c:14` `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)`
- `mse_release` (function) `gui/bui_mse.c:15` `static void mse_release(void *ctx)`
- `mse_for_tab` (function) `gui/bui_mse.c:19` `msp_hub *mse_for_tab(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_for_frame` (function) `gui/bui_mse.c:26` `void *mse_for_frame(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_close_frame` (function) `gui/bui_mse.c:27` `void mse_close_frame(void *engine)`
- `paint_mse_frame` (function) `gui/bui_mse.c:33` `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    doub...` -- msp_hub *mse_for_tab(tab *t) { msp_hub *h = msp_new(1); if (h != NULL) tab_set_mse(t, mse_answer, msp_ref(h)...
- `mse_gap` (function) `gui/bui_mse.c:62` `static uint64_t mse_gap(const browser_window *w)`
- `mse_timeout` (function) `gui/bui_mse.c:68` `int mse_timeout(browser_window *w, uint64_t now)` -- cairo_fill(cr); cairo_restore(cr); } cairo_surface_destroy(s); msp_unlock_frame(w->live.mse); return ok; } static...
- `mse_step` (function) `gui/bui_mse.c:79` `void mse_step(browser_window *w)`
- `video_display_size` (function) `gui/bui_mse.c:97` `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
             ...` -- The used size of a <video>'s content box (CSS 2.1 10.3.2, 10.6.2): the declared axes, the other * one by the aspect...
- `video_row_rect` (function) `gui/bui_mse.c:119` `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
       ...` -- Where a video row's content box lands: inside its own margin, border and padding.

## gui/bui_nav.c
Depends on: `gui/bui_shared.h`
- `reference` (function) `gui/bui_nav.c:23` `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
- `do_load_as` (function) `gui/bui_nav.c:31` `void do_load_as(browser_window *w, const char *url, nav_cause why)` -- Resolves a clicked link's raw href against the current page location through the pure navigation policy and, only...
- `tab_new_from_page` (function) `gui/bui_nav.c:38` `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` -- hostile content cannot drive an unsafe load. /* Navigates to an internal page (spec/about_page.md) with a history...
- `follow_link` (function) `gui/bui_nav.c:49` `static void follow_link(browser_window *w, const char *href)`
- `load` (function) `gui/bui_nav.c:58` `* without a load (spec/anchor.md);`
- `open_link_background` (function) `gui/bui_nav.c:82` `void open_link_background(browser_window *w, const char *href)` -- Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the...
- `set_page_url` (function) `gui/bui_nav.c:105` `void set_page_url(browser_window *w, const char *url)` -- Makes url the page's base (link/image resolution) without touching the cached * source: after pushState the...
- `gui_ws_emit` (function) `gui/bui_nav.c:112` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
- `gui_frame_top_msg` (function) `gui/bui_nav.c:143` `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` -- fh_top_msg_fn: a frame posted to the top document.
- `frames_drain` (function) `gui/bui_nav.c:156` `void frames_drain(browser_window *w)` -- Delivers the queued frame messages to the top document, one at a time.
- `frames_apply` (function) `gui/bui_nav.c:170` `static void frames_apply(browser_window *w, const tab_page *page)` -- void frames_drain(browser_window *w) { if (w->frame_draining) return; w->frame_draining = 1; while (w->live.frame_qn...
- `ws_apply_ops` (function) `gui/bui_nav.c:193` `void ws_apply_ops(browser_window *w, const tab_page *page)`
- `sf_ws_url_check` (function) `gui/bui_nav.c:204` `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
- `apply_history_ops` (function) `gui/bui_nav.c:234` `void apply_history_ops(browser_window *w, const tab_page *page)` -- Mirrors the page's history.pushState/replaceState into the session history (spec/js_dom.md 7e): same-document...
- `history_step` (function) `gui/bui_nav.c:246` `void history_step(browser_window *w, int steps)` -- Moves steps entries through the session history (negative = back).
- `refresh_fragment_target` (function) `gui/bui_nav.c:288` `static void refresh_fragment_target(browser_window *w)` -- Re-points :target at the current entry's fragment after Back/Forward within a document * (spec/anchor.md 3c): the...
- `gui_navigate` (function) `gui/bui_nav.c:305` `browser_status gui_navigate(browser_window *w, const char *url)` -- Every new navigation from this window: the entry being left keeps its scroll (Back to it * restores it...
- `page_render_caps` (function) `gui/bui_nav.c:313` `static rdp_caps page_render_caps(const browser_window *w)` -- The caps a document of THIS page is rendered with: the user's toggles widened by the host's trust * (webcaps)...
- `tab_index_of_uid` (function) `gui/bui_nav.c:319` `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
- `tab_top_url` (function) `gui/bui_nav.c:329` `static const char *tab_top_url(const browser_window *w, int idx)` -- } /* --- script-opened windows (spec/popup_link.md) --- int tab_index_of_uid(const browser_window *w, uint32_t uid)...
- `win_enqueue` (function) `gui/bui_nav.c:335` `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                   ...` -- Records a cross-window action for win_drain.
- `popup_open` (function) `gui/bui_nav.c:352` `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` -- Opens a WindowProxy target in a new tab and links it to its opener (token 0 = noopener). "" is * about:blank.
- `window_url` (function) `gui/bui_nav.c:368` `static const char *window_url(const browser_window *w, uint32_t uid)` -- The WIN_* ops a page recorded: each is routed by popup_link and becomes a queued action.
- `frame_owner_tab` (function) `gui/bui_nav.c:380` `static int frame_owner_tab(const browser_window *w, uint32_t uid)` -- matched against the receiver's CURRENT origin with the iframe rule. /* The current URL of window uid: a tab's...
- `win_apply_ops` (function) `gui/bui_nav.c:388` `static void win_apply_ops(browser_window *w, const tab_page *page)`
- `gui_frame_uid` (function) `gui/bui_nav.c:417` `static uint32_t gui_frame_uid(void *ctx)` -- char *m = (bl <= FBK_MAX_MSG * 4) ?
- `gui_frame_win` (function) `gui/bui_nav.c:425` `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` -- fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run * here: the frame host...
- `gui_port_hook` (function) `gui/bui_nav.c:452` `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` -- Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and * writes the ones the...
- `split3` (function) `gui/bui_nav.c:471` `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...` -- mp_ref r[MP_MAX_PER_MSG]; int k = mp_parse(ports, len, r, MP_MAX_PER_MSG); size_t n = 0; for (int i = 0; i < k; ++i)...
- `win_enqueue_msg` (function) `gui/bui_nav.c:486` `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` -- const char **rest, size_t *rl) { const char *a = memchr(d, '\n', n); if (a == NULL) return -1; hl = (size_t)(a - d)...
- `win_apply_ops_as` (function) `gui/bui_nav.c:502` `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
- `has_live_popup` (function) `gui/bui_nav.c:630` `static int has_live_popup(const browser_window *w, uint32_t uid)` -- memset(&page, 0, sizeof page); if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)...
- `win_background_ticks` (function) `gui/bui_nav.c:639` `int win_background_ticks(browser_window *w, uint64_t now)` -- A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls...
- `more` (function) `gui/bui_nav.c:657` `* more (a reply, a close);`
- `win_drain` (function) `gui/bui_nav.c:658` `void win_drain(browser_window *w)` -- Runs the queued cross-window actions from the event loop, oldest first.
- `focus_follow_page` (function) `gui/bui_nav.c:697` `void focus_follow_page(browser_window *w, dom_node_id node)` -- The page's focus moved (a script's focus(), a label): the control painted for it takes the keyboard, natively.
- `apply_click_result` (function) `gui/bui_nav.c:713` `int apply_click_result(browser_window *w, tab_page *page)`
- `control_of_node` (function) `gui/bui_nav.c:792` `static const rd_block *control_of_node(const browser_window *w, int node, int type)` -- location.hash= / href='#x' (spec/anchor.md 3b): a same-document fragment navigation, after the view the handler...
- `form_has_password` (function) `gui/bui_nav.c:800` `static int form_has_password(const browser_window *w, int node)`
- `input_pump` (function) `gui/bui_nav.c:810` `void input_pump(browser_window *w)` -- } return NULL; } static int form_has_password(const browser_window *w, int node) { const rd_block *b =...
- `input_post` (function) `gui/bui_nav.c:820` `void input_post(browser_window *w, iq_item *it)` -- return 0; } /* Starts the next queued event on the page's worker, unless it is busy. void input_pump(browser_window...
- `input_default` (function) `gui/bui_nav.c:830` `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` -- What the window does after the page saw the event (activation behavior). navigated: a handler * already left this...
- `key_wait_step` (function) `gui/bui_nav.c:873` `int key_wait_step(browser_window *w, uint64_t now)` -- Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).
- `on_tab_async` (function) `gui/bui_nav.c:889` `void on_tab_async(browser_window *w)` -- Completion of the tab's background job (a tick, geometry or an input event).
- `settle_page` (function) `gui/bui_nav.c:929` `void settle_page(browser_window *w)` -- size_t lines_after = fb_buffer_count(&tp.console); int handled = apply_click_result(w, &tp); if (same_doc &&...
- `vcl_layout` (function) `gui/bui_nav.c:947` `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
- `input_at_point` (function) `gui/bui_nav.c:1025` `const rd_block *input_at_point(browser_window *w, double px, double py)`
- `GET` (function) `gui/bui_nav.c:1054` `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`

## gui/bui_oof.c
Depends on: `gui/bui_shared.h`
- `box_path_of` (function) `gui/bui_oof.c:19` `static int box_path_of(const rd_doc *doc, int block_id, int *out)` -- Box path root..block_id via the box-def parent_id chain (root first), written into * out (bounded by RC_BOX_STACK_MAX).
- `oof_static_xy` (function) `gui/bui_oof.c:39` `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                     ...` -- Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would...
- `rc_box_is_open` (function) `gui/bui_oof.c:69` `int rc_box_is_open(const rc_state *s, int bid)` -- Below the previous sibling's bottom margin, which waits in prev_bottom until the next * in-flow block spends it....
- `flex_container_of` (function) `gui/bui_oof.c:75` `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
- `oof_static_note` (function) `gui/bui_oof.c:83` `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
- `oof_static_shift` (function) `gui/bui_oof.c:91` `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
- `trim_trailing_oof` (function) `gui/bui_oof.c:117` `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` -- The end of container `cont`'s run range [i, j) without the out-of-flow boxes that come after it: * they are outside...
- `opens_inline_block` (function) `gui/bui_oof.c:130` `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` -- they are outside its box, so their static position is below it, not its row's top. static size_t...
- `band_parent_box` (function) `gui/bui_oof.c:142` `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` -- The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the * founder carries no box of its own...
- `band_common_box_ex` (function) `gui/bui_oof.c:149` `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
- `band_common_box` (function) `gui/bui_oof.c:174` `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
- `context` (function) `gui/bui_oof.c:236` `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
- `row` (function) `gui/bui_oof.c:240` `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
- `float_leads_with_child` (function) `gui/bui_oof.c:246` `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` -- The float's first run belongs to a block INSIDE the float: a float is a block formatting * context, so that block's...
- `layout_float_band` (function) `gui/bui_oof.c:252` `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
- `whole` (function) `gui/bui_oof.c:459` `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
- `flow` (function) `gui/bui_oof.c:659` `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
- `it` (function) `gui/bui_oof.c:678` `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
- `several` (function) `gui/bui_oof.c:741` `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if ...`
- `OUTER` (function) `gui/bui_oof.c:754` `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
- `yet` (function) `gui/bui_oof.c:773` `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
- `band_is_one_float` (function) `gui/bui_oof.c:789` `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` -- Content is text or a sized atom: an icon-and-caret toggle (two empty * inline-blocks in a flex `a`) is still the...
- `float_goes_under` (function) `gui/bui_oof.c:799` `static int float_goes_under(const rc_state *s, const rd_block *b)` -- return text; } /* One floated element makes up the whole band [i, j). static int band_is_one_float(const rd_doc...
- `opens_bfc` (function) `gui/bui_oof.c:809` `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` -- return 1; } /* The float of block b goes under every live one, which keep shortening the lines beside them. static...
- `layout_doc` (function) `gui/bui_oof.c:844` `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
- `chain` (function) `gui/bui_oof.c:910` `* chain (the box that left the normal flow at this pen position);`
- `anchor` (function) `gui/bui_oof.c:1035` `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
- `key` (function) `gui/bui_oof.c:1132` `* founders splits by key (stories, rail, footer nav each take * their column);`
- `inline` (function) `gui/bui_oof.c:1134` `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
- `have` (function) `gui/bui_oof.c:1177` `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
- `first` (function) `gui/bui_oof.c:1214` `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);`
- `standalone` (function) `gui/bui_oof.c:1218` `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
- `line` (function) `gui/bui_oof.c:1272` `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...`

## gui/bui_pagemenu.c
Depends on: `gui/bui_shared.h`, `include/data_url.h`, `include/page_menu.h`
- `pagemenu_close` (function) `gui/bui_pagemenu.c:34` `void pagemenu_close(browser_window *w)`
- `click_of` (function) `gui/bui_pagemenu.c:45` `static xu_ctx click_of(const struct page_menu *m)`
- `fill` (function) `gui/bui_pagemenu.c:50` `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` -- w->pmenu = NULL; if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page); free(m); }...
- `place` (function) `gui/bui_pagemenu.c:80` `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
- `link_address` (function) `gui/bui_pagemenu.c:86` `static char *link_address(const browser_window *w, const char *href)` -- const pm_row *p = &m->rows[i]; double kw = p->keys[0] != '\0' ? measure_slice(cr, p->keys, strlen(p->keys)) + 24.0...
- `image_address` (function) `gui/bui_pagemenu.c:95` `static char *image_address(const browser_window *w, const char *src)`
- `fetchable` (function) `gui/bui_pagemenu.c:102` `static int fetchable(const char *url)`
- `field_focus` (function) `gui/bui_pagemenu.c:104` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
- `tell_page` (function) `gui/bui_pagemenu.c:115` `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` -- static int fetchable(const char *url) { return url != NULL && strncmp(url, "https://", 8) == 0; } void...
- `page_hears` (function) `gui/bui_pagemenu.c:127` `static int page_hears(const browser_window *w)`
- `open_chrome` (function) `gui/bui_pagemenu.c:130` `static void open_chrome(browser_window *w, struct page_menu *m)` -- double top, h; content_geometry(w, &top, &h); iq_item it; iq_item_init(&it, IQ_MOUSE, (int)node)...
- `pagemenu_open` (function) `gui/bui_pagemenu.c:156` `void pagemenu_open(browser_window *w, double x, double y, int force)`
- `pagemenu_release` (function) `gui/bui_pagemenu.c:216` `void pagemenu_release(browser_window *w, double x, double y)`
- `pagemenu_allowed` (function) `gui/bui_pagemenu.c:223` `void pagemenu_allowed(browser_window *w, int prevented)`
- `pagemenu_step` (function) `gui/bui_pagemenu.c:230` `int pagemenu_step(browser_window *w, uint64_t now)`
- `search_for` (function) `gui/bui_pagemenu.c:237` `static void search_for(browser_window *w, const char *text)`
- `take` (function) `gui/bui_pagemenu.c:246` `static void take(browser_window *w, int row)`
- `pagemenu_shown` (function) `gui/bui_pagemenu.c:285` `int pagemenu_shown(const browser_window *w)`
- `pagemenu_press` (function) `gui/bui_pagemenu.c:287` `int pagemenu_press(browser_window *w, double x, double y)`
- `pagemenu_motion` (function) `gui/bui_pagemenu.c:300` `int pagemenu_motion(browser_window *w, double x, double y)`
- `pagemenu_key` (function) `gui/bui_pagemenu.c:310` `int pagemenu_key(browser_window *w, xkb_keysym_t sym)`
- `pagemenu_paint` (function) `gui/bui_pagemenu.c:328` `void pagemenu_paint(cairo_t *cr, browser_window *w)`

## gui/bui_paint.c
Depends on: `gui/bui_shared.h`
- `row_align_offset` (function) `gui/bui_paint.c:17` `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `atom_hosts_offset` (function) `gui/bui_paint.c:24` `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `align_inline_boxes` (function) `gui/bui_paint.c:36` `void align_inline_boxes(rc_layout *L, double content_w)`
- `upstream` (function) `gui/bui_paint.c:78` `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
- `box_path` (function) `gui/bui_paint.c:106` `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/bui_paint.c:119` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/bui_paint.c:143` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/bui_paint.c:181` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/bui_paint.c:221` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/bui_paint.c:285` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/bui_paint.c:289` `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
- `grad_stop` (function) `gui/bui_paint.c:316` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/bui_paint.c:331` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `spaced` (function) `gui/bui_paint.c:362` `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
- `paint_bg_layer` (function) `gui/bui_paint.c:395` `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/bui_paint.c:441` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/bui_paint.c:488` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `snap_to_device` (function) `gui/bui_paint.c:517` `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` -- Moves a rectangle's edges to whole device pixels, as Firefox does at paint time: a 1px border on a * fractional edge...
- `paint_box_decoration` (function) `gui/bui_paint.c:529` `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
- `layer` (function) `gui/bui_paint.c:598` `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
- `cairo_set_dash` (function) `gui/bui_paint.c:634` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:637` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/bui_paint.c:673` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/bui_paint.c:707` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:709` `cairo_set_dash(cr, (double[])`
- `paint_inline_replaced` (function) `gui/bui_paint.c:719` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- if (style == CSS_TDS_DASHED) { double on = 4.0 * thick, off = 2.0 * thick; cairo_set_dash(cr, (double[]){ on, off }...
- `exactly` (function) `gui/bui_paint.c:730` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/bui_paint.c:760` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/bui_paint.c:771` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/bui_paint.c:792` `void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/bui_paint.c:803` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/bui_paint.c:809` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/bui_paint.c:831` `void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/bui_paint.c:881` `void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/bui_paint.c:891` `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
- `paint_content_row_ex` (function) `gui/bui_paint.c:897` `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
- `bg` (function) `gui/bui_paint.c:952` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/bui_paint.c:1119` `int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...

## gui/bui_pane.c
Depends on: `gui/bui_shared.h`
- `pane_new` (function) `gui/bui_pane.c:22` `doc_pane *pane_new(int view_w, int view_h)`
- `drop_layout` (function) `gui/bui_pane.c:37` `static void drop_layout(doc_pane *p)`
- `pane_free` (function) `gui/bui_pane.c:44` `void pane_free(doc_pane *p)`
- `pane_set_fonts` (function) `gui/bui_pane.c:55` `void pane_set_fonts(doc_pane *p, pgl_fonts *f)`
- `pane_ready` (function) `gui/bui_pane.c:64` `int pane_ready(const doc_pane *p)`
- `lay_out` (function) `gui/bui_pane.c:66` `static void lay_out(doc_pane *p)`
- `follow_focus` (function) `gui/bui_pane.c:87` `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)` -- The control of the focused element; its caret keeps its distance to the end of the text, which is * what typing and...
- `focused_field` (function) `gui/bui_pane.c:100` `static tf_field *focused_field(doc_pane *p)`
- `pane_set` (function) `gui/bui_pane.c:105` `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...`
- `pane_focus` (function) `gui/bui_pane.c:126` `void pane_focus(doc_pane *p, dom_node_id focus)`
- `pane_focused` (function) `gui/bui_pane.c:127` `dom_node_id pane_focused(const doc_pane *p)`
- `pane_caret` (function) `gui/bui_pane.c:129` `void pane_caret(doc_pane *p, int delta, int edge)`
- `pane_height` (function) `gui/bui_pane.c:137` `int pane_height(const doc_pane *p)`
- `paint_thumb` (function) `gui/bui_pane.c:143` `static void paint_thumb(cairo_t *cr, const doc_pane *p)` -- void pane_caret(doc_pane *p, int delta, int edge) { tf_field *f = focused_field(p); if (f == NULL) return; if (edge...
- `pane_paint` (function) `gui/bui_pane.c:151` `cairo_surface_t *pane_paint(doc_pane *p)`
- `pane_hit` (function) `gui/bui_pane.c:168` `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)`
- `pane_select` (function) `gui/bui_pane.c:180` `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...`
- `pane_wheel` (function) `gui/bui_pane.c:195` `int pane_wheel(doc_pane *p, double x, double y, double delta)`
- `pane_geometry` (function) `gui/bui_pane.c:212` `void pane_geometry(const doc_pane *p, jg_table *g)`

## gui/bui_popup.c
Depends on: `gui/bui_shared.h`
- `action_ext` (function) `gui/bui_popup.c:39` `size_t action_ext(const browser_window *w, int k)` -- int              pw;       /* panel width: the painted content's, clamped int              x0;       /* blank...
- `ext_action_count` (function) `gui/bui_popup.c:49` `int ext_action_count(const browser_window *w)`
- `ext_action_name` (function) `gui/bui_popup.c:55` `const char *ext_action_name(const browser_window *w, int k)`
- `ext_panel_action` (function) `gui/bui_popup.c:60` `int ext_panel_action(const browser_window *w)`
- `panel_rect` (function) `gui/bui_popup.c:65` `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...` -- while (c < (int)CHL_MAX_ACTIONS && action_ext(w, c) != (size_t)-1) ++c; return c; } const char...
- `panel_tab` (function) `gui/bui_popup.c:110` `static tab *panel_tab(const struct ext_panel *p)`
- `panel_repaint` (function) `gui/bui_popup.c:112` `static void panel_repaint(browser_window *w, struct ext_panel *p)`
- `panel_navigate` (function) `gui/bui_popup.c:125` `static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to)` -- static void panel_repaint(browser_window *w, struct ext_panel *p) { if (p->surf != NULL)...
- `panel_apply` (function) `gui/bui_popup.c:139` `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` -- static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to) { char id[256], path[1024]; const...
- `panel_unload` (function) `gui/bui_popup.c:177` `static void panel_unload(struct ext_panel *p)` -- memset(&an, 0, sizeof an); memset(&next, 0, sizeof next); memcpy(p->url, pg->nav_url, strlen(pg->nav_url) + 1); if...
- `ext_panel_close` (function) `gui/bui_popup.c:195` `void ext_panel_close(browser_window *w)`
- `panel_load` (function) `gui/bui_popup.c:207` `static int panel_load(browser_window *w, struct ext_panel *p)` -- } void ext_panel_close(browser_window *w) { select_close(w); struct ext_panel *p = w->xpanel; if (p == NULL) return...
- `ext_panel_open` (function) `gui/bui_popup.c:217` `void ext_panel_open(browser_window *w, int action)`
- `ext_panel_deliver` (function) `gui/bui_popup.c:250` `int ext_panel_deliver(browser_window *w, fetch_job *j)` -- if (p->uid == 0) p->uid = ++w->next_tab_uid; int r = snprintf(p->url, sizeof p->url, "moz-extension://%s/%s", id...
- `ext_panel_uid` (function) `gui/bui_popup.c:272` `uint32_t ext_panel_uid(const browser_window *w, size_t ext)`
- `ext_panel_owns` (function) `gui/bui_popup.c:276` `int ext_panel_owns(const browser_window *w, uint32_t uid)`
- `panel_pump` (function) `gui/bui_popup.c:281` `static void panel_pump(struct ext_panel *p)` -- tab_page_free(&pg); if (w->xpanel == p) panel_pump(p); return 1; } uint32_t ext_panel_uid(const browser_window *w...
- `panel_post` (function) `gui/bui_popup.c:308` `static void panel_post(struct ext_panel *p, iq_item *it)`
- `ext_panel_select` (function) `gui/bui_popup.c:313` `void ext_panel_select(browser_window *w, dom_node_id node, int option)`
- `ext_panel_event` (function) `gui/bui_popup.c:322` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
- `ext_panel_fd` (function) `gui/bui_popup.c:336` `int ext_panel_fd(const browser_window *w)`
- `panel_follow` (function) `gui/bui_popup.c:342` `static void panel_follow(browser_window *w, struct ext_panel *p, const char *href)` -- it.msg_kind = kind; if ((it.value = (char *)malloc(len + 1)) == NULL) return; if (len != 0) memcpy(it.value, data...
- `ext_panel_async` (function) `gui/bui_popup.c:348` `void ext_panel_async(browser_window *w)`
- `ext_panel_timeout` (function) `gui/bui_popup.c:377` `int ext_panel_timeout(const browser_window *w, uint64_t now)`
- `ext_panel_step` (function) `gui/bui_popup.c:383` `void ext_panel_step(browser_window *w)`
- `panel_at` (function) `gui/bui_popup.c:388` `static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, dou...` -- if (w->xpanel == p) panel_pump(p); } int ext_panel_timeout(const browser_window *w, uint64_t now) { const struct...
- `post_mouse` (function) `gui/bui_popup.c:396` `static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, doubl...`
- `ext_panel_press` (function) `gui/bui_popup.c:407` `int ext_panel_press(browser_window *w, double px, double py)`
- `ext_panel_release` (function) `gui/bui_popup.c:434` `int ext_panel_release(browser_window *w, double px, double py)`
- `ext_panel_motion` (function) `gui/bui_popup.c:455` `int ext_panel_motion(browser_window *w, double px, double py)`
- `ext_panel_cursor` (function) `gui/bui_popup.c:476` `int ext_panel_cursor(const browser_window *w)`
- `ext_panel_wheel` (function) `gui/bui_popup.c:480` `int ext_panel_wheel(browser_window *w, double px, double py, double delta)`
- `ext_panel_key` (function) `gui/bui_popup.c:494` `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)`
- `ext_panel_editing` (function) `gui/bui_popup.c:519` `int ext_panel_editing(const browser_window *w)`
- `ext_panel_paint` (function) `gui/bui_popup.c:523` `void ext_panel_paint(cairo_t *cr, browser_window *w)`

## gui/bui_replaced.c
Depends on: `gui/bui_shared.h`
- `replaced_edges` (function) `gui/bui_replaced.c:12` `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_is_oof_root` (function) `gui/bui_replaced.c:38` `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` -- Whether b is the root of the out-of-flow subtree doc lays out: the column it is given already is its * percentage of...
- `repl_avail` (function) `gui/bui_replaced.c:44` `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
- `repl_edges_x` (function) `gui/bui_replaced.c:56` `double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/bui_replaced.c:60` `double repl_edges_y(const repl_edges *e)`
- `repl_ascent` (function) `gui/bui_replaced.c:108` `double repl_ascent(const rd_block *b, double h, double font_px)` -- The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says...
- `repl_fx_begin` (function) `gui/bui_replaced.c:119` `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...` -- Opens the group a replaced element composes in; repl_fx_end closes it.
- `repl_fx_end` (function) `gui/bui_replaced.c:142` `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
- `paint_svg_at` (function) `gui/bui_replaced.c:151` `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/bui_replaced.c:169` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_svg_box` (function) `gui/bui_replaced.c:178` `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...

## gui/bui_select.c
Depends on: `gui/bui_shared.h`
- `select_rows` (function) `gui/bui_select.c:35` `size_t select_rows(const char *opts, sm_opt **out)`
- `select_close` (function) `gui/bui_select.c:41` `void select_close(browser_window *w)`
- `box_of` (function) `gui/bui_select.c:50` `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)`
- `show_row` (function) `gui/bui_select.c:56` `static void show_row(browser_window *w, int row)`
- `anchor_of` (function) `gui/bui_select.c:65` `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` -- double top = toolbar_top(w) + UI_TOOLBAR_H; return sm_place(m->ax, m->ay, m->aw, m->ah, m->want_w, m->n, SEL_ROW_H...
- `open_list` (function) `gui/bui_select.c:93` `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...`
- `select_open` (function) `gui/bui_select.c:121` `void select_open(browser_window *w, const rd_block *b)`
- `select_open_panel` (function) `gui/bui_select.c:130` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...`
- `select_open_focused` (function) `gui/bui_select.c:134` `int select_open_focused(browser_window *w, xkb_keysym_t sym)`
- `pick` (function) `gui/bui_select.c:148` `static void pick(browser_window *w, int row)` -- The user took row: the page's own script changes the control and hears about it; without script * the window...
- `select_press` (function) `gui/bui_select.c:167` `int select_press(browser_window *w, double x, double y)`
- `select_release` (function) `gui/bui_select.c:180` `int select_release(browser_window *w)`
- `select_motion` (function) `gui/bui_select.c:186` `int select_motion(browser_window *w, double x, double y)`
- `select_wheel` (function) `gui/bui_select.c:198` `int select_wheel(browser_window *w, double delta)`
- `type_ahead` (function) `gui/bui_select.c:210` `static void type_ahead(browser_window *w, const char *utf8, size_t n)`
- `select_key` (function) `gui/bui_select.c:223` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)`
- `select_paint` (function) `gui/bui_select.c:248` `void select_paint(cairo_t *cr, browser_window *w)`


Next: [API_p5.md](API_p5.md)
