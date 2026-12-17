/*
 * bui_ext -- the window's side of WebExtension backgrounds (spec/ext_background.md): starts them,
 * routes runtime messages between page workers and backgrounds through the pure router (ext_msg),
 * and fails the requests of whatever goes away. Only moves bytes; every decision is xm_'s.
 */
#include "bui_shared.h"

#include <stdlib.h>
#include <string.h>

void ext_bg_start(browser_window *w) {
    w->xhosts = xh_group_start(w->webext);
    if (w->xhosts == NULL) return;
    w->xmr = (xm_router *)calloc(1, sizeof *w->xmr);
    if (w->xmr == NULL) { xh_group_free(w->xhosts); w->xhosts = NULL; }
}

void ext_bg_stop(browser_window *w) {
    xh_group_free(w->xhosts);
    w->xhosts = NULL;
    free(w->xmr);
    w->xmr = NULL;
}

static void notices(browser_window *w, const xm_req *g, size_t n);

/* Hands one delivery to its end: a window through the cross-window queue (it may be parked or a
 * frame), a background through its host. A background that cannot take it is gone. */
static void deliver(browser_window *w, xm_delivery *d) {
    if (d->to_bg) {
        if (xh_group_post(w->xhosts, d->ext, d->data, d->len) != 0) {
            xm_req g[XM_MAX_PENDING];
            size_t k = xm_bg_gone(w->xmr, d->ext, g, XM_MAX_PENDING);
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
        if (op->kind == TAB_WS_EXT_MSG && op->id >= 0 && op->id <= 0xffff
            && xm_from_window(w->xmr, &s, (uint16_t)op->id, op->data, op->len, &d))
            deliver(w, &d);
    }
}

void ext_from_bg(browser_window *w) {
    xh_out out[64];
    size_t n;
    while ((n = xh_group_take(w->xhosts, out, sizeof out / sizeof out[0])) > 0) {
        for (size_t i = 0; i < n; ++i) {
            if (out[i].data == NULL) {
                xm_req g[XM_MAX_PENDING];
                size_t k = xm_bg_gone(w->xmr, out[i].ext, g, XM_MAX_PENDING);
                notices(w, g, k);
                continue;
            }
            xm_delivery d;
            if (w->xmr != NULL && xm_from_bg(w->xmr, out[i].ext, out[i].data, out[i].len, &d)) deliver(w, &d);
            free(out[i].data);
        }
        if (n < sizeof out / sizeof out[0]) break;
    }
}

void ext_window_gone(browser_window *w, uint32_t uid) {
    if (w->xmr == NULL || uid == 0) return;
    xm_req g[XM_MAX_PENDING];
    size_t k = xm_gone(w->xmr, uid, g, XM_MAX_PENDING);
    notices(w, g, k);
}
