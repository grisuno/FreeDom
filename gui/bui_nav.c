/*
 * bui_nav — navigation: link resolution, history moves, page caps, script-opened windows
 * (spec/popup_link.md) and worker results applied to the page.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static void refresh_fragment_target(browser_window *w);
static void win_apply_ops(browser_window *w, const tab_page *page);
static uint32_t gui_frame_uid(void *ctx);
static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page);
static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,
                            char *out, size_t cap);
static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable,
                             const tab_page *page);


/* Resolves a clicked link's raw href against the current page location through
 * the pure navigation policy and, only when it yields a navigable target, records
 * the navigation and performs the load. A same-document fragment or a blocked
 * reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content cannot drive an unsafe load. */
/* Navigates to an internal page (spec/about_page.md) with a history entry, like any page. */
void open_internal(browser_window *w, const char *url) {
    if (gui_navigate(w, url) == BROWSER_OK) do_load(w, url);
}

/* do_load for a navigation the page started: its request says which document it leaves. */
void do_load_as(browser_window *w, const char *url, nav_cause why) {
    w->nav_why = why;
    do_load(w, url);
    w->nav_why = NAV_TYPED;
}

static int url_trusted(const browser_window *w, const char *url) {
    char host[256];
    return url != NULL && rp_host_of(url, host, sizeof host) == 0 && site_trusted(w, host);
}

void nav_by(browser_window *w, const char *from, int trusted) {
    int other = from != NULL && (w->cur_top == NULL || strcmp(from, w->cur_top) != 0);
    w->nav_opener = other ? from : NULL;
    w->nav_opener_trusted = other && trusted;
}

/* tab_new for a tab this page, or its frame `by`, opens: the new document's request names its opener. */
static void tab_new_from_page(browser_window *w, const char *url, nav_cause why, const char *by) {
    const char *who = (by != NULL) ? by : (w->cur_top != NULL) ? w->cur_top : "about:blank";
    char *from = strdup(who);
    if (from == NULL) return;
    w->nav_opener = from;
    w->nav_opener_trusted = (by != NULL) ? url_trusted(w, by) : page_trusted(w);
    w->nav_why = why;
    tab_new(w, url);
    w->nav_why = NAV_TYPED;
    w->nav_opener = NULL;
    free(from);
}

static void follow_link_now(browser_window *w, const char *href) {
    ln_result res;
    if (ln_resolve(browser_current_url(&w->bs), href, &res) != LN_OK) return;
    if (res.action == LN_BLOCKED) {
        /* Tell the user why an unsafe link did nothing (the toast auto-hides). */
        browser_set_status(&w->bs, ln_block_reason_text(res.reason), now_ms());
        return;
    }
    /* A fragment of THIS document (href="#x", or the page's own URL with one) scrolls
     * without a load (spec/anchor.md); a fragment of another document travels with it. */
    int has_frag = (strchr(href, '#') != NULL);
    const char *cur = browser_current_url(&w->bs);
    size_t cur_base = (cur != NULL) ? strcspn(cur, "#") : 0;
    if (res.action == LN_SAME_DOCUMENT
        || (res.action == LN_NAVIGATE && has_frag && cur != NULL
            && strlen(res.target) == cur_base && strncmp(res.target, cur, cur_base) == 0)) {
        if (has_frag) navigate_fragment(w, res.fragment);
        return;
    }
    if (res.action != LN_NAVIGATE) return;
    char target[LN_MAX_TARGET];
    int tn = (has_frag && res.fragment[0] != '\0')
           ? snprintf(target, sizeof target, "%s#%s", res.target, res.fragment)
           : snprintf(target, sizeof target, "%s", res.target);
    if (tn < 0 || (size_t)tn >= sizeof target) snprintf(target, sizeof target, "%s", res.target);
    if (rd_link_blank(w->doc, href) && w->tab_count < UI_MAX_TABS) {   /* <a target=_blank> */
        tab_new_from_page(w, target, NAV_LINK, NULL);
        return;
    }
    if (gui_navigate(w, target) != BROWSER_OK) return;
    do_load_as(w, target, NAV_LINK);
}

/* A link is followed under its own Referrer Policy, when it has one (spec/req_meta.md). */
static void link_policy_on(browser_window *w, const char *href) {
    w->nav_rpolicy = rd_link_rpolicy(w->doc, href);
}

static void follow_link(browser_window *w, const char *href) {
    link_policy_on(w, href);
    follow_link_now(w, href);
    w->nav_rpolicy = RQM_RP_UNSET;
}

/* Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to
 * this one that loads in the background (spec/nav_token.md) while this tab stays in
 * front. The target passes the same ln_resolve policy as a plain click; a blocked or
 * same-document reference opens nothing. href must not alias w->doc (tab_new drops it). */
void open_link_background(browser_window *w, const char *href) {
    ln_result res;
    if (ln_resolve(browser_current_url(&w->bs), href, &res) != LN_OK) return;
    if (res.action == LN_BLOCKED) {
        browser_set_status(&w->bs, ln_block_reason_text(res.reason), now_ms());
        return;
    }
    if (res.action != LN_NAVIGATE || w->tab_count >= UI_MAX_TABS) return;
    int from = w->active_tab;
    if (w->bg_open_from != from || w->bg_open_count != w->tab_count) w->bg_open_n = 0;
    link_policy_on(w, href);
    tab_new_from_page(w, res.target, NAV_LINK, NULL);
    w->nav_rpolicy = RQM_RP_UNSET;
    if (w->active_tab == from) return;           /* not opened (limit, OOM) */
    tab_switch(w, from);
    int to = from + 1 + w->bg_open_n;
    if (to > w->tab_count - 1) to = w->tab_count - 1;
    tab_move(w, from + 1, to);
    w->bg_open_from = w->active_tab;
    w->bg_open_n++;
    w->bg_open_count = w->tab_count;
}

/* Makes url the page's base (link/image resolution) without touching the cached
 * source: after pushState the document's URL changes in place, like Firefox. */
void set_page_url(browser_window *w, const char *url) {
    if (url == NULL) return;
    char *copy = strdup(url);
    if (copy == NULL) return;
    free(w->cur_top);
    w->cur_top = copy;
}
void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len) {
    browser_window *w = (browser_window *)ctx;
    if (w->live.tab_worker == NULL || len == (size_t)-1) return;
    iq_item it;
    iq_item_init(&it, IQ_MESSAGE, 0);
    it.msg_id = id;
    it.msg_kind = kind;
    it.msg_code = code;
    it.value = (char *)malloc(len + 1);
    if (it.value == NULL) return;
    if (len != 0) memcpy(it.value, data, len);
    it.value[len] = '\0';
    it.value_len = len;
    if (iq_push(&w->live.inputs, &it) != 0) {    /* flooded: deliver in order, now, as a last resort */
        settle_page(w);
        tab_page page;
        memset(&page, 0, sizeof page);
        if (tab_ws_event(w->live.tab_worker, id, kind, code, data, len, &page) == TAB_OK)
            (void)apply_click_result(w, &page);
        tab_page_free(&page);
        redraw(w);
    }
    input_pump(w);
}

/* Opens/sends/closes the page's WebSockets (trusted host only; spec/js_dom.md 7f).
 * Each open gets the SAME gates as any subresource of a trusted page: the tracker/
 * host blocklist, realm routing (fail-closed), the allowlist's relaxed strength and
 * peer verification always on -- never an unverified certificate. */
/* fh_top_msg_fn: a frame posted to the top document. Queued, not delivered here: the delivery runs
 * page script and may navigate, which would free the host that is mid-call. */
static void gui_frame_top_msg(void *ctx, const char *data, size_t len) {
    browser_window *w = (browser_window *)ctx;
    if (w == NULL || data == NULL || w->live.frame_qn >= sizeof w->live.frame_q / sizeof w->live.frame_q[0]) return;
    if (len == (size_t)-1) return;
    char *c = (char *)malloc(len + 1);
    if (c == NULL) return;
    memcpy(c, data, len);
    c[len] = '\0';
    w->live.frame_q[w->live.frame_qn++] = c;
}

