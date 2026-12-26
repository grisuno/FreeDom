# API (page 5 of 32)
Previous: [API_p4.md](API_p4.md)

## gui/bui_measure.c
Depends on: `gui/browser_ui_internal.h`, `gui/bui_layout.h`, `gui/bui_shared.h`
- `ask_unref` (function) `gui/bui_measure.c:28` `static void ask_unref(layout_ask *a)`
- `ask_settle` (function) `gui/bui_measure.c:38` `static void ask_settle(layout_ask *a, int state)`
- `measure_drop` (function) `gui/bui_measure.c:45` `void measure_drop(layout_ask *a)`
- `measure_doc` (function) `gui/bui_measure.c:52` `static int measure_doc(browser_window *w, rd_doc *doc, jg_table *out)` -- static void ask_settle(layout_ask *a, int state) { pthread_mutex_lock(&a->mu); if (a->state == 0) a->state = state...
- `frame_block` (function) `gui/bui_measure.c:79` `static const rd_block *frame_block(const rd_doc *doc, int token)`
- `inner_frame_box` (function) `gui/bui_measure.c:88` `static int inner_frame_box(const browser_window *w, const char *name, int token, int *bw, int *bh)` -- cairo_surface_destroy(s); free(mw); return 0; } static const rd_block *frame_block(const rd_doc *doc, int token) {...
- `frame_box` (function) `gui/bui_measure.c:110` `static int frame_box(browser_window *w, const char *name, int *bw, int *bh)` -- const rd_block *b = ok ? frame_block(doc, token) : NULL; if (b != NULL) { const jg_rect *r = jg_finish(&g) == 0 ?...
- `measure_in_frame` (function) `gui/bui_measure.c:129` `static int measure_in_frame(browser_window *w, layout_ask *a)` -- frame_view_size(w, b, bw, bh); const ui_image *slot = find_image(w, b->href); if (b->box_w_pct != 0 && (slot == NULL...
- `measure_wanted` (function) `gui/bui_measure.c:137` `int measure_wanted(const fetch_job *j)`
- `measure_answer` (function) `gui/bui_measure.c:139` `void measure_answer(browser_window *w, layout_ask *a)`
- `measure_here` (function) `gui/bui_measure.c:143` `int measure_here(void *ctx, const pv_view *view, jg_table *out)`
- `ask_new` (function) `gui/bui_measure.c:153` `static layout_ask *ask_new(fetch_job **job)` -- void measure_answer(browser_window *w, layout_ask *a) { ask_settle(a, (a->frame != NULL ? measure_in_frame(w, a)...
- `ask_window` (function) `gui/bui_measure.c:167` `static int ask_window(layout_ask *a, fetch_job *j, int ready, int fd, const nt_token *nav, jg_tab...` -- static layout_ask *ask_new(fetch_job **job) { layout_ask *a = (layout_ask *)calloc(1, sizeof *a); fetch_job *j =...
- `measure_page` (function) `gui/bui_measure.c:191` `int measure_page(void *ctx, const pv_view *view, jg_table *out)`
- `measure_frame` (function) `gui/bui_measure.c:202` `int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out)`

## gui/bui_media.c
Depends on: `gui/bui_shared.h`
- `bar` (function) `gui/bui_media.c:3` `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
- `video_feeder_thread` (function) `gui/bui_media.c:11` `static void *video_feeder_thread(void *arg);`
- `v_read` (function) `gui/bui_media.c:34` `static int v_read(int fd, void *buf, size_t n)` -- EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- `video_stop` (function) `gui/bui_media.c:90` `void video_stop(browser_window *w)`
- `hb_is_allowlisted` (function) `gui/bui_media.c:238` `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
- `video_feed_cancelled` (function) `gui/bui_media.c:246` `static int video_feed_cancelled(void *ctx)` -- Fetches a single resource (m3u8 or TS segment) under the full policy gates: impersonation, routing, auth...
- `video_fetch_ex` (function) `gui/bui_media.c:252` `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...` -- cancellable: the feeder's fetches stop as soon as the pipeline is torn down (seek, stop), * so the join never waits...
- `video_fetch` (function) `gui/bui_media.c:267` `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
- `video_play` (function) `gui/bui_media.c:277` `int video_play(browser_window *w, const char *m3u8_url)` -- Starts video playback from an m3u8 playlist URL.
- `video_pipeline_up` (function) `gui/bui_media.c:353` `static int video_pipeline_up(browser_window *w, size_t start_seg)` -- Spawns the decoder and the feeder thread starting at segment start_seg of the playlist already held in w->video_pl...
- `blocking` (function) `gui/bui_media.c:376` `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
- `video_seek_to` (function) `gui/bui_media.c:392` `void video_seek_to(browser_window *w, double t)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_position_s` (function) `gui/bui_media.c:400` `double video_position_s(const browser_window *w)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_toggle_pause` (function) `gui/bui_media.c:407` `void video_toggle_pause(browser_window *w)` -- Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the * audio sink; resume...
- `video_stop` (function) `gui/bui_media.c:422` `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
- `video_draw_rect` (function) `gui/bui_media.c:498` `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...` -- } if (w->video_active) { uint8_t f = MD_FLUSH; v_write(w->decoder_cmd_fd, &f, 1); w->video_eof = 1; uint64_t one =...
- `blit_video_frame` (function) `gui/bui_media.c:538` `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
- `paint_video_row` (function) `gui/bui_media.c:566` `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
- `row_line_slack` (function) `gui/bui_media.c:642` `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` -- Free space left on a row's LINE BOX after its last fragment, or a negative/zero value when the line is full.

## gui/bui_menu.c
Depends on: `gui/browser_ui_internal.h`
- `text_baseline` (function) `gui/bui_menu.c:31` `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
- `zoom_button` (function) `gui/bui_menu.c:37` `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
- `paint_zoom_row` (function) `gui/bui_menu.c:43` `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
- `bui_paint_menu` (function) `gui/bui_menu.c:79` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`

## gui/bui_minsize.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `box_edges_x` (function) `gui/bui_minsize.c:6` `static double box_edges_x(const pv_box_def *d)`
- `sized_box_below` (function) `gui/bui_minsize.c:13` `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` -- The outermost box strictly between run `bk` and the item's root box that declares a px width or * `min-width...
- `run_compressible` (function) `gui/bui_minsize.c:27` `static int run_compressible(const rd_doc *doc, const rd_block *bk)` -- A replaced element sized or capped by a percentage is compressible: it contributes nothing to a * min-content size...
- `flow_min_content_w` (function) `gui/bui_minsize.c:34` `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- A replaced element sized or capped by a percentage is compressible: it contributes nothing to a * min-content size...
- `item_max_content_outer` (function) `gui/bui_minsize.c:85` `double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th,
         ...` -- Outer max-content size of the CONTENT of item [k, e) of container cid: what `min-width: * max-content` floors it at...
- `item_min_contribution` (function) `gui/bui_minsize.c:95` `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- Outer max-content size of the CONTENT of item [k, e) of container cid: what `min-width: * max-content` floors it at...
- `cont_min_content_w` (function) `gui/bui_minsize.c:120` `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all of its items side by...
- `item_min_content_w` (function) `gui/bui_minsize.c:145` `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of the CONTENT of an item of container cid, its root box's edges out.
- `box_min_content_w` (function) `gui/bui_minsize.c:165` `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
              ...` -- The preferred minimum width (CSS 2.1 10.3.7) of box `box` holding runs [b0, b1): its content's * min-content width...
- `flex_item_min_main` (function) `gui/bui_minsize.c:183` `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...
- `grid_item_cell` (function) `gui/bui_minsize.c:229` `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
- `grid_flow_columns` (function) `gui/bui_minsize.c:243` `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
- `grid_template` (function) `gui/bui_minsize.c:255` `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` -- The template of container cd over ncols columns.
- `grid_solve_columns` (function) `gui/bui_minsize.c:264` `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
- `grid_intrinsic_w` (function) `gui/bui_minsize.c:301` `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`
- `float_under` (function) `gui/bui_minsize.c:326` `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)` -- from[n] = k; to[n] = e; grid_item_cell(doc, k, cid, &cell[n]); ++n; } grid_flow_columns(cd, cell, n); /* auto-fill...
- `measure_float_lines_w` (function) `gui/bui_minsize.c:336` `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...` -- Max-content width of runs [b0, b1) when box root holds floats: those between two clears stand side by side, with the...

## gui/bui_motion.c
Depends on: `gui/bui_shared.h`
- `motion_document` (function) `gui/bui_motion.c:10` `void motion_document(browser_window *w)`
- `motion_forget` (function) `gui/bui_motion.c:21` `void motion_forget(browser_window *w)`
- `motion_frame` (function) `gui/bui_motion.c:27` `int motion_frame(browser_window *w)`
- `motion_background` (function) `gui/bui_motion.c:34` `void motion_background(const pv_box_def *def, rc_box *bx)`

## gui/bui_mse.c
Depends on: `gui/bui_shared.h`
- `mse_answer` (function) `gui/bui_mse.c:14` `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)`
- `mse_release` (function) `gui/bui_mse.c:15` `static void mse_release(void *ctx)`
- `mse_for_tab` (function) `gui/bui_mse.c:19` `msp_hub *mse_for_tab(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_for_frame` (function) `gui/bui_mse.c:26` `void *mse_for_frame(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_close_frame` (function) `gui/bui_mse.c:27` `void mse_close_frame(void *engine)`
- `paint_mse_frame` (function) `gui/bui_mse.c:33` `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    doub...` -- msp_hub *mse_for_tab(tab *t) { msp_hub *h = msp_new(1); if (h != NULL) tab_set_mse(t, mse_answer, msp_ref(h)...
- `mse_gap` (function) `gui/bui_mse.c:61` `static uint64_t mse_gap(const browser_window *w)`
- `mse_timeout` (function) `gui/bui_mse.c:67` `int mse_timeout(browser_window *w, uint64_t now)` -- cairo_fill(cr); cairo_restore(cr); } cairo_surface_destroy(s); msp_unlock_frame(w->live.mse); return ok; } static...
- `paint_media_bar` (function) `gui/bui_mse.c:83` `void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, dou...` -- Draws the bar of an element whose page asks for controls: an <audio> is its bar; over a picture it shows while...
- `media_bars_stale` (function) `gui/bui_mse.c:116` `int media_bars_stale(browser_window *w)` -- if (w->caps.js && w->nmbar < UI_MAX_MEDIA_BARS && blk->node_id != DOM_NODE_NONE) w->mbar[w->nmbar++] = b; if...
- `media_bar_press` (function) `gui/bui_mse.c:129` `int media_bar_press(browser_window *w, double px, double py)` -- /* 1 when what a painted bar shows is no longer so. int media_bars_stale(browser_window *w) { for (size_t i = 0; i <...
- `mse_step` (function) `gui/bui_mse.c:149` `void mse_step(browser_window *w)`
- `video_display_size` (function) `gui/bui_mse.c:167` `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
             ...` -- The used size of a <video>'s content box (CSS 2.1 10.3.2, 10.6.2): the declared axes, the other * one by the aspect...
- `video_row_rect` (function) `gui/bui_mse.c:194` `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
       ...` -- Where a video row's content box lands: inside its own margin, border and padding.

## gui/bui_nav.c
Depends on: `gui/bui_shared.h`
- `reference` (function) `gui/bui_nav.c:23` `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
- `do_load_as` (function) `gui/bui_nav.c:31` `void do_load_as(browser_window *w, const char *url, nav_cause why)` -- Resolves a clicked link's raw href against the current page location through the pure navigation policy and, only...
- `url_trusted` (function) `gui/bui_nav.c:37` `static int url_trusted(const browser_window *w, const char *url)`
- `nav_by` (function) `gui/bui_nav.c:42` `void nav_by(browser_window *w, const char *from, int trusted)`
- `tab_new_from_page` (function) `gui/bui_nav.c:49` `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why, const char *by)` -- } static int url_trusted(const browser_window *w, const char *url) { char host[256]; return url != NULL &&...
- `follow_link` (function) `gui/bui_nav.c:62` `static void follow_link(browser_window *w, const char *href)`
- `load` (function) `gui/bui_nav.c:71` `* without a load (spec/anchor.md);`
- `open_link_background` (function) `gui/bui_nav.c:99` `void open_link_background(browser_window *w, const char *href)` -- Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the...
- `set_page_url` (function) `gui/bui_nav.c:122` `void set_page_url(browser_window *w, const char *url)` -- Makes url the page's base (link/image resolution) without touching the cached * source: after pushState the...
- `gui_ws_emit` (function) `gui/bui_nav.c:129` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
- `gui_frame_top_msg` (function) `gui/bui_nav.c:160` `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` -- fh_top_msg_fn: a frame posted to the top document.
- `frames_drain` (function) `gui/bui_nav.c:173` `void frames_drain(browser_window *w)` -- Delivers the queued frame messages to the top document, one at a time.
- `frames_apply` (function) `gui/bui_nav.c:187` `static void frames_apply(browser_window *w, const tab_page *page)` -- void frames_drain(browser_window *w) { if (w->frame_draining) return; w->frame_draining = 1; while (w->live.frame_qn...
- `ws_apply_ops` (function) `gui/bui_nav.c:213` `void ws_apply_ops(browser_window *w, const tab_page *page)`
- `sf_ws_url_check` (function) `gui/bui_nav.c:224` `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
- `apply_history_ops` (function) `gui/bui_nav.c:254` `void apply_history_ops(browser_window *w, const tab_page *page)` -- Mirrors the page's history.pushState/replaceState into the session history (spec/js_dom.md 7e): same-document...
- `history_step` (function) `gui/bui_nav.c:266` `void history_step(browser_window *w, int steps)` -- Moves steps entries through the session history (negative = back).
- `refresh_fragment_target` (function) `gui/bui_nav.c:308` `static void refresh_fragment_target(browser_window *w)` -- Re-points :target at the current entry's fragment after Back/Forward within a document * (spec/anchor.md 3c): the...
- `gui_navigate` (function) `gui/bui_nav.c:325` `browser_status gui_navigate(browser_window *w, const char *url)` -- Every new navigation from this window: the entry being left keeps its scroll (Back to it * restores it...
- `page_render_caps` (function) `gui/bui_nav.c:333` `static rdp_caps page_render_caps(const browser_window *w)` -- The caps a document of THIS page is rendered with: the user's toggles widened by the host's trust * (webcaps)...
- `tab_index_of_uid` (function) `gui/bui_nav.c:339` `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
- `tab_top_url` (function) `gui/bui_nav.c:349` `static const char *tab_top_url(const browser_window *w, int idx)` -- } /* --- script-opened windows (spec/popup_link.md) --- int tab_index_of_uid(const browser_window *w, uint32_t uid)...
- `win_enqueue_from` (function) `gui/bui_nav.c:355` `static void win_enqueue_from(browser_window *w, int act, uint32_t dest, int kind, int id,
       ...` -- Records a cross-window action for win_drain.
- `win_enqueue` (function) `gui/bui_nav.c:373` `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, s...`
- `frame_owner_tab` (function) `gui/bui_nav.c:378` `static int frame_owner_tab(const browser_window *w, uint32_t uid)` -- c[len] = '\0'; } char *by = (from != NULL) ? strdup(from) : NULL; if (from != NULL && by == NULL) { free(c); return...
- `coop_keeps` (function) `gui/bui_nav.c:386` `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const cha...`
- `coop_adopt` (function) `gui/bui_nav.c:392` `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url)`
- `popup_open` (function) `gui/bui_nav.c:406` `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token, const char...` -- Opens a WindowProxy target in a new tab and links it to its opener (token 0 = noopener). "" is * about:blank.
- `window_url` (function) `gui/bui_nav.c:430` `static const char *window_url(const browser_window *w, uint32_t uid)` -- The WIN_* ops a page recorded: each is routed by popup_link and becomes a queued action.
- `win_apply_ops` (function) `gui/bui_nav.c:441` `static void win_apply_ops(browser_window *w, const tab_page *page)`
- `gui_frame_uid` (function) `gui/bui_nav.c:471` `static uint32_t gui_frame_uid(void *ctx)` -- char *m = (bl <= (multi ?
- `gui_frame_win` (function) `gui/bui_nav.c:479` `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` -- fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run * here: the frame host...
- `gui_port_hook` (function) `gui/bui_nav.c:506` `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` -- Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and * writes the ones the...
- `split3` (function) `gui/bui_nav.c:525` `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...` -- mp_ref r[MP_MAX_PER_MSG]; int k = mp_parse(ports, len, r, MP_MAX_PER_MSG); size_t n = 0; for (int i = 0; i < k; ++i)...
- `win_enqueue_msg` (function) `gui/bui_nav.c:540` `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` -- const char **rest, size_t *rl) { const char *a = memchr(d, '\n', n); if (a == NULL) return -1; hl = (size_t)(a - d)...
- `win_apply_ops_as` (function) `gui/bui_nav.c:556` `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
- `gesture` (function) `gui/bui_nav.c:591` `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);`
- `has_live_popup` (function) `gui/bui_nav.c:717` `static int has_live_popup(const browser_window *w, uint32_t uid)` -- memset(&page, 0, sizeof page); if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)...
- `win_background_ticks` (function) `gui/bui_nav.c:726` `int win_background_ticks(browser_window *w, uint64_t now)` -- A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls...
- `win_act_waits` (function) `gui/bui_nav.c:748` `static int win_act_waits(browser_window *w, size_t i, int filling)` -- Whether queued action i has to wait: its frame is running a script (delivering now would hold the window until it...
- `more` (function) `gui/bui_nav.c:756` `* more (a reply, a close);`
- `win_drain` (function) `gui/bui_nav.c:757` `int win_drain(browser_window *w)` -- Runs the queued cross-window actions from the event loop, oldest first.
- `focus_follow_page` (function) `gui/bui_nav.c:805` `void focus_follow_page(browser_window *w, dom_node_id node)` -- The page's focus moved (a script's focus(), a label): the control painted for it takes the keyboard, natively.
- `apply_click_result` (function) `gui/bui_nav.c:821` `int apply_click_result(browser_window *w, tab_page *page)`
- `control_of_node` (function) `gui/bui_nav.c:902` `static const rd_block *control_of_node(const browser_window *w, int node, int type)` -- location.hash= / href='#x' (spec/anchor.md 3b): a same-document fragment navigation, after the view the handler...
- `form_has_password` (function) `gui/bui_nav.c:910` `static int form_has_password(const browser_window *w, int node)`
- `input_pump` (function) `gui/bui_nav.c:920` `void input_pump(browser_window *w)` -- } return NULL; } static int form_has_password(const browser_window *w, int node) { const rd_block *b =...
- `input_post` (function) `gui/bui_nav.c:930` `void input_post(browser_window *w, iq_item *it)` -- return 0; } /* Starts the next queued event on the page's worker, unless it is busy. void input_pump(browser_window...
- `input_default` (function) `gui/bui_nav.c:940` `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` -- What the window does after the page saw the event (activation behavior). navigated: a handler * already left this...
- `key_wait_step` (function) `gui/bui_nav.c:983` `int key_wait_step(browser_window *w, uint64_t now)` -- Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).
- `on_tab_async` (function) `gui/bui_nav.c:999` `void on_tab_async(browser_window *w)` -- Completion of the tab's background job (a tick, geometry or an input event).
- `settle_page` (function) `gui/bui_nav.c:1039` `void settle_page(browser_window *w)` -- size_t lines_after = fb_buffer_count(&tp.console); int handled = apply_click_result(w, &tp); if (same_doc &&...
- `vcl_layout` (function) `gui/bui_nav.c:1057` `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
- `input_at_point` (function) `gui/bui_nav.c:1139` `const rd_block *input_at_point(browser_window *w, double px, double py)`
- `GET` (function) `gui/bui_nav.c:1168` `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`

## gui/bui_oof.c
Depends on: `gui/bui_shared.h`
- `box_path_of` (function) `gui/bui_oof.c:20` `int box_path_of(const rd_doc *doc, int block_id, int *out)` -- Box path root..block_id via the box-def parent_id chain (root first), written into out[RC_BOX_STACK_MAX].
- `oof_static_xy` (function) `gui/bui_oof.c:44` `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
  ...` -- Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would...
- `rc_box_is_open` (function) `gui/bui_oof.c:77` `int rc_box_is_open(const rc_state *s, int bid)` -- Below the previous sibling's bottom margin, which waits in prev_bottom until the next * in-flow block spends it....
- `inline_box_is_open` (function) `gui/bui_oof.c:84` `int inline_box_is_open(const rc_state *s, int bid)` -- in-flow block spends it. double gap = (s->pending_gap > 0.0 || s->prev_bottom < 0.0) ? s->pending_gap...
- `flex_container_of` (function) `gui/bui_oof.c:90` `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
- `oof_static_note` (function) `gui/bui_oof.c:98` `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
- `oof_static_shift` (function) `gui/bui_oof.c:106` `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
- `trim_trailing_oof` (function) `gui/bui_oof.c:132` `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` -- The end of container `cont`'s run range [i, j) without the out-of-flow boxes that come after it: * they are outside...
- `opens_inline_block` (function) `gui/bui_oof.c:145` `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` -- they are outside its box, so their static position is below it, not its row's top. static size_t...
- `band_parent_box` (function) `gui/bui_oof.c:157` `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` -- The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the * founder carries no box of its own...
- `band_common_box_ex` (function) `gui/bui_oof.c:164` `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
- `band_common_box` (function) `gui/bui_oof.c:189` `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
- `table_outer_box` (function) `gui/bui_oof.c:195` `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)` -- The box around table cd, which has none of its own and spans runs [start, end).
- `context` (function) `gui/bui_oof.c:266` `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
- `row` (function) `gui/bui_oof.c:270` `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
- `float_leads_with_child` (function) `gui/bui_oof.c:276` `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` -- The float's first run belongs to a block INSIDE the float: a float is a block formatting * context, so that block's...
- `layout_float_band` (function) `gui/bui_oof.c:282` `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
- `whole` (function) `gui/bui_oof.c:499` `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
- `flow` (function) `gui/bui_oof.c:701` `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
- `it` (function) `gui/bui_oof.c:720` `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
- `several` (function) `gui/bui_oof.c:783` `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if ...`
- `OUTER` (function) `gui/bui_oof.c:796` `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
- `yet` (function) `gui/bui_oof.c:815` `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
- `cont_in_outer_float` (function) `gui/bui_oof.c:832` `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)` -- The container cid of runs [i, j) lies inside ONE outer float, which also holds floats of its own (an * infobox table...
- `band_is_one_float` (function) `gui/bui_oof.c:846` `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` -- static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid) { int key =...
- `float_goes_under` (function) `gui/bui_oof.c:856` `static int float_goes_under(const rc_state *s, const rd_block *b)` -- return fbox >= 0 && cbox >= 0 && box_path_has(doc, cbox, fbox); } /* One floated element makes up the whole band [i...
- `float_band_begin` (function) `gui/bui_oof.c:866` `int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j)` -- return 1; } /* The float of block b goes under every live one, which keep shortening the lines beside them. static...
- `float_band_place` (function) `gui/bui_oof.c:873` `void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_t...` -- if (b->float_clear == CSS_CLEAR_BOTH) return 1; for (int f = s->float_base; f < s->nfloats; ++f) if...
- `opens_bfc` (function) `gui/bui_oof.c:906` `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` -- } else if (lone && s->nfloats == nf + 1) { s->floats[nf].bottom += mb; s->cur_top = flow_top; } else if (s->nfloats...
- `block_box_around` (function) `gui/bui_oof.c:942` `static int block_box_around(const rd_doc *doc, int id)` -- rc_float_band(s, y, RC_FLOAT_STRUT, *left, *wide, &fl, &fr); if (fl + fr <= 0.0) return; if (*wide - fl - fr >=...
- `layout_doc` (function) `gui/bui_oof.c:952` `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
- `chain` (function) `gui/bui_oof.c:1024` `* chain (the box that left the normal flow at this pen position);`
- `anchor` (function) `gui/bui_oof.c:1158` `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
- `key` (function) `gui/bui_oof.c:1264` `* founders splits by key (stories, rail, footer nav each take * their column);`
- `inline` (function) `gui/bui_oof.c:1266` `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
- `have` (function) `gui/bui_oof.c:1316` `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
- `first` (function) `gui/bui_oof.c:1328` `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);`
- `standalone` (function) `gui/bui_oof.c:1332` `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`

## gui/bui_pagemenu.c
Depends on: `gui/bui_shared.h`, `include/data_url.h`, `include/page_menu.h`
- `pagemenu_close` (function) `gui/bui_pagemenu.c:36` `void pagemenu_close(browser_window *w)`
- `click_of` (function) `gui/bui_pagemenu.c:48` `static xu_ctx click_of(const struct page_menu *m)`
- `fill` (function) `gui/bui_pagemenu.c:53` `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` -- if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page); if (m->pixels != NULL)...
- `place` (function) `gui/bui_pagemenu.c:83` `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
- `link_address` (function) `gui/bui_pagemenu.c:89` `static char *link_address(const browser_window *w, const char *href)` -- const pm_row *p = &m->rows[i]; double kw = p->keys[0] != '\0' ? measure_slice(cr, p->keys, strlen(p->keys)) + 24.0...
- `image_address` (function) `gui/bui_pagemenu.c:98` `static char *image_address(const browser_window *w, const char *src)`
- `fetchable` (function) `gui/bui_pagemenu.c:105` `static int fetchable(const char *url)`
- `field_focus` (function) `gui/bui_pagemenu.c:107` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
- `tell_page` (function) `gui/bui_pagemenu.c:118` `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` -- static int fetchable(const char *url) { return url != NULL && strncmp(url, "https://", 8) == 0; } void...
- `page_hears` (function) `gui/bui_pagemenu.c:130` `static int page_hears(const browser_window *w)`
- `open_chrome` (function) `gui/bui_pagemenu.c:133` `static void open_chrome(browser_window *w, struct page_menu *m)` -- double top, h; content_geometry(w, &top, &h); iq_item it; iq_item_init(&it, IQ_MOUSE, (int)node)...
- `pagemenu_open` (function) `gui/bui_pagemenu.c:159` `void pagemenu_open(browser_window *w, double x, double y, int force)`
- `pagemenu_release` (function) `gui/bui_pagemenu.c:224` `void pagemenu_release(browser_window *w, double x, double y)`
- `pagemenu_allowed` (function) `gui/bui_pagemenu.c:231` `void pagemenu_allowed(browser_window *w, int prevented)`
- `pagemenu_step` (function) `gui/bui_pagemenu.c:238` `int pagemenu_step(browser_window *w, uint64_t now)`
- `search_for` (function) `gui/bui_pagemenu.c:245` `static void search_for(browser_window *w, const char *text)`
- `take` (function) `gui/bui_pagemenu.c:254` `static void take(browser_window *w, int row)`
- `pagemenu_shown` (function) `gui/bui_pagemenu.c:298` `int pagemenu_shown(const browser_window *w)`
- `pagemenu_press` (function) `gui/bui_pagemenu.c:300` `int pagemenu_press(browser_window *w, double x, double y)`
- `pagemenu_motion` (function) `gui/bui_pagemenu.c:313` `int pagemenu_motion(browser_window *w, double x, double y)`
- `pagemenu_key` (function) `gui/bui_pagemenu.c:323` `int pagemenu_key(browser_window *w, xkb_keysym_t sym)`
- `pagemenu_paint` (function) `gui/bui_pagemenu.c:341` `void pagemenu_paint(cairo_t *cr, browser_window *w)`

## gui/bui_paint.c
Depends on: `gui/bui_shared.h`
- `row_align_offset` (function) `gui/bui_paint.c:17` `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `atom_hosts_offset` (function) `gui/bui_paint.c:24` `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `align_inline_boxes` (function) `gui/bui_paint.c:36` `void align_inline_boxes(rc_layout *L, double content_w)`
- `upstream` (function) `gui/bui_paint.c:78` `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
- `box_path` (function) `gui/bui_paint.c:108` `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/bui_paint.c:121` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/bui_paint.c:145` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/bui_paint.c:183` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/bui_paint.c:223` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/bui_paint.c:287` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/bui_paint.c:291` `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
- `grad_stop` (function) `gui/bui_paint.c:318` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/bui_paint.c:333` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `conic_turn` (function) `gui/bui_paint.c:362` `static double conic_turn(double dx, double dy)` -- The angle of (dx, dy) in turns, clockwise from 12 o'clock.
- `bui_paint_conic` (function) `gui/bui_paint.c:376` `static void bui_paint_conic(cairo_t *cr, double x, double y, double w, double h,
                ...` -- conic-gradient fill: Cairo has no conic pattern (and a fan of sectors shows their antialiased seams), * so the...
- `first_layer_geo` (function) `gui/bui_paint.c:418` `static void first_layer_geo(const rc_box *bx, int geo[CSS_MASK_GEO_N])` -- double t = conic_turn(x0 + i + 0.5 - (x + cx), dy) + from; row[i] = lut[(unsigned)(t * BUI_CONIC_LUT) %...
- `paint_bg_layer` (function) `gui/bui_paint.c:429` `static void paint_bg_layer(cairo_t *cr, const int geo[CSS_MASK_GEO_N], const ui_bg_image *img,
  ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/bui_paint.c:475` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/bui_paint.c:520` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, const int geo[CSS_MASK_GEO_N], do...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `snap_to_device` (function) `gui/bui_paint.c:549` `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` -- Moves a rectangle's edges to whole device pixels, as Firefox does at paint time: a 1px border on a * fractional edge...
- `paint_box_decoration` (function) `gui/bui_paint.c:561` `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
- `cairo_set_dash` (function) `gui/bui_paint.c:651` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:654` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/bui_paint.c:690` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/bui_paint.c:724` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:726` `cairo_set_dash(cr, (double[])`
- `paint_inline_replaced` (function) `gui/bui_paint.c:736` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- if (style == CSS_TDS_DASHED) { double on = 4.0 * thick, off = 2.0 * thick; cairo_set_dash(cr, (double[]){ on, off }...
- `exactly` (function) `gui/bui_paint.c:747` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/bui_paint.c:780` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/bui_paint.c:791` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/bui_paint.c:812` `void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/bui_paint.c:823` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/bui_paint.c:829` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/bui_paint.c:851` `void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/bui_paint.c:901` `void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/bui_paint.c:911` `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
- `paint_content_row_ex` (function) `gui/bui_paint.c:917` `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
- `bg` (function) `gui/bui_paint.c:974` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/bui_paint.c:1145` `int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...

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

## gui/bui_panel.c
Depends on: `gui/bui_shared.h`, `include/utf8_step.h`
- `use_font` (function) `gui/bui_panel.c:26` `static void use_font(cairo_t *cr, stp_font f)`
- `advance` (function) `gui/bui_panel.c:32` `static double advance(cairo_t *cr, const char *s, size_t n)`
- `panel_measure` (function) `gui/bui_panel.c:43` `double panel_measure(void *ctx, const char *s, size_t n, stp_font f)`
- `field_shift` (function) `gui/bui_panel.c:52` `static double field_shift(cairo_t *cr, const tf_field *f, double room)` -- cairo_text_extents_t te; cairo_text_extents(cr, buf, &te); return te.x_advance; } double panel_measure(void *ctx...
- `panel_focus` (function) `gui/bui_panel.c:57` `void panel_focus(panel_ui *p, int act, int arg, int ring)`
- `panel_caret` (function) `gui/bui_panel.c:63` `void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x)`
- `panel_point` (function) `gui/bui_panel.c:81` `int panel_point(browser_window *w, panel_ui *p, const stp_item *it)`
- `panel_edit` (function) `gui/bui_panel.c:87` `int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n)`
- `panel_reveal` (function) `gui/bui_panel.c:102` `void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l)`
- `ink` (function) `gui/bui_panel.c:115` `static void ink(cairo_t *cr, ui_rgb c, double a)`
- `draw_text` (function) `gui/bui_panel.c:118` `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` -- content_geometry(w, &top, &h); int i = stp_find(l, p->focus, p->focus_arg); if (i < 0 || l->it[i].fixed) return...
- `draw_label` (function) `gui/bui_panel.c:138` `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` -- memcpy(line, s, len); line[len] = '\0'; use_font(cr, f); cairo_font_extents_t fe; cairo_font_extents(cr, &fe)...
- `check_mark` (function) `gui/bui_panel.c:153` `static void check_mark(cairo_t *cr, double x, double cy)`
- `line_icon` (function) `gui/bui_panel.c:165` `static void line_icon(cairo_t *cr, int c, double x, double y)` -- } static void check_mark(cairo_t *cr, double x, double cy) { cairo_new_path(cr); cairo_set_line_width(cr, 2.0)...
- `paint_field` (function) `gui/bui_panel.c:248` `static void paint_field(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)`
- `paint_item` (function) `gui/bui_panel.c:283` `static void paint_item(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)`
- `draw_label` (function) `gui/bui_panel.c:308` `draw_label(cr, it->label, (stp_rect)`
- `set_rgb` (function) `gui/bui_panel.c:349` `set_rgb(cr, strong ? (ui_rgb)`
- `draw_label` (function) `gui/bui_panel.c:359` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_panel.c:375` `draw_label(cr, it->sub, (stp_rect)`
- `draw_label` (function) `gui/bui_panel.c:378` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_panel.c:414` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_panel.c:416` `draw_label(cr, it->sub, (stp_rect)`
- `panel_items` (function) `gui/bui_panel.c:428` `void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l)`
- `panel_page` (function) `gui/bui_panel.c:432` `void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, dou...`
- `panel_shown` (function) `gui/bui_panel.c:454` `int panel_shown(const browser_window *w)`
- `panel_paint` (function) `gui/bui_panel.c:458` `void panel_paint(cairo_t *cr, browser_window *w, double top, double h)`
- `panel_press` (function) `gui/bui_panel.c:462` `void panel_press(browser_window *w, double x, double y)`
- `panel_hover` (function) `gui/bui_panel.c:466` `int panel_hover(browser_window *w, double x, double y)`
- `panel_key` (function) `gui/bui_panel.c:470` `int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `panel_focus_search` (function) `gui/bui_panel.c:474` `void panel_focus_search(browser_window *w)`
- `panel_field` (function) `gui/bui_panel.c:478` `tf_field *panel_field(browser_window *w)`
- `panel_field_changed` (function) `gui/bui_panel.c:485` `void panel_field_changed(browser_window *w)`

## gui/bui_picker.c
Depends on: `gui/bui_shared.h`
- `layout_of` (function) `gui/bui_picker.c:42` `static int layout_of(const browser_window *w, fpk_layout *l)`
- `drop_entries` (function) `gui/bui_picker.c:47` `static void drop_entries(struct picker_ui *p)`
- `by_order` (function) `gui/bui_picker.c:58` `static int by_order(const void *a, const void *b)`
- `go` (function) `gui/bui_picker.c:61` `static int go(browser_window *w, const char *dir)` -- static void drop_entries(struct picker_ui *p) { for (size_t i = 0; i < p->n; ++i) free((void...
- `add_place` (function) `gui/bui_picker.c:100` `static void add_place(struct picker_ui *p, const char *label, const char *path)`
- `find_places` (function) `gui/bui_picker.c:111` `static void find_places(struct picker_ui *p)` -- return 0; } static void add_place(struct picker_ui *p, const char *label, const char *path) { struct stat st; if...
- `free_picker` (function) `gui/bui_picker.c:140` `static void free_picker(browser_window *w)`
- `picker_free` (function) `gui/bui_picker.c:148` `void picker_free(browser_window *w)`
- `picker_shown` (function) `gui/bui_picker.c:150` `int picker_shown(const browser_window *w)`
- `finish` (function) `gui/bui_picker.c:153` `static void finish(browser_window *w, char **paths, size_t n)` -- static void free_picker(browser_window *w) { struct picker_ui *p = w->picker; w->picker = NULL; if (p == NULL)...
- `picker_cancel` (function) `gui/bui_picker.c:166` `void picker_cancel(browser_window *w)`
- `picker_open` (function) `gui/bui_picker.c:168` `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int mu...`
- `accept_selection` (function) `gui/bui_picker.c:192` `static void accept_selection(browser_window *w)`
- `go_up` (function) `gui/bui_picker.c:212` `static void go_up(browser_window *w)`
- `take` (function) `gui/bui_picker.c:225` `static void take(browser_window *w, long row, int ctrl, int shift)` -- static void go_up(browser_window *w) { char up[PATH_MAX], from[PATH_MAX]; struct picker_ui *p = w->picker...
- `picker_press` (function) `gui/bui_picker.c:243` `int picker_press(browser_window *w, double x, double y, int ctrl, int shift)`
- `picker_hover` (function) `gui/bui_picker.c:277` `int picker_hover(browser_window *w, double x, double y)`
- `picker_wheel` (function) `gui/bui_picker.c:295` `int picker_wheel(browser_window *w, double delta)`
- `picker_key` (function) `gui/bui_picker.c:307` `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
- `ink` (function) `gui/bui_picker.c:346` `static void ink(cairo_t *cr, const ui_theme *th, double a)`
- `put` (function) `gui/bui_picker.c:351` `static void put(cairo_t *cr, chl_rect r, const char *s, int at_start)` -- } break; } redraw(w); return 1; } /* --- painting --- static void ink(cairo_t *cr, const ui_theme *th, double a) {...
- `icon` (function) `gui/bui_picker.c:376` `static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir)`
- `push_button` (function) `gui/bui_picker.c:398` `static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, ...`
- `put` (function) `gui/bui_picker.c:408` `put(cr, (chl_rect)`
- `paint_rows` (function) `gui/bui_picker.c:411` `static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layo...`
- `put` (function) `gui/bui_picker.c:427` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:432` `put(cr, (chl_rect)`
- `picker_paint` (function) `gui/bui_picker.c:449` `void picker_paint(cairo_t *cr, browser_window *w)`
- `put` (function) `gui/bui_picker.c:485` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:494` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:518` `put(cr, (chl_rect)`
- `open_picked` (function) `gui/bui_picker.c:530` `static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
- `open_file_dialog` (function) `gui/bui_picker.c:541` `void open_file_dialog(browser_window *w)`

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
- `replaced_edges` (function) `gui/bui_replaced.c:20` `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_is_oof_root` (function) `gui/bui_replaced.c:47` `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` -- Whether b is the root of the out-of-flow subtree doc lays out: the column it is given already is its * percentage of...
- `repl_avail` (function) `gui/bui_replaced.c:53` `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
- `repl_edges_x` (function) `gui/bui_replaced.c:65` `double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/bui_replaced.c:69` `double repl_edges_y(const repl_edges *e)`
- `repl_ascent` (function) `gui/bui_replaced.c:128` `double repl_ascent(const rd_block *b, double h, double font_px)` -- The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says...
- `repl_fx_begin` (function) `gui/bui_replaced.c:139` `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...` -- Opens the group a replaced element composes in; repl_fx_end closes it.
- `repl_fx_end` (function) `gui/bui_replaced.c:161` `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
- `svg_embedded` (function) `gui/bui_replaced.c:167` `int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX])`
- `svg_picture` (function) `gui/bui_replaced.c:181` `static cairo_surface_t *svg_picture(void *ctx, const sv_shape *sh)` -- int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX]) { if (b->kind != RD_SVG || b->img_decision !=...
- `paint_svg_at` (function) `gui/bui_replaced.c:193` `static void paint_svg_at(cairo_t *cr, const browser_window *w, const rd_block *blk, int cur,
    ...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/bui_replaced.c:211` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_svg_box` (function) `gui/bui_replaced.c:220` `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...

## gui/bui_scaled.c
Depends on: `gui/bui_shared.h`
- `same` (function) `gui/bui_scaled.c:22` `static int same(const scaled_key *a, const scaled_key *b)`
- `copy_free` (function) `gui/bui_scaled.c:27` `static void copy_free(void *p)`
- `draw` (function) `gui/bui_scaled.c:34` `static void draw(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, int nearest)` -- static const cairo_user_data_key_t copy_key; static int same(const scaled_key *a, const scaled_key *b) { return a->x...
- `resample` (function) `gui/bui_scaled.c:44` `static cairo_surface_t *resample(cairo_surface_t *img, double nat_w, double nat_h, const scaled_k...`
- `check_hit` (function) `gui/bui_scaled.c:61` `static void check_hit(cairo_surface_t *img, double nat_w, double nat_h, const scaled_copy *c, int...` -- cairo_t *c = cairo_create(s); cairo_rectangle(c, k->x, k->y, k->w, k->h); cairo_clip(c); cairo_matrix_t m = { k->sx...
- `bui_draw_picture` (function) `gui/bui_scaled.c:75` `void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_...`

## gui/bui_select.c
Depends on: `gui/bui_shared.h`
- `select_rows` (function) `gui/bui_select.c:35` `size_t select_rows(const char *opts, sm_opt **out)`
- `select_close` (function) `gui/bui_select.c:41` `void select_close(browser_window *w)`
- `box_of` (function) `gui/bui_select.c:50` `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)`
- `show_row` (function) `gui/bui_select.c:56` `static void show_row(browser_window *w, int row)`
- `anchor_of` (function) `gui/bui_select.c:65` `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` -- double top = toolbar_top(w) + UI_TOOLBAR_H; return sm_place(m->ax, m->ay, m->aw, m->ah, m->want_w, m->n, SEL_ROW_H...
- `open_list` (function) `gui/bui_select.c:79` `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...`
- `select_open` (function) `gui/bui_select.c:107` `void select_open(browser_window *w, const rd_block *b)`
- `select_open_panel` (function) `gui/bui_select.c:116` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...`
- `select_open_focused` (function) `gui/bui_select.c:120` `int select_open_focused(browser_window *w, xkb_keysym_t sym)`
- `pick` (function) `gui/bui_select.c:134` `static void pick(browser_window *w, int row)` -- The user took row: the page's own script changes the control and hears about it; without script * the window...
- `select_press` (function) `gui/bui_select.c:153` `int select_press(browser_window *w, double x, double y)`
- `select_release` (function) `gui/bui_select.c:166` `int select_release(browser_window *w)`
- `select_motion` (function) `gui/bui_select.c:172` `int select_motion(browser_window *w, double x, double y)`
- `select_wheel` (function) `gui/bui_select.c:184` `int select_wheel(browser_window *w, double delta)`
- `type_ahead` (function) `gui/bui_select.c:196` `static void type_ahead(browser_window *w, const char *utf8, size_t n)`
- `select_key` (function) `gui/bui_select.c:209` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)`
- `select_paint` (function) `gui/bui_select.c:234` `void select_paint(cairo_t *cr, browser_window *w)`


Next: [API_p6.md](API_p6.md)
