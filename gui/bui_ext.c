/*
 * bui_ext -- the window's side of WebExtension backgrounds (spec/ext_background.md): starts them,
 * routes runtime messages between page workers and backgrounds through the pure router (ext_msg),
 * and fails the requests of whatever goes away. Only moves bytes; every decision is xm_'s.
 */
#include "bui_shared.h"
#include "ext_persist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

/* storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b). A file that does
 * not open or restore is left alone and never written over this session. */
static void storage_restore(browser_window *w, size_t i) {
    const char *id = wxs_ext_id(w->webext, i);
    if (!w->profile.ready || !w->profile_rw || id == NULL || i >= 64) { w->xp_off |= (uint64_t)1 << (i & 63); return; }
    uint8_t *img = NULL;
    size_t n = 0;
    xp_status st = xp_load(w->profile.dir, w->profile.key, id, &img, &n);
    if (st == XP_OK && xa_storage_restore(w->xapi, (uint16_t)i, img, n) != 0) st = XP_ERR_AUTH;
    if (st != XP_OK && st != XP_ABSENT) {
        w->xp_off |= (uint64_t)1 << i;
        fprintf(stderr, "freedom: extension '%s': stored data unreadable, kept in memory only\n", id);
    }
    if (img != NULL) xp_free(img, n);
}

int ext_storage_flush(browser_window *w, uint64_t now, int force) {
    uint64_t due = w->xp_dirty & ~w->xp_off;
    if (w->xapi == NULL || due == 0 || !w->profile.ready) return -1;     /* locked: unlocking saves it */
    if (!force && now - w->xp_last_ms < FC_EXT_STORAGE_SAVE_MS) return (int)(FC_EXT_STORAGE_SAVE_MS - (now - w->xp_last_ms));
    for (size_t i = 0; i < 64; ++i) {
        if (!((due >> i) & 1u)) continue;
        size_t n = 0;
        uint8_t *img = xa_storage_dump(w->xapi, (uint16_t)i, &n);
        const char *id = wxs_ext_id(w->webext, i);
        if (img == NULL || id == NULL || xp_save(w->profile.dir, w->profile.key, id, img, n) != XP_OK)
            fprintf(stderr, "freedom: extension %zu: storage not saved\n", i);
        free(img);
    }
    w->xp_dirty = 0;
    w->xp_last_ms = now;
    return -1;
}

void ext_bg_start(browser_window *w) {
    size_t n = wxs_count(w->webext);
    if (n == 0) return;
    w->xapi = xa_new();
    for (size_t i = 0; w->xapi != NULL && i < n && i < XA_MAX_EXTS; ++i) {
        size_t ml = 0;
        const char *mj = wxs_manifest_json(w->webext, i, &ml);
        if (mj != NULL && xa_add_ext(w->xapi, (uint16_t)i, mj, ml) == 0) storage_restore(w, i);
    }
    w->xmr = (xm_router *)calloc(1, sizeof *w->xmr);
    w->xinj = xj_new();
    if (w->xmr == NULL) { xa_free(w->xapi); w->xapi = NULL; return; }
    w->xhosts = xh_group_start(w->webext, &(xh_net){ gui_ext_fetch, w }, getenv("FREEDOM_EXT_VERBOSE") != NULL);
    ext_gate_set(w->xhosts);
}

/* Applies what is installed now without a restart (spec/ext_install.md): the background
 * workers stop (their storage is saved), a fresh store is read and they start again over it.
 * The old store is retired, never freed here: a load thread or a frame may still hold it. */
int ext_reload(browser_window *w) {
    hcf_dirs wd;
    hcf_search_dirs_from_env(&wd);
    wxs_store *fresh = wxs_load_dirs(&wd);
    if (w->webext != NULL) {
        wxs_store **r = (wxs_store **)realloc(w->webext_retired, (w->n_webext_retired + 1) * sizeof *r);
        if (r == NULL) { wxs_free(fresh); return -1; }
        w->webext_retired = r;
    }
    ext_bg_stop(w);
    if (w->webext != NULL) w->webext_retired[w->n_webext_retired++] = w->webext;
    w->webext = fresh;
    if (w->live.frames != NULL) fh_set_extensions(w->live.frames, fresh);
    ext_bg_start(w);
    return 0;
}