/* Delivers the queued frame messages to the top document, one at a time. A delivery can queue more
 * (and can navigate: then the queue is gone and the loop ends). */
void frames_drain(browser_window *w) {
    if (w->frame_draining) return;
    w->frame_draining = 1;
    while (w->live.frame_qn > 0 && w->live.tab_worker != NULL) {
        char *m = w->live.frame_q[0];
        memmove(&w->live.frame_q[0], &w->live.frame_q[1], (w->live.frame_qn - 1) * sizeof w->live.frame_q[0]);
        w->live.frame_qn--;
        gui_ws_emit(w, 0, TAB_WSE_FRAME_MSG, 0, m, strlen(m));
        free(m);
    }
    w->frame_draining = 0;
}

/* Frame ops (iframe open/close, cross-window postMessage) of a TRUSTED page go to the frame host. */
static void frames_apply(browser_window *w, const tab_page *page) {
    int any = 0;
    for (size_t i = 0; i < page->nws; ++i)
        if (page->ws[i].kind >= TAB_WS_FRAME_POST && page->ws[i].kind <= TAB_WS_FRAME_CLOSE) any = 1;
    if (!any || !page_trusted(w) || w->cur_top == NULL) return;
    if (w->live.frames == NULL) {
        w->live.frames = fh_new(w->cur_top, gui_async_fetch, w->live.net_ctx, gui_frame_top_msg, w);
        if (fh_set_policy(w->live.frames, w->cur_csp, w->cur_rpolicy) != 0) return;
        fh_set_text(w->live.frames, cvt_layout);
        fh_set_media_decoder(w->live.frames, mf_decode_media, mpc_decode_media);
        fh_set_layout(w->live.frames, measure_frame, (void *)(intptr_t)w->fetch_pipe[1]);
        fh_set_cookie_jar(w->live.frames, sf_document_cookie);
        fh_set_extensions(w->live.frames, w->webext);
        fh_set_media_engine(w->live.frames, mse_for_frame, mse_close_frame);
        fh_set_window_hooks(w->live.frames, gui_frame_uid, gui_frame_win, w);
        fh_set_port_hook(w->live.frames, gui_port_hook, w, w->live.uid);
        w->live.frames_con = 0;
    }
    if (w->live.frames == NULL) return;
    fh_set_async(w->live.frames, 1);   /* iframes load off the GUI thread: the page paints first */
    fh_apply_top(w->live.frames, page);
    w->live.frames_last_ms = now_ms();
    w->live.frames_due_ms = w->live.frames_last_ms + 50;
    frames_drain(w);
    refresh_frame_images(w);
}

void ws_apply_ops(browser_window *w, const tab_page *page) {
    if (page->nws == 0) return;
    win_apply_ops(w, page);
    frames_apply(w, page);
    if (w->live.tab_worker == NULL) return;   /* a delivered message navigated away */
    if (w->live.ws_hub == NULL) w->live.ws_hub = wh_new();
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        if (op->kind == TAB_WS_OPEN) {
            char host[256];
            int ok = (w->live.ws_hub != NULL && page_trusted(w)
                      && sf_ws_url_check(op->data) == SF_OK
                      && rp_host_of(op->data, host, sizeof host) == 0
                      && hb_check_subresource(w->hosts, host, 1) != HB_BLOCK
                      && wxs_net_decide(w->webext, op->data, w->cur_top, RQM_WEBSOCKET, "GET").verdict == DNR_PASS);
            sf_config cfg = sf_config_default();
            if (ok) {
                /* The page is trusted: the allowlist's relaxed strength, certificate
                 * still verified (same rule as its other subresources). */
                cfg.policy = SF_POLICY_ALLOWLISTED_INSECURE;
                cfg.referrer_url = w->cur_top;
                cfg.share_referrer = 1;
                ok = (apply_route(w, op->data, &cfg) != NR_ROUTE_BLOCKED)
                     && wh_open_async(w->live.ws_hub, op->id, op->data, &cfg) == 0;
            }
            if (!ok) {
                gui_ws_emit(w, op->id, WH_EV_ERROR, 0, NULL, 0);
                gui_ws_emit(w, op->id, WH_EV_CLOSE, WH_CLOSE_ABNORMAL, NULL, 0);
            }
        } else if (op->kind == TAB_WS_SEND_TEXT || op->kind == TAB_WS_SEND_BIN) {
            (void)wh_send(w->live.ws_hub, op->id, op->data, op->len, op->kind == TAB_WS_SEND_BIN);
        } else if (op->kind == TAB_WS_CLOSE) {
            wh_close(w->live.ws_hub, op->id);
            gui_ws_emit(w, op->id, WH_EV_CLOSE, 1000, NULL, 0);
        }
    }
}

/* Mirrors the page's history.pushState/replaceState into the session history
 * (spec/js_dom.md 7e): same-document entries, no load. The URLs were re-validated
 * as same-origin by the parent's tab reader. */
void apply_history_ops(browser_window *w, const tab_page *page) {
    for (size_t i = 0; i < page->nhist; ++i) {
        const tab_hist_op *op = &page->hist[i];
        browser_status st = op->replace ? browser_replace_state(&w->bs, op->url)
                                        : browser_push_state(&w->bs, op->url);
        if (st == BROWSER_OK) set_page_url(w, op->url);
    }
}

/* Moves steps entries through the session history (negative = back). Within the
 * SAME document (pushState entries) nothing is reloaded: the worker moves its own
 * history and dispatches popstate; across documents the entry is reloaded. */
void history_step(browser_window *w, int steps) {
    if (steps == 0) return;
    w->frag_hold[0] = '\0';
    browser_set_entry_scroll(&w->bs, w->scroll);   /* the entry being left keeps its place */
    size_t from = w->bs.history_pos;
    int from_doc = browser_entry_doc(&w->bs, from);
    int n = (steps < 0) ? -steps : steps;
    for (int i = 0; i < n; ++i) {
        browser_status st = (steps < 0) ? browser_back(&w->bs) : browser_forward(&w->bs);
        if (st != BROWSER_OK) break;
    }
    if (w->bs.history_pos == from) return;
    if (w->live.tab_worker != NULL && from_doc >= 0
        && browser_entry_doc(&w->bs, w->bs.history_pos) == from_doc) {
        tab_page page;
        memset(&page, 0, sizeof page);
        /* TAB_ERR_RENDER: a page without JS has no history of its own to move. */
        settle_page(w);
        tab_status ps = tab_popstate(w->live.tab_worker, browser_doc_index(&w->bs), &page);
        if (ps == TAB_OK || ps == TAB_ERR_RENDER) {
            browser_commit_pending(&w->bs);   /* same document: nothing to wait for */
            set_page_url(w, browser_current_url(&w->bs));
            int navigated = (ps == TAB_OK) ? apply_click_result(w, &page) : 0;
            tab_page_free(&page);
            if (!navigated) refresh_fragment_target(w);   /* :target follows (spec 3c) */
            if (!navigated && w->live.tab_worker != NULL) {   /* spec/anchor.md 3: its own scroll */
                double sc = browser_entry_scroll(&w->bs);
                sms_jump(&w->sscroll, sc);
                w->scroll = sc;
                redraw(w);
            }
            return;
        }
        tab_page_free(&page);
    }
    w->restore_scroll = browser_entry_scroll(&w->bs);   /* spec/anchor.md 3d */
    w->restore_pending = 1;
    load_current(w);
}

/* Re-points :target at the current entry's fragment after Back/Forward within a document
 * (spec/anchor.md 3c): the worker answers with a re-derived view only when it changed. */
