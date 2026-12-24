# API (page 26 of 28)
Previous: [API_p25.md](API_p25.md)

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
- `tab_write_full` (function) `src/tab_child_ev.c:203` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
- `child_handle_click` (function) `src/tab_child_ev.c:223` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:229` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:271` `static void child_handle_event(int wfd, child_state *cs)`
- `child_handle_mouse` (function) `src/tab_child_ev.c:317` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `geom_parent` (function) `src/tab_child_ev.c:350` `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
- `child_frame_viewport` (function) `src/tab_child_ev.c:356` `static void child_frame_viewport(child_state *cs)` -- A frame's viewport is the box its page gives it, which is known only once laid out: vh and @media * follow it, and...
- `child_handle_geom` (function) `src/tab_child_ev.c:369` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:397` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_handle_eval` (function) `src/tab_child_ev.c:430` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_attach_canvases` (function) `src/tab_child_ev.c:473` `void child_attach_canvases(js_context *js, pv_view *v)` -- Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
- `child_handle_decode_image` (function) `src/tab_child_ev.c:486` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:513` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:533` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:553` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:555` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:571` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:587` `* defense in depth (seccomp already excludes open/socket/exec);`
- `jx_port_deliver` (function) `src/tab_child_ev.c:657` `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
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
- `does` (function) `src/tab_child_js.c:563` `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...`
- `libraries` (function) `src/tab_child_js.c:594` `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
- `buffer` (function) `src/tab_child_js.c:667` `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
- `WHERE` (function) `src/tab_child_js.c:790` `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
- `content` (function) `src/tab_child_js.c:870` `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
- `page` (function) `src/tab_child_js.c:878` `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
- `once` (function) `src/tab_child_js.c:939` `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
- `swap` (function) `src/tab_child_js.c:948` `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
- `tab_write_full` (function) `src/tab_child_js.c:964` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`

## src/tab_child_motion.c
Depends on: `src/tab_internal.h`
- `motion_event` (function) `src/tab_child_motion.c:10` `static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_...`
- `child_motion` (function) `src/tab_child_motion.c:17` `void child_motion(child_state *cs, const pv_view *v)`
- `child_motion_free` (function) `src/tab_child_motion.c:25` `void child_motion_free(child_state *cs)`

## src/tab_child_point.c
Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`
- `by_handle` (function) `src/tab_child_point.c:13` `static int by_handle(const void *a, const void *b)`
- `has` (function) `src/tab_child_point.c:18` `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
- `next_in` (function) `src/tab_child_point.c:23` `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` -- #include "hit_stack.h" #include "js_geom.h" static int by_handle(const void *a, const void *b) { dom_node_id x =...
- `stack_inputs` (function) `src/tab_child_point.c:37` `static void stack_inputs(child_state *cs, hs_elem *e)`
- `child_elements_at` (function) `src/tab_child_point.c:55` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/cookie.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_addons.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_cookie.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_web.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/motion.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_box.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_motion.c`, `src/tab_child_point.c`, `src/tab_parent.c`
- `unchanged` (function) `src/tab_internal.h:259` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:327` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:414` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:415` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:416` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:418` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:419` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:420` `shc_cache *child_sheets(child_state *cs);`
- `child_state_drawn` (function) `src/tab_internal.h:422` `void child_state_drawn(child_state *cs, double ms);` -- #define TAB_CANCEL_POLL_MS 100 /* --- functions and data one unit provides to another --- extern _Thread_local...
- `child_state_stale` (function) `src/tab_internal.h:424` `int child_state_stale(child_state *cs);` -- /* --- functions and data one unit provides to another --- extern _Thread_local tab_iobuf tl_rbuf; extern...
- `child_pointer_state` (function) `src/tab_internal.h:426` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` -- extern _Thread_local tab_iobuf tl_rbuf; extern _Thread_local tab_iobuf tl_wbuf; int tab_wflush(void); int...
- `child_reset_page` (function) `src/tab_internal.h:427` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:428` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
- `child_elements_at` (function) `src/tab_internal.h:430` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
- `child_computed` (function) `src/tab_internal.h:431` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` -- dom_node_id child_node_id(void *ctx, const void *native); pv_cq_src *child_cq(child_state *cs); void...
- `child_rect` (function) `src/tab_internal.h:432` `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);`
- `child_fetch` (function) `src/tab_internal.h:433` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `child_cookie` (function) `src/tab_internal.h:437` `const char *child_cookie(void *vctx, const char *set);`
- `child_cookie_forget` (function) `src/tab_internal.h:438` `void child_cookie_forget(child_state *cs);`
- `fd_write_io` (function) `src/tab_internal.h:439` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_text` (function) `src/tab_internal.h:440` `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);`
- `child_media_frames` (function) `src/tab_internal.h:441` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:442` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_gl_exec` (function) `src/tab_internal.h:443` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:444` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:445` `int child_start_parser_async(child_state *cs, const char *src);`
- `prof_now_ms` (function) `src/tab_internal.h:446` `double prof_now_ms(void);`
- `child_motion` (function) `src/tab_internal.h:448` `void child_motion(child_state *cs, const pv_view *v);` -- const char *body, size_t body_len, const char *req_headers, int *out_status, char **out_body, size_t *out_body_len...
- `child_motion_free` (function) `src/tab_internal.h:449` `void child_motion_free(child_state *cs);`
- `prof_on` (function) `src/tab_internal.h:450` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:451` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:452` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:453` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:455` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:456` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:457` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:458` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:459` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:462` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:463` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:464` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:465` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:466` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:469` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_js_flush` (function) `src/tab_internal.h:473` `void child_js_flush(child_state *cs);` -- Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change * recomposes the sheet...
- `child_user_css` (function) `src/tab_internal.h:476` `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` -- An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and * composed.
- `child_ext_decode` (function) `src/tab_internal.h:480` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_run` (function) `src/tab_internal.h:483` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_inject` (function) `src/tab_internal.h:485` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:486` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:488` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:489` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:490` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:491` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:492` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:493` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:497` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:498` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:499` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:500` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:501` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:502` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:503` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:504` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:505` `int read_field(int fd, char **out, size_t *out_len);`
- `read_view` (function) `src/tab_internal.h:506` `int read_view(int fd, pv_view **out);`
- `read_console` (function) `src/tab_internal.h:507` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:508` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:511` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:512` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:513` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:515` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:518` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:521` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:523` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:524` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:525` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:526` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

## src/tab_parent.c
Depends on: `include/file_grant.h`, `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_async_join` (function) `src/tab_parent.c:22` `static void tab_async_join(tab *t);`
- `tab_batch_run_stable` (function) `src/tab_parent.c:29` `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
- `tab_batch_run` (function) `src/tab_parent.c:37` `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
- `tab_batch` (function) `src/tab_parent.c:47` `static sqb *tab_batch(tab *t)` -- The batch, created on first use: with a stable fetcher it owns a copy of the pair and its * requests may be...
- `tab_submit_async` (function) `src/tab_parent.c:70` `static int tab_submit_async(tab *t, int net_granted, int css_granted)` -- TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a batch thread and goes...
- `tab_serve_netwait` (function) `src/tab_parent.c:96` `static int tab_serve_netwait(tab *t)` -- TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus...
- `tab_serve_media` (function) `src/tab_parent.c:127` `static int tab_serve_media(tab *t, int net_granted)` -- TAG_MEDIA: decodes the worker's media bytes only on a load the parent granted network to and * with a decoder...
- `tab_serve_text` (function) `src/tab_parent.c:148` `static int tab_serve_text(tab *t, int net_granted)` -- TAG_TEXT: shapes one canvas string, only on a load the parent granted network to: a font's * measures are the page's...
- `tab_serve_gl` (function) `src/tab_parent.c:168` `static int tab_serve_gl(tab *t, int net_granted)` -- TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted network to...
- `fd_read_io` (function) `src/tab_parent.c:194` `static int fd_read_io(void *c, void *buf, size_t n)`
- `tab_serve_mse` (function) `src/tab_parent.c:197` `static int tab_serve_mse(tab *t, int net_granted)` -- if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000; } }...
- `tab_serve_cookie` (function) `src/tab_parent.c:210` `static int tab_serve_cookie(tab *t, int net_granted)` -- TAG_COOKIE: document.cookie of the page THIS side loaded, never of a URL the worker names, on a * load the parent...
- `tab_take_preview` (function) `src/tab_parent.c:226` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:241` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:255` `static void tab_batch_discard(tab *t)` -- static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted) { if (tag == TAG_SUBREQ)...
- `hist_ops_free` (function) `src/tab_parent.c:263` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:328` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:337` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:348` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:394` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:403` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload for the page...
- `read_scroll` (function) `src/tab_parent.c:474` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:504` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:526` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:530` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:536` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:541` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:553` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `tab_load_full` (function) `src/tab_parent.c:557` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:769` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:773` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:788` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:793` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:803` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:831` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:879` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:923` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:933` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:937` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:945` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:954` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1076` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1118` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1165` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1172` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1186` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1192` `pid_t tab_child_pid(const tab *t)`
- `tab_grant_file` (function) `src/tab_parent.c:1196` `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)`
- `tab_close` (function) `src/tab_parent.c:1202` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1225` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1227` `void tab_dispose(tab *t)`
- `tab_page_free` (function) `src/tab_parent.c:1235` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1269` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1278` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1290` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1295` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1308` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1318` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1332` `static void job_discard(tab *t)`
- `tab_async_sync` (function) `src/tab_parent.c:1345` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1367` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1385` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1404` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1413` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1417` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1424` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1437` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1447` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1462` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1477` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1499` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1506` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1527` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1533` `void tab_set_storage(tab *t, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1546` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1552` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1557` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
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

## src/text_shape.c
Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`, `src/emoji_pres.inc`
- `entry_opsz_for` (function) `src/text_shape.c:68` `static int entry_opsz_for(const tsh_entry *e, double px)` -- The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1, * font-optical-sizing:auto): the...
- `entry_apply_size` (function) `src/text_shape.c:77` `static void entry_apply_size(tsh_entry *e, double px)` -- Points the entry's HarfBuzz font at the instance for this size.
- `generic_name` (function) `src/text_shape.c:104` `static const char *generic_name(int family)`
- `lib_unref` (function) `src/text_shape.c:124` `static void lib_unref(ft_lib *l)`
- `backend_init` (function) `src/text_shape.c:130` `static int backend_init(void)`
- `read_font_file` (function) `src/text_shape.c:150` `static unsigned char *read_font_file(const char *path, long *out_n)`
- `ft_owned_free` (function) `src/text_shape.c:172` `static void ft_owned_free(void *p)`
- `cairo_owning` (function) `src/text_shape.c:181` `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` -- FT_Face        face; unsigned char *bytes; ft_lib        *lib; } ft_owned; static void ft_owned_free(void *p) {...
- `instance_weight` (function) `src/text_shape.c:202` `static int instance_weight(FT_Face ft)` -- The wght of the named instance fontconfig chose in a variable system font, or 0: its OS/2 table * still states the...
- `entry_describe` (function) `src/text_shape.c:216` `static void entry_describe(tsh_entry *e)`
- `entry_synth` (function) `src/text_shape.c:226` `static int entry_synth(const tsh_entry *e, int bold, int italic)` -- FT_Done_MM_Var(ft->glyph->library, mm); return weight; } static void entry_describe(tsh_entry *e) { const TT_OS2...
- `synth_bold_advance` (function) `src/text_shape.c:232` `static double synth_bold_advance(double px)` -- int inst = instance_weight(e->ftface); int weight = e->has_wght ? e->wght : (inst > 0) ? inst : (os2 != NULL &&...
- `synth_base_free` (function) `src/text_shape.c:234` `static void synth_base_free(void *p)`
- `entry_face` (function) `src/text_shape.c:238` `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` -- The Cairo face that paints e, emboldened when faux.
- `set_run_font` (function) `src/text_shape.c:259` `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
- `characters` (function) `src/text_shape.c:268` `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
- `load_entry_named` (function) `src/text_shape.c:271` `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
- `load_entry_file` (function) `src/text_shape.c:301` `static int load_entry_file(tsh_entry *e, const char *path, int index)` -- Loads face `index` of the font file at `path` into e (FreeType + cairo + * HarfBuzz over one owned copy of the bytes).
- `load_entry` (function) `src/text_shape.c:331` `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
- `get_entry` (function) `src/text_shape.c:335` `static tsh_entry *get_entry(int family, int bold, int italic)`
- `next_gen` (function) `src/text_shape.c:372` `static unsigned next_gen(void)`
- `web_entry_free` (function) `src/text_shape.c:378` `static void web_entry_free(tsh_web *w)`
- `slice` (function) `src/text_shape.c:388` `* woff2 slice (spec/webfont.md);`
- `web_magic_ok` (function) `src/text_shape.c:389` `static int web_magic_ok(const unsigned char *b, size_t n)` -- True for font programs FreeType parses without new decoders: wOFF/TrueType/ CFF-OpenType (and the mac aliases). wOF2...
- `web_make_entry` (function) `src/text_shape.c:446` `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
- `blob` (function) `src/text_shape.c:465` `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
- `key_weight` (function) `src/text_shape.c:499` `static double key_weight(int bold)`
- `tsh_face_generation` (function) `src/text_shape.c:502` `unsigned tsh_face_generation(void)` -- e->nbytes = (long)nbytes; e->ftface = ft; e->cface = cf; e->blob = blob; e->hbface = hf; e->hbfont = hfont...
- `tsh_webfont_register` (function) `src/text_shape.c:506` `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
- `tsh_webfont_clear` (function) `src/text_shape.c:565` `void tsh_webfont_clear(void)`
- `tsh_webset_new` (function) `src/text_shape.c:571` `tsh_webset *tsh_webset_new(void)`
- `tsh_webset_use` (function) `src/text_shape.c:577` `tsh_webset *tsh_webset_use(tsh_webset *s)`
- `tsh_webset_free` (function) `src/text_shape.c:583` `void tsh_webset_free(tsh_webset *s)`
- `web_slot` (function) `src/text_shape.c:591` `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
- `web_weighted` (function) `src/text_shape.c:605` `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` -- The instance wf_weight_face names: made once from the family's variable face, or the family's own * 400/700 face...
- `web_find` (function) `src/text_shape.c:634` `static tsh_entry *web_find(unsigned h, int bold, int italic)` -- A family that lacks the style asked for answers with the nearest face it has (CSS Fonts 4 5.2): the * slope first...
- `entry_free` (function) `src/text_shape.c:643` `static void entry_free(tsh_entry *e)`
- `ascii_ieq` (function) `src/text_shape.c:655` `static int ascii_ieq(const char *a, const char *b)`
- `tsh_family_is_generic` (function) `src/text_shape.c:664` `int tsh_family_is_generic(const char *name)`
- `tsh_pick_from_list` (function) `src/text_shape.c:676` `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
- `tsh_pick_family` (function) `src/text_shape.c:697` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
- `fc_installed` (function) `src/text_shape.c:710` `static int fc_installed(const char *name, void *ctx)` -- const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...
- `fc_resolve` (function) `src/text_shape.c:753` `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
- `local_clear` (function) `src/text_shape.c:798` `static void local_clear(void)`
- `lfam_index` (function) `src/text_shape.c:809` `static int lfam_index(const char *fam)`
- `tsh_local_handle` (function) `src/text_shape.c:817` `int tsh_local_handle(const char *list)`
- `local_entry` (function) `src/text_shape.c:836` `static tsh_entry *local_entry(int handle, int bold, int italic)`
- `get_entry_ex` (function) `src/text_shape.c:856` `static tsh_entry *get_entry_ex(const tsh_font *f)` -- Entry for a full font selector: a registered @font-face wins over the local bucket stack; a set-but-unregistered...
- `tsh_ready` (function) `src/text_shape.c:868` `int tsh_ready(void)`
- `tsh_shape` (function) `src/text_shape.c:873` `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
- `utf8_next` (function) `src/text_shape.c:923` `static unsigned utf8_next(const char *s, size_t n, size_t *len)` -- Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed * sequence) and its byte length (>= 1...
- `is_private_use` (function) `src/text_shape.c:942` `static int is_private_use(unsigned cp)` -- if (l > n) l = 1; if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; } unsigned cp = c & (0x7fu >> l); for...
- `rides_previous` (function) `src/text_shape.c:947` `static int rides_previous(unsigned cp)` -- cp = (cp << 6) | (u[k] & 0x3fu); } len = l; return cp; } #define TSH_BLANK_GLYPH ((unsigned long)-1) /* Private Use...
- `emoji_by_default` (function) `src/text_shape.c:956` `static int emoji_by_default(unsigned cp)` -- static int is_private_use(unsigned cp) { return (cp >= 0xe000 && cp <= 0xf8ff) || cp >= 0xf0000; } /* A character...
- `tsh_segment` (function) `src/text_shape.c:971` `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
- `fb_clear` (function) `src/text_shape.c:1036` `static void fb_clear(void)`
- `fb_match_covering` (function) `src/text_shape.c:1056` `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` -- FcFontMatch(pat) among the installed fonts that have cp.
- `fb_entry` (function) `src/text_shape.c:1080` `static tsh_entry *fb_entry(unsigned cp, int bold)`
- `cjk_family` (function) `src/text_shape.c:1099` `static const char *cjk_family(unsigned cp)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_load` (function) `src/text_shape.c:1109` `static size_t fb_load(FcPattern *match, int bold)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_entry_uncached` (function) `src/text_shape.c:1131` `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
- `emoji_entry` (function) `src/text_shape.c:1171` `static tsh_entry *emoji_entry(void)` -- FcPatternDestroy(pat); FcCharSetDestroy(cs); FcCharSet *mcs = NULL; size_t at = 0; if (match != NULL &&...
- `entry_has` (function) `src/text_shape.c:1199` `static int entry_has(tsh_entry *e, unsigned cp)`
- `cover_cp` (function) `src/text_shape.c:1212` `static int cover_cp(unsigned cp, void *vctx)` -- cover callback: 0 when the requested face has the glyph (or nothing else * does), else the id of the fallback face...
- `shape_entry` (function) `src/text_shape.c:1233` `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...` -- } if (e == NULL) { if (cp == ' ' || entry_has(c->primary, cp)) return 0; if (is_private_use(cp)) return 0; e =...
- `shape_runs` (function) `src/text_shape.c:1270` `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...` -- Measures (cr == NULL) or draws [text,len) run by run, each with the face that * has its glyphs.
- `tsh_measure` (function) `src/text_shape.c:1357` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
- `tsh_draw` (function) `src/text_shape.c:1397` `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
- `tsh_face` (function) `src/text_shape.c:1404` `cairo_font_face_t *tsh_face(const tsh_font *f)`
- `tsh_shutdown` (function) `src/text_shape.c:1410` `void tsh_shutdown(void)`

## src/textfield.c
Depends on: `include/textfield.h`, `include/utf8_step.h`
- `stack_drop_oldest` (function) `src/textfield.c:22` `static void stack_drop_oldest(stack *k)`
- `stack_clear` (function) `src/textfield.c:29` `static void stack_clear(stack *k)`
- `stack_push` (function) `src/textfield.c:31` `static void stack_push(stack *k, const tf_field *f)`
- `history_free` (function) `src/textfield.c:40` `static void history_free(struct tf_history *h)`
- `remember` (function) `src/textfield.c:48` `static void remember(tf_field *f, edit_kind kind)` -- memcpy(s.s, tf_text(f), f->len + 1); while (k->n > 0 && (k->n == TF_UNDO_MAX || k->bytes + s.len > TF_MAX))...
- `changed` (function) `src/textfield.c:57` `static void changed(tf_field *f)`
- `tf_init` (function) `src/textfield.c:62` `void tf_init(tf_field *f)`
- `tf_free` (function) `src/textfield.c:64` `void tf_free(tf_field *f)`
- `tf_take` (function) `src/textfield.c:71` `void tf_take(tf_field *dst, tf_field *src)`
- `reserve` (function) `src/textfield.c:82` `static int reserve(tf_field *f, size_t len)`
- `tf_set` (function) `src/textfield.c:94` `tf_status tf_set(tf_field *f, const char *s)`
- `tf_clear` (function) `src/textfield.c:107` `void tf_clear(tf_field *f)`
- `tf_selection` (function) `src/textfield.c:109` `int tf_selection(const tf_field *f, size_t *a, size_t *b)`
- `splice` (function) `src/textfield.c:117` `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` -- changed(f); return TF_OK; } void tf_clear(tf_field *f) { (void)tf_set(f, ""); } int tf_selection(const tf_field *f...
- `tf_insert` (function) `src/textfield.c:131` `tf_status tf_insert(tf_field *f, char c)`
- `tf_insert_text` (function) `src/textfield.c:138` `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)`
- `erase` (function) `src/textfield.c:161` `static void erase(tf_field *f, int dir)`
- `tf_backspace` (function) `src/textfield.c:170` `void tf_backspace(tf_field *f)`
- `tf_delete` (function) `src/textfield.c:171` `void tf_delete(tf_field *f)`
- `place` (function) `src/textfield.c:173` `static void place(tf_field *f, size_t pos, int extend)`
- `tf_step` (function) `src/textfield.c:178` `void tf_step(tf_field *f, long delta, int extend)`
- `tf_move` (function) `src/textfield.c:190` `void tf_move(tf_field *f, long delta)`
- `class_of` (function) `src/textfield.c:194` `static char_class class_of(char ch)`
- `tf_word` (function) `src/textfield.c:201` `void tf_word(tf_field *f, int dir, int extend)`
- `tf_edge` (function) `src/textfield.c:215` `void tf_edge(tf_field *f, int dir, int extend)`
- `tf_to` (function) `src/textfield.c:224` `void tf_to(tf_field *f, size_t pos, int extend)`
- `tf_home` (function) `src/textfield.c:231` `void tf_home(tf_field *f)`
- `tf_end` (function) `src/textfield.c:232` `void tf_end(tf_field *f)`
- `tf_select_all` (function) `src/textfield.c:234` `void tf_select_all(tf_field *f)`
- `tf_pick_word` (function) `src/textfield.c:240` `void tf_pick_word(tf_field *f, size_t pos)`
- `travel` (function) `src/textfield.c:253` `static int travel(tf_field *f, stack *from, stack *to)` -- void tf_pick_word(tf_field *f, size_t pos) { if (f == NULL || f->len == 0) return; const char *s = f->buf; if (pos...
- `tf_undo` (function) `src/textfield.c:270` `int tf_undo(tf_field *f)`
- `tf_redo` (function) `src/textfield.c:271` `int tf_redo(tf_field *f)`
- `tf_text` (function) `src/textfield.c:273` `const char *tf_text(const tf_field *f)`
- `tf_len` (function) `src/textfield.c:274` `size_t tf_len(const tf_field *f)`
- `tf_cursor` (function) `src/textfield.c:275` `size_t tf_cursor(const tf_field *f)`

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


Next: [API_p27.md](API_p27.md)