void ext_bg_stop(browser_window *w) {
    (void)ext_storage_flush(w, 0, 1);
    ext_gate_set(NULL);
    ext_icons_free(w);
    xh_group_free(w->xhosts);
    w->xhosts = NULL;
    free(w->xmr);
    w->xmr = NULL;
    xj_free(w->xinj);
    w->xinj = NULL;
    xa_free(w->xapi);
    w->xapi = NULL;
}

static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len);

/* A finished executeScript goes back to whoever asked. */
static void inject_answer(browser_window *w, xj_done *d) {
    if (d->data != NULL) {
        trace("injection result", d->ext, d->caller, d->data, d->len);
        if (d->caller == XJ_BG) (void)xh_group_post(w->xhosts, d->ext, d->data, d->len);
        else win_enqueue(w, WIN_ACT_EVENT, d->caller, TAB_WSE_EXT_MSG, d->ext, d->data, d->len);
    }
    xj_done_free(d);
}

/* Window uid will not answer injection id (0: any). */
static void inject_gone(browser_window *w, uint32_t uid, uint64_t id) {
    xj_done d[XJ_MAX_OPEN];
    size_t n = xj_gone(w->xinj, uid, id, d, XJ_MAX_OPEN);
    for (size_t i = 0; i < n; ++i) inject_answer(w, &d[i]);
}

/* scripting.executeScript / insertCSS: the files come from the extension's own package, read by
 * the parent; the code goes to each target window, where only ext's content-script channel can
 * take it (a window ext does not inject into has none, and drops it). */
static int inject(browser_window *w, uint16_t ext, uint32_t caller, const xa_result *f) {
    size_t cap = 0, n = 0;
    char *text = NULL;
    int ok = 1;
    for (size_t i = 0; ok && i <= f->n_files; ++i) {
        size_t l = 0;
        char *part = i < f->n_files ? wxs_read(w->webext, ext, f->files[i], &l) : NULL;
        const char *src = i < f->n_files ? part : f->code;
        if (i == f->n_files) l = f->code_len;
        if (src == NULL) { ok = i == f->n_files; free(part); continue; }
        if (l > XA_MAX_INJECT || n + l + 3 > XA_MAX_INJECT) { ok = 0; free(part); break; }
        if (n + l + 3 > cap) {
            size_t nc = (n + l + 3) * 2;
            char *g = (char *)realloc(text, nc);
            if (g == NULL) { ok = 0; free(part); break; }
            text = g;
            cap = nc;
        }
        memcpy(text + n, src, l);
        n += l;
        memcpy(text + n, f->inject_css ? "\n" : "\n;\n", f->inject_css ? 1 : 3);
        n += f->inject_css ? 1 : 3;
        free(part);
    }
    size_t ml = 0, tl = 0;
    const char *meta = wxs_meta(w->webext, ext, &tl);
    uint64_t id = 0;
    if (ok && text != NULL && !f->inject_css)
        id = xj_open(w->xinj, caller, ext, f->call, f->targets, f->frames, f->n_targets);
    char *m = (ok && text != NULL && (f->inject_css || id != 0)) ? xa_inject_message(f, id, text, n, meta, tl, &ml) : NULL;
    if (m == NULL) fprintf(stderr, "freedom: extension %u: injection not delivered (unreadable file, too large or too many)\n", (unsigned)ext);
    for (size_t i = 0; i < f->n_targets; ++i) {
        if (m != NULL) win_enqueue(w, WIN_ACT_EVENT, f->targets[i], TAB_WSE_EXT_MSG, ext, m, ml);
        else if (id != 0) inject_gone(w, f->targets[i], id);
    }
    free(m);
    free(text);
    return m != NULL || id != 0;
}

/* Delivery (win_drain): the tab may have navigated since the call was checked. 1: the message is
 * an injection that may not reach this document any more, and its caller has been told. */
int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len) {
    if (d == NULL || len < 3 || d[0] != 'i' || d[1] != '\t') return 0;
    ext_tabs_sync(w);
    if (ext >= 0 && ext <= 0xffff && xa_may_inject(w->xapi, (uint16_t)ext, uid)) return 0;
    ext_inject_lost(w, uid, d, len);
    return 1;
}