static void refresh_fragment_target(browser_window *w) {
    if (w->live.tab_worker == NULL || w->doc == NULL) return;
    const char *f = url_fragment(browser_current_url(&w->bs));
    tab_anchor a;
    tab_page page;
    settle_page(w);
    if (tab_anchor_query(w->live.tab_worker, (f != NULL) ? f : "", NULL, &a, &page) == TAB_OK
        && page.view != NULL) {
        page.scroll = (srq_req){ .kind = SRQ_NONE };   /* the entry's saved scroll is what comes back */
        (void)apply_click_result(w, &page);
    }
    tab_page_free(&page);
    tab_anchor_free(&a);
}

/* Every new navigation from this window: the entry being left keeps its scroll (Back to it
 * restores it, spec/anchor.md 3d), and a restoration still pending is dropped. */
browser_status gui_navigate(browser_window *w, const char *url) {
    browser_set_entry_scroll(&w->bs, w->scroll);
    w->restore_pending = 0;
    return browser_navigate(&w->bs, url);
}

/* The caps a document of THIS page is rendered with: the user's toggles widened by the host's trust
 * (webcaps), identical for the first load and for every later re-render. */
static rdp_caps page_render_caps(const browser_window *w) {
    return wc_render_caps(page_wc(w));
}

/* --- script-opened windows (spec/popup_link.md) --- */

int tab_index_of_uid(const browser_window *w, uint32_t uid) {
    if (uid == 0) return -1;
    for (int i = 0; i < w->tab_count; ++i) {
        uint32_t u = (i == w->active_tab) ? w->live.uid : w->tab_slots[i].live.uid;
        if (u == uid) return i;
    }
    return -1;
}

/* The current URL of tab idx (its document's base). */
static const char *tab_top_url(const browser_window *w, int idx) {
    return (idx == w->active_tab) ? w->cur_top : w->tab_slots[idx].cur_top;
}

/* Records a cross-window action for win_drain. Bounded: past the cap the action is dropped (a page
 * cannot grow the queue without limit). */
static void win_enqueue_from(browser_window *w, int act, uint32_t dest, int kind, int id,
                             const char *data, size_t len, const char *from) {
    if (w->win_qn >= sizeof w->win_q / sizeof w->win_q[0] || dest == 0) return;
    char *c = NULL;
    if (data != NULL) {
        if (len == (size_t)-1) return;
        c = (char *)malloc(len + 1);
        if (c == NULL) return;
        memcpy(c, data, len);
        c[len] = '\0';
    }
    char *by = (from != NULL) ? strdup(from) : NULL;
    if (from != NULL && by == NULL) { free(c); return; }
    struct win_act *a = &w->win_q[w->win_qn++];
    a->act = act; a->dest = dest; a->kind = kind; a->id = id; a->data = c; a->len = (c != NULL) ? len : 0;
    a->from = by;
}

void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len) {
    win_enqueue_from(w, act, dest, kind, id, data, len, NULL);
}

/* The tab whose page holds frame uid, or -1. */
static int frame_owner_tab(const browser_window *w, uint32_t uid) {
    for (int i = 0; i < w->tab_count; ++i) {
        const page_live *l = (i == w->active_tab) ? &w->live : &w->tab_slots[i].live;
        if (fh_window_url(l->frames, uid) != NULL) return i;
    }
    return -1;
}

int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url) {
    char origin[RQM_ORIGIN_MAX];
    if (rqm_origin_of(url, origin, sizeof origin) != 0) origin[0] = '\0';
    return rsg_coop_keeps_via(w->live.coop, w->live.coop_origin, w->live.coop_fresh, via, next, origin);
}

void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url) {
    if (!coop_keeps(w, via, next, url)) {
        pl_note notes[PL_MAX_LINKS];
        const size_t nn = pl_gone(&w->popups, w->live.uid, notes, PL_MAX_LINKS);
        for (size_t i = 0; i < nn; ++i)
            win_enqueue(w, WIN_ACT_EVENT, notes[i].dest, TAB_WSE_WIN_CLOSED, notes[i].id, NULL, 0);
    }
    w->live.coop = next;
    w->live.coop_fresh = 0;
    if (rqm_origin_of(url, w->live.coop_origin, sizeof w->live.coop_origin) != 0) w->live.coop_origin[0] = '\0';
}

/* Opens a WindowProxy target in a new tab and links it to its opener (token 0 = noopener). "" is
 * about:blank. A link that cannot be recorded leaves the proxy closed. */
static void popup_open(browser_window *w, uint32_t opener, const char *url, int token, const char *by) {
    int before = w->tab_count;
    w->nav_rpolicy = token < 0 ? RQM_RP_NO_REFERRER : RQM_RP_UNSET;
    tab_new_from_page(w, (url != NULL && url[0] != '\0') ? url : "about:blank", NAV_SCRIPT, by);
    w->nav_rpolicy = RQM_RP_UNSET;
    if (w->tab_count == before) {   /* tab limit: the page sees a blocked popup */
        if (token > 0) win_enqueue(w, WIN_ACT_EVENT, opener, TAB_WSE_WIN_CLOSED, token, NULL, 0);
        return;
    }
    w->live.script_opened = 1;
    int from = tab_index_of_uid(w, opener);
    if (from < 0) from = frame_owner_tab(w, opener);
    if (from >= 0 && from != w->active_tab) {
        w->live.coop = w->tab_slots[from].live.coop;
        memcpy(w->live.coop_origin, w->tab_slots[from].live.coop_origin, sizeof w->live.coop_origin);
        w->live.coop_fresh = 1;
    }
    if (token > 0 && from >= 0) wst_copy_scope(w->session_store, w->tab_slots[from].live.uid, w->live.uid);
    if (token > 0 && pl_link(&w->popups, opener, w->live.uid, token) != 0)
        win_enqueue(w, WIN_ACT_EVENT, opener, TAB_WSE_WIN_CLOSED, token, NULL, 0);
}

/* The WIN_* ops a page recorded: each is routed by popup_link and becomes a queued action. The
 * sender's origin is the parent's view of its URL (the worker cannot forge it) and targetOrigin is
 * matched against the receiver's CURRENT origin with the iframe rule. */
/* The current URL of window uid: a tab's document, or a live frame of any tab's page. */
static const char *window_url(const browser_window *w, uint32_t uid) {
    int ti = tab_index_of_uid(w, uid);
    if (ti >= 0) return tab_top_url(w, ti);
    for (int i = 0; i < w->tab_count; ++i) {
        const page_live *l = (i == w->active_tab) ? &w->live : &w->tab_slots[i].live;
        const char *u = fh_window_url(l->frames, uid);
        if (u != NULL) return u;
    }
    return NULL;
}

static void win_apply_ops(browser_window *w, const tab_page *page) {
    ext_route_page(w, w->live.uid, w->live.uid, w->cur_top, w->cur_top, 0, page);   /* any page */
    if (w->live.uid == 0 || !page_trusted(w)) return;
    /* The page submitted a POST form itself (spec/form.md): https only, resolved against its own URL,
     * sent from the loop like every navigation a page asks for. The last one wins. */
    const tab_ws_op *fp = NULL;
    for (size_t i = 0; i < page->nws; ++i)
        if (page->ws[i].kind == TAB_WS_FORM_POST || page->ws[i].kind == TAB_WS_FORM_MULTIPART) fp = &page->ws[i];
    int multi = fp != NULL && fp->kind == TAB_WS_FORM_MULTIPART;
    const char *nl = (fp != NULL) ? memchr(fp->data, '\n', fp->len) : NULL;
    if (nl != NULL && w->cur_top != NULL) {
        char *action = strndup(fp->data, (size_t)(nl - fp->data));
        ln_result ln;
        if (action != NULL && ln_resolve(w->cur_top, action, &ln) == LN_OK
            && ln.action == LN_NAVIGATE && ln.kind == LN_TARGET_HTTPS) {
            size_t ul = strlen(ln.target), bl = fp->len - (size_t)(nl - fp->data);   /* body with its \n */
            char *m = (bl <= (multi ? FM_MULTIPART_MAX + 1 : FBK_MAX_MSG * 4)) ? (char *)malloc(ul + bl) : NULL;
            if (m != NULL) {
                memcpy(m, ln.target, ul);
                memcpy(m + ul, nl, bl);
                win_enqueue_from(w, WIN_ACT_POST, w->live.uid, multi, 0, m, ul + bl, w->cur_top);
                free(m);
            }
        }
        free(action);
    }
    win_apply_ops_as(w, w->live.uid, w->cur_top, w->live.script_opened, page);
}

