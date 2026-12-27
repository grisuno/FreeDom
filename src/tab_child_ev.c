/*
 * tab_child_ev — the worker's event loop: WebSocket ops, events, timers and
 * canvas attachment back to the view.
 */

#define _GNU_SOURCE

#include "webcrypto.h"
#include "tab_internal.h"

static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                                     dom_node_id node_id, int32_t elapsed_ms,
                                     int32_t prevented_in);


/* The @font-face blocks the page's sheets gained since the last response, whatever brought them in: a
 * <style> a script wrote, an adopted sheet, a FontFace. NULL when the text was not parsed anew. */
static char *child_new_faces(child_state *cs, size_t *len) {
    shc_stats st;
    char *out = NULL;
    *len = 0;
    if (!cs->last_net || cs->sheets == NULL) return NULL;
    shc_stats_get(cs->sheets, &st);
    if (st.misses == cs->faces_parse) return NULL;
    cs->faces_parse = st.misses;
    size_t n = 0;
    const char *css = shc_current_text(cs->sheets, &n);
    if (css == NULL || !wf_declares_face(css, n)) return NULL;
    if (cs->faces == NULL && (cs->faces = (wf_seen *)calloc(1, sizeof *cs->faces)) == NULL) return NULL;
    *len = wf_new_faces(css, n, cs->faces, &out);
    return out;
}

static int write_page_op(int wfd, int32_t kind, int32_t id, const char *data, size_t len) {
    return (tab_write_full(wfd, &kind, sizeof kind) == 0 && tab_write_full(wfd, &id, sizeof id) == 0
            && tab_write_full(wfd, &len, sizeof len) == 0
            && (len == 0 || tab_write_full(wfd, data, len) == 0)) ? 0 : -1;
}

/* Writes the WebSocket block of a response: [n:int32] then per op
 * [kind:int32][id:int32][len][bytes] (spec/js_dom.md 7f). Empty without JS. */
int write_ws(int wfd, child_state *cs) {
    jt_ws_op ops[JT_WS_MAX_OPS];
    size_t n = (cs->js != NULL) ? jt_take_ws(cs->js, ops, JT_WS_MAX_OPS) : 0;
    jx_msg xm[JX_MAX_QUEUE];
    size_t nx = (cs->xport != NULL) ? jx_port_take(cs->xport, xm, JX_MAX_QUEUE) : 0;
    size_t faces_len = 0;
    char *faces = child_new_faces(cs, &faces_len);
    int32_t cnt = (int32_t)(n + nx + (faces_len > 0 ? 1 : 0));
    int rc = (tab_write_full(wfd, &cnt, sizeof cnt) == 0) ? 0 : -1;
    for (size_t i = 0; i < n && rc == 0; ++i)
        rc = write_page_op(wfd, (int32_t)ops[i].kind, (int32_t)ops[i].id, ops[i].data, ops[i].len);
    for (size_t i = 0; i < nx && rc == 0; ++i)
        rc = write_page_op(wfd, TAB_WS_EXT_MSG, (int32_t)xm[i].ext, xm[i].data, xm[i].len);
    if (faces_len > 0 && rc == 0) rc = write_page_op(wfd, TAB_WS_FACES, 0, faces, faces_len);
    free(faces);
    jx_msgs_free(xm, nx);
    jt_ws_ops_free(ops, n);
    return rc;
}

/* Writes the storage block of a response, one per area: [dirty:int32][len][snapshot]. */
int write_storage(int wfd, child_state *cs) {
    int rc = 0;
    for (int a = 0; a < WST_AREAS && rc == 0; ++a) {
        char *blob = NULL;
        size_t len = 0;
        int32_t dirty = (cs->js != NULL && jt_take_storage(cs->js, (wst_area)a, &blob, &len)) ? 1 : 0;
        if (dirty && len > TAB_MAX_STORAGE) dirty = 0;
        if (!dirty) len = 0;
        rc = (tab_write_full(wfd, &dirty, sizeof dirty) == 0
           && tab_write_full(wfd, &len, sizeof len) == 0
           && (len == 0 || tab_write_full(wfd, blob, len) == 0)) ? 0 : -1;
        free(blob);
    }
    return rc;
}

static void stored_free(tab_stored *s) {
    for (int a = 0; a < WST_AREAS; ++a) { free(s[a].blob); s[a].blob = NULL; s[a].len = 0; }
}

/* The storage seeds of OP_LOAD, one per area: [len][snapshot]. -1: *s may hold what was read. */
static int read_seeds(int rfd, tab_stored *s) {
    for (int a = 0; a < WST_AREAS; ++a) {
        size_t n = 0;
        if (tab_read_full(rfd, &n, sizeof n) != 0 || n > TAB_MAX_STORAGE) return -1;
        if (n == 0) continue;
        if ((s[a].blob = (char *)malloc(n)) == NULL || tab_read_full(rfd, s[a].blob, n) != 0) return -1;
        s[a].len = n;
    }
    return 0;
}

/* Writes the window.open block of a response: [len][targets "url\n"...]. */
int write_opens(int wfd, child_state *cs) {
    char *o = (cs->js != NULL) ? jt_take_opens(cs->js) : NULL;
    size_t n = (o != NULL) ? strlen(o) : 0;
    if (n > TAB_MAX_OPEN_BYTES) n = 0;
    int rc = (tab_write_full(wfd, &n, sizeof n) == 0
           && (n == 0 || tab_write_full(wfd, o, n) == 0)) ? 0 : -1;
    free(o);
    return rc;
}

/* Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the
 * eval fails, or nothing is pending. Does NOT touch the console transcript. */
int32_t child_next_timer_ms(child_state *cs) {
    if (cs->js == NULL) return -1;
    static const char q[] = "typeof __nextTimerMs==='function'?__nextTimerMs():-1";
    js_result r;
    if (js_eval(cs->js, q, sizeof q - 1, &r) != JS_OK) return -1;
    int32_t ms = (r.value != NULL) ? (int32_t)atoi(r.value) : -1;
    js_result_free(&r);
    /* Replies still in flight need a tick to land (spec/subreq_async.md). */
    if (cs->async_pending > 0 && (ms < 0 || ms > FC_NET_POLL_MS)) ms = FC_NET_POLL_MS;
    return (ms >= 0) ? ms : -1;
}
static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                                  dom_node_id node_id, int32_t elapsed_ms) {
    child_handle_mutation_ex(wfd, cs, is_tick, node_id, elapsed_ms, 0);
}