/* The window could not take injection message d: nobody will answer it. */
void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len) {
    uint64_t id = 0;
    if (d == NULL || len < 3 || d[0] != 'i' || d[1] != '\t') return;
    for (size_t i = 2; i < len && i < 18 && d[i] >= '0' && d[i] <= '9'; ++i) id = id * 10u + (uint64_t)(d[i] - '0');
    if (id != 0) inject_gone(w, uid, id);
}

/* FREEDOM_TRACE_EXT=1: every message the parent moves for an extension, cut to 300 bytes. */
static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len) {
    if (getenv("FREEDOM_TRACE_EXT") == NULL || d == NULL) return;
    fprintf(stderr, "ext %u %s %u [%zu] %.*s\n", ext, what, (unsigned)uid, len, (int)(len > 300 ? 300 : len), d);
}

/* One wire message to every page of ext's own that is open: tabs and its popup. */
static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len) {
    const char *own = wxs_ext_id(w->webext, ext);
    char id[256], path[1024];
    for (int i = 0; own != NULL && i < w->tab_count; ++i) {
        const page_live *lv = i == w->active_tab ? &w->live : &w->tab_slots[i].live;
        const char *top = i == w->active_tab ? w->cur_top : w->tab_slots[i].cur_top;
        if (lv->uid != 0 && top != NULL && wx_ext_url(top, id, sizeof id, path, sizeof path) == 0 && strcmp(id, own) == 0)
            win_enqueue(w, WIN_ACT_EVENT, lv->uid, TAB_WSE_EXT_MSG, ext, m, len);
    }
    uint32_t pop = ext_panel_uid(w, ext);
    if (pop != 0) win_enqueue(w, WIN_ACT_EVENT, pop, TAB_WSE_EXT_MSG, ext, m, len);
}

/* The window's tabs as the extensions see them, and what changed since the last look as events
 * (spec/ext_background.md 4b, 4c). Runs every turn of the loop and before a call that reads tabs. */
void ext_tabs_sync(browser_window *w) {
    if (w->xapi == NULL) return;
    xa_tab t[UI_MAX_TABS];
    xa_frame fr[XA_MAX_FRAMES];
    size_t n = 0, nf = 0;
    for (int i = 0; i < w->tab_count && n < UI_MAX_TABS; ++i) {
        const tab_ctx *c = i == w->active_tab ? NULL : &w->tab_slots[i];
        const browser_state *bs = c ? &c->bs : &w->bs;
        const page_live *lv = c ? &c->live : &w->live;
        const char *top = c ? c->cur_top : w->cur_top, *u = browser_current_url(bs);
        int loading = c ? c->loading || c->ready != NULL : w->loading;
        uint32_t ids[FBK_MAX_FRAMES];
        size_t k = fh_window_uids(lv->frames, ids, FBK_MAX_FRAMES), from = nf;
        for (size_t j = 0; j < k && nf < XA_MAX_FRAMES; ++j) {
            const char *fu = fh_window_url(lv->frames, ids[j]);
            fr[nf++] = (xa_frame){ ids[j], fu ? fu : "" };
        }
        if (u == NULL) u = "about:blank";
        t[n++] = (xa_tab){ .id = lv->uid, .index = i, .active = c == NULL, .url = loading && top != NULL ? top : u,
                           .title = bs->page_title ? bs->page_title : "", .loading = loading, .pending = loading ? u : NULL,
                           .doc = lv->doc_gen, .frames = &fr[from], .nframes = nf - from };
    }
    if (xa_set_tabs(w->xapi, t, n) != 1) return;
    for (size_t e = 0; e < wxs_count(w->webext) && e < XA_MAX_EXTS; ++e) {
        size_t l = 0;
        char *m = xa_tab_events(w->xapi, (uint16_t)e, &l);
        if (m == NULL) continue;
        trace("events", (unsigned)e, 0, m, l);
        (void)xh_group_post(w->xhosts, (uint16_t)e, m, l);
        post_own_pages(w, (uint16_t)e, m, l);
        free(m);
    }
}