/* fh_uid_fn: a frame is a window in the same uid space as the tabs (spec/frame_broker.md 6). */
static uint32_t gui_frame_uid(void *ctx) {
    browser_window *w = (browser_window *)ctx;
    uint32_t u = ++w->next_tab_uid;
    return (u != 0) ? u : ++w->next_tab_uid;
}

/* fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run
 * here: the frame host is mid-call). page == NULL: the frame is gone. */
static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page) {
    browser_window *w = (browser_window *)ctx;
    if (page == NULL) {
        mp_gone(&w->ports, uid);
        ext_window_gone(w, uid);
        pl_note notes[PL_MAX_LINKS];
        size_t nn = pl_gone(&w->popups, uid, notes, PL_MAX_LINKS);
        for (size_t i = 0; i < nn; ++i)
            win_enqueue(w, WIN_ACT_EVENT, notes[i].dest, TAB_WSE_WIN_CLOSED, notes[i].id, NULL, 0);
        return;
    }
    {
        int owner = frame_owner_tab(w, uid);
        uint32_t tuid = owner < 0 ? 0 : (owner == w->active_tab ? w->live.uid : w->tab_slots[owner].live.uid);
        if (tuid != 0) ext_route_page(w, uid, tuid, url, tab_top_url(w, owner), (int)uid, page);
    }
    for (size_t i = 0; i < page->ndropped; ++i)
        win_enqueue(w, WIN_ACT_EVENT, uid, TAB_WSE_WIN_CLOSED, page->open_dropped[i], NULL, 0);
    for (size_t i = 0; i < page->nopen; ++i) {
        const char *u = page->open_urls[i];
        win_enqueue_from(w, WIN_ACT_OPEN, uid, 0, page->open_tokens[i], u, strlen(u), url);
    }
    win_apply_ops_as(w, uid, url, 0, page);
}

/* Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and
 * writes the ones the registry accepted: a window can only hand over an end it holds. */
static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,
                            char *out, size_t cap) {
    browser_window *w = (browser_window *)ctx;
    if (cap == 0) return 0;
    out[0] = '\0';
    mp_ref r[MP_MAX_PER_MSG];
    int k = mp_parse(ports, len, r, MP_MAX_PER_MSG);
    size_t n = 0;
    for (int i = 0; i < k; ++i) {
        if (mp_transfer(&w->ports, from, to, r[i].gid, r[i].side) != 0) continue;
        int wr = snprintf(out + n, cap - n, "%s%llu:%d", n != 0 ? "," : "",
                          (unsigned long long)r[i].gid, r[i].side);
        if (wr < 0 || (size_t)wr >= cap - n) { out[n] = '\0'; break; }
        n += (size_t)wr;
    }
    return n;
}

/* Splits "head\nports\nrest" in place-free form: head/ports lengths and the rest pointer. */
static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
                  const char **rest, size_t *rl) {
    const char *a = memchr(d, '\n', n);
    if (a == NULL) return -1;
    *hl = (size_t)(a - d);
    const char *b = memchr(a + 1, '\n', n - *hl - 1);
    if (b == NULL) return -1;
    *pp = a + 1;
    *pl = (size_t)(b - (a + 1));
    *rest = b + 1;
    *rl = n - *hl - 1 - *pl - 1;
    return 0;
}

/* "a\nb\nc\nd" into a fresh buffer and onto the action queue as an event for dest. */
static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char *b,
                            const char *c, const char *d, size_t dl) {
    size_t al = strlen(a), bl = (b != NULL) ? strlen(b) : 0, cl = strlen(c);
    size_t ml = al + 1 + (b != NULL ? bl + 1 : 0) + cl + 1 + dl;
    char *m = (char *)malloc(ml + 1);
    if (m == NULL) return;
    size_t o = 0;
    memcpy(m + o, a, al); o += al; m[o++] = '\n';
    if (b != NULL) { memcpy(m + o, b, bl); o += bl; m[o++] = '\n'; }
    memcpy(m + o, c, cl); o += cl; m[o++] = '\n';
    memcpy(m + o, d, dl); o += dl;
    m[o] = '\0';
    win_enqueue(w, WIN_ACT_EVENT, dest, kind, 0, m, ml);
    free(m);
}

static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable,
                             const tab_page *page) {
    if (self == 0 || self_url == NULL) return;
    if (self == w->live.uid || frame_owner_tab(w, self) == w->active_tab) {
        clipboard_from_page(w, page);
        files_from_page(w, self, page);
        fullscreen_from_page(w, self, self_url, page);
        if (self == w->live.uid) fonts_from_page(w, page);
    }
    addons_from_page(w, self, self_url, page);
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *pop = &page->ws[i];
        if (pop->kind == TAB_WS_PORT_POST) {   /* spec/msg_port.md: capability, no origin check */
            size_t hl, pl, jl;
            const char *pp, *json;
            mp_ref ref[1];
            uint32_t dest = 0;
            if (pop->len > FBK_MAX_MSG || split3(pop->data, pop->len, &hl, &pp, &pl, &json, &jl) != 0
                || mp_parse(pop->data, hl, ref, 1) != 1
                || mp_route(&w->ports, self, ref[0].gid, ref[0].side, &dest) != 0) continue;
            char ports[256], head[32];
            (void)gui_port_hook(w, self, dest, pp, pl, ports, sizeof ports);
            snprintf(head, sizeof head, "%llu:%d", (unsigned long long)ref[0].gid, 1 - ref[0].side);
            win_enqueue_msg(w, dest, TAB_WSE_PORT_MSG, head, NULL, ports, json, jl);
            continue;
        }
        if (pop->kind == TAB_WS_PORT_CLOSE) {
            mp_ref ref[1];
            if (mp_parse(pop->data, pop->len, ref, 1) == 1) mp_close(&w->ports, self, ref[0].gid, ref[0].side);
            continue;
        }
    }
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        if (op->kind == TAB_WS_WIN_NAV && op->id == -2) {   /* a frame sends its page elsewhere: only on a
                                                             * gesture (HTML 7.4.2.1), as in Firefox */
            int owner = frame_owner_tab(w, self);
            ln_result ln;
            if (owner >= 0 && owner == w->active_tab && w->activation_ms != 0
                && now_ms() - w->activation_ms <= UI_ACTIVATION_MS
                && ln_resolve(self_url, op->data, &ln) == LN_OK && ln.action == LN_NAVIGATE
                && ln.kind == LN_TARGET_HTTPS)
                win_enqueue_from(w, WIN_ACT_NAV, w->live.uid, 0, 0, ln.target, strlen(ln.target), self_url);
            continue;
        }
        if (op->kind < TAB_WS_WIN_POST || op->kind > TAB_WS_WIN_NAV || op->id < 0) continue;   /* 12/13: above */
        if (op->kind == TAB_WS_WIN_CLOSE && op->id == 0) {
            if (closable) win_enqueue(w, WIN_ACT_CLOSE, self, 0, 0, NULL, 0);
            continue;
        }
        uint32_t dest = 0;
        char rel[PL_REL_MAX];
        if (pl_route(&w->popups, self, op->id, &dest, rel, sizeof rel) != 0) continue;
        const char *rtop = window_url(w, dest);
        if (rtop == NULL) continue;
        if (op->kind == TAB_WS_WIN_POST) {
            size_t tl, pl, jl;
            const char *pp, *json;
            if (op->len > FBK_MAX_MSG || split3(op->data, op->len, &tl, &pp, &pl, &json, &jl) != 0)
                continue;
            char target[FBK_ORIGIN_MAX + 8], snd[FBK_ORIGIN_MAX], rcv[FBK_ORIGIN_MAX];
            if (tl >= sizeof target) continue;
            memcpy(target, op->data, tl);
            target[tl] = '\0';
            if (fbk_origin_of(self_url, snd, sizeof snd) != 0
                || fbk_origin_of(rtop, rcv, sizeof rcv) != 0
                || !fbk_target_admits(target, snd, rcv)) continue;
            char ports[256];
            (void)gui_port_hook(w, self, dest, pp, pl, ports, sizeof ports);
            win_enqueue_msg(w, dest, TAB_WSE_WIN_MSG, snd, rel, ports, json, jl);
        } else if (op->kind == TAB_WS_WIN_CLOSE) {
            if (op->id > 0) win_enqueue(w, WIN_ACT_CLOSE, dest, 0, 0, NULL, 0);
        } else if (op->kind == TAB_WS_WIN_FOCUS) {
            win_enqueue(w, WIN_ACT_FOCUS, dest, 0, 0, NULL, 0);
        } else {   /* TAB_WS_WIN_NAV: gated like any JS navigation of the sender's page */
            ln_result ln;
            if (ln_resolve(self_url, op->data, &ln) != LN_OK
                || ln.action != LN_NAVIGATE
                || (ln.kind != LN_TARGET_HTTPS && ln.kind != LN_TARGET_FILE)) continue;
            win_enqueue_from(w, WIN_ACT_NAV, dest, 0, 0, ln.target, strlen(ln.target), self_url);
        }
    }
}

