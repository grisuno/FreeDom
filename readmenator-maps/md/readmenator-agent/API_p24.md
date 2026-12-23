# API (page 24 of 26)
Previous: [API_p23.md](API_p23.md)

## src/tab.c
Depends on: `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_wflush` (function) `src/tab.c:18` `int tab_wflush(void)`
- `tab_write_full` (function) `src/tab.c:29` `int tab_write_full(int fd, const void *buf, size_t n)` -- The buffered pipe I/O of the tab protocol.
- `tab_read_full` (function) `src/tab.c:41` `int tab_read_full(int fd, void *buf, size_t n)`
- `clip_pm_ok` (function) `src/tab.c:69` `static int clip_pm_ok(int32_t v)` -- A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile * worker cannot hand the painter...
- `rad_len_ok` (function) `src/tab.c:75` `static int rad_len_ok(int32_t v, int dflt)` -- A radial-gradient length off the wire (cg_radial encoding, css_gradient.h).
- `parse_worker_fd` (function) `src/tab.c:86` `static int parse_worker_fd(const char *s, int *out)` -- A radial-gradient length off the wire (cg_radial encoding, css_gradient.h).
- `tab_parse_worker_args` (function) `src/tab.c:98` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
- `tab_worker_dispatch` (function) `src/tab.c:108` `void tab_worker_dispatch(int argc, char **argv)`
- `ignore_sigpipe` (function) `src/tab.c:118` `void ignore_sigpipe(void)` -- A write to a dead child must not kill the parent with SIGPIPE.
- `tab_refresh_alive` (function) `src/tab.c:125` `void tab_refresh_alive(tab *t)`
- `read_links` (function) `src/tab.c:143` `static int read_links(int fd, pv_links *l)` -- if (r == t->pid) { if (getenv("FREEDOM_DEBUG_WORKER") != NULL) { if (WIFSIGNALED(st)) fprintf(stderr, "[worker]...
- `read_field` (function) `src/tab.c:168` `int read_field(int fd, char **out, size_t *out_len)` -- Read one length-prefixed owned field from the child, capped against * amplification. *out is NUL-terminated.
- `read_view` (function) `src/tab.c:181` `int read_view(int fd, pv_view **out)`
- `read_view_raw` (function) `src/tab.c:189` `static int read_view_raw(int fd, pv_view **out)`
- `tests` (function) `src/tab.c:264` `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
- `layout` (function) `src/tab.c:399` `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
- `column` (function) `src/tab.c:410` `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
- `read_console` (function) `src/tab.c:819` `int read_console(int fd, fb_buffer *out)` -- Reads the console section written by write_console into out (a zero-initialised fb_buffer).
- `write_op` (function) `src/tab.c:857` `int write_op(tab *t, uint8_t op)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `send_request` (function) `src/tab.c:864` `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `io_failure` (function) `src/tab.c:874` `tab_status io_failure(tab *t)`
- `lifeline_forked` (function) `src/tab.c:884` `static void lifeline_forked(void)` -- The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the * kernel closes it when...
- `lifeline_open` (function) `src/tab.c:888` `static void lifeline_open(void)`
- `lifeline_hold` (function) `src/tab.c:902` `static void lifeline_hold(void)` -- Child, before exec: SIGKILL me when the lifeline's writer is gone.
- `exec_worker_child` (function) `src/tab.c:917` `static void exec_worker_child(int rfd, int wfd)` -- Child half of the fork: re-exec a fresh worker image so it inherits NONE of the parent's address space (no other...
- `spawn_worker` (function) `src/tab.c:944` `static tab_status spawn_worker(tab_spawned *sp)` -- Forks and execs one confined worker WITHOUT waiting for its handshake.
- `reap_spawned` (function) `src/tab.c:975` `static void reap_spawned(const tab_spawned *sp, int kill_it)`
- `adopt_worker` (function) `src/tab.c:984` `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` -- sp->resp_r = resp[0]; sp->pid = pid; return TAB_OK; } static void reap_spawned(const tab_spawned *sp, int kill_it) {...
- `tab_prewarm` (function) `src/tab.c:1006` `void tab_prewarm(void)`
- `tab_prewarmed` (function) `src/tab.c:1012` `int tab_prewarmed(void)`
- `tab_prewarmed_pid` (function) `src/tab.c:1019` `int tab_prewarmed_pid(void)`
- `tab_shutdown_spare` (function) `src/tab.c:1026` `void tab_shutdown_spare(void)`
- `tab_open` (function) `src/tab.c:1035` `tab_status tab_open(tab **out)`
- `tab_set_live_frames` (function) `src/tab.c:1058` `void tab_set_live_frames(tab *t, int on)`
- `tab_set_webgl` (function) `src/tab.c:1060` `int tab_set_webgl(tab *t, int on, const char *exe)`
- `tab_set_media_decoder` (function) `src/tab.c:1079` `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
- `tab_set_mse` (function) `src/tab.c:1083` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_fetcher` (function) `src/tab.c:1091` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
- `tab_retire_batch` (function) `src/tab.c:1097` `void tab_retire_batch(tab *t)`
- `tab_set_async_fetcher` (function) `src/tab.c:1108` `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_css_sink` (function) `src/tab.c:1116` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
- `tab_set_op_net_budget_ms` (function) `src/tab.c:1122` `void tab_set_op_net_budget_ms(tab *t, int ms)`
- `tab_set_net_allowed` (function) `src/tab.c:1126` `void tab_set_net_allowed(tab *t, int allowed)`
- `tab_set_lazy_ticks` (function) `src/tab.c:1131` `void tab_set_lazy_ticks(tab *t, int on)`
- `tab_page_keep_view` (function) `src/tab.c:1136` `void tab_page_keep_view(tab_page *prev, tab_page *next)`
- `tab_set_css_allowed` (function) `src/tab.c:1147` `void tab_set_css_allowed(tab *t, int allowed)`
- `tab_last_subreq_stats` (function) `src/tab.c:1152` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
- `tab_set_identity` (function) `src/tab.c:1157` `void tab_set_identity(tab *t, const char *serialized)`
- `tab_set_has_opener` (function) `src/tab.c:1165` `void tab_set_has_opener(tab *t, int on)`
- `tab_set_frame_id` (function) `src/tab.c:1169` `void tab_set_frame_id(tab *t, int id)`
- `tab_set_frame_names` (function) `src/tab.c:1174` `void tab_set_frame_names(tab *t, const char *names)`
- `tab_set_viewport_w` (function) `src/tab.c:1180` `void tab_set_viewport_w(tab *t, int px)`
- `tab_set_viewport` (function) `src/tab.c:1185` `void tab_set_viewport(tab *t, int w, int h)`
- `tab_set_extensions` (function) `src/tab.c:1189` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
- `tab_set_cookie_jar` (function) `src/tab.c:1200` `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn)`
- `tab_subreq_permitted` (function) `src/tab.c:1202` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
- `tab_report_response_headers` (function) `src/tab.c:1216` `void tab_report_response_headers(const char *lines)`
- `tab_report_final_url` (function) `src/tab.c:1230` `void tab_report_final_url(const char *url)`
- `tab_take_final_url` (function) `src/tab.c:1235` `char *tab_take_final_url(void)`
- `tab_inflight_request_headers` (function) `src/tab.c:1241` `const char *tab_inflight_request_headers(void)`
- `tab_write_reply` (function) `src/tab.c:1247` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...` -- Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd * (the worker...
- `fn` (function) `src/tab.c:1284` `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
- `tab_fetch_one` (function) `src/tab.c:1293` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
- `tab_read_subreq_fields` (function) `src/tab.c:1301` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...` -- g_inflight_active = 0; *out_hdrs = g_inflight_resp;      /* ownership moves to the caller g_inflight_resp = NULL...
- `tab_op_budget_us` (function) `src/tab.c:1312` `int64_t tab_op_budget_us(const tab *t)`
- `tab_note_css_served` (function) `src/tab.c:1316` `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
- `tab_serve_subreq` (function) `src/tab.c:1332` `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` -- Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants...
- `tab_net_fn_free` (function) `src/tab.c:1361` `void tab_net_fn_free(void *p)`
- `tab_batch_fill` (function) `src/tab.c:1368` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`

## src/tab_child.c
Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`
- `child_cq_width` (function) `src/tab_child.c:17` `static int child_cq_width(void *ctx, dom_node_id node)` -- pv_cq_src.width: the element's laid-out border-box width from the last geometry * table the parent sent, or -1 (no...
- `child_cq` (function) `src/tab_child.c:31` `pv_cq_src *child_cq(child_state *cs)`
- `child_sheets` (function) `src/tab_child.c:57` `shc_cache *child_sheets(child_state *cs)`
- `child_state_now` (function) `src/tab_child.c:63` `static cch_state *child_state_now(child_state *cs)` -- if (w != cs->cq.used[i]) { cs->view_gen_ok = 0; ++cs->cq_rederives; return; } } } shc_cache...
- `child_state_serial` (function) `src/tab_child.c:67` `static unsigned child_state_serial(child_state *cs)`
- `child_state_drawn` (function) `src/tab_child.c:72` `void child_state_drawn(child_state *cs, double ms)`
- `child_state_stale` (function) `src/tab_child.c:78` `int child_state_stale(child_state *cs)`
- `child_pointer_state` (function) `src/tab_child.c:86` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
- `child_reset_page` (function) `src/tab_child.c:103` `void child_reset_page(child_state *cs)`
- `sig_mix` (function) `src/tab_child.c:141` `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
- `computed_signature` (function) `src/tab_child.c:149` `static uint64_t computed_signature(dom_index *idx)` -- What the retained cascade depends on: every <style> text plus the attributes of <html>/<body> (class/data-* theme...
- `child_computed_style` (function) `src/tab_child.c:192` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...` -- Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).
- `net_reply_free` (function) `src/tab_child.c:274` `static void net_reply_free(net_reply *r)`
- `child_write_subreq` (function) `src/tab_child.c:277` `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...` -- st.display = CSS_DISP_NONE; size_t tl = 0; const char *tag = dom_tag_name(cs->idx, h, &tl); char tagbuf[32]; if (tag...
- `child_cookie_forget` (function) `src/tab_child.c:301` `void child_cookie_forget(child_state *cs)`
- `child_cookie` (function) `src/tab_child.c:305` `const char *child_cookie(void *vctx, const char *set)` -- jck_fn: one answer serves until something may change the jar (a write, a response, the next * operation); outside...
- `child_read_reply` (function) `src/tab_child.c:323` `static int child_read_reply(child_state *cs, net_reply *out)` -- size_t n = set != NULL ? strlen(set) : 0, rl = 0; if (n > CK_MAX_LINE) return cs->cookie; child_cookie_forget(cs)...
- `child_fetch` (function) `src/tab_child.c:352` `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
- `fd_read_io` (function) `src/tab_child.c:367` `static int fd_read_io(void *c, void *buf, size_t n)`
- `fd_write_io` (function) `src/tab_child.c:368` `int fd_write_io(void *c, void *buf, size_t n)`
- `child_media_frames` (function) `src/tab_child.c:373` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` -- jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the...
- `child_mse` (function) `src/tab_child.c:387` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` -- int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) { child_state *cs = (child_state...
- `child_fetch_async` (function) `src/tab_child.c:421` `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...` -- uint32_t st = 0; size_t rl = 0; if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl...
- `child_net_drain` (function) `src/tab_child.c:437` `void child_net_drain(child_state *cs, int settle_ms)` -- Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only * what is already finished).
- `child_start_parser_async` (function) `src/tab_child.c:483` `int child_start_parser_async(child_state *cs, const char *src)` -- Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext __startParserAsync).
- `prof_now_ms` (function) `src/tab_child.c:518` `double prof_now_ms(void)` -- } } memcpy(code + w, post, sizeof post - 1); w += sizeof post - 1; js_result r; memset(&r, 0, sizeof r); int ok =...
- `prof_on` (function) `src/tab_child.c:523` `int prof_on(void)`
- `prof_lap` (function) `src/tab_child.c:528` `void prof_lap(const char *what, double *t0)`
- `run_js` (function) `src/tab_child.c:539` `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
- `child_load` (function) `src/tab_child.c:566` `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
- `buffer` (function) `src/tab_child.c:635` `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
- `write_field` (function) `src/tab_child.c:674` `static int write_field(int fd, const char *s)` -- Writes one length-prefixed string field (the write mirror of read_field): a size_t * length then the bytes, with...
- `write_links` (function) `src/tab_child.c:681` `static int write_links(int wfd, const pv_links *l)`
- `write_view` (function) `src/tab_child.c:695` `int write_view(int wfd, const pv_view *v)`
- `write_view_raw` (function) `src/tab_child.c:707` `static int write_view_raw(int wfd, const pv_view *v)`
- `FB_MAX_FILE_BYTES` (function) `src/tab_child.c:1183` `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
- `budget_remaining_ms` (function) `src/tab_child.c:1213` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` -- Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent. * Used to share one page-wide JS...
- `ctype_is_javascript` (function) `src/tab_child.c:1227` `int ctype_is_javascript(const char *ctype)` -- Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types)...
- `ctype_is_css` (function) `src/tab_child.c:1236` `int ctype_is_css(const char *ctype)` -- Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is...
- `log_external_skip` (function) `src/tab_child.c:1244` `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...` -- Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).
- `run` (function) `src/tab_child.c:1257` `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`

## src/tab_child_css.c
Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`
- `css_text_put` (function) `src/tab_child_css.c:16` `static int css_text_put(css_text *t, const char *s, size_t n)`
- `css_text_emit` (function) `src/tab_child_css.c:33` `static int css_text_emit(void *ctx, const char *s, size_t n)`
- `css_text_wrap` (function) `src/tab_child_css.c:79` `static int css_text_wrap(css_text *t, const ci_import *cond)` -- Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- `sheet_expand` (function) `src/tab_child_css.c:108` `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...` -- Writes into out the sheet's @import tree (spec/css_import.md) -- each imported sheet fetched like a <link>, expanded...
- `extern_append` (function) `src/tab_child_css.c:158` `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` -- Appends t to the external CSS.
- `extern_css_append` (function) `src/tab_child_css.c:174` `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
- `sheet_text` (function) `src/tab_child_css.c:179` `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` -- if (grown == NULL) return; cs->extern_css = grown; memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n); if...
- `ext_css_first` (function) `src/tab_child_css.c:191` `static void ext_css_first(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `adopted_last` (function) `src/tab_child_css.c:201` `static void adopted_last(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `child_ext_css_compose` (function) `src/tab_child_css.c:223` `void child_ext_css_compose(child_state *cs)`
- `links_compose` (function) `src/tab_child_css.c:231` `static void links_compose(child_state *cs)`
- `links_scan` (function) `src/tab_child_css.c:262` `static int links_scan(child_state *cs)` -- extern_css_append(cs, &t, e->url); else log_external_skip(&cs->log, "stylesheet", "dropped (over budget or...
- `inline_imports_fetch` (function) `src/tab_child_css.c:295` `static void inline_imports_fetch(child_state *cs)` -- The @import trees of the document's inline <style> sheets (their own text is read from the DOM * by page_view).
- `sheet_keep_source` (function) `src/tab_child_css.c:321` `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...` -- const char *media = dom_get_attribute(cs->idx, st[i], "media", NULL); int lm = ci_link_media(media, media != NULL ?...
- `link_sheet` (function) `src/tab_child_css.c:334` `static int link_sheet(void *vctx, dom_node_id h, const char *set, size_t set_len, const char **te...` -- #define TAB_EXT_PATH_CAP 1024   /* over any package path static void sheet_keep_source(child_state *cs, uint32_t id...
- `window` (function) `src/tab_child_css.c:357` `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
- `child_links_free` (function) `src/tab_child_css.c:379` `void child_links_free(child_state *cs)`
- `link_accept` (function) `src/tab_child_css.c:387` `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` -- inline_imports_fetch(cs); links_compose(cs); cs->links_gen = dom_mutation_count(cs->idx); if (cs->js != NULL)...
- `link_reply` (function) `src/tab_child_css.c:403` `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...` -- for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i) if (lks_at(cs->links, i)->id == id) e =...
- `child_links_install` (function) `src/tab_child_css.c:415` `int child_links_install(child_state *cs)`
- `child_links_sync` (function) `src/tab_child_css.c:421` `void child_links_sync(child_state *cs)` -- Follows what scripts did to the page's <link> elements: new sheets are requested, removed, * disabled or re-targeted...
- `child_user_css` (function) `src/tab_child_css.c:443` `void child_user_css(child_state *cs, const char *code, size_t n, int remove)`
- `child_js_flush` (function) `src/tab_child_css.c:475` `void child_js_flush(child_state *cs)`

## src/tab_child_ev.c
Depends on: `include/webcrypto.h`, `src/tab_internal.h`
- `write_ws` (function) `src/tab_child_ev.c:18` `int write_ws(int wfd, child_state *cs)` -- Writes the WebSocket block of a response: [n:int32] then per op * [kind:int32][id:int32][len][bytes] (spec/js_dom.md...
- `write_storage` (function) `src/tab_child_ev.c:45` `int write_storage(int wfd, child_state *cs)` -- } for (size_t i = 0; i < nx && rc == 0; ++i) { int32_t k = TAB_WS_EXT_MSG, id = (int32_t)xm[i].ext; size_t len =...
- `write_opens` (function) `src/tab_child_ev.c:59` `int write_opens(int wfd, child_state *cs)` -- int write_storage(int wfd, child_state *cs) { char *blob = NULL; size_t len = 0; int32_t dirty = (cs->js != NULL &&...
- `child_next_timer_ms` (function) `src/tab_child_ev.c:71` `int32_t child_next_timer_ms(child_state *cs)` -- Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the * eval fails, or nothing is pending.
- `child_handle_mutation` (function) `src/tab_child_ev.c:82` `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
- `child_reply_after_event` (function) `src/tab_child_ev.c:92` `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` -- default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control, * reported as...
- `child_handle_mutation_ex` (function) `src/tab_child_ev.c:99` `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...` -- cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived * view was built...
- `here` (function) `src/tab_child_ev.c:140` `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
- `tab_write_full` (function) `src/tab_child_ev.c:202` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
- `child_handle_click` (function) `src/tab_child_ev.c:222` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:228` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:270` `static void child_handle_event(int wfd, child_state *cs)`
- `child_handle_mouse` (function) `src/tab_child_ev.c:316` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `geom_parent` (function) `src/tab_child_ev.c:349` `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
- `child_frame_viewport` (function) `src/tab_child_ev.c:355` `static void child_frame_viewport(child_state *cs)` -- A frame's viewport is the box its page gives it, which is known only once laid out: vh and @media * follow it, and...
- `child_handle_geom` (function) `src/tab_child_ev.c:368` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:396` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_handle_eval` (function) `src/tab_child_ev.c:429` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_attach_canvases` (function) `src/tab_child_ev.c:471` `void child_attach_canvases(js_context *js, pv_view *v)` -- Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
- `child_handle_decode_image` (function) `src/tab_child_ev.c:484` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:511` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:531` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:551` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:553` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:569` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:585` `* defense in depth (seccomp already excludes open/socket/exec);`
- `jx_port_deliver` (function) `src/tab_child_ev.c:654` `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`

## src/tab_child_js.c
Depends on: `include/data_url.h`, `include/js_webgl.h`, `include/json_lite.h`, `src/tab_internal.h`
- `tab_url_resolve` (function) `src/tab_child_js.c:16` `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
- `tab_mod_resolve` (function) `src/tab_child_js.c:30` `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...` -- Resolves a module specifier against the importing module's URL.
- `tab_mod_fetch` (function) `src/tab_child_js.c:60` `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` -- Loads a module's source through the trusted parent (TAG_SUBREQ: the full network policy applies), only inside a...
- `write_history` (function) `src/tab_child_js.c:82` `int write_history(int wfd, child_state *cs)` -- Writes the history block of a response: [len][ops "K url\n"...][go:int32] * (spec/js_dom.md 7e).
- `autofocus_node` (function) `src/tab_child_js.c:111` `static dom_node_id autofocus_node(const dom_index *idx)` -- void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom) { top = 0.0; bottom = 0.0...
- `write_scroll` (function) `src/tab_child_js.c:129` `int write_scroll(int wfd, child_state *cs)` -- The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's...
- `child_prescript_view` (function) `src/tab_child_js.c:187` `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...` -- The pre-script view, rebuilt on demand.
- `child_send_preview` (function) `src/tab_child_js.c:219` `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` -- } free(texts); free(lens); } hp_free_scripts(scripts, nscripts); pv_view *view = NULL; if (pv_build_cq(doc, run_js...
- `child_ext_decode` (function) `src/tab_child_js.c:241` `wx_item *child_ext_decode(child_state *cs, size_t *n)`
- `ext_eval` (function) `src/tab_child_js.c:279` `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...` -- One program of extension ext: in its isolated world, or (background, own page) in the page's * own global.
- `ext_eval_in` (function) `src/tab_child_js.c:283` `static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what,...`
- `ext_settle` (function) `src/tab_child_js.c:297` `static void ext_settle(child_state *cs)`
- `ext_offer` (function) `src/tab_child_js.c:304` `static int ext_offer(child_state *cs, uint16_t ext, char *chan)` -- js_status st = world ? js_world_eval(cs->js, key, src, len, name, &r) : js_eval_named(cs->js, src, len, name, &r)...
- `ext_boot` (function) `src/tab_child_js.c:310` `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...` -- static void ext_settle(child_state *cs) { (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); child_js_flush(cs)...
- `ext_user_open` (function) `src/tab_child_js.c:335` `static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it)` -- Observers hear what the parser inserted up to the script about to run, or up to the end of the * document (all != 0).
- `ext_scripts` (function) `src/tab_child_js.c:349` `static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at,...` -- static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it) { uint32_t key =...
- `child_ext_run` (function) `src/tab_child_js.c:373` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
- `inject_head` (function) `src/tab_child_js.c:407` `static int inject_head(const char *d, size_t len, inject_msg *o)` -- if (fresh) { char chan[JX_NAME_LEN + 1]; const char *ch = ext_offer(cs, ext, chan) ? chan : NULL; char *src =...
- `inject_failed` (function) `src/tab_child_js.c:418` `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)`
- `child_ext_inject` (function) `src/tab_child_js.c:424` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)`
- `child_handle_load` (function) `src/tab_child_js.c:458` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
- `does` (function) `src/tab_child_js.c:562` `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
- `libraries` (function) `src/tab_child_js.c:593` `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
- `buffer` (function) `src/tab_child_js.c:666` `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
- `WHERE` (function) `src/tab_child_js.c:789` `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
- `content` (function) `src/tab_child_js.c:869` `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
- `page` (function) `src/tab_child_js.c:877` `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
- `once` (function) `src/tab_child_js.c:937` `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
- `swap` (function) `src/tab_child_js.c:946` `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
- `tab_write_full` (function) `src/tab_child_js.c:962` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`

## src/tab_child_point.c
Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`
- `by_handle` (function) `src/tab_child_point.c:13` `static int by_handle(const void *a, const void *b)`
- `has` (function) `src/tab_child_point.c:18` `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
- `next_in` (function) `src/tab_child_point.c:23` `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` -- #include "hit_stack.h" #include "js_geom.h" static int by_handle(const void *a, const void *b) { dom_node_id x =...
- `stack_inputs` (function) `src/tab_child_point.c:37` `static void stack_inputs(child_state *cs, hs_elem *e)`
- `child_elements_at` (function) `src/tab_child_point.c:55` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/cookie.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_addons.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_cookie.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_point.c`, `src/tab_parent.c`
- `unchanged` (function) `src/tab_internal.h:254` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:321` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:407` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:408` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:409` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:411` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:412` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:413` `shc_cache *child_sheets(child_state *cs);`
- `child_state_drawn` (function) `src/tab_internal.h:415` `void child_state_drawn(child_state *cs, double ms);` -- #define TAB_CANCEL_POLL_MS 100 /* --- functions and data one unit provides to another --- extern _Thread_local...
- `child_state_stale` (function) `src/tab_internal.h:417` `int child_state_stale(child_state *cs);` -- /* --- functions and data one unit provides to another --- extern _Thread_local tab_iobuf tl_rbuf; extern...
- `child_pointer_state` (function) `src/tab_internal.h:419` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` -- extern _Thread_local tab_iobuf tl_rbuf; extern _Thread_local tab_iobuf tl_wbuf; int tab_wflush(void); int...
- `child_reset_page` (function) `src/tab_internal.h:420` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:421` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
- `child_elements_at` (function) `src/tab_internal.h:423` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
- `child_computed` (function) `src/tab_internal.h:424` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` -- dom_node_id child_node_id(void *ctx, const void *native); pv_cq_src *child_cq(child_state *cs); void...
- `child_fetch` (function) `src/tab_internal.h:425` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `child_cookie` (function) `src/tab_internal.h:429` `const char *child_cookie(void *vctx, const char *set);`
- `child_cookie_forget` (function) `src/tab_internal.h:430` `void child_cookie_forget(child_state *cs);`
- `fd_write_io` (function) `src/tab_internal.h:431` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_media_frames` (function) `src/tab_internal.h:432` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:433` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_gl_exec` (function) `src/tab_internal.h:434` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:435` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:436` `int child_start_parser_async(child_state *cs, const char *src);`
- `prof_now_ms` (function) `src/tab_internal.h:437` `double prof_now_ms(void);`
- `prof_on` (function) `src/tab_internal.h:438` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:439` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:440` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:441` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:443` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:444` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:445` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:446` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:447` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:450` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:451` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:452` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:453` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:454` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:457` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_js_flush` (function) `src/tab_internal.h:461` `void child_js_flush(child_state *cs);` -- Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change * recomposes the sheet...
- `child_user_css` (function) `src/tab_internal.h:464` `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` -- An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and * composed.
- `child_ext_decode` (function) `src/tab_internal.h:468` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_run` (function) `src/tab_internal.h:471` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_inject` (function) `src/tab_internal.h:473` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:474` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:476` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:477` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:478` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:479` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:480` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:481` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:485` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:486` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:487` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:488` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:489` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:490` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:491` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:492` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:493` `int read_field(int fd, char **out, size_t *out_len);`
- `read_view` (function) `src/tab_internal.h:494` `int read_view(int fd, pv_view **out);`
- `read_console` (function) `src/tab_internal.h:495` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:496` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:499` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:500` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:501` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:503` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:506` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:509` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:511` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:512` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:513` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:514` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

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
- `tab_serve_cookie` (function) `src/tab_parent.c:190` `static int tab_serve_cookie(tab *t, int net_granted)` -- TAG_COOKIE: document.cookie of the page THIS side loaded, never of a URL the worker names, on a * load the parent...
- `tab_take_preview` (function) `src/tab_parent.c:206` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:221` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:234` `static void tab_batch_discard(tab *t)` -- tag, -1 = pipe/protocol error. static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted) { if...
- `hist_ops_free` (function) `src/tab_parent.c:242` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:307` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:316` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:327` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:373` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:382` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload for the page...
- `read_scroll` (function) `src/tab_parent.c:451` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:481` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:503` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:507` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:513` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:518` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:530` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `tab_load_full` (function) `src/tab_parent.c:534` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:745` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:749` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:764` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:769` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:779` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:807` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:855` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:899` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:909` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:913` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:921` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:930` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1052` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1093` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1140` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1147` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1161` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1167` `pid_t tab_child_pid(const tab *t)`
- `tab_close` (function) `src/tab_parent.c:1171` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1193` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1195` `void tab_dispose(tab *t)`
- `tab_page_free` (function) `src/tab_parent.c:1203` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1237` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1246` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1258` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1263` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1276` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1286` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1300` `static void job_discard(tab *t)`
- `tab_async_sync` (function) `src/tab_parent.c:1313` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1335` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1353` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1372` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1381` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1385` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1392` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1405` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1415` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1430` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1445` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1467` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1474` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1495` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1501` `void tab_set_storage(tab *t, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1514` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1520` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1525` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`

## src/table_layout.c
Depends on: `include/table_layout.h`
- `tl_spread` (function) `src/table_layout.c:18` `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` -- Weights that sum to less than this px carry no proportion: a denormal one loses it to rounding, * and the columns...
- `tl_measure` (function) `src/table_layout.c:27` `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...` -- Weights that sum to less than this px carry no proportion: a denormal one loses it to rounding, * and the columns...
- `tl_intrinsic` (function) `src/table_layout.c:87` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_distribute` (function) `src/table_layout.c:107` `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...` -- Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9): above the sum of their...
- `tl_columns` (function) `src/table_layout.c:143` `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_columns_fixed` (function) `src/table_layout.c:219` `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
- `tl_row_head` (function) `src/table_layout.c:259` `static int tl_row_head(const double *y, size_t i)` -- size_t open = 0; for (size_t c = 0; c < ncols; ++c) { used += out[c]; open += !sized[c]; } double left = room...
- `tl_row_height` (function) `src/table_layout.c:275` `static double tl_row_height(const tl_fill *f, size_t i, int *fixed)` -- if (fabs(y[k] - y[i]) <= 0.5) return 0; return 1; } typedef struct { const double *y, *h; const unsigned char...
- `tl_fill_rows` (function) `src/table_layout.c:302` `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, doubl...`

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

## src/text_codec.c
Depends on: `include/text_codec.h`
- `is_space` (function) `src/text_codec.c:29` `static int is_space(char c)`
- `tcd_label` (function) `src/text_codec.c:31` `tcd_encoding tcd_label(const char *s, size_t n)`
- `tcd_name` (function) `src/text_codec.c:44` `const char *tcd_name(tcd_encoding e)`
- `put_cp` (function) `src/text_codec.c:49` `static size_t put_cp(char *o, uint32_t c)`
- `utf8_at` (function) `src/text_codec.c:62` `static int utf8_at(const uint8_t *p, size_t n, size_t *len)` -- static size_t put_cp(char *o, uint32_t c) { if (c < 0x80) { o[0] = (char)c; return 1; } if (c < 0x800) { o[0] =...
- `unit_at` (function) `src/text_codec.c:77` `static uint32_t unit_at(const uint8_t *p, int be)`
- `utf16_at` (function) `src/text_codec.c:80` `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp)` -- if (need == 9) return 0; if (c == 0xE0) lo = 0xA0; else if (c == 0xED) hi = 0x9F; else if (c == 0xF0) lo = 0x90...
- `restart` (function) `src/text_codec.c:95` `static void restart(tcd_state *st)`
- `tcd_decode` (function) `src/text_codec.c:97` `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t ...`
- `tcd_scrub` (function) `src/text_codec.c:167` `void tcd_scrub(char *s, size_t n)`

## src/text_select.c
Depends on: `include/text_select.h`
- `txs_cmp` (function) `src/text_select.c:6` `int txs_cmp(txs_pos a, txs_pos b)`
- `txs_order` (function) `src/text_select.c:11` `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)`
- `outside` (function) `src/text_select.c:18` `static double outside(double v, double lo, double hi)`
- `txs_nearest` (function) `src/text_select.c:22` `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)`
- `char_start` (function) `src/text_select.c:39` `static size_t char_start(const txs_block *b, size_t off)` -- for (size_t i = 0; p != NULL && i < n; ++i) { double d = outside(x, p[i].cx0, p[i].cx1) + outside(y, p[i].y, p[i].y...
- `char_end` (function) `src/text_select.c:45` `static size_t char_end(const txs_block *b, size_t off)`
- `is_space` (function) `src/text_select.c:51` `static int is_space(char c)`
- `class_at` (function) `src/text_select.c:59` `static int class_at(const txs_block *b, size_t off)` -- What the character starting at off belongs to.
- `step_back` (function) `src/text_select.c:78` `static int step_back(const txs_block *b, txs_pos *p)` -- unsigned char d = left > 1 ?
- `settle_forward` (function) `src/text_select.c:88` `static int settle_forward(const txs_block *b, size_t n, txs_pos *p)`
- `txs_word` (function) `src/text_select.c:97` `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
- `txs_para` (function) `src/text_select.c:113` `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
- `txs_all` (function) `src/text_select.c:123` `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)`
- `put` (function) `src/text_select.c:137` `static void put(sink *k, const char *s, size_t n)`
- `walk` (function) `src/text_select.c:143` `static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k)`
- `txs_text` (function) `src/text_select.c:173` `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)`
- `reads` (function) `src/text_select.c:180` `static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen)` -- } for (; run < to && is_space(t->text[run]) && !t->pre; ++run) blank = 1; at = run; } } } size_t txs_text(const...
- `txs_rebase` (function) `src/text_select.c:187` `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
          ...`


Next: [API_p25.md](API_p25.md)
