/* Fullscreen: the user's own (F11), the playing video's (Alt+Enter) and a page's request (spec/fullscreen.md). */
#include "bui_shared.h"

#include <stdio.h>
#include <string.h>

enum { FS_REVEAL_PX = 2,         /* the pointer against the top edge brings the chrome back */
       FS_HOST_SHOWN = 48,
       FS_SETTLE_MS = 1000,      /* a compositor that never answers */
       FS_POLL_MS = 15,
       VIEW_SETTLE_MS = 60 };

int chrome_hidden(const browser_window *w) {
    if (!w->fullscreen) return 0;
    if (w->fs_page_uid != 0) return 1;
    return !(w->fs_reveal || w->url_bar_focused || w->menu_open || w->site_panel_open || star_shown(w));
}

static void set_fullscreen(browser_window *w, int on) {
    if (w->xdg_toplevel == NULL || w->fullscreen == on) return;
    if (on) {
        w->fs_back_w = w->width;
        w->fs_back_h = w->height;
        xdg_toplevel_set_fullscreen(w->xdg_toplevel, NULL);
    } else {
        xdg_toplevel_unset_fullscreen(w->xdg_toplevel);
    }
    w->fullscreen = on;
    w->fs_seen = w->fs_reveal = 0;
    if (!on) w->fs_video = 0;
}

static void answer_page(browser_window *w, int ok) {
    const int id = w->fs_answer;
    w->fs_answer = 0;
    if (id > 0) win_enqueue(w, WIN_ACT_EVENT, w->fs_page_uid, TAB_WSE_FULLSCREEN, id, ok ? "1" : "0", 1);
}

/* The page's fullscreen ends: the window goes back to what the user had, and the page is told. */
static void page_leaves(browser_window *w) {
    const uint32_t uid = w->fs_page_uid;
    if (uid == 0) return;
    w->fs_page_uid = 0;
    w->fs_answer = 0;
    if (!w->fs_user) set_fullscreen(w, 0);
    win_enqueue(w, WIN_ACT_EVENT, uid, TAB_WSE_FULLSCREEN, 0, "0", 1);
    redraw(w);
}

void toggle_fullscreen(browser_window *w, int video) {
    if (w == NULL || w->xdg_toplevel == NULL) return;
    if (w->fs_page_uid != 0) { w->fs_user = 0; page_leaves(w); return; }
    set_fullscreen(w, !w->fullscreen);
    w->fs_user = w->fullscreen;
    w->fs_video = w->fullscreen && video;
    redraw(w);
}

int fullscreen_escape(browser_window *w) {
    if (w->fs_page_uid != 0) { page_leaves(w); return 1; }
    if (w->fullscreen && w->fs_video) { toggle_fullscreen(w, 0); return 1; }
    return 0;
}

void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page) {
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        if (op->kind != TAB_WS_FULLSCREEN || op->len != 1) continue;
        if (op->data[0] == '0') { if (uid == w->fs_page_uid) page_leaves(w); continue; }
        int ok = op->id > 0 && uid == w->live.uid && w->xdg_toplevel != NULL
                 && w->activation_ms != 0 && now_ms() - w->activation_ms <= UI_ACTIVATION_MS;
        if (ok) {
            w->activation_ms = 0;                               /* one press, one request */
            set_fullscreen(w, 1);
            if (w->fs_page_uid == 0) w->fs_answer = 0;
            w->fs_page_uid = uid;
            w->fs_page_doc = w->live.doc_gen;
            char host[256], msg[320];
            if (rp_host_of(url, host, sizeof host) != 0) (void)snprintf(host, sizeof host, "This page");
            const size_t hl = strlen(host);                     /* the end of a long host is what says whose it is */
            (void)snprintf(msg, sizeof msg, "%s%s is now full screen. Press Esc to leave.", hl > FS_HOST_SHOWN ? "..." : "",
                           hl > FS_HOST_SHOWN ? host + hl - FS_HOST_SHOWN : host);
            browser_set_status(&w->bs, msg, now_ms());
            redraw(w);
        }
        if (!ok) { win_enqueue(w, WIN_ACT_EVENT, uid, TAB_WSE_FULLSCREEN, op->id, "0", 1); continue; }
        answer_page(w, 0);
        w->fs_answer = op->id;
        w->fs_asked_ms = now_ms();
    }
}

void fullscreen_configured(browser_window *w, int width, int height, int on) {
    if (on) { w->fullscreen = w->fs_seen = 1; return; }
    if (!w->fullscreen || !w->fs_seen) {                        /* a configure from before the request, or the way back */
        if (!w->fullscreen && (width <= 0 || height <= 0) && w->fs_back_w > 0) { w->width = w->fs_back_w; w->height = w->fs_back_h; }
        if (!w->fullscreen) w->fs_back_w = 0;
        return;
    }
    w->fullscreen = w->fs_user = w->fs_video = w->fs_seen = 0;  /* the compositor took it out */
}

int fullscreen_step(browser_window *w) {
    if (w->fs_page_uid == 0) return -1;
    if (w->live.uid != w->fs_page_uid || w->live.doc_gen != w->fs_page_doc || !w->fullscreen) { page_leaves(w); return -1; }
    if (w->fs_answer == 0) return -1;
    /* The promise settles with the page already at its new size, as in Firefox. */
    const int sized = w->fs_seen && w->live.geom_w == gui_viewport_w(w) && w->live.geom_h == gui_viewport_h(w);
    if (sized || now_ms() - w->fs_asked_ms > FS_SETTLE_MS) { answer_page(w, 1); return 0; }
    return FS_POLL_MS;
}

int viewport_step(browser_window *w) {
    const int vw = gui_viewport_w(w), vh = gui_viewport_h(w);
    const uint64_t t = now_ms();
    if (w->live.tab_worker == NULL || w->doc == NULL) return -1;
    if (vw != w->resize_w || vh != w->resize_h) { w->resize_w = vw; w->resize_h = vh; w->resize_ms = t; }
    if (w->resize_ms == 0) return -1;
    if (t - w->resize_ms < VIEW_SETTLE_MS) return (int)(VIEW_SETTLE_MS - (t - w->resize_ms));    /* the border is still moving */
    if (tab_resize(w->live.tab_worker, vw, vh) == TAB_ERR_BUSY) return FS_POLL_MS;
    w->resize_ms = 0;
    if (w->live.js_ticks_left < 1) w->live.js_ticks_left = 1;
    schedule_js_tick(w, 0);
    return -1;
}

void fullscreen_pointer(browser_window *w) {
    if (!w->fullscreen || w->fs_page_uid != 0) return;
    int near = w->fs_reveal ? w->ptr_y < CHL_TABBAR_H + CHL_TOOLBAR_H : w->ptr_y < FS_REVEAL_PX;
    if (near != w->fs_reveal) { w->fs_reveal = near; redraw(w); }
}