/* Runs one action with tab idx in the foreground: a parked tab is brought in WITHOUT a repaint, its
 * worker gets the event (handlers run, the view is rebuilt, a navigation starts in that tab), and
 * the tab that was in front comes back -- unless the action closed it (then the receiver stays). */
static void win_run_in(browser_window *w, int idx, const struct win_act *a) {
    uint32_t back = w->live.uid;
    int was = w->active_tab;
    if (idx != w->active_tab) {
        tab_save(w);
        w->active_tab = idx;
        tab_restore(w);
    }
    /* The worker calls below discard a job in flight: its posts, opens and extension messages first.
     * An event for the page in front or for one of its frames makes none: it is queued, or runs in the
     * frame's own worker. Waiting there froze the window while a page's script was busy (Reddit, whose
     * frames post to it as it loads: seconds). */
    if (idx != was || a->act != WIN_ACT_EVENT) settle_page(w);
    if (a->act == WIN_ACT_EVENT && a->dest != w->live.uid) {   /* a frame of this tab's page */
        if (fh_window_event(w->live.frames, a->dest, a->kind, a->id, a->data, a->len) == 0) {
            frames_drain(w);
            refresh_frame_images(w);
            /* what the handler queued (a port message is a task) runs on the next frame tick */
            uint64_t soon = now_ms() + 16;
            if (w->live.frames != NULL && (w->live.frames_due_ms == 0 || w->live.frames_due_ms > soon))
                w->live.frames_due_ms = soon;
        } else {
            ext_inject_lost(w, a->dest, a->data, a->len);
        }
    } else if (a->act == WIN_ACT_EVENT && w->live.tab_worker != NULL && w->live.uid == back) {
        gui_ws_emit(w, a->id, a->kind, 0, a->data, a->len);   /* in front: queued, the window never waits */
    } else if (a->act == WIN_ACT_EVENT && w->live.tab_worker != NULL) {
        tab_page page;
        memset(&page, 0, sizeof page);
        if (tab_ws_event(w->live.tab_worker, a->id, a->kind, 0, a->data, a->len, &page) == TAB_OK)
            (void)apply_click_result(w, &page);
        else ext_inject_lost(w, a->dest, a->data, a->len);
        tab_page_free(&page);
    } else if (a->act == WIN_ACT_EVENT) {   /* a tab without a document */
        ext_inject_lost(w, a->dest, a->data, a->len);
    } else if (a->act == WIN_ACT_HISTORY) {
        history_step(w, a->id);
    } else if (a->act == WIN_ACT_RELOAD) {
        load_current(w);
    } else if (a->act == WIN_ACT_NAV && a->data != NULL) {
        nav_by(w, a->from, url_trusted(w, a->from));
        if (gui_navigate(w, a->data) == BROWSER_OK)
            do_load_as(w, a->data, a->kind == WIN_NAV_BROWSER ? NAV_TYPED : NAV_SCRIPT);
        nav_by(w, NULL, 0);
    } else if (a->act == WIN_ACT_POST && a->data != NULL) {   /* "url\nbody", gated when queued */
        char *nl = strchr(a->data, '\n');
        if (nl != NULL) {
            *nl = '\0';
            size_t bl = a->len - (size_t)(nl + 1 - a->data);
            char type[160];
            /* Sent by the page's code, but on a press of the user: a navigation of the user's (Sec-Fetch-User). */
            const nav_cause why = (w->activation_ms != 0 && now_ms() - w->activation_ms <= UI_ACTIVATION_MS) ? NAV_LINK : NAV_SCRIPT;
            nav_by(w, a->from, url_trusted(w, a->from));
            if (a->kind == 0) do_submit_post(w, a->data, nl + 1, bl, FM_CONTENT_TYPE_URLENCODED, why);
            else if (fm_multipart_type(nl + 1, bl, type, sizeof type) == FM_OK) do_submit_post(w, a->data, nl + 1, bl, type, why);
            nav_by(w, NULL, 0);
        }
    } else if (a->act == WIN_ACT_TICK && w->live.tab_worker != NULL && w->live.js_ticks_left > 0) {
        w->live.js_ticks_left--;
        tab_page page;
        memset(&page, 0, sizeof page);
        if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)
            (void)apply_click_result(w, &page);   /* schedules its next tick */
        tab_page_free(&page);
    }
    int b = tab_index_of_uid(w, back);
    if (b >= 0 && b != w->active_tab) {
        tab_save(w);
        w->active_tab = b;
        tab_restore(w);
    }
}

/* 1 when tab uid opened a popup that is still open. */
static int has_live_popup(const browser_window *w, uint32_t uid) {
    for (size_t i = 0; i < PL_MAX_LINKS; ++i)
        if (uid != 0 && w->popups.e[i].opener == uid) return 1;
    return 0;
}

/* A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a
 * setTimeout, polls popup.closed): due ticks of such tabs become queued actions. Every other
 * parked tab stays frozen. Returns the ms until the next such tick, or -1. */
int win_background_ticks(browser_window *w, uint64_t now) {
    int next = -1;
    for (int i = 0; i < w->tab_count; ++i) {
        if (i == w->active_tab) continue;
        page_live *l = &w->tab_slots[i].live;
        if (l->js_tick_due_ms == 0 || l->tab_worker == NULL || !has_live_popup(w, l->uid)) continue;
        if (now >= l->js_tick_due_ms) {
            l->js_tick_due_ms = 0;
            win_enqueue(w, WIN_ACT_TICK, l->uid, 0, 0, NULL, 0);
        } else {
            int d = (int)(l->js_tick_due_ms - now);
            if (next < 0 || d < next) next = d;
        }
    }
    return next;
}

#define WIN_WAIT_MS 8   /* how soon a waiting action is looked at again */

/* Whether queued action i has to wait: its frame is running a script (delivering now would hold the
 * window until it ends), or an earlier action for the same window waits (they keep their order). A
 * queue filling up delivers all the same: a message is never lost. */