/* The reply of an operation that already fired ITS OWN event (OP_EVENT / OP_MOUSE): re-derive
 * only. Going through the click path fired a click on the node after every hover, press and
 * keystroke. default_action is the event's own (0 = a listener called preventDefault()). */
/* default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control,
 * reported as default_prevented 2 (tab.h). */
static void child_reply_after_event(int wfd, child_state *cs, int default_action) {
    child_handle_mutation_ex(wfd, cs, 0, DOM_NODE_NONE, 0,
                             default_action == 0 ? 1 : (default_action == 2 ? 2 : 0));
}

/* cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived
 * view was built at, the reply says VIEW_REPLY_UNCHANGED and omits title, text and view. */
static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                                     dom_node_id node_id, int32_t elapsed_ms,
                                     int32_t prevented_in) {
    char  *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    int ok = 0;
    int unchanged = 0;
    int32_t default_prevented = (prevented_in == 2) ? 2 : (prevented_in ? 1 : 0);
    uint64_t gen0 = dom_mutation_count(cs->idx);
    double tp0 = prof_now_ms();
    if (cs->js == NULL && cs->static_rederive && cs->doc != NULL && cs->idx != NULL) {
        /* No script to run: only the cascade moved (spec/anchor.md 3c, :target). */
        title = hp_get_title(cs->doc, &tl);
        text  = hp_extract_text(cs->doc, &xl);
        if (title != NULL && text != NULL
            && pv_build_live(cs->doc, cs->last_run_js, cs->last_reader, cs->last_prefers_dark,
                             cs->extern_css, cs->extern_css_len, cs->last_viewport_w,
                             child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs },
                             &view) == PV_OK)
            ok = 1;
    } else if (cs->js != NULL && cs->doc != NULL && cs->idx != NULL) {
        if (is_tick) {
            char tick[64];
            int n = snprintf(tick, sizeof tick, "__tickTimers(%d)",
                             (int)(elapsed_ms >= 0 ? elapsed_ms : 0));
            js_result r;
            memset(&r, 0, sizeof r);
            if (n > 0 && (size_t)n < sizeof tick
                && js_eval(cs->js, tick, (size_t)n, &r) == JS_OK) {
                if (r.is_exception && r.value != NULL)
                    fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                                       r.file, r.line, r.col);
                js_result_free(&r);
                (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
            }
        } else if (jd_fire_click_at(cs->js, node_id, cs->click_x, cs->click_y) == 0
                   && node_id != DOM_NODE_NONE) {
            default_prevented = 1;   /* a handler called preventDefault(): no link follow */
        }
        /* Microtask checkpoint after the callback (HTML 8.1.7.3): whatever the event that brought us
         * here (click, message, socket, popstate) resolved settles now, not at a timer tick that a
         * page without timers never gets. */
        if (!is_tick && cs->js != NULL) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        child_net_drain(cs, FC_NET_TICK_SETTLE_MS);
        child_js_flush(cs);
        if (cs->js != NULL && jc_take_dirty(cs->js)) dom_note_repaint(cs->idx);  /* canvas pixels */
        if (!cs->view_gen_ok || dom_mutation_count(cs->idx) != cs->view_gen) jt_scan_frames(cs->js);
        uint64_t gen_now = dom_mutation_count(cs->idx);
        if (cs->view_gen_ok && child_state_stale(cs)) cs->view_gen_ok = 0;
        if (cs->op_lazy && cs->view_gen_ok && gen_now == cs->view_gen) {
            unchanged = 1;                 /* the view the parent holds is still the page */
            ok = 1;
        } else {
            double t0 = prof_now_ms();
            title = hp_get_title(cs->doc, &tl);
            text  = hp_extract_text(cs->doc, &xl);
            if (title != NULL && text != NULL
                && pv_build_live(cs->doc, cs->last_run_js, cs->last_reader,
                                   cs->last_prefers_dark, cs->extern_css,
                                   cs->extern_css_len, cs->last_viewport_w, child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &view) == PV_OK) {
                ok = 1;
                cs->view_gen = gen_now;
                cs->view_gen_ok = 1;
                child_state_drawn(cs, prof_now_ms() - t0);
                child_attach_canvases(cs->js, view);
                child_motion(cs, view);
            } else {
                cs->view_gen_ok = 0;
            }
        }
    }

    if (prof_on())
        fprintf(stderr, "tab-profile %s mutated=%d skipped=%d %7.1f ms\n", is_tick ? "tick" : "click",
                dom_mutation_count(cs->idx) != gen0, unchanged, prof_now_ms() - tp0);

    if (!unchanged) inject_video_into_view(cs, &view);

    uint8_t rtag = TAG_RESULT;
    int32_t k = !ok ? VIEW_REPLY_FAIL : (unchanged ? VIEW_REPLY_UNCHANGED : VIEW_REPLY_FULL);
    /* Mutation may corrupt the DOM (jQuery's support tests break Lexbor
     * siblings). Fall back to the preserved pre-script view when the
     * rebuilt view lost >= 2 blocks (severe DOM corruption). A diff of
     * exactly 1 is almost always a display:none hiding an element via
     * class swap (CSS, not DOM removal). */
    pv_view *write_which = view;
    if (ok && view != NULL && cs->preserved_view != NULL
        && pv_count(cs->preserved_view) > pv_count(view) + 1) {
        write_which = cs->preserved_view;
    }
    /* A handler or timer may have navigated (location.href=/assign/replace): raw and
     * unresolved, the parent gates it exactly like a load-time request. */
    char navbuf[LN_MAX_TARGET];
    int rep = 0;
    navbuf[0] = '\0';
    if (ok && cs->js != NULL)
        (void)jd_take_nav_request(cs->js, navbuf, sizeof navbuf, &rep);
    size_t navlen = strlen(navbuf);
    int32_t nav_replace = rep;
    int32_t next_ms = child_next_timer_ms(cs);
    if (tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, &k, sizeof k) == 0 && ok) {
        (void)((unchanged
                || (tab_write_full(wfd, &tl, sizeof tl) == 0
                    && (tl == 0 || tab_write_full(wfd, title, tl) == 0)
                    && tab_write_full(wfd, &xl, sizeof xl) == 0
                    && (xl == 0 || tab_write_full(wfd, text, xl) == 0)
                    && child_write_view(wfd, cs, write_which) == 0))
            && tab_write_full(wfd, &navlen, sizeof navlen) == 0
            && (navlen == 0 || tab_write_full(wfd, navbuf, navlen) == 0)
            && tab_write_full(wfd, &nav_replace, sizeof nav_replace) == 0
            && tab_write_full(wfd, &default_prevented, sizeof default_prevented) == 0
            && write_history(wfd, cs) == 0
            && write_opens(wfd, cs) == 0
            && write_ws(wfd, cs) == 0
            && write_storage(wfd, cs) == 0
            && write_console(wfd, &cs->log) == 0
            && tab_write_full(wfd, &next_ms, sizeof next_ms) == 0
            && write_scroll(wfd, cs) == 0);
    }
    hp_free(title);
    hp_free(text);
    pv_free(view);
}