void ext_action_clicked(browser_window *w, size_t ext) {
    if (w->xapi == NULL || ext > 0xffff) return;
    ext_grant_active(w, ext);
    size_t l = 0;
    char *m = xa_action_clicked(w->xapi, (uint16_t)ext, w->live.uid, &l);
    if (m != NULL) (void)xh_group_post(w->xhosts, (uint16_t)ext, m, l);
    free(m);
}

void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c) {
    if (w->xapi == NULL || ext > 0xffff) return;
    ext_tabs_sync(w);
    ext_grant_active(w, ext);
    size_t l = 0;
    int kept = 0;
    char *m = xa_menu_clicked(w->xapi, (uint16_t)ext, id, c, w->live.uid, &kept, &l);
    if (m != NULL) (void)xh_group_post(w->xhosts, (uint16_t)ext, m, l);
    if (m != NULL && kept && ext < 64) w->xp_dirty |= (uint64_t)1 << ext;
    free(m);
}

/* "a\t<n>\t[\"tabs.…": the call reads the tab list. */
static int is_tabs_call(const char *d, size_t len) {
    size_t i = 2;
    if (len < 4 || d[0] != 'a' || d[1] != '\t') return 0;
    while (i < len && d[i] != '\t') ++i;
    return len - i > 9 && (memcmp(d + i + 1, "[\"tabs.", 7) == 0 || memcmp(d + i + 1, "[\"webNav", 8) == 0
                             || memcmp(d + i + 1, "[\"script", 8) == 0 || memcmp(d + i + 1, "[\"action", 8) == 0);
}

/* storage.onChanged to every context of ext: its background and, unless the area is session,
 * every tab and every frame of it (a window where ext does not inject has no channel and drops it). */
static void broadcast_changes(browser_window *w, uint16_t ext, const xa_result *f) {
    (void)xh_group_post(w->xhosts, ext, f->changes, f->changes_len);
    if (f->changes_bg_only) return;
    for (int i = 0; i < w->tab_count; ++i) {
        const page_live *lv = i == w->active_tab ? &w->live : &w->tab_slots[i].live;
        if (lv->uid != 0) win_enqueue(w, WIN_ACT_EVENT, lv->uid, TAB_WSE_EXT_MSG, ext, f->changes, f->changes_len);
        uint32_t fr[FBK_MAX_FRAMES];
        size_t nf = fh_window_uids(lv->frames, fr, FBK_MAX_FRAMES);
        for (size_t j = 0; j < nf; ++j) win_enqueue(w, WIN_ACT_EVENT, fr[j], TAB_WSE_EXT_MSG, ext, f->changes, f->changes_len);
    }
}

/* tabs.reload/update/create/remove, runtime.openOptionsPage (spec/ext_pages.md 8): queued for the
 * loop, never run inside the page operation that asked. An extension URL must be ext's own; a
 * package path becomes one. The tab's id was checked against the window's tabs by ext_api. */