static int win_act_waits(browser_window *w, size_t i, int filling) {
    const struct win_act *a = &w->win_q[i];
    if (a->act != WIN_ACT_EVENT || filling) return 0;
    for (size_t k = 0; k < i; ++k) if (w->win_q[k].dest == a->dest) return 1;
    return w->live.frames != NULL && fh_window_busy(w->live.frames, a->dest);
}

/* Runs the queued cross-window actions from the event loop, oldest first. An action may queue
 * more (a reply, a close); the loop is bounded by the queue cap per call. */
int win_drain(browser_window *w) {
    if (w->win_draining || w->win_qn == 0) return -1;
    w->win_draining = 1;
    size_t at = 0;
    int ran = 0, filling = w->win_qn > sizeof w->win_q / sizeof w->win_q[0] / 2u;
    for (int budget = 64; budget > 0 && at < w->win_qn; --budget) {
        if (win_act_waits(w, at, filling)) { ++at; continue; }
        struct win_act a = w->win_q[at];
        memmove(&w->win_q[at], &w->win_q[at + 1], (w->win_qn - at - 1) * sizeof w->win_q[0]);
        w->win_qn--;
        ran = 1;
        int idx = tab_index_of_uid(w, a.dest);
        if (a.act == WIN_ACT_EVENT && a.kind == TAB_WSE_EXT_MSG && ext_inject_drop(w, a.dest, a.id, a.data, a.len)) {
            free(a.data);
            free(a.from);
            continue;
        }
        if (ext_panel_owns(w, a.dest)) {   /* the extension popup: a window, never a tab */
            if (a.act == WIN_ACT_EVENT) ext_panel_event(w, a.kind, a.id, a.data, a.len);
            else if (a.act == WIN_ACT_CLOSE) ext_panel_close(w);
        } else if (a.act == WIN_ACT_NEWTAB) {   /* an extension's tabs.create / options page */
            ext_panel_close(w);
            int from = w->active_tab;
            tab_new_as(w, a.data, a.dest);
            if (a.id != 0 && w->active_tab != from) tab_switch(w, from);   /* active: false */
        } else if (a.act == WIN_ACT_OPEN) {   /* a frame's window.open: the frame is the opener */
            if (frame_owner_tab(w, a.dest) >= 0) popup_open(w, a.dest, a.data, a.id, a.from);
        } else if (idx >= 0) {
            if (a.act == WIN_ACT_CLOSE) uitab_close(w, idx);
            else if (a.act == WIN_ACT_FOCUS) tab_switch(w, idx);
            else win_run_in(w, idx, &a);
        } else if ((idx = frame_owner_tab(w, a.dest)) >= 0) {
            if (a.act == WIN_ACT_FOCUS) tab_switch(w, idx);
            else if (a.act == WIN_ACT_EVENT) win_run_in(w, idx, &a);
        } else if (a.act == WIN_ACT_EVENT && a.kind == TAB_WSE_EXT_MSG) {
            ext_window_gone(w, a.dest);   /* no such window: whoever waits on it is told */
        }
        free(a.data);
        free(a.from);
    }
    w->win_draining = 0;
    if (ran) redraw(w);
    return (w->win_qn == 0) ? -1 : (at >= w->win_qn) ? WIN_WAIT_MS : 0;
}

/* The page's focus moved (a script's focus(), a label): the control painted for it takes the
 * keyboard, natively. Only a CHANGE counts, and never over input still on its way to the page:
 * the user's newer click wins. */
void focus_follow_page(browser_window *w, dom_node_id node) {
    dom_node_id seen = node + 1u;                 /* DOM_NODE_NONE wraps to 0 */
    if (seen == w->live.focus_seen) return;
    if (w->live.inputs.n != 0) return;
    w->live.focus_seen = seen;
    if (w->url_bar_focused || w->fip_focused) return;
    w->focused_input = -1;
    for (size_t i = 0; seen != 0 && i < w->input_count; ++i) {
        const rd_block *b = w->inputs[i].blk;
        if (b == NULL || b->node_id != node || !input_is_editable(b->input_type)) continue;
        w->focused_input = (int)i;
        w->live.fkey_uid = 0;
        break;
    }
}

int apply_click_result(browser_window *w, tab_page *page) {
    collect_page_storage(w, page);   /* first: the same handler may leave for another page */
    char js_frag[ANC_MAX_FRAGMENT];
    const char *jf = js_same_doc_fragment(w, page);
    int js_frag_set = (jf != NULL && snprintf(js_frag, sizeof js_frag, "%s", jf) >= 0);
    int js_frag_replace = page->nav_replace;
    if (!js_frag_set && page->nav_url != NULL && page->nav_url[0] != '\0') {
        if (w->js_nav_depth < JS_NAV_MAX) {
            char target[LN_MAX_TARGET];
            snprintf(target, sizeof target, "%s", page->nav_url);
            w->js_nav_depth++;
            w->nav_rpolicy = page->nav_quiet ? RQM_RP_NO_REFERRER : RQM_RP_UNSET;
            if (gui_navigate(w, target) == BROWSER_OK) do_load_as(w, target, NAV_SCRIPT);
            w->nav_rpolicy = RQM_RP_UNSET;
            return 1;
        }
        browser_set_status(&w->bs, "Stopped a JavaScript redirect loop.", now_ms());
    }
    /* A lazy tick that found the document untouched carries no view: the laid-out document,
     * the hover state and the page title/text all stay exactly as they are. */
    if (!page->unchanged) {
        rd_doc *old = w->doc;
        set_doc(w, NULL);
        int had_hover = (w->hover_href != NULL);
        w->hover_href = NULL; /* aliased the doc we just freed; re-resolved below */
        w->hover_cursor = CSS_CUR_UNSET;
        rdp_caps eff = page_render_caps(w);
        rd_doc *doc = NULL;
        if (rd_build(page->view, eff, w->cur_top, &doc) == RD_OK) {
            set_doc(w, doc);
        }
        refresh_canvas_slots(w);
        refresh_inputs(w, old);
        if (old != NULL) rd_free(old);
        browser_set_page(&w->bs, page->title, page->text, 0);
        /* The pointer has not moved but what is under it may have: re-resolve now, or the
         * status strip keeps naming a link of the old document until the next motion (and
         * the next motion, finding "no link" twice, never repaints it away). */
        if (had_hover) {
            update_hover(w);
            if (w->hover_href == NULL) redraw(w);
        }
    }
    focus_follow_page(w, page->focus_node);
    fb_buffer_free(&w->live.console);
    w->live.console = page->console;
    fb_buffer_init(&page->console);
    /* Handlers may have (re)armed timers: schedule the next tick from the report. */
    schedule_js_tick(w, page->next_timer_ms);
    apply_history_ops(w, page);
    ws_apply_ops(w, page);
    /* window.scrollTo/scrollBy/scrollIntoView (spec/scroll_req.md), on the view just built. */
    if (w->live.tab_worker != NULL) (void)scroll_apply_request(w, &page->scroll, page->scroll_handles, 1);
    /* window.open on a user gesture (trusted host, noopener): each target in a new
     * tab. Last, because tab_new parks this tab and switches the window to the new
     * one -- the caller must not touch the (now background) document afterwards. */
    for (size_t i = 0; i < page->ndropped; ++i)   /* blocked popups: their proxies read closed */
        win_enqueue(w, WIN_ACT_EVENT, w->live.uid, TAB_WSE_WIN_CLOSED, page->open_dropped[i], NULL, 0);
    if (page->nopen > 0) {
        uint32_t opener = w->live.uid;
        char *by = strdup(w->cur_top != NULL ? w->cur_top : "about:blank");   /* the first one changes the page in front */
        for (size_t i = 0; by != NULL && i < page->nopen; ++i) popup_open(w, opener, page->open_urls[i], page->open_tokens[i], by);
        free(by);
        return 1;
    }
    if (page->hist_go != 0 && w->hist_depth < HIST_STEP_DEPTH_MAX) {
        w->hist_depth++;
        history_step(w, page->hist_go);
        w->hist_depth--;
        return 1;   /* history_step may have replaced the document */
    }
    /* location.hash= / href='#x' (spec/anchor.md 3b): a same-document fragment navigation,
     * after the view the handler produced. A hashchange listener that sets the hash again
     * re-enters here, bounded. */
    if (js_frag_set && w->js_frag_depth < FC_JS_FRAGMENT_DEPTH) {
        w->js_frag_depth++;
        navigate_fragment_ex(w, js_frag, js_frag_replace);
        w->js_frag_depth--;
    }
    return 0;
}