static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id) {
    child_handle_mutation(wfd, cs, 0, node_id, 0);
}

/* OP_ANCHOR reply: [TAG_RESULT][kind][n][nsub][margin_top][margin_bottom][n x handle][has_view], then -- only when
 * has_view -- a full mutation reply. The target is resolved BEFORE the page hears about
 * the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * before any handler runs, so a handler's subrequest cannot interleave with it. */
static void child_handle_anchor(int wfd, child_state *cs, const char *frag, const char *push_url,
                                int replace) {
    dom_node_id target = DOM_NODE_NONE;
    int32_t kind = (cs->idx != NULL) ? (int32_t)anc_resolve(cs->idx, frag, &target) : ANC_NONE;
    dom_node_id *h = (kind == ANC_ELEMENT)
                   ? (dom_node_id *)calloc(ANC_MAX_HANDLES, sizeof *h) : NULL;
    size_t n = 0, nsub = 0;
    if (h != NULL) n = anc_collect(cs->idx, target, h, ANC_MAX_HANDLES, &nsub);
    /* :target (spec/anchor.md 3c): the document's indicated element, compared by pointer. */
    int target_moved = 0;
    if (cs->doc != NULL && cs->idx != NULL) {
        const void *nat = (kind == ANC_ELEMENT) ? dom_native_node(cs->idx, target) : NULL;
        target_moved = cch_set_target((lxb_dom_node_t *)hp_document_root(cs->doc),
                                      (lxb_dom_element_t *)nat);
    }
    int pushed = (push_url[0] != '\0' && cs->js != NULL);
    int32_t has_view = ((pushed || target_moved) && cs->doc != NULL && cs->idx != NULL) ? 1 : 0;
    double mt = 0.0, mb = 0.0;
    if (n > 0) child_scroll_margins(cs, target, &mt, &mb);
    srq_req mr = { .margin_top = mt, .margin_bottom = mb };
    int32_t mrec[SRQ_WIRE_N];
    srq_encode(&mr, mrec);   /* the same clamp as a script request */
    uint8_t rtag = TAG_RESULT;
    int32_t hdr[5] = { kind, (int32_t)n, (int32_t)nsub, mrec[4], mrec[5] };
    int sent = tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, hdr, sizeof hdr) == 0;
    for (size_t i = 0; sent && i < n; ++i) {
        int32_t v = (int32_t)h[i];
        sent = tab_write_full(wfd, &v, sizeof v) == 0;
    }
    free(h);
    if (!sent || tab_write_full(wfd, &has_view, sizeof has_view) != 0 || !has_view) return;
    if (pushed) {
        (void)jd_frag_push(cs->js, push_url, replace);
        (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    }
    cs->static_rederive = 1;
    child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
    cs->static_rederive = 0;
}

