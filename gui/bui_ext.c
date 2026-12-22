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
    if (!w->profile_rw || id == NULL || i >= 64) { w->xp_off |= (uint64_t)1 << (i & 63); return; }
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
    if (w->xapi == NULL || due == 0) return -1;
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
    if (w->xmr == NULL) { xa_free(w->xapi); w->xapi = NULL; return; }
    w->xhosts = xh_group_start(w->webext, 0);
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
    xh_group_free(w->xhosts);
    w->xhosts = NULL;
    free(w->xmr);
    w->xmr = NULL;
    xa_free(w->xapi);
    w->xapi = NULL;
}

/* scripting.executeScript / insertCSS: the files come from the extension's own package, read by
 * the parent; the code goes to each target window, where only ext's content-script channel can
 * take it (a window ext does not inject into has none, and drops it). */
static void inject(browser_window *w, uint16_t ext, const xa_result *f) {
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
    size_t ml = 0;
    char *m = (ok && text != NULL) ? xa_inject_message(f->inject_css, text, n, &ml) : NULL;
    if (m == NULL) fprintf(stderr, "freedom: extension %u: injection not delivered (unreadable file or too large)\n", (unsigned)ext);
    for (size_t i = 0; m != NULL && i < f->n_targets; ++i)
        win_enqueue(w, WIN_ACT_EVENT, f->targets[i], TAB_WSE_EXT_MSG, ext, m, ml);
    free(m);
    free(text);
}

/* The window's tabs as tabs.query sees them (spec/ext_background.md 4b). */
static void tabs_to_api(browser_window *w) {
    xa_tab t[UI_MAX_TABS];
    size_t n = 0;
    for (int i = 0; i < w->tab_count && n < UI_MAX_TABS; ++i) {
        const browser_state *bs = i == w->active_tab ? &w->bs : &w->tab_slots[i].bs;
        uint32_t uid = i == w->active_tab ? w->live.uid : w->tab_slots[i].live.uid;
        const char *u = browser_current_url(bs);
        t[n++] = (xa_tab){ uid, i, i == w->active_tab, u ? u : "", bs->page_title ? bs->page_title : "" };
    }
    (void)xa_set_tabs(w->xapi, t, n);
}

/* "a\t<n>\t[\"tabs.…": the call reads the tab list. */
static int is_tabs_call(const char *d, size_t len) {
    size_t i = 2;
    if (len < 4 || d[0] != 'a' || d[1] != '\t') return 0;
    while (i < len && d[i] != '\t') ++i;
    return len - i > 8 && memcmp(d + i + 1, "[\"tabs.", 7) == 0;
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
            r = snprintf(url, sizeof url, "moz-extension://%s/%s", own, path);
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
    case XA_TAB_NAVIGATE: win_enqueue(w, WIN_ACT_NAV, f->tab_id, 0, 0, url, ul); break;
    case XA_TAB_REMOVE: win_enqueue(w, WIN_ACT_CLOSE, f->tab_id, 0, 0, NULL, 0); break;
    case XA_TAB_CREATE: case XA_TAB_OPTIONS: win_enqueue(w, WIN_ACT_NEWTAB, 0, 0, 0, ul ? url : NULL, ul); break;
    default: break;
    }
}

/* An API call ("a\t...") from a window or background of ext: run it and answer the asker only.
 * Returns 1 when d was a call (answered or dropped). */
static int api_call(browser_window *w, uint16_t ext, uint32_t uid, int to_bg, const char *d, size_t len) {
    char *rep = NULL;
    size_t rl = 0;
    xa_result f;
    if (is_tabs_call(d, len)) tabs_to_api(w);
    if (xa_wire(w->xapi, ext, d, len, &rep, &rl, &f) == 0) return 0;
    if ((f.scripts_changed || f.rulesets_changed) && wxs_apply_api(w->webext, w->xapi, ext, &f) != 0)
        fprintf(stderr, "freedom: extension %u: registered scripts or network rules not applied\n", (unsigned)ext);
    if (f.n_targets > 0) inject(w, ext, &f);   /* before the answer: the asker may wait on it */
    if (f.changes != NULL) broadcast_changes(w, ext, &f);
    if (f.changes != NULL && !f.changes_bg_only && ext < 64) w->xp_dirty |= (uint64_t)1 << ext;
    if (f.tab_op != XA_TAB_NONE) tab_action(w, ext, &f);
    if (rep != NULL) {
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
        if (getenv("FREEDOM_TRACE_PTR") != NULL) fprintf(stderr, "xmsg uid=%u ext=%d %.*s\n", uid, op->id, (int)(op->len > 200 ? 200 : op->len), op->data);   /* TEMP-DEBUG */
        /* the parent's own test: ext injects into this window's URL, or it cannot speak here */
        if (!wxs_ext_applies(w->webext, (size_t)op->id, url, frame_id != 0)) continue;
        if (api_call(w, (uint16_t)op->id, uid, 0, op->data, op->len)) continue;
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
                size_t k = xm_bg_gone(w->xmr, out[i].ext, g, XM_MAX_GONE);
                notices(w, g, k);
                continue;
            }
            xm_delivery d;
            if (api_call(w, out[i].ext, 0, 1, out[i].data, out[i].len)) { free(out[i].data); continue; }
            if (w->xmr != NULL && xm_from_bg(w->xmr, out[i].ext, out[i].data, out[i].len, &d)) deliver(w, &d);
            free(out[i].data);
        }
        if (n < sizeof out / sizeof out[0]) break;
    }
}

void ext_grant_active(browser_window *w, size_t ext) {
    if (w->xapi == NULL || ext > 0xffff) return;
    tabs_to_api(w);
    if (xa_grant_active_tab(w->xapi, (uint16_t)ext, w->live.uid) != 0)
        fprintf(stderr, "freedom: extension %zu: activeTab not granted\n", ext);
}

void ext_window_gone(browser_window *w, uint32_t uid) {
    if (w->xmr == NULL || uid == 0) return;
    xm_req g[XM_MAX_GONE];
    size_t k = xm_gone(w->xmr, uid, g, XM_MAX_GONE);
    notices(w, g, k);
}