/* The control the current document paints for a node, or NULL: a handler may have rebuilt it. */
static const rd_block *control_of_node(const browser_window *w, int node, int type) {
    for (size_t i = 0; w->doc != NULL && i < rd_count(w->doc); ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind == RD_INPUT && (int)b->node_id == node && (type < 0 || (int)b->input_type == type)) return b;
    }
    return NULL;
}

static int form_has_password(const browser_window *w, int node) {
    const rd_block *b = control_of_node(w, node, -1);
    for (size_t i = 0; b != NULL && b->form_id >= 0 && i < rd_count(w->doc); ++i) {
        const rd_block *f = rd_at(w->doc, i);
        if (f->kind == RD_INPUT && f->form_id == b->form_id && f->input_type == PV_IN_PASSWORD) return 1;
    }
    return 0;
}

/* Starts the next queued event on the page's worker, unless it is busy. */
void input_pump(browser_window *w) {
    if (w->live.tab_worker == NULL) { iq_clear(&w->live.inputs); return; }
    if (w->live.inputs.n == 0 || tab_async_busy(w->live.tab_worker)) return;
    iq_item_free(&w->live.input_now);
    if (!iq_pop(&w->live.inputs, &w->live.input_now)) return;
    if (tab_input_async(w->live.tab_worker, &w->live.input_now) != TAB_OK)
        iq_item_free(&w->live.input_now);
}

/* Queues one event for the page; its default action waits for the page's verdict. */
void input_post(browser_window *w, iq_item *it) {
    if (!w->caps.js || w->live.tab_worker == NULL) { iq_item_free(it); return; }
    if (it->kind == IQ_CLICK || (it->kind == IQ_MOUSE && (strcmp(it->type, IQ_T_DOWN) == 0 || strcmp(it->type, IQ_T_UP) == 0))
        || (it->kind == IQ_EVENT && strcmp(it->type, "hostkey") == 0)) w->activation_ms = now_ms();
    (void)iq_push(&w->live.inputs, it);
    input_pump(w);
}

/* What the window does after the page saw the event (activation behavior). navigated: a handler
 * already left this document. Returns 1 when it did something the window must show. */
static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated) {
    if (it->kind == IQ_EVENT && strcmp(it->type, "hostkey") == 0) {
        w->live.js_edit_focus = (prevented == 2);
        w->live.key_wait_ms = (w->live.inputs.n != 0) ? now_ms() : 0;
        if (!prevented && !navigated && it->sym != 0) page_key_default(w, (xkb_keysym_t)it->sym);   /* repaints itself */
        return 0;
    }
    /* The page refused the edit the window already showed: its own text comes back. */
    if (it->kind == IQ_EVENT && prevented == 1 && it->value != NULL && strcmp(it->type, "hostedit") == 0
        && !iq_has_text(&w->live.inputs, it->node)) {
        for (size_t i = 0; i < w->input_count; ++i) {
            const rd_block *ib = w->inputs[i].blk;
            if (ib != NULL && (int)ib->node_id == it->node)
                {
                    size_t at = tf_cursor(&w->inputs[i].field);
                    (void)tf_set(&w->inputs[i].field, ib->value != NULL ? ib->value : "");
                    tf_to(&w->inputs[i].field, at, 0);
                }
        }
        return 1;
    }
    if (it->kind == IQ_MOUSE && it->button == 0 && prevented && strcmp(it->type, IQ_T_DOWN) == 0) textsel_cancel_press(w);
    if (it->kind == IQ_MOUSE && strcmp(it->type, "contextmenu") == 0) pagemenu_allowed(w, prevented || navigated);
    if (navigated || prevented == 1 || (prevented && it->submit_node < 0)) return 0;
    if (it->kind == IQ_EVENT && it->submit_node >= 0) {      /* Enter in a field (2: it took the key): implicit submission */
        submit_form(w, control_of_node(w, it->submit_node, -1));
        return 1;
    }
    if (it->kind == IQ_CLICK && it->href != NULL) {
        follow_link(w, it->href);
        return 1;
    }
    const rd_block *b = NULL;
    if (it->kind == IQ_CLICK && it->submit_node >= 0) b = control_of_node(w, it->submit_node, PV_IN_SUBMIT_BOX);
    else if (it->kind == IQ_SUBMIT) b = control_of_node(w, it->node, -1);
    if (b == NULL) return 0;
    if (it->kind == IQ_SUBMIT) submit_form_now(w, b);
    else submit_form(w, b);
    return 1;
}

/* Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md). Returns the
 * ms until that happens, or -1. */
int key_wait_step(browser_window *w, uint64_t now) {
    page_live *l = &w->live;
    if (l->key_wait_ms == 0) return -1;
    uint64_t due = l->key_wait_ms + FC_KEY_RESPONSE_MS;
    if (now < due) return (int)(due - now);
    l->key_wait_ms = 0;
    if (l->js_edit_focus) return -1;             /* the page is taking text: its key to answer */
    unsigned sym = l->input_now.sym;
    l->input_now.sym = 0;
    for (; sym != 0; sym = iq_take_key(&l->inputs)) page_key_default(w, (xkb_keysym_t)sym);
    return -1;
}

/* Completion of the tab's background job (a tick, geometry or an input event). The refreshed view is
 * applied exactly like a synchronous one; a geometry job has nothing to apply. A result
 * another worker call already discarded as stale is simply not there. */
void on_tab_async(browser_window *w) {
    if (w->live.tab_worker == NULL) return;
    tab_page tp;
    tab_status st = TAB_ERR_IO;
    int kind = 0;
    if (tab_async_finish(w->live.tab_worker, &tp, &st, &kind) != TAB_OK) return;
    iq_item it = w->live.input_now;
    if (kind == TAB_JOB_INPUT) memset(&w->live.input_now, 0, sizeof w->live.input_now);
    else memset(&it, 0, sizeof it);
    int repaint = 1;
    if (kind == TAB_JOB_INPUT && it.kind == IQ_SUBMIT) {
        /* The handlers' mutations travel with a tick: ask for one now. */
        if (w->live.js_ticks_left > 0) { w->live.js_tick_elapsed = 0; w->live.js_tick_due_ms = now_ms(); }
        int prevented = (st == TAB_OK) ? tp.default_prevented : 0;
        /* A page that died in its submit handler was going to send this itself: its password never
         * goes out through the form's own (often GET) action instead. */
        if (st != TAB_OK && form_has_password(w, it.node)) {
            prevented = 1;
            browser_set_status(&w->bs, "The page stopped responding: the form was not sent.", now_ms());
        }
        (void)input_default(w, &it, prevented, 0);
    } else if (kind != 0 && st == TAB_OK) {
        /* Nothing on screen moved when the document is untouched and the console (shown by
         * Freebug) did not grow; a navigation or a new tab repaints on its own path. */
        size_t lines_before = fb_buffer_count(&w->live.console);
        int same_doc = tp.unchanged, prevented = tp.default_prevented;
        size_t lines_after = fb_buffer_count(&tp.console);
        int handled = apply_click_result(w, &tp);
        if (same_doc && !handled && lines_after == lines_before) repaint = 0;
        if (kind == TAB_JOB_INPUT && input_default(w, &it, prevented, handled)) repaint = 1;
    } else if (kind == TAB_JOB_INPUT) {
        (void)input_default(w, &it, 0, 0);      /* the page could not answer: a dead page stays navigable */
    }
    tab_page_free(&tp);
    iq_item_free(&it);
    input_pump(w);
    if (repaint) redraw(w);
}