static void child_handle_event(int wfd, child_state *cs) {
    if (cs->js == NULL || cs->idx == NULL || cs->doc == NULL) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t nid;
    if (tab_read_full(cs->rfd, &nid, sizeof nid) != 0) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t tlen = 0;
    char *etype = NULL;
    if (read_field(cs->rfd, &etype, &tlen) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t klen = 0;
    char *key = NULL;
    if (read_field(cs->rfd, &key, &klen) != 0) {
        free(etype); free(key);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t key_code = 0;
    if (tab_read_full(cs->rfd, &key_code, sizeof key_code) != 0) {
        free(etype); free(key);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t vlen = 0;
    char *value = NULL;
    if (read_field(cs->rfd, &value, &vlen) != 0) {
        free(etype); free(key); free(value);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }

    int da = jd_fire_event(cs->js, (dom_node_id)nid, etype, key, (int)key_code, value);
    free(etype); free(key); free(value);
    child_reply_after_event(wfd, cs, da);
}

/* The element a pointer event is about. The window knows the elements it laid out; a block with nothing of
 * its own to paint, or the bare page, only shows in the tree: that one is found here, and always when it is
 * inside what the window named. The root answers for a page that has no geometry. */
static dom_node_id pointer_target(child_state *cs, dom_node_id named, double x, double y) {
    if (cs->idx == NULL || named == DOM_NODE_NONE) return named;
    dom_node_id at[2] = { DOM_NODE_NONE, DOM_NODE_NONE };
    if (cs->last_net && child_elements_at(cs, x, y, at, 2) > 0 && at[0] != named) {
        dom_node_id up = named == DOM_NODE_PAGE ? DOM_NODE_NONE : at[0];
        for (size_t n = 0; up != DOM_NODE_NONE && up != named && n < JG_MAX_DEPTH; ++n) up = dom_parent(cs->idx, up);
        if (named == DOM_NODE_PAGE || up == named) return at[0];
    }
    if (named != DOM_NODE_PAGE) return named;
    if (dom_get_by_tag(cs->idx, "body", at, 1) == 0) (void)dom_get_by_tag(cs->idx, "html", at, 1);
    return at[0];
}

/* Handles a mouse DOM event (OP_MOUSE). Reads: node_id:int32,
 * event_type_len:size_t, event_type, client_x:int32, client_y:int32,
 * button:int32. Fires JS handlers via jd_fire_mouse_event, re-derives the view. */
static void child_handle_mouse(int wfd, child_state *cs) {
    if (cs->js == NULL || cs->idx == NULL || cs->doc == NULL) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t nid;
    if (tab_read_full(cs->rfd, &nid, sizeof nid) != 0) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t tlen = 0;
    char *etype = NULL;
    if (read_field(cs->rfd, &etype, &tlen) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t cx = 0, cy = 0, btn = -1;
    if (tab_read_full(cs->rfd, &cx, sizeof cx) != 0
     || tab_read_full(cs->rfd, &cy, sizeof cy) != 0
     || tab_read_full(cs->rfd, &btn, sizeof btn) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    if (!cs->last_net) cx = cy = 0;   /* the pointer point is geometry (spec/js_geom.md) */
    nid = (int32_t)pointer_target(cs, (dom_node_id)nid, cx, cy);
    child_pointer_state(cs, etype, (dom_node_id)nid, btn == TAB_POINTER_LEFT_PAGE);
    if (btn == TAB_POINTER_LEFT_PAGE) btn = -1;
    int da = jd_fire_mouse_event(cs->js, (dom_node_id)nid, etype, (int)cx, (int)cy, (int)btn);
    free(etype);
    child_reply_after_event(wfd, cs, da);
}

static int viewport_h_of(int vp) {
    const int h = PV_VIEWPORT_H(vp);
    return h > 0 ? h : CSS_MEDIA_DEFAULT_HEIGHT;
}

/* The page is shown at another size -- the window's, or the box a frame's page gives it, known only once laid
 * out: vh and @media follow it, and the next tick derives the view again. */
static void child_set_viewport(child_state *cs, int vp) {
    if (!(cs->last_net && cs->last_run_js)) vp = PV_VIEWPORT_W(vp);         /* the real height is identity */
    if (vp <= 0 || (PV_VIEWPORT_W(vp) == PV_VIEWPORT_W(cs->last_viewport_w)
                    && viewport_h_of(vp) == viewport_h_of(cs->last_viewport_w))) return;
    cs->last_viewport_w = vp;
    cs->view_gen_ok = 0;
    pv_computed_free(cs->computed);
    cs->computed = NULL;
}

/* OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's
 * JS, aggregated into ancestors over this worker's own DOM. Accepted only when the
 * current page was loaded with net granted -- the same trust bit the parent gates
 * on, re-checked here (fail closed). Reply: [TAG_RESULT][accepted:int32]. */
static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n) {
    int32_t accepted = 0;
    if (child_install_geometry(cs, words, n)) {
        accepted = 1;
        /* Observers and 'scroll' listeners see the new layout/scroll right away. */
        (void)jt_geometry_changed(cs->js);
        child_cq_geometry_changed(cs);
        if (cs->geom.view_w > 0 && cs->geom.view_h > 0) child_set_viewport(cs, PV_VIEWPORT(cs->geom.view_w, cs->geom.view_h));
    }
    uint8_t rtag = TAG_RESULT;
    (void)(tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, &accepted, sizeof accepted) == 0);
}

/* Fires a submit event on the form enclosing node_id. Walks up the DOM to find
 * the <form> element, dispatches the event, and reports whether preventDefault
 * was called. Response: [TAG_RESULT][ok:int32][prevented:int32]. No view
 * re-derivation — the submission is the default action, not a repaint. */
static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id) {
    int prevented = 1; /* fail-closed: if anything goes wrong, submission proceeds */
    int ok = 0;
    if (cs->js != NULL && cs->idx != NULL && node_id != DOM_NODE_NONE) {
        /* Walk up the DOM to find the form. */
        dom_node_id form_id = DOM_NODE_NONE;
        dom_node_id cur = node_id;
        while (cur != DOM_NODE_NONE) {
            size_t tlen = 0;
            const char *tag = dom_tag_name(cs->idx, cur, &tlen);
            if (tag != NULL && tlen == 4 && strncasecmp(tag, "form", 4) == 0) {
                form_id = cur;
                break;
            }
            cur = dom_parent(cs->idx, cur);
        }
        if (form_id != DOM_NODE_NONE) {
            prevented = jd_fire_submit_from(cs->js, form_id, node_id);
            ok = 1;
        }
    }

    uint8_t rtag = TAG_RESULT;
    int32_t k = ok ? 1 : 0;
    int32_t p = prevented ? 1 : 0;
    (void)(tab_write_full(wfd, &rtag, 1) == 0
        && tab_write_full(wfd, &k, sizeof k) == 0
        && tab_write_full(wfd, &p, sizeof p) == 0);
}

/* A stopped script (spec/debugger.md): the parent is told and this process waits on its pipe. */
static char *child_pause(void *vcs, const char *state, size_t n) {
    child_state *cs = (child_state *)vcs;
    uint8_t tag = TAG_PAUSE;
    size_t len = 0;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &n, sizeof n) != 0
     || tab_write_full(cs->wfd, state, n) != 0 || tab_read_full(cs->rfd, &len, sizeof len) != 0
     || len > DBG_CMD_MAX) _exit(0);                  /* the parent is gone, or the stream is */
    char *cmd = len != 0 ? (char *)malloc(len + 1) : NULL;
    if (len == 0) return NULL;
    if (cmd == NULL || tab_read_full(cs->rfd, cmd, len) != 0) _exit(0);
    cmd[len] = '\0';
    return cmd;
}

void child_debug_attach(child_state *cs) {
    if (cs->dbg != NULL || cs->js == NULL) return;
    cs->dbg = jdbg_new(cs->js, child_pause, cs);
    if (cs->dbg_breaks != NULL) (void)jdbg_set_breaks(cs->dbg, cs->dbg_breaks, strlen(cs->dbg_breaks));
}