static void tab_action(browser_window *w, uint16_t ext, const xa_result *f) {
    const char *own = wxs_ext_id(w->webext, ext);
    const char *u = f->tab_op == XA_TAB_OPTIONS ? wxs_options(w->webext, ext) : f->tab_url;
    char url[2048];
    url[0] = '\0';
    if (u != NULL && own != NULL) {
        char id[256], path[1024];
        int ext_url = strncasecmp(u, "moz-extension://", 16) == 0 || strncasecmp(u, "chrome-extension://", 19) == 0;
        int r;
        if (ext_url) {
            if (wx_ext_url(u, id, sizeof id, path, sizeof path) != 0 || strcmp(id, own) != 0) {
                fprintf(stderr, "freedom: extension %u: not its own page, not opened\n", (unsigned)ext);
                return;
            }
            r = wx_ext_canonical(u, url, sizeof url);
        } else if (f->tab_op == XA_TAB_OPTIONS || (strncasecmp(u, "https://", 8) != 0 && strncasecmp(u, "http://", 7) != 0)) {
            r = snprintf(url, sizeof url, "moz-extension://%s/%s", own, u);   /* a package path */
        } else {
            r = snprintf(url, sizeof url, "%s", u);
        }
        if (r < 0 || (size_t)r >= sizeof url) return;
    } else if (u != NULL || f->tab_op == XA_TAB_OPTIONS) {
        return;
    }
    size_t ul = strlen(url);
    switch (f->tab_op) {
    case XA_TAB_RELOAD: win_enqueue(w, WIN_ACT_RELOAD, f->tab_id, 0, 0, NULL, 0); break;
    case XA_TAB_NAVIGATE:
        win_enqueue(w, WIN_ACT_NAV, f->tab_id, WIN_NAV_BROWSER, 0, url, ul);
        if (f->tab_front) win_enqueue(w, WIN_ACT_FOCUS, f->tab_id, 0, 0, NULL, 0);
        break;
    case XA_TAB_FOCUS: win_enqueue(w, WIN_ACT_FOCUS, f->tab_id, 0, 0, NULL, 0); break;
    case XA_TAB_BACK: case XA_TAB_FORWARD:
        win_enqueue(w, WIN_ACT_HISTORY, f->tab_id, 0, f->tab_op == XA_TAB_BACK ? -1 : 1, NULL, 0);
        break;
    case XA_TAB_REMOVE: win_enqueue(w, WIN_ACT_CLOSE, f->tab_id, 0, 0, NULL, 0); break;
    case XA_TAB_CREATE:
        win_enqueue(w, WIN_ACT_NEWTAB, f->tab_id, 0, !f->tab_front, ul ? url : NULL, ul);
        if (f->tab_id > w->next_tab_uid) w->next_tab_uid = f->tab_id;
        break;
    case XA_TAB_OPTIONS: win_enqueue(w, WIN_ACT_NEWTAB, 0, 0, 0, ul ? url : NULL, ul); break;
    default: break;
    }
}

/* An API call ("a\t...") from a window or background of ext: run it and answer the asker only.
 * Returns 1 when d was a call (answered or dropped). */
static int api_call(browser_window *w, uint16_t ext, uint32_t uid, int to_bg, const char *d, size_t len) {
    char *rep = NULL;
    size_t rl = 0;
    xa_result f;
    if (is_tabs_call(d, len)) {
        ext_tabs_sync(w);
        xa_set_next_tab(w->xapi, w->next_tab_uid + 1u);
    }
    if (to_bg) xa_set_caller(w->xapi, XA_CALLER_BG);
    int is_call = xa_wire(w->xapi, ext, d, len, &rep, &rl, &f);
    if (to_bg) xa_set_caller(w->xapi, 0);
    if (is_call == 0) return 0;
    if ((f.scripts_changed || f.rulesets_changed) && wxs_apply_api(w->webext, w->xapi, ext, &f) != 0)
        fprintf(stderr, "freedom: extension %u: registered scripts or network rules not applied\n", (unsigned)ext);
    if (f.n_targets > 0) {   /* before the answer: the asker may wait on it */
        int sent = inject(w, ext, to_bg ? XJ_BG : uid, &f);
        if (!f.inject_css && rep != NULL) {   /* executeScript: answered by the windows, or refused here */
            free(rep);
            rep = sent ? NULL : (char *)malloc(96);
            if (rep != NULL) rl = (size_t)snprintf(rep, 96, "B\t%llu\t\"scripting: the script could not be loaded\"", (unsigned long long)f.call);
        }
    }
    if (f.changes != NULL) broadcast_changes(w, ext, &f);
    if (((f.changes != NULL && !f.changes_bg_only) || f.persist) && ext < 64) w->xp_dirty |= (uint64_t)1 << ext;
    if (f.action_changed) redraw(w);
    if (f.tab_op != XA_TAB_NONE) tab_action(w, ext, &f);
    if (f.notice != NULL) {   /* always under the extension's own name: never mistaken for the browser */
        char line[256];
        const char *nm = wxs_name(w->webext, ext);
        (void)snprintf(line, sizeof line, "%s: %s", nm ? nm : "Extension", f.notice);
        browser_set_status(&w->bs, line, now_ms());
        redraw(w);
    }
    if (rep != NULL) {
        trace(to_bg ? "answer to background" : "answer to window", ext, uid, rep, rl);
        if (to_bg) (void)xh_group_post(w->xhosts, ext, rep, rl);
        else win_enqueue(w, WIN_ACT_EVENT, uid, TAB_WSE_EXT_MSG, ext, rep, rl);
    }
    free(rep);
    xa_result_free(&f);
    return 1;
}