/* Collects a finished (or running) job before a call that would discard it. */
void settle_page(browser_window *w) {
    if (w->live.tab_worker != NULL && tab_async_busy(w->live.tab_worker)) on_tab_async(w);
}

/* Sends a click on the node under the cursor to the page. Its default action -- following the link,
 * or submitting through submit_node (a styled submit control, -1 = none) -- waits for the handlers. */
void dispatch_click(browser_window *w, double px, double py, int submit_node) {
    /* Check video click (play button / placeholder) before dispatching to the
     * worker, since video blocks have no text fragments for node_at_point. */
    /* Prevent re-entrant clicks while video is already playing: the feeder
     * thread writes to decoder pipes and the event loop reads frames. A
     * second video_play would kill the decoder and restart from scratch. */
    /* While playing, the painted video rect belongs to the browser's player bar
     * (spec/video_controls.md): it toggles or seeks and never reaches the page; a
     * click elsewhere is an ordinary page click. */
    if (w->video_active) {
        vcl_geom g;
        int has_bar = w->video_rect_ok
            && vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);
        if (has_bar) vcl_add_buttons(&g, 0, 1);
        double frac = 0.0;
        vcl_hit_kind k = w->video_rect_ok
            ? vcl_hit(has_bar ? &g : NULL, &w->video_rect, px, py, &frac) : VCL_HIT_NONE;
        if (k == VCL_HIT_TOGGLE) video_toggle_pause(w);
        else if (k == VCL_HIT_SEEK) video_seek_to(w, frac * w->video_total_s);
        else if (k == VCL_HIT_FULL) toggle_fullscreen(w, 1);
        if (k != VCL_HIT_NONE) {
            redraw(w);
            return;
        }
    }
    if (media_bar_press(w, px, py)) return;
    const char *video_host = NULL;
    const char *video_url = w->video_active ? NULL : video_at_point(w, px, py, &video_host);
    if (video_url != NULL) {
        /* video_play stops any previous playback (freeing its host) before starting, and does
         * not touch w->doc, so video_host is still a live alias here. */
        char *url = strdup(video_url);
        char *host = (video_host != NULL) ? strdup(video_host) : NULL;
        char in[URL_MAX_LEN + 1];
        const int framed = host != NULL && live_frame_view(w, host, NULL, in) != NULL;
        if (url != NULL && (host == NULL || framed)
            && video_play(w, url, framed ? in : w->cur_top, framed ? fh_frame_csp(w->live.frames, in) : w->cur_csp, framed) == 0) {
            w->video_host_href = host;
            host = NULL;
            if (w->video_host_href == NULL) { w->video_row_href = url; url = NULL; }
        }
        free(host);
        free(url);
        return;
    }

    dom_node_id nid = event_node_at(w, px, py);
    const char *href = link_at_point(w, px, py);
    if (!w->caps.js || w->live.tab_worker == NULL || nid == DOM_NODE_NONE) {
        if (href != NULL) { char *own = strdup(href); if (own != NULL) follow_link(w, own); free(own); }
        else if (submit_node >= 0) submit_form(w, control_of_node(w, submit_node, PV_IN_SUBMIT_BOX));
        return;
    }
    double ctop, ch;
    content_geometry(w, &ctop, &ch);
    iq_item it;
    iq_item_init(&it, IQ_CLICK, (int)nid);
    it.x = (int)lround(px);
    it.y = (int)lround(py - ctop);
    it.href = (href != NULL) ? strdup(href) : NULL;
    it.submit_node = submit_node;
    input_post(w, &it);
}

/* Returns the painted form control under (px, py), or NULL. Mirrors the layout and
 * scroll clamping of paint_structured so the hit matches what is on screen. The
 * returned block aliases the current rd_doc (not owned). */
/* The form control of layout L under (px, py), placed at (left, origin) with width content_w. */
const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp,
                                       double px, double py, double origin, double left,
                                       double content_w) {
    const ui_theme *th = &w->theme;
    for (size_t i = 0; i < Lp->nrow; ++i) {
        const rc_row *r = &Lp->rows[i];
        double ry = origin + r->top;
        if (py < ry || py > ry + r->height) continue;
        /* A control flowing INSIDE a line: its fragment's own rect. */
        for (size_t k = r->first; r->kind != RC_INPUT && k < r->first + r->count && k < Lp->nfrag; ++k) {
            const rc_frag *f = &Lp->frags[k];
            if (f->repl == NULL || f->repl->kind != RD_INPUT) continue;
            double fx = left + r->x_off + f->x;
            if (px >= fx && px <= fx + f->repl_w) return f->repl;
        }
        if (r->kind != RC_INPUT || r->blk == NULL) continue;
        const rd_block *b = r->blk;
        double rw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        double bw = (b->input_type == PV_IN_SUBMIT || b->input_type == PV_IN_BUTTON)
                    ? button_box_width(cr, th, b, rw)
                    : input_field_width(cr, w, b, rw);
        /* The row's own x offset: a control re-seated inside a box is there, not
         * at the page's left edge. */
        double bx = left + r->x_off;
        if (px >= bx && px <= bx + bw) return b;
    }
    return NULL;
}

const rd_block *input_at_point(browser_window *w, double px, double py) {
    if (w->doc == NULL || w->cairo_surface == NULL) return NULL;
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return NULL;
    double left = content_left(w);
    double content_w = content_width(w);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *Lp = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);
    double scroll = hit_scroll(w, Lp, content_h);
    double origin = content_top + page_gutter(w) - scroll;
    const rd_block *hit = input_in_layout(cr, w, Lp, px, py, origin, left, content_w);
    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    if (hit == NULL) {   /* the control's own padding and declared size take clicks too */
        dom_node_id nid = node_at_point(w, px, py);
        if (nid != DOM_NODE_NONE) hit = control_of_node(w, (int)nid, -1);
        if (hit != NULL && rd_input_invisible(hit->input_type)) hit = NULL;
    }
    return hit;
}

/* Submits a POST plan ASYNCHRONOUSLY (same model as do_load): the pre-fetch gates run
 * here, then the blocking POST goes to a worker thread and the result is rendered by
 * deliver_fetch_result. Goes through the SAME gates as a GET (host filter, exception,
 * allowlist, Tor/I2P realm route) and the SAME navigability fallbacks: a POST to a
 * .onion is routed through Tor instead of failing SF_ERR_NETWORK, and never reaches
 * the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len,
                           const char *content_type, nav_cause why) {
    w->net_gen++;        /* new navigation: supersede any in-flight fetch */
    nav_supersede(w);
    w->menu_open = 0;

    sf_config cfg;
    fetch_prep pr;
    if (!prepare_fetch(w, url, &cfg, &pr)) {
        clear_doc(w);
        w->scroll = 0.0; w->focused_input = -1; w->loading = 0;
        set_cache(w, NULL, 0, NULL);
        browser_set_page(&w->bs, NULL, pr.err, 1);
        return;
    }

    w->nav_why = why;
    int launched = fetch_launch(w, url, &cfg, pr.allowlisted, 1, body, body_len, content_type);
    w->nav_why = NAV_TYPED;
    if (!launched) {
        clear_doc(w);
        w->scroll = 0.0; w->loading = 0;
        set_cache(w, NULL, 0, NULL);
        browser_set_page(&w->bs, NULL, "Could not start the POST (out of resources).", 1);
        return;
    }
    show_busy(w); /* spinner on; the form page stays visible until the response lands */
}