/* OP_DEBUG: [on:1][len][breakpoints]. */
static int child_debug_op(child_state *cs, int rfd) {
    uint8_t on = 0;
    size_t len = 0;
    if (tab_read_full(rfd, &on, 1) != 0 || tab_read_full(rfd, &len, sizeof len) != 0 || len > DBG_TEXT_MAX) return -1;
    char *text = (char *)malloc(len + 1);
    if (text == NULL || (len != 0 && tab_read_full(rfd, text, len) != 0)) { free(text); return -1; }
    text[len] = '\0';
    cs->dbg_on = on != 0;
    free(cs->dbg_breaks);
    cs->dbg_breaks = text;
    if (cs->dbg != NULL) (void)jdbg_set_breaks(cs->dbg, text, len);
    return 0;
}

/* Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a
 * worker-level failure (no page loaded); a JS-level error is ok==1 with the
 * exception flag set. */
static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len) {
    const uint8_t rtag = TAG_RESULT;        /* what the code asked of the network came before it */
    if (cs->js == NULL) {
        int32_t k = 0;
        (void)(tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, &k, sizeof k) == 0);
        return;
    }

    /* Fresh transcript: this eval reports only its own console output. */
    fb_buffer_reset(&cs->log);

    /* The Freebug command-line API belongs to the REPL, never to the page's own scripts. */
    if (!cs->repl_api) {
        (void)jd_set_repl_css(cs->js, cs->inline_imports.p, cs->inline_imports.n);
        (void)jdbg_expose(cs->dbg);
        (void)js_devtools_expose(cs->js);   /* the report natives exist only now, for the REPL shim to take */
        (void)jd_install_repl_api(cs->js);
        cs->repl_api = 1;
    }

    js_result r;
    js_status s = js_eval_named(cs->js, js, len, "<repl>", &r);
    if (s != JS_OK && r.is_exception && r.value != NULL)
        fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                           r.file, r.line, r.col);
    (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    int32_t  ok = 1;
    int32_t  is_exc = (s != JS_OK) ? 1 : 0;
    const char *val = (r.value != NULL) ? r.value : "";
    size_t   vlen = (r.value != NULL) ? r.value_len : 0;

    if (tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, &ok, sizeof ok) == 0) {
        (void)(tab_write_full(wfd, &is_exc, sizeof is_exc) == 0
            && tab_write_full(wfd, &vlen, sizeof vlen) == 0
            && (vlen == 0 || tab_write_full(wfd, val, vlen) == 0)
            && write_console(wfd, &cs->log) == 0);
    }
    js_result_free(&r);
}

/* Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
 * Decoding hostile image bytes happens here, inside the confinement; ok==0 means
 * the bytes were not a decodable PNG/JPEG (no partial pixels are sent). */
/* Attaches the pixels of every scripted canvas the view emitted (spec/js_canvas.md 4), and wakes the
 * videos it shows (spec/mp4_remux.md). */
void child_attach_canvases(js_context *js, pv_view *v) {
    if (js == NULL || v == NULL) return;
    jm_touch(js, DOM_NODE_NONE);
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_VIDEO && r->node_id != DOM_NODE_NONE) jm_touch(js, r->node_id);
        if (r->kind != PV_IMAGE) continue;
        int32_t node = pv_canvas_src_node(r->src);
        if (node < 0 || pv_canvas_find(v, node) != NULL) continue;
        uint32_t w = 0, h = 0;
        const uint8_t *px = jc_canvas_pixels(js, node, &w, &h);
        if (px != NULL) (void)pv_canvas_add(v, node, w, h, px);
    }
}

static void child_handle_decode_image(int wfd, const char *bytes, size_t len) {
    img_pixels px;
    memset(&px, 0, sizeof px);
    int ok = (img_decode((const uint8_t *)bytes, len, &px) == IMG_OK);
    /* An SVG document served as an image (spec/svg_raster.md): rasterized here,
     * inside the same confinement, with no text and no URL form to follow. */
    if (!ok && sr_sniff((const uint8_t *)bytes, len))
        ok = (sr_rasterize((const uint8_t *)bytes, len, &px) == IMG_OK);
    int32_t k = ok ? 1 : 0;
    if (tab_write_full(wfd, &k, sizeof k) == 0 && ok) {
        uint32_t w = px.width, h = px.height, stride = px.stride;
        uint32_t scale = (px.scale >= 1u) ? px.scale : 1u;
        uint32_t ratio = px.ratio_only != 0;
        size_t dlen = (size_t)stride * (size_t)h;
        (void)(tab_write_full(wfd, &w, sizeof w) == 0
            && tab_write_full(wfd, &h, sizeof h) == 0
            && tab_write_full(wfd, &stride, sizeof stride) == 0
            && tab_write_full(wfd, &scale, sizeof scale) == 0
            && tab_write_full(wfd, &ratio, sizeof ratio) == 0
            && tab_write_full(wfd, &dlen, sizeof dlen) == 0
            && (dlen == 0 || tab_write_full(wfd, px.data, dlen) == 0));
    }
    img_pixels_free(&px);
}

/* data: URI images: the parent only checked the URI's shape (du_shape_ok, no
 * interpretation); decoding the hostile payload -- base64 or percent-encoded --
 * happens here, confined, same as the image-format decode it feeds into. A
 * malformed payload answers exactly like an undecodable image: ok=0. */
static void child_handle_decode_image_data(int wfd, const char *url, size_t len) {
    char *z = (len == (size_t)-1) ? NULL : (char *)malloc(len + 1);
    uint8_t *raw = NULL;
    size_t raw_len = 0;
    char mime[64];
    if (z != NULL) {
        memcpy(z, url, len);
        z[len] = '\0';
    }
    if (z == NULL || du_decode(z, mime, sizeof mime, &raw, &raw_len) != DU_OK) {
        free(z);
        int32_t k = 0;
        (void)tab_write_full(wfd, &k, sizeof k);
        return;
    }
    free(z);
    child_handle_decode_image(wfd, (const char *)raw, raw_len);
    free(raw);
}

static uint64_t gen_session_key(void) {
    uint64_t k = 0;
    uint8_t *p = (uint8_t *)&k;
    size_t got = 0;
    while (got < sizeof k) {
        ssize_t r = getrandom(p + got, sizeof k - got, 0);
        if (r < 0) { if (errno == EINTR) continue; break; }
        got += (size_t)r;
    }
    if (got < sizeof k) { /* fallback: still distinct per process start */
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        k ^= ((uint64_t)ts.tv_sec << 20) ^ (uint64_t)ts.tv_nsec
           ^ ((uint64_t)getpid() << 1);
    }
    return k;
}