static void notices(browser_window *w, const xm_req *g, size_t n);

/* Hands one delivery to its end: a window through the cross-window queue (it may be parked or a
 * frame), a background through its host. A background that cannot take it is gone. */
static void deliver(browser_window *w, xm_delivery *d) {
    trace(d->to_bg ? "to background" : "to window", d->ext, d->uid, d->data, d->len);
    if (d->to_bg) {
        if (xh_group_post(w->xhosts, d->ext, d->data, d->len) != 0) {
            xm_req g[XM_MAX_GONE];
            size_t k = xm_bg_gone(w->xmr, d->ext, g, XM_MAX_GONE);
            notices(w, g, k);
        }
    } else if (d->uid != 0) {
        win_enqueue(w, WIN_ACT_EVENT, d->uid, TAB_WSE_EXT_MSG, d->ext, d->data, d->len);
    }
    xm_delivery_free(d);
}

static void notices(browser_window *w, const xm_req *g, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        xm_delivery d;
        if (xm_notice(&g[i], &d)) deliver(w, &d);
    }
}

void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
                    const char *tab_url, int frame_id, const tab_page *page) {
    if (w->xmr == NULL || page == NULL || uid == 0) return;
    xm_sender s = { uid, tab_uid, url, tab_url, frame_id };
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        xm_delivery d;
        if (op->kind != TAB_WS_EXT_MSG || op->id < 0 || op->id > 0xffff) continue;
        trace("from window", (unsigned)op->id, uid, op->data, op->len);
        uint64_t id;
        const char *body;
        size_t bl;
        if (xj_parse(op->data, op->len, &id, &body, &bl)) {   /* only a window it was sent to can answer */
            xj_done done;
            if (xj_answer(w->xinj, id, uid, (uint16_t)op->id, body, bl, &done) == 1) inject_answer(w, &done);
            continue;
        }
        /* the parent's own test: ext injects into this window's URL, or it cannot speak here */
        if (!op->injected && !wxs_ext_applies(w->webext, (size_t)op->id, url, frame_id != 0)) continue;
        xa_set_caller(w->xapi, tab_uid);
        int api = api_call(w, (uint16_t)op->id, uid, 0, op->data, op->len);
        xa_set_caller(w->xapi, 0);
        if (api) continue;
        if (xm_from_window(w->xmr, &s, (uint16_t)op->id, op->data, op->len, &d)) deliver(w, &d);
    }
}

void ext_from_bg(browser_window *w) {
    xh_out out[64];
    size_t n;
    while ((n = xh_group_take(w->xhosts, out, sizeof out / sizeof out[0])) > 0) {
        for (size_t i = 0; i < n; ++i) {
            if (out[i].data == NULL) {
                xm_req g[XM_MAX_GONE];
                xj_bg_gone(w->xinj, out[i].ext);
                size_t k = xm_bg_gone(w->xmr, out[i].ext, g, XM_MAX_GONE);
                notices(w, g, k);
                continue;
            }
            xm_delivery d;
            trace("from background", out[i].ext, 0, out[i].data, out[i].len);
            if (api_call(w, out[i].ext, 0, 1, out[i].data, out[i].len)) { free(out[i].data); continue; }
            if (w->xmr != NULL && xm_from_bg(w->xmr, out[i].ext, out[i].data, out[i].len, &d)) deliver(w, &d);
            free(out[i].data);
        }
        if (n < sizeof out / sizeof out[0]) break;
    }
}

void ext_grant_active(browser_window *w, size_t ext) {
    if (w->xapi == NULL || ext > 0xffff) return;
    ext_tabs_sync(w);
    if (xa_grant_active_tab(w->xapi, (uint16_t)ext, w->live.uid) != 0)
        fprintf(stderr, "freedom: extension %zu: activeTab not granted\n", ext);
}

void ext_window_gone(browser_window *w, uint32_t uid) {
    if (w->xmr == NULL || uid == 0) return;
    inject_gone(w, uid, 0);
    xm_req g[XM_MAX_GONE];
    size_t k = xm_gone(w->xmr, uid, g, XM_MAX_GONE);
    notices(w, g, k);
}
