# API (page 18 of 19)
Previous: [API_p17.md](API_p17.md)

## src/tab.c
Depends on: `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_wflush` (function) `src/tab.c:18` `int tab_wflush(void)`
- `tab_write_full` (function) `src/tab.c:29` `int tab_write_full(int fd, const void *buf, size_t n)` -- The buffered pipe I/O of the tab protocol.
- `tab_read_full` (function) `src/tab.c:41` `int tab_read_full(int fd, void *buf, size_t n)`
- `clip_pm_ok` (function) `src/tab.c:69` `static int clip_pm_ok(int32_t v)` -- A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile * worker cannot hand the painter...
- `rad_len_ok` (function) `src/tab.c:75` `static int rad_len_ok(int32_t v, int dflt)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `parse_worker_fd` (function) `src/tab.c:85` `static int parse_worker_fd(const char *s, int *out)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `tab_parse_worker_args` (function) `src/tab.c:97` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
- `tab_worker_dispatch` (function) `src/tab.c:107` `void tab_worker_dispatch(int argc, char **argv)`
- `ignore_sigpipe` (function) `src/tab.c:117` `void ignore_sigpipe(void)` -- A write to a dead child must not kill the parent with SIGPIPE.
- `tab_refresh_alive` (function) `src/tab.c:124` `void tab_refresh_alive(tab *t)`
- `read_field` (function) `src/tab.c:143` `int read_field(int fd, char **out, size_t *out_len)` -- Read one length-prefixed owned field from the child, capped against * amplification. *out is NUL-terminated.
- `read_view` (function) `src/tab.c:156` `int read_view(int fd, pv_view **out)`
- `read_view_raw` (function) `src/tab.c:164` `static int read_view_raw(int fd, pv_view **out)`
- `tests` (function) `src/tab.c:239` `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
- `layout` (function) `src/tab.c:357` `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
- `column` (function) `src/tab.c:368` `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
- `read_console` (function) `src/tab.c:752` `int read_console(int fd, fb_buffer *out)` -- Reads the console section written by write_console into out (a zero-initialised fb_buffer).
- `write_op` (function) `src/tab.c:790` `int write_op(tab *t, uint8_t op)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `send_request` (function) `src/tab.c:797` `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `io_failure` (function) `src/tab.c:807` `tab_status io_failure(tab *t)`
- `lifeline_forked` (function) `src/tab.c:817` `static void lifeline_forked(void)` -- The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the * kernel closes it when...
- `lifeline_open` (function) `src/tab.c:821` `static void lifeline_open(void)`
- `lifeline_hold` (function) `src/tab.c:835` `static void lifeline_hold(void)` -- Child, before exec: SIGKILL me when the lifeline's writer is gone.
- `exec_worker_child` (function) `src/tab.c:850` `static void exec_worker_child(int rfd, int wfd)` -- Child half of the fork: re-exec a fresh worker image so it inherits NONE of the parent's address space (no other...
- `spawn_worker` (function) `src/tab.c:877` `static tab_status spawn_worker(tab_spawned *sp)` -- Forks and execs one confined worker WITHOUT waiting for its handshake.
- `reap_spawned` (function) `src/tab.c:908` `static void reap_spawned(const tab_spawned *sp, int kill_it)`
- `adopt_worker` (function) `src/tab.c:917` `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` -- sp->resp_r = resp[0]; sp->pid = pid; return TAB_OK; } static void reap_spawned(const tab_spawned *sp, int kill_it) {...
- `tab_prewarm` (function) `src/tab.c:939` `void tab_prewarm(void)`
- `tab_prewarmed` (function) `src/tab.c:945` `int tab_prewarmed(void)`
- `tab_prewarmed_pid` (function) `src/tab.c:952` `int tab_prewarmed_pid(void)`
- `tab_shutdown_spare` (function) `src/tab.c:959` `void tab_shutdown_spare(void)`
- `tab_open` (function) `src/tab.c:968` `tab_status tab_open(tab **out)`
- `tab_set_live_frames` (function) `src/tab.c:991` `void tab_set_live_frames(tab *t, int on)`
- `tab_set_webgl` (function) `src/tab.c:993` `int tab_set_webgl(tab *t, int on, const char *exe)`
- `tab_set_media_decoder` (function) `src/tab.c:1012` `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
- `tab_set_mse` (function) `src/tab.c:1016` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_fetcher` (function) `src/tab.c:1024` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
- `tab_retire_batch` (function) `src/tab.c:1030` `void tab_retire_batch(tab *t)`
- `tab_set_async_fetcher` (function) `src/tab.c:1041` `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_css_sink` (function) `src/tab.c:1049` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
- `tab_set_op_net_budget_ms` (function) `src/tab.c:1055` `void tab_set_op_net_budget_ms(tab *t, int ms)`
- `tab_set_net_allowed` (function) `src/tab.c:1059` `void tab_set_net_allowed(tab *t, int allowed)`
- `tab_set_lazy_ticks` (function) `src/tab.c:1064` `void tab_set_lazy_ticks(tab *t, int on)`
- `tab_page_keep_view` (function) `src/tab.c:1069` `void tab_page_keep_view(tab_page *prev, tab_page *next)`
- `tab_set_css_allowed` (function) `src/tab.c:1080` `void tab_set_css_allowed(tab *t, int allowed)`
- `tab_last_subreq_stats` (function) `src/tab.c:1085` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
- `tab_set_identity` (function) `src/tab.c:1090` `void tab_set_identity(tab *t, const char *serialized)`
- `tab_set_has_opener` (function) `src/tab.c:1098` `void tab_set_has_opener(tab *t, int on)`
- `tab_set_frame_id` (function) `src/tab.c:1102` `void tab_set_frame_id(tab *t, int id)`
- `tab_set_frame_names` (function) `src/tab.c:1107` `void tab_set_frame_names(tab *t, const char *names)`
- `tab_set_viewport_w` (function) `src/tab.c:1113` `void tab_set_viewport_w(tab *t, int px)`
- `tab_set_viewport` (function) `src/tab.c:1118` `void tab_set_viewport(tab *t, int w, int h)`
- `tab_set_extensions` (function) `src/tab.c:1122` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
- `tab_set_cookies` (function) `src/tab.c:1133` `void tab_set_cookies(tab *t, const char *cookies)`
- `tab_subreq_permitted` (function) `src/tab.c:1139` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
- `tab_report_response_headers` (function) `src/tab.c:1153` `void tab_report_response_headers(const char *lines)`
- `tab_report_final_url` (function) `src/tab.c:1167` `void tab_report_final_url(const char *url)`
- `tab_take_final_url` (function) `src/tab.c:1172` `char *tab_take_final_url(void)`
- `tab_inflight_request_headers` (function) `src/tab.c:1178` `const char *tab_inflight_request_headers(void)`
- `tab_write_reply` (function) `src/tab.c:1184` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...` -- Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd * (the worker...
- `fn` (function) `src/tab.c:1221` `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
- `tab_fetch_one` (function) `src/tab.c:1230` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
- `tab_read_subreq_fields` (function) `src/tab.c:1238` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...` -- g_inflight_active = 0; *out_hdrs = g_inflight_resp;      /* ownership moves to the caller g_inflight_resp = NULL...
- `tab_op_budget_us` (function) `src/tab.c:1249` `int64_t tab_op_budget_us(const tab *t)`
- `tab_note_css_served` (function) `src/tab.c:1253` `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
- `tab_serve_subreq` (function) `src/tab.c:1269` `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` -- Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants...
- `tab_net_fn_free` (function) `src/tab.c:1298` `void tab_net_fn_free(void *p)`
- `tab_batch_fill` (function) `src/tab.c:1305` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`

## src/tab_child.c
Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`
- `child_cq_width` (function) `src/tab_child.c:17` `static int child_cq_width(void *ctx, dom_node_id node)` -- pv_cq_src.width: the element's laid-out border-box width from the last geometry * table the parent sent, or -1 (no...
- `child_cq` (function) `src/tab_child.c:31` `pv_cq_src *child_cq(child_state *cs)`
- `child_sheets` (function) `src/tab_child.c:57` `shc_cache *child_sheets(child_state *cs)`
- `child_reset_page` (function) `src/tab_child.c:62` `void child_reset_page(child_state *cs)`
- `sig_mix` (function) `src/tab_child.c:87` `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
- `computed_signature` (function) `src/tab_child.c:95` `static uint64_t computed_signature(dom_index *idx)` -- What the retained cascade depends on: every <style> text plus the attributes of <html>/<body> (class/data-* theme...
- `child_computed_style` (function) `src/tab_child.c:138` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...` -- Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).
- `net_reply_free` (function) `src/tab_child.c:199` `static void net_reply_free(net_reply *r)`
- `child_write_subreq` (function) `src/tab_child.c:202` `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...` -- st.display = CSS_DISP_NONE; size_t tl = 0; const char *tag = dom_tag_name(cs->idx, h, &tl); char tagbuf[32]; if (tag...
- `child_read_reply` (function) `src/tab_child.c:227` `static int child_read_reply(child_state *cs, net_reply *out)` -- if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &mlen, sizeof mlen) != 0 || (mlen != 0 &&...
- `child_fetch` (function) `src/tab_child.c:255` `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
- `fd_read_io` (function) `src/tab_child.c:270` `static int fd_read_io(void *c, void *buf, size_t n)`
- `fd_write_io` (function) `src/tab_child.c:271` `int fd_write_io(void *c, void *buf, size_t n)`
- `child_media_frames` (function) `src/tab_child.c:276` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` -- jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the...
- `child_mse` (function) `src/tab_child.c:290` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` -- int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) { child_state *cs = (child_state...
- `child_fetch_async` (function) `src/tab_child.c:324` `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...` -- uint32_t st = 0; size_t rl = 0; if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl...
- `child_net_drain` (function) `src/tab_child.c:340` `void child_net_drain(child_state *cs, int settle_ms)` -- Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only * what is already finished).
- `child_start_parser_async` (function) `src/tab_child.c:386` `int child_start_parser_async(child_state *cs, const char *src)` -- Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext __startParserAsync).
- `prof_now_ms` (function) `src/tab_child.c:421` `double prof_now_ms(void)` -- } } memcpy(code + w, post, sizeof post - 1); w += sizeof post - 1; js_result r; memset(&r, 0, sizeof r); int ok =...
- `prof_on` (function) `src/tab_child.c:426` `int prof_on(void)`
- `prof_lap` (function) `src/tab_child.c:431` `void prof_lap(const char *what, double *t0)`
- `run_js` (function) `src/tab_child.c:442` `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
- `child_load` (function) `src/tab_child.c:469` `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
- `buffer` (function) `src/tab_child.c:538` `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
- `write_field` (function) `src/tab_child.c:577` `static int write_field(int fd, const char *s)` -- Writes one length-prefixed string field (the write mirror of read_field): a size_t * length then the bytes, with...
- `write_view` (function) `src/tab_child.c:583` `int write_view(int wfd, const pv_view *v)`
- `write_view_raw` (function) `src/tab_child.c:594` `static int write_view_raw(int wfd, const pv_view *v)`
- `FB_MAX_FILE_BYTES` (function) `src/tab_child.c:1052` `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
- `budget_remaining_ms` (function) `src/tab_child.c:1082` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` -- Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent. * Used to share one page-wide JS...
- `ctype_is_javascript` (function) `src/tab_child.c:1096` `int ctype_is_javascript(const char *ctype)` -- Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types)...
- `ctype_is_css` (function) `src/tab_child.c:1105` `int ctype_is_css(const char *ctype)` -- Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is...
- `log_external_skip` (function) `src/tab_child.c:1113` `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...` -- Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).
- `run` (function) `src/tab_child.c:1126` `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`

## src/tab_child_css.c
Depends on: `include/data_url.h`, `include/js_link.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`
- `css_text_put` (function) `src/tab_child_css.c:14` `static int css_text_put(css_text *t, const char *s, size_t n)`
- `css_text_emit` (function) `src/tab_child_css.c:31` `static int css_text_emit(void *ctx, const char *s, size_t n)`
- `css_text_wrap` (function) `src/tab_child_css.c:77` `static int css_text_wrap(css_text *t, const ci_import *cond)` -- Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- `sheet_expand` (function) `src/tab_child_css.c:106` `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...` -- Writes into out the sheet's @import tree (spec/css_import.md) -- each imported sheet fetched like a <link>, expanded...
- `sheet_text` (function) `src/tab_child_css.c:170` `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` -- if (t->n > TAB_MAX_EXTERN_CSS || cs->extern_css_len > TAB_MAX_EXTERN_CSS - t->n - 1) { log_external_skip(&cs->log...
- `ext_css_first` (function) `src/tab_child_css.c:182` `static void ext_css_first(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `child_ext_css_compose` (function) `src/tab_child_css.c:191` `void child_ext_css_compose(child_state *cs)`
- `links_compose` (function) `src/tab_child_css.c:197` `static void links_compose(child_state *cs)`
- `links_scan` (function) `src/tab_child_css.c:226` `static int links_scan(child_state *cs)` -- css_text t = { NULL, 0, 0 }; if (css_text_put(&t, e->text, e->len) == 0 && (lm != CI_LM_WRAP || css_text_wrap(&t...
- `inline_imports_fetch` (function) `src/tab_child_css.c:259` `static void inline_imports_fetch(child_state *cs)` -- The @import trees of the document's inline <style> sheets (their own text is read from the DOM * by page_view).
- `window` (function) `src/tab_child_css.c:281` `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
- `child_links_free` (function) `src/tab_child_css.c:301` `void child_links_free(child_state *cs)`
- `link_accept` (function) `src/tab_child_css.c:309` `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` -- } inline_imports_fetch(cs); links_compose(cs); cs->links_gen = dom_mutation_count(cs->idx); } void...
- `link_reply` (function) `src/tab_child_css.c:324` `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...` -- const lks_entry *e = NULL; for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i) if (lks_at(cs->links...
- `child_links_install` (function) `src/tab_child_css.c:336` `int child_links_install(child_state *cs)`
- `child_links_sync` (function) `src/tab_child_css.c:342` `void child_links_sync(child_state *cs)` -- Follows what scripts did to the page's <link> elements: new sheets are requested, removed, * disabled or re-targeted...

## src/tab_child_ev.c
Depends on: `include/webcrypto.h`, `src/tab_internal.h`
- `write_ws` (function) `src/tab_child_ev.c:18` `int write_ws(int wfd, child_state *cs)` -- Writes the WebSocket block of a response: [n:int32] then per op * [kind:int32][id:int32][len][bytes] (spec/js_dom.md...
- `write_storage` (function) `src/tab_child_ev.c:35` `int write_storage(int wfd, child_state *cs)` -- int32_t cnt = (int32_t)n; int rc = (tab_write_full(wfd, &cnt, sizeof cnt) == 0) ?
- `write_opens` (function) `src/tab_child_ev.c:49` `int write_opens(int wfd, child_state *cs)` -- int write_storage(int wfd, child_state *cs) { char *blob = NULL; size_t len = 0; int32_t dirty = (cs->js != NULL &&...
- `child_next_timer_ms` (function) `src/tab_child_ev.c:61` `int32_t child_next_timer_ms(child_state *cs)` -- Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the * eval fails, or nothing is pending.
- `child_handle_mutation` (function) `src/tab_child_ev.c:72` `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
- `child_reply_after_event` (function) `src/tab_child_ev.c:82` `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` -- default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control, * reported as...
- `child_handle_mutation_ex` (function) `src/tab_child_ev.c:89` `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...` -- cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived * view was built...
- `here` (function) `src/tab_child_ev.c:130` `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
- `tab_write_full` (function) `src/tab_child_ev.c:189` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
- `child_handle_click` (function) `src/tab_child_ev.c:209` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:215` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:257` `static void child_handle_event(int wfd, child_state *cs)`
- `child_handle_mouse` (function) `src/tab_child_ev.c:303` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `geom_parent` (function) `src/tab_child_ev.c:334` `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
- `child_handle_geom` (function) `src/tab_child_ev.c:342` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:369` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_handle_eval` (function) `src/tab_child_ev.c:402` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_attach_canvases` (function) `src/tab_child_ev.c:444` `void child_attach_canvases(js_context *js, pv_view *v)` -- Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
- `child_handle_decode_image` (function) `src/tab_child_ev.c:457` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:484` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:504` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:524` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:526` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:542` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:558` `* defense in depth (seccomp already excludes open/socket/exec);`

## src/tab_child_js.c
Depends on: `include/data_url.h`, `include/js_webgl.h`, `src/tab_internal.h`
- `tab_url_resolve` (function) `src/tab_child_js.c:15` `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
- `tab_mod_resolve` (function) `src/tab_child_js.c:28` `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...` -- Resolves a module specifier against the importing module's URL.
- `tab_mod_fetch` (function) `src/tab_child_js.c:58` `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` -- Loads a module's source through the trusted parent (TAG_SUBREQ: the full network policy applies), only inside a...
- `write_history` (function) `src/tab_child_js.c:80` `int write_history(int wfd, child_state *cs)` -- Writes the history block of a response: [len][ops "K url\n"...][go:int32] * (spec/js_dom.md 7e).
- `write_scroll` (function) `src/tab_child_js.c:112` `int write_scroll(int wfd, child_state *cs)` -- The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's...
- `child_prescript_view` (function) `src/tab_child_js.c:161` `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...` -- The pre-script view, rebuilt on demand.
- `child_send_preview` (function) `src/tab_child_js.c:193` `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` -- } free(texts); free(lens); } hp_free_scripts(scripts, nscripts); pv_view *view = NULL; if (pv_build_cq(doc, run_js...
- `child_ext_decode` (function) `src/tab_child_js.c:215` `wx_item *child_ext_decode(child_state *cs, size_t *n)`
- `child_ext_run` (function) `src/tab_child_js.c:245` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
- `child_handle_load` (function) `src/tab_child_js.c:269` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
- `does` (function) `src/tab_child_js.c:373` `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
- `libraries` (function) `src/tab_child_js.c:403` `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
- `buffer` (function) `src/tab_child_js.c:471` `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
- `WHERE` (function) `src/tab_child_js.c:593` `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
- `content` (function) `src/tab_child_js.c:673` `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
- `page` (function) `src/tab_child_js.c:681` `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
- `once` (function) `src/tab_child_js.c:736` `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
- `swap` (function) `src/tab_child_js.c:745` `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
- `tab_write_full` (function) `src/tab_child_js.c:766` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_parent.c`
- `unchanged` (function) `src/tab_internal.h:242` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:292` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:376` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:377` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:378` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:380` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:381` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:382` `shc_cache *child_sheets(child_state *cs);`
- `child_reset_page` (function) `src/tab_internal.h:383` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:384` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);`
- `child_computed` (function) `src/tab_internal.h:386` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
- `child_fetch` (function) `src/tab_internal.h:387` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `fd_write_io` (function) `src/tab_internal.h:391` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_media_frames` (function) `src/tab_internal.h:392` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:393` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_gl_exec` (function) `src/tab_internal.h:394` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:395` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:396` `int child_start_parser_async(child_state *cs, const char *src);`
- `prof_now_ms` (function) `src/tab_internal.h:397` `double prof_now_ms(void);`
- `prof_on` (function) `src/tab_internal.h:398` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:399` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:400` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:401` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:403` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:404` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:405` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:406` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:407` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:410` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:411` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:412` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:413` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:414` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:417` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_ext_decode` (function) `src/tab_internal.h:422` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_run` (function) `src/tab_internal.h:425` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:426` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:428` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:429` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:430` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:431` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:432` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:433` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:437` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:438` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:439` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:440` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:441` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:442` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:443` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:444` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:445` `int read_field(int fd, char **out, size_t *out_len);`
- `read_view` (function) `src/tab_internal.h:446` `int read_view(int fd, pv_view **out);`
- `read_console` (function) `src/tab_internal.h:447` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:448` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:451` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:452` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:453` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:455` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:458` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:461` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:463` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:464` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:465` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:466` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

## src/tab_parent.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_async_join` (function) `src/tab_parent.c:21` `static void tab_async_join(tab *t);`
- `tab_batch_run_stable` (function) `src/tab_parent.c:28` `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
- `tab_batch_run` (function) `src/tab_parent.c:36` `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
- `tab_batch` (function) `src/tab_parent.c:46` `static sqb *tab_batch(tab *t)` -- The batch, created on first use: with a stable fetcher it owns a copy of the pair and its * requests may be...
- `tab_submit_async` (function) `src/tab_parent.c:69` `static int tab_submit_async(tab *t, int net_granted, int css_granted)` -- TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a batch thread and goes...
- `tab_serve_netwait` (function) `src/tab_parent.c:95` `static int tab_serve_netwait(tab *t)` -- TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus...
- `tab_serve_media` (function) `src/tab_parent.c:126` `static int tab_serve_media(tab *t, int net_granted)` -- TAG_MEDIA: decodes the worker's media bytes only on a load the parent granted network to and * with a decoder...
- `tab_serve_gl` (function) `src/tab_parent.c:148` `static int tab_serve_gl(tab *t, int net_granted)` -- TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted network to...
- `fd_read_io` (function) `src/tab_parent.c:174` `static int fd_read_io(void *c, void *buf, size_t n)`
- `tab_serve_mse` (function) `src/tab_parent.c:177` `static int tab_serve_mse(tab *t, int net_granted)` -- if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000; } }...
- `tab_take_preview` (function) `src/tab_parent.c:188` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:203` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:215` `static void tab_batch_discard(tab *t)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `hist_ops_free` (function) `src/tab_parent.c:223` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:288` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:297` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:308` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:354` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:363` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload.
- `read_scroll` (function) `src/tab_parent.c:430` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:460` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:482` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:486` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:492` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:497` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:509` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `tab_load_full` (function) `src/tab_parent.c:513` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:738` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:742` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:757` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:762` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:772` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:800` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:848` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:892` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:902` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:906` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:914` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:923` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1045` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1086` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1133` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1140` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1154` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1160` `pid_t tab_child_pid(const tab *t)`
- `tab_close` (function) `src/tab_parent.c:1164` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1187` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1189` `void tab_dispose(tab *t)`
- `tab_page_free` (function) `src/tab_parent.c:1197` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1233` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1242` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1254` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1259` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1272` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1282` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1296` `static void job_discard(tab *t)`
- `tab_async_sync` (function) `src/tab_parent.c:1309` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1331` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1349` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1368` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1377` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1381` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1388` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1401` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1411` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1426` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1441` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1463` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1470` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1489` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1495` `void tab_set_storage(tab *t, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1508` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1514` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1519` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`

## src/table_layout.c
Depends on: `include/table_layout.h`
- `tl_spread` (function) `src/table_layout.c:14` `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` -- A width from the caller: non-finite or negative reads as 0, and anything past TL_WIDTH_MAX * is capped so sums over...
- `tl_measure` (function) `src/table_layout.c:23` `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...` -- if (!isfinite(v) || v <= 0.0) return 0.0; return (v > TL_WIDTH_MAX) ?
- `tl_intrinsic` (function) `src/table_layout.c:78` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_distribute` (function) `src/table_layout.c:98` `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...` -- Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9): above the sum of their...
- `tl_columns` (function) `src/table_layout.c:134` `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`

## src/text_case.c
Depends on: `include/css.h`, `include/text_case.h`
- `pair_parity` (function) `src/text_case.c:8` `static int pair_parity(uint32_t cp)` -- Latin Extended-A and the Cyrillic historic block pair letters on adjacent code points, uppercase first.
- `tc_upper` (function) `src/text_case.c:18` `uint32_t tc_upper(uint32_t cp)`
- `tc_lower` (function) `src/text_case.c:37` `uint32_t tc_lower(uint32_t cp)`
- `tc_is_lower` (function) `src/text_case.c:54` `int tc_is_lower(uint32_t cp)`
- `utf8_decode` (function) `src/text_case.c:61` `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` -- Decodes one UTF-8 code point of s[0,n) into *cp.
- `utf8_put` (function) `src/text_case.c:79` `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` -- if ((c >> 5) == 0x6) { if (n < 2 || (s[1] & 0xC0) != 0x80) return 0; cp = ((c & 0x1Fu) << 6) | (s[1] & 0x3Fu)...
- `utf8_len_of` (function) `src/text_case.c:91` `static size_t utf8_len_of(uint32_t cp)`
- `tc_transform` (function) `src/text_case.c:95` `size_t tc_transform(const char *s, size_t n, int transform, int word_start,
                    c...`
- `tc_smallcaps_runs` (function) `src/text_case.c:117` `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)`

## src/text_shape.c
Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`
- `entry_opsz_for` (function) `src/text_shape.c:57` `static int entry_opsz_for(const tsh_entry *e, double px)` -- The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1, * font-optical-sizing:auto): the...
- `entry_apply_size` (function) `src/text_shape.c:66` `static void entry_apply_size(tsh_entry *e, double px)` -- Points the entry's HarfBuzz font at the instance for this size.
- `generic_name` (function) `src/text_shape.c:93` `static const char *generic_name(int family)`
- `lib_unref` (function) `src/text_shape.c:113` `static void lib_unref(ft_lib *l)`
- `backend_init` (function) `src/text_shape.c:119` `static int backend_init(void)`
- `read_font_file` (function) `src/text_shape.c:139` `static unsigned char *read_font_file(const char *path, long *out_n)`
- `ft_owned_free` (function) `src/text_shape.c:161` `static void ft_owned_free(void *p)`
- `cairo_owning` (function) `src/text_shape.c:170` `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` -- FT_Face        face; unsigned char *bytes; ft_lib        *lib; } ft_owned; static void ft_owned_free(void *p) {...
- `characters` (function) `src/text_shape.c:190` `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
- `load_entry_named` (function) `src/text_shape.c:193` `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
- `load_entry_file` (function) `src/text_shape.c:223` `static int load_entry_file(tsh_entry *e, const char *path, int index)` -- Loads face `index` of the font file at `path` into e (FreeType + cairo + * HarfBuzz over one owned copy of the bytes).
- `load_entry` (function) `src/text_shape.c:252` `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
- `get_entry` (function) `src/text_shape.c:256` `static tsh_entry *get_entry(int family, int bold, int italic)`
- `web_entry_free` (function) `src/text_shape.c:284` `static void web_entry_free(tsh_web *w)`
- `slice` (function) `src/text_shape.c:294` `* woff2 slice (spec/webfont.md);`
- `web_magic_ok` (function) `src/text_shape.c:295` `static int web_magic_ok(const unsigned char *b, size_t n)` -- True for font programs FreeType parses without new decoders: wOFF/TrueType/ CFF-OpenType (and the mac aliases). wOF2...
- `web_make_entry` (function) `src/text_shape.c:352` `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, int bold,
    ...`
- `blob` (function) `src/text_shape.c:371` `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
- `tsh_face_generation` (function) `src/text_shape.c:407` `unsigned tsh_face_generation(void)`
- `tsh_webfont_register` (function) `src/text_shape.c:409` `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
- `tsh_webfont_clear` (function) `src/text_shape.c:466` `void tsh_webfont_clear(void)`
- `web_find` (function) `src/text_shape.c:472` `static tsh_entry *web_find(unsigned h, int bold, int italic)`
- `entry_free` (function) `src/text_shape.c:484` `static void entry_free(tsh_entry *e)`
- `ascii_ieq` (function) `src/text_shape.c:495` `static int ascii_ieq(const char *a, const char *b)`
- `tsh_family_is_generic` (function) `src/text_shape.c:504` `int tsh_family_is_generic(const char *name)`
- `tsh_pick_from_list` (function) `src/text_shape.c:516` `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
- `tsh_pick_family` (function) `src/text_shape.c:537` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
- `fc_installed` (function) `src/text_shape.c:550` `static int fc_installed(const char *name, void *ctx)` -- const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...
- `fc_resolve` (function) `src/text_shape.c:593` `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
- `local_clear` (function) `src/text_shape.c:638` `static void local_clear(void)`
- `lfam_index` (function) `src/text_shape.c:649` `static int lfam_index(const char *fam)`
- `tsh_local_handle` (function) `src/text_shape.c:657` `int tsh_local_handle(const char *list)`
- `local_entry` (function) `src/text_shape.c:676` `static tsh_entry *local_entry(int handle, int bold, int italic)`
- `get_entry_ex` (function) `src/text_shape.c:696` `static tsh_entry *get_entry_ex(const tsh_font *f)` -- Entry for a full font selector: a registered @font-face wins over the local bucket stack; a set-but-unregistered...
- `tsh_ready` (function) `src/text_shape.c:708` `int tsh_ready(void)`
- `tsh_shape` (function) `src/text_shape.c:713` `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
- `utf8_next` (function) `src/text_shape.c:763` `static unsigned utf8_next(const char *s, size_t n, size_t *len)` -- Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed * sequence) and its byte length (>= 1...
- `is_private_use` (function) `src/text_shape.c:782` `static int is_private_use(unsigned cp)` -- if (l > n) l = 1; if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; } unsigned cp = c & (0x7fu >> l); for...
- `rides_previous` (function) `src/text_shape.c:787` `static int rides_previous(unsigned cp)` -- cp = (cp << 6) | (u[k] & 0x3fu); } len = l; return cp; } #define TSH_BLANK_GLYPH ((unsigned long)-1) /* Private Use...
- `tsh_segment` (function) `src/text_shape.c:795` `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
- `fb_clear` (function) `src/text_shape.c:848` `static void fb_clear(void)`
- `fb_match_covering` (function) `src/text_shape.c:868` `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)` -- Best fontconfig match for `pat` among the installed fonts that contain every code point of `cs`.
- `fb_entry` (function) `src/text_shape.c:890` `static tsh_entry *fb_entry(unsigned cp, int bold)`
- `fb_entry_uncached` (function) `src/text_shape.c:907` `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
- `cover_cp` (function) `src/text_shape.c:977` `static int cover_cp(unsigned cp, void *vctx)` -- cover callback: 0 when the requested face has the glyph (or nothing else * does), else the id of the fallback face...
- `shape_entry` (function) `src/text_shape.c:991` `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...` -- static int cover_cp(unsigned cp, void *vctx) { tsh_cover_ctx *c = (tsh_cover_ctx *)vctx; hb_codepoint_t g; if (cp ==...
- `shape_runs` (function) `src/text_shape.c:1028` `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...` -- Measures (cr == NULL) or draws [text,len) run by run, each with the face that * has its glyphs.
- `tsh_measure` (function) `src/text_shape.c:1109` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
- `tsh_draw` (function) `src/text_shape.c:1144` `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
- `tsh_face` (function) `src/text_shape.c:1151` `cairo_font_face_t *tsh_face(const tsh_font *f)`
- `tsh_shutdown` (function) `src/text_shape.c:1157` `void tsh_shutdown(void)`

## src/textfield.c
Depends on: `include/textfield.h`
- `whole` (function) `src/textfield.c:6` `* the buffer is rejected whole (fail closed), never applied partially.
 */

#include "textfield.h...`
- `tf_clear` (function) `src/textfield.c:20` `void tf_clear(tf_field *f)`
- `tf_set` (function) `src/textfield.c:24` `tf_status tf_set(tf_field *f, const char *s)`
- `tf_insert` (function) `src/textfield.c:35` `tf_status tf_insert(tf_field *f, char c)`
- `tf_backspace` (function) `src/textfield.c:47` `void tf_backspace(tf_field *f)`
- `tf_delete` (function) `src/textfield.c:55` `void tf_delete(tf_field *f)`
- `tf_move` (function) `src/textfield.c:62` `void tf_move(tf_field *f, long delta)`
- `tf_home` (function) `src/textfield.c:73` `void tf_home(tf_field *f)`
- `tf_end` (function) `src/textfield.c:78` `void tf_end(tf_field *f)`
- `tf_text` (function) `src/textfield.c:83` `const char *tf_text(const tf_field *f)`
- `tf_len` (function) `src/textfield.c:87` `size_t tf_len(const tf_field *f)`
- `tf_cursor` (function) `src/textfield.c:91` `size_t tf_cursor(const tf_field *f)`

## src/tls_impersonate.c
Depends on: `include/tls_impersonate.h`
- `ti_should_impersonate` (function) `src/tls_impersonate.c:18` `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,
                          i...`
- `bounded_len` (function) `src/tls_impersonate.c:25` `static size_t bounded_len(const char *s, size_t max)`
- `put_u8` (function) `src/tls_impersonate.c:35` `static void put_u8(ti_wr *w, uint8_t v)`
- `put_u32` (function) `src/tls_impersonate.c:40` `static void put_u32(ti_wr *w, uint32_t v)`
- `put_u64` (function) `src/tls_impersonate.c:48` `static void put_u64(ti_wr *w, uint64_t v)`
- `put_blob` (function) `src/tls_impersonate.c:53` `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)`
- `get_u8` (function) `src/tls_impersonate.c:65` `static uint8_t get_u8(ti_rd *r)`
- `get_u32` (function) `src/tls_impersonate.c:70` `static uint32_t get_u32(ti_rd *r)`
- `get_u64` (function) `src/tls_impersonate.c:80` `static uint64_t get_u64(ti_rd *r)`
- `get_bytes` (function) `src/tls_impersonate.c:89` `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` -- | ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t get_u64(ti_rd *r) { if (r->err ||...
- `get_str` (function) `src/tls_impersonate.c:103` `static char *get_str(ti_rd *r, size_t cap)` -- static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len) { out = NULL; *out_len = 0; uint32_t n =...
- `valid_profile` (function) `src/tls_impersonate.c:116` `static int valid_profile(int p)`
- `ti_encode_req` (function) `src/tls_impersonate.c:122` `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)`
- `ti_decode_req` (function) `src/tls_impersonate.c:140` `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)`
- `ti_req_free` (function) `src/tls_impersonate.c:166` `void ti_req_free(ti_req *r)`
- `ti_encode_resp` (function) `src/tls_impersonate.c:177` `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)`
- `ti_decode_resp` (function) `src/tls_impersonate.c:196` `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)`
- `ti_resp_free` (function) `src/tls_impersonate.c:230` `void ti_resp_free(ti_resp *r)`

## src/ui_layout.c
Depends on: `include/ui.h`
- `layout_push` (function) `src/ui_layout.c:13` `static int layout_push(ui_layout *lay, size_t offset, size_t len)`
- `ui_wrap_text` (function) `src/ui_layout.c:27` `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)`
- `ui_layout_free` (function) `src/ui_layout.c:91` `void ui_layout_free(ui_layout *lay)`
- `ui_clamp_scroll` (function) `src/ui_layout.c:99` `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)`


Next: [API_p19.md](API_p19.md)