/* The confined request loop. Runs in the re-exec'd worker image (see
 * tab_worker_dispatch). Never returns to the caller (always _exit). */
void tab_worker_run(int rfd, int wfd) {
    /* The exec reset SIGPIPE to default; restore SIG_IGN so a write to a dead parent
     * surfaces as EPIPE (graceful loop exit), not a signal. */
    ignore_sigpipe();

    child_state cs;
    memset(&cs, 0, sizeof cs);
    cs.session_key = gen_session_key();
    cs.rfd = rfd; cs.wfd = wfd;  /* child_fetch proxies subresource requests over these */

    /* Normalize the timezone to UTC before confinement, for two independent
     * reasons. Anti-fingerprinting (Zero Knowledge): the host timezone is a
     * fingerprinting vector, and QuickJS's Date reads it via localtime_r -- every
     * page's JS must see the same UTC clock. Sandbox correctness: with TZ unset,
     * glibc's first localtime_r lazily openat()s /etc/localtime, and openat is
     * (rightly) not on the seccomp allowlist -- page JS calling
     * Date.getTimezoneOffset() got the worker SIGSYS-killed. "UTC0" is a pure
     * POSIX TZ spec glibc parses without touching the filesystem; the eager
     * tzset() caches it while syscalls are still unrestricted. */
    setenv("TZ", "UTC0", 1);
    tzset();
    js_prime_stack_limit();   /* getrlimit is not allowed once seccomp is on */
    wg_prime_stack();         /* nor is WAMR's /proc/self/maps + getrlimit probe (spec/js_wasm.md) */
    wcr_prime();              /* nor libcrypto's lazy provider/config loading (spec/webcrypto.md) */
    {   /* operator debugging prelude: open() is not allowed once seccomp is on either */
        const char *pre = getenv("FREEDOM_JS_PRELUDE");
        FILE *pf = (pre != NULL && pre[0] != '\0') ? fopen(pre, "rb") : NULL;
        if (pf != NULL) {
            cs.prelude_len = fread(cs.prelude, 1, sizeof cs.prelude - 1, pf);
            fclose(pf);
        }
    }

    /* Confine before any content. Namespace isolation and Landlock are best-effort
     * defense in depth (seccomp already excludes open/socket/exec); seccomp is
     * mandatory: if it cannot be installed, report not-confined and exit (fail
     * closed). Namespaces go first: unshare(CLONE_NEWUSER) needs a single-threaded
     * context, which this freshly exec'd image is, and detaching the network/IPC/UTS
     * stacks means even a seccomp bypass finds no network to reach. */
    os_isolate_namespaces();
    os_no_dump();
    (void)os_cap_memory(FC_WORKER_DATA_BYTES);   /* best-effort like the two above */
    os_landlock_restrict(NULL, 0);
    uint8_t hs = (os_harden(OS_VIOLATION_KILL) == OS_OK) ? TAB_READY : TAB_NO_CONFINE;
    if (tab_write_full(wfd, &hs, 1) != 0 || hs != TAB_READY) {
        _exit(hs == TAB_READY ? 0 : 70);
    }

    /* A spare worker (tab_prewarm) waits here for its page: spend that idle time installing the
     * page-independent JS shims. Not repeated between requests -- poll(2) is not on the seccomp
     * allowlist and a prepare in front of a pending click would only add latency. */
    child_prepare_js(&cs);
    int lazy_next = 0;
    for (;;) {
        uint8_t op;
        if (tab_read_full(rfd, &op, 1) != 0) break; /* EOF / error => quit */
        cs.computed_last.ok = 0;
        if (op == OP_QUIT) break;
        if (op == OP_LAZY) {             /* prefix: the parent holds the last view (spec/tab.md) */
            lazy_next = 1;
            continue;
        }
        if (op == OP_RESIZE) {           /* no reply */
            int32_t vp = 0;
            if (tab_read_full(rfd, &vp, sizeof vp) != 0) break;
            child_set_viewport(&cs, vp);
            continue;
        }
        if (op == OP_DEBUG) {            /* no reply (spec/debugger.md) */
            if (child_debug_op(&cs, rfd) != 0) break;
            continue;
        }
        cs.op_lazy = lazy_next && op != OP_ANCHOR;   /* :target moves the cascade, not the tree */
        lazy_next = 0;
        js_task_begin(cs.js);
        if (op != OP_LOAD && op != OP_EVAL && op != OP_DECODE_IMAGE &&
            op != OP_DECODE_IMAGE_DATA &&
            op != OP_CLICK && op != OP_TICK && op != OP_SUBMIT &&
            op != OP_EVENT && op != OP_MOUSE && op != OP_GEOM && op != OP_POPSTATE &&
            op != OP_WS_EVENT && op != OP_ANCHOR)
            break; /* desync */

        /* The network window follows the operation, not just the load: a timer, a click or an
         * observer callback of a TRUSTED page may issue XHR/fetch/import()/script src, each a
         * TAG_SUBREQ the parent serves (tab_await_result) under the full policy. Every other
         * op (decode) keeps it closed. The console's code is the user's, on the page's own terms:
         * a fetch typed there is the page's fetch. Fresh budget per operation. */
        cs.net_active = (cs.last_net && cs.js != NULL
                         && (op == OP_SUBMIT || op == OP_CLICK || op == OP_TICK || op == OP_EVENT
                             || op == OP_MOUSE
                             || op == OP_GEOM || op == OP_POPSTATE || op == OP_WS_EVENT
                             || op == OP_ANCHOR || op == OP_EVAL)) ? 1 : 0;
        if (cs.net_active) cs.subreq_used = 0;
        child_cookie_forget(&cs);            /* another tab, or a response, may have changed it */

        /* OP_WS_EVENT: [id][kind][code][len][bytes] -- an event of a WebSocket the
         * parent owns. Delivered only to a page loaded trusted (fail closed). */
        if (op == OP_WS_EVENT) {
            int32_t wid = 0, wkind = 0, wcode = 0;
            size_t wlen = 0;
            if (tab_read_full(rfd, &wid, sizeof wid) != 0 || tab_read_full(rfd, &wkind, sizeof wkind) != 0
             || tab_read_full(rfd, &wcode, sizeof wcode) != 0
             || tab_read_full(rfd, &wlen, sizeof wlen) != 0) break;
            if (wlen > (wkind == TAB_WSE_EXT_MSG ? JX_MAX_DELIVER : TAB_MAX_WS_MSG)) break;
            char *wdata = (char *)malloc(wlen + 1);
            if (wdata == NULL) break;
            if (wlen != 0 && tab_read_full(rfd, wdata, wlen) != 0) { free(wdata); break; }
            wdata[wlen] = '\0';
            if (wkind == TAB_WSE_EXT_MSG) {
                /* An extension's message (spec/ext_background.md), for any page: to the code of
                 * that extension only, through its channel. Nobody listening answers at once. */
                if (wid >= 0 && wid < 64 && wlen > 2 && wdata[0] == 'i' && wdata[1] == '\t') {
                    child_ext_inject(&cs, (uint16_t)wid, wdata, wlen);
                } else if (cs.xport != NULL && wid >= 0 && wid <= 0xffff
                    && jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && (wdata[0] == 'm' || wdata[0] == 't')) {
                    const char *tab2 = memchr(wdata + 2, '\t', wlen - 2);
                    char nack[48];
                    int nl = tab2 ? snprintf(nack, sizeof nack, "%c\t%.*s\t0", wdata[0] == 'm' ? 'x' : 'X',
                                             (int)(tab2 - wdata - 2), wdata + 2) : -1;
                    if (nl > 0 && (size_t)nl < sizeof nack) (void)jx_port_push(cs.xport, (uint16_t)wid, nack, (size_t)nl);
                }
            } else if (cs.last_net && cs.js != NULL)
                (void)jt_ws_event(cs.js, (int)wid, (int)wkind, (int)wcode, wdata, wlen);
            free(wdata);
            child_handle_mutation(wfd, &cs, 0, DOM_NODE_NONE, 0);
            continue;
        }

        /* OP_ANCHOR: [flen:size_t][fragment][ulen:size_t][push url][replace:1] (spec/anchor.md). */
        if (op == OP_ANCHOR) {
            char frag[ANC_MAX_FRAGMENT], purl[LN_MAX_TARGET];
            size_t flen = 0, ulen = 0;
            if (tab_read_full(rfd, &flen, sizeof flen) != 0 || flen >= sizeof frag) break;
            if (flen != 0 && tab_read_full(rfd, frag, flen) != 0) break;
            frag[flen] = '\0';
            if (tab_read_full(rfd, &ulen, sizeof ulen) != 0 || ulen >= sizeof purl) break;
            if (ulen != 0 && tab_read_full(rfd, purl, ulen) != 0) break;
            purl[ulen] = '\0';
            uint8_t rflag = 0;
            if (tab_read_full(rfd, &rflag, 1) != 0 || rflag > 1) break;
            child_handle_anchor(wfd, &cs, frag, purl, rflag);
            continue;
        }

        /* OP_POPSTATE: [index:int32] -- the parent went Back/Forward within the
         * same document; move the page's history and re-derive like a click. */
        if (op == OP_POPSTATE) {
            int32_t idx = -1;
            if (tab_read_full(rfd, &idx, sizeof idx) != 0) break;
            if (cs.js != NULL) (void)jd_pop_state(cs.js, (int)idx);
            child_handle_mutation(wfd, &cs, 0, DOM_NODE_NONE, 0);
            continue;
        }

        /* OP_GEOM: [words:size_t][int32 x words], bounded by a full js_geom table. */
        if (op == OP_GEOM) {
            size_t words = 0;
            if (tab_read_full(rfd, &words, sizeof words) != 0) break;
            if (words == 0 || words > TAB_MAX_GEOM_WORDS) break;
            int32_t *gw = (int32_t *)calloc(words, sizeof *gw);
            if (gw == NULL) break;
            if (tab_read_full(rfd, gw, words * sizeof *gw) != 0) { free(gw); break; }
            child_handle_geom(wfd, &cs, gw, words);
            free(gw);
            continue;
        }

        /* OP_CLICK: [node][client x][client y]. The point is geometry: only a trusted page sees it
         * (spec/js_geom.md); every other page gets 0, 0. */
        if (op == OP_CLICK) {
            int32_t nid = (int32_t)DOM_NODE_NONE, cx = 0, cy = 0;
            if (tab_read_full(rfd, &nid, sizeof nid) != 0 || tab_read_full(rfd, &cx, sizeof cx) != 0
             || tab_read_full(rfd, &cy, sizeof cy) != 0) break;
            cs.click_x = cs.last_net ? cx : 0;
            cs.click_y = cs.last_net ? cy : 0;
            child_handle_click(wfd, &cs, pointer_target(&cs, (dom_node_id)nid, cs.click_x, cs.click_y));
            cs.click_x = cs.click_y = 0;
            continue;
        }

        /* OP_TICK is a short command: the elapsed virtual ms to advance. */
        if (op == OP_TICK) {
            int32_t elapsed = 0;
            if (tab_read_full(rfd, &elapsed, sizeof elapsed) != 0) break;
            child_handle_mutation(wfd, &cs, 1, DOM_NODE_NONE, elapsed);
            continue;
        }

        /* OP_SUBMIT is a short command: the element's node_id. */
        if (op == OP_SUBMIT) {
            int32_t nid = (int32_t)DOM_NODE_NONE;
            if (tab_read_full(rfd, &nid, sizeof nid) != 0) break;
            child_handle_submit(wfd, &cs, (dom_node_id)nid);
            continue;
        }

        /* OP_EVENT dispatches a generic DOM event. Reads: node_id, event_type (size+str),
         * key (size+str), key_code, value (size+str). */
        if (op == OP_EVENT) {
            child_handle_event(wfd, &cs);
            continue;
        }

        /* OP_MOUSE dispatches a mouse DOM event. Reads: node_id, event_type (size+str),
         * client_x:int32, client_y:int32, button:int32. */
        if (op == OP_MOUSE) {
            child_handle_mouse(wfd, &cs);
            continue;
        }

        /* OP_LOAD carries five leading flag bytes: run_js (JS policy), net (XHR/fetch
         * allowed: host in allow.conf AND js.conf), reader (distraction-free), dark
         * (prefers-color-scheme) and css (external stylesheet fetch, Hito 27), then
         * the page URL (for the real location), before length+payload. */
        uint8_t run_js = 0, net = 0, reader = 0, dark = 0, css = 0, fid = 0;
        int32_t vpw = 0;
        char *url = NULL;
        tab_stored storage[WST_AREAS] = { { NULL, 0 } };
        if (op == OP_LOAD) {
            if (tab_read_full(rfd, &run_js, 1) != 0
             || tab_read_full(rfd, &net, 1) != 0
             || tab_read_full(rfd, &reader, 1) != 0
             || tab_read_full(rfd, &dark, 1) != 0
             || tab_read_full(rfd, &css, 1) != 0
             || tab_read_full(rfd, &fid, 1) != 0
             || (fid & (uint8_t)~(TAB_FRAME_OPENER_BIT | 0x0fu)) != 0
             || run_js > 3 || tab_read_full(rfd, &vpw, sizeof vpw) != 0) break;
            cs.preview = run_js >> 1;
            run_js &= 1u;
            if ((net & (uint8_t)~(1u | TAB_NET_WEBGL_BIT | TAB_NET_FRAMES_BIT | TAB_NET_INLINE_BIT)) != 0) break;
            cs.inline_on = run_js && (net & 1u) && (net & TAB_NET_INLINE_BIT);
            cs.webgl = (net & 1u) && (net & TAB_NET_WEBGL_BIT);
            cs.live_frames = (net & 1u) && (net & TAB_NET_FRAMES_BIT);
            net &= 1u;
            cs.frame_id = fid & 0x0f;
            cs.has_opener = (fid & TAB_FRAME_OPENER_BIT) != 0;
            size_t ulen = 0;
            if (tab_read_full(rfd, &ulen, sizeof ulen) != 0) break;
            if (ulen > TAB_MAX_URL) break; /* defensive: URLs are small */
            if (ulen == (size_t)-1) break;
            url = (char *)malloc(ulen + 1);
            if (url == NULL) break;
            if (ulen != 0 && tab_read_full(rfd, url, ulen) != 0) { free(url); break; }
            url[ulen] = '\0';
            if (read_seeds(rfd, storage) != 0) { stored_free(storage); free(url); break; }
            size_t idlen = 0;
            if (tab_read_full(rfd, &idlen, sizeof idlen) != 0 || idlen >= sizeof cs.identity) {
                stored_free(storage); free(url); break;
            }
            if (idlen != 0 && tab_read_full(rfd, cs.identity, idlen) != 0) {
                stored_free(storage); free(url); break;
            }
            cs.identity[idlen] = '\0';
            size_t fnlen = 0;
            if (tab_read_full(rfd, &fnlen, sizeof fnlen) != 0 || fnlen > TAB_MAX_FRAME_NAMES) {
                stored_free(storage); free(url); break;
            }
            static const char FN_HEAD[] = "null\nn\n\n";   /* the same message a later change arrives in */
            cs.frame_names[0] = '\0';
            if (fnlen != 0) {
                memcpy(cs.frame_names, FN_HEAD, sizeof FN_HEAD - 1);
                if (tab_read_full(rfd, cs.frame_names + sizeof FN_HEAD - 1, fnlen) != 0) {
                    stored_free(storage); free(url); break;
                }
                cs.frame_names[sizeof FN_HEAD - 1 + fnlen] = '\0';
            }
            size_t cslen = 0;
            free(cs.csp);
            cs.csp = NULL;
            free(cs.style_seen);                 /* verdicts of the document that goes away */
            cs.style_seen = NULL;
            cs.style_seen_n = 0;
            if (tab_read_full(rfd, &cslen, sizeof cslen) != 0 || cslen > CSPM_LIST_MAX) { stored_free(storage); free(url); break; }
            if (cslen != 0) {
                if ((cs.csp = (char *)calloc(cslen + 1, 1)) == NULL || tab_read_full(rfd, cs.csp, cslen) != 0) {
                    stored_free(storage); free(url); break;
                }
            }
            size_t exlen = 0;
            free(cs.ext);
            cs.ext = NULL;
            cs.ext_len = 0;
            if (tab_read_full(rfd, &exlen, sizeof exlen) != 0 || exlen > WX_MAX_BUNDLE) {
                stored_free(storage); free(url); break;
            }
            if (exlen != 0) {
                if ((cs.ext = (uint8_t *)malloc(exlen)) == NULL
                    || tab_read_full(rfd, cs.ext, exlen) != 0) {
                    stored_free(storage); free(url); break;
                }
                cs.ext_len = exlen;
            }
        }

        size_t len = 0;
        if (tab_read_full(rfd, &len, sizeof len) != 0) { stored_free(storage); free(url); break; }
        if (len > TAB_MAX_INPUT) { stored_free(storage); free(url); break; } /* parent enforces; defensive */
        if (len == (size_t)-1) { stored_free(storage); free(url); break; }

        char *buf = (char *)malloc(len + 1);
        if (buf == NULL) { stored_free(storage); free(url); break; }
        if (len != 0 && tab_read_full(rfd, buf, len) != 0) { free(buf); stored_free(storage); free(url); break; }
        buf[len] = '\0';

        if (op == OP_LOAD)                   child_handle_load(wfd, &cs, buf, len, run_js, net, reader, dark, css, (int)vpw, url, storage);
        else if (op == OP_EVAL)              child_handle_eval(wfd, &cs, buf, len);
        else if (op == OP_DECODE_IMAGE)      child_handle_decode_image(wfd, buf, len);
        else /* OP_DECODE_IMAGE_DATA */      child_handle_decode_image_data(wfd, buf, len);
        free(buf);
        free(url);
        stored_free(storage);
    }

    child_reset_page(&cs);
    shc_free(cs.sheets);
    cs.sheets = NULL;
    fb_buffer_free(&cs.log);
    _exit(0);
}
