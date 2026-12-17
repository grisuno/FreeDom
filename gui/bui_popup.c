/*
 * bui_popup -- an extension's action popup as a panel anchored under its toolbar button
 * (spec/ext_pages.md 7). The popup is its own confined worker with the extension-page bundle,
 * served only from its own package; it is a window with a uid of its own (messages, ports) but
 * never a tab, so tabs.query({active:true}) keeps answering the page the user is looking at.
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ext_panel {
    tab             *t;
    gui_net_ctx      net;      /* package-only fetcher context: top = the popup's own URL */
    char             url[2048];
    size_t           ext;
    int              action;   /* toolbar slot it hangs from */
    uint32_t         uid;
    pv_view         *view;     /* owned: the popup's current display list */
    cairo_surface_t *surf;     /* the view painted at the panel's size; NULL = repaint */
    int              h;        /* panel height (content, clamped) */
    int              pw;       /* panel width: the painted content's, clamped */
    uint64_t         due_ms;   /* next timer tick, 0 = none */
    uint64_t         last_ms;
};

/* Extension i of the store for toolbar slot k (the extensions that declare a popup, in order). */
static size_t action_ext(const browser_window *w, int k) {
    size_t n = wxs_count(w->webext);
    int seen = 0;
    for (size_t i = 0; i < n; ++i) {
        if (wxs_popup(w->webext, i) == NULL) continue;
        if (seen++ == k) return i;
    }
    return (size_t)-1;
}

int ext_action_count(const browser_window *w) {
    int c = 0;
    while (c < (int)CHL_MAX_ACTIONS && action_ext(w, c) != (size_t)-1) ++c;
    return c;
}

const char *ext_action_name(const browser_window *w, int k) {
    size_t e = action_ext(w, k);
    return e == (size_t)-1 ? NULL : wxs_name(w->webext, e);
}

int ext_panel_action(const browser_window *w) {
    return w->xpanel != NULL ? w->xpanel->action : -1;
}

/* The panel's rectangle: right edge on its button's, under the toolbar, inside the window. */
static void panel_rect(const browser_window *w, const struct ext_panel *p,
                       double *x, double *y, double *pw, double *ph) {
    chl_layout l = chrome_of(w);
    chl_rect b = (p->action >= 0 && p->action < l.n_actions) ? l.actions[p->action] : l.menu;
    *pw = (double)p->pw;
    *ph = (double)p->h;
    *x = b.x + b.w - *pw;
    if (*x + *pw > (double)w->width - 4.0) *x = (double)w->width - 4.0 - *pw;
    if (*x < 4.0) *x = 4.0;
    *y = l.content_top + 2.0;
}

/* A popup is as wide as what it paints (Firefox sizes it to its content): the rightmost column
 * that differs from the page's own background at the far right edge, plus a small margin. */
static int painted_width(cairo_surface_t *s) {
    int full = (int)FC_EXT_POPUP_W;
    if (s == NULL) return full;
    cairo_surface_flush(s);
    int sw = cairo_image_surface_get_width(s), sh = cairo_image_surface_get_height(s);
    int stride = cairo_image_surface_get_stride(s);
    const unsigned char *d = cairo_image_surface_get_data(s);
    if (d == NULL || sw <= 0 || sh <= 0) return full;
    int right = 0;
    for (int y = 0; y < sh; ++y) {
        const uint32_t *row = (const uint32_t *)(const void *)(d + (size_t)y * (size_t)stride);
        uint32_t bg = row[sw - 1];
        for (int x = sw - 1; x > right; --x)
            if (row[x] != bg) { right = x; break; }
    }
    int wdt = right + 1 + (int)FC_EXT_POPUP_PAD;
    if (wdt < (int)FC_EXT_POPUP_MIN_W) wdt = (int)FC_EXT_POPUP_MIN_W;
    return wdt > sw ? sw : wdt;
}

static void panel_repaint(browser_window *w, struct ext_panel *p) {
    if (p->surf != NULL) cairo_surface_destroy(p->surf);
    p->surf = NULL;
    if (p->view == NULL) return;
    long h = 0;
    p->surf = ext_view_surface(p->view, p->t, p->url, gui_async_fetch, &p->net,
                               (int)FC_EXT_POPUP_W, (int)FC_EXT_POPUP_MAX_H, &h);
    p->h = (int)h;
    if (p->h < (int)FC_EXT_POPUP_MIN_H) p->h = (int)FC_EXT_POPUP_MIN_H;
    if (p->h > (int)FC_EXT_POPUP_MAX_H) p->h = (int)FC_EXT_POPUP_MAX_H;
    p->pw = painted_width(p->surf);
    redraw(w);
}

/* What one worker call returned: messages to route, the new view, the next timer. */
static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg) {
    if (getenv("FREEDOM_TRACE_PTR") != NULL)   /* TEMP-DEBUG */
        for (size_t i = 0; i < fb_buffer_count(&pg->console); ++i)
            fprintf(stderr, "popup-console: %s\n", fb_buffer_at(&pg->console, i)->text);
    ext_route_page(w, p->uid, 0, p->url, NULL, 0, pg);
    if (w->xpanel != p) return;   /* routing may not close it, but never trust a stale pointer */
    p->due_ms = pg->next_timer_ms >= 0 ? now_ms() + (uint64_t)(pg->next_timer_ms < 16 ? 16 : pg->next_timer_ms) : 0;
    if (!pg->unchanged && pg->view != NULL) {
        pv_free(p->view);
        p->view = pg->view;
        pg->view = NULL;
        panel_repaint(w, p);
    }
}

void ext_panel_close(browser_window *w) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL) return;
    w->xpanel = NULL;
    ext_window_gone(w, p->uid);   /* its requests and ports end with it */
    if (p->t != NULL) tab_dispose(p->t);
    pv_free(p->view);
    if (p->surf != NULL) cairo_surface_destroy(p->surf);
    free(p->net.top);
    free(p);
    redraw(w);
}

void ext_panel_open(browser_window *w, int action) {
    int again = (w->xpanel != NULL && w->xpanel->action == action);
    ext_panel_close(w);
    if (again) return;   /* a second click on the open popup's button closes it (Firefox) */
    size_t e = action_ext(w, action);
    const char *id = e != (size_t)-1 ? wxs_ext_id(w->webext, e) : NULL;
    const char *pp = e != (size_t)-1 ? wxs_popup(w->webext, e) : NULL;
    if (id == NULL || pp == NULL) return;
    struct ext_panel *p = (struct ext_panel *)calloc(1, sizeof *p);
    if (p == NULL) return;
    int r = snprintf(p->url, sizeof p->url, "moz-extension://%s/%s", id, pp);
    size_t hl = 0;
    char *html = (r > 0 && (size_t)r < sizeof p->url) ? wxs_read(w->webext, e, pp, &hl) : NULL;
    p->net.w = w;
    p->net.top = strdup(p->url);
    p->net.alive = 1;
    if (html == NULL || p->net.top == NULL || tab_open(&p->t) != TAB_OK) {
        fprintf(stderr, "freedom: extension popup '%s' not opened\n", p->url);
        free(html);
        free(p->net.top);
        free(p);
        return;
    }
    p->ext = e;
    p->action = action;
    p->h = (int)FC_EXT_POPUP_MIN_H;
    p->pw = (int)FC_EXT_POPUP_W;
    p->uid = ++w->next_tab_uid;
    if (p->uid == 0) p->uid = ++w->next_tab_uid;
    /* An extension page: js + css + its package, never the network (webcaps ext_page). */
    wc_caps wc = wc_derive((wc_input){ .js_mode = w->js_mode, .ext_page = 1 });
    tab_set_fetcher(p->t, gui_async_fetch, &p->net);
    tab_set_net_allowed(p->t, wc.net);
    tab_set_css_allowed(p->t, wc.css);
    tab_set_identity(p->t, w->prefs.identity);
    gui_seed_extensions(w, p->t, p->url);
    tab_set_viewport(p->t, (int)FC_EXT_POPUP_W, (int)FC_EXT_POPUP_MAX_H);
    w->xpanel = p;
    ext_grant_active(w, e);   /* the user's click: activeTab for the page in front (Chrome) */
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    int dark = (!w->reader && w->theme_mode == UI_THEME_DARK);
    if (tab_load_full(p->t, html, hl, p->url, wc.js, 0, dark, &pg) == TAB_OK) panel_apply(w, p, &pg);
    else fprintf(stderr, "freedom: extension popup '%s' did not load\n", p->url);
    tab_page_free(&pg);
    free(html);
    p->last_ms = now_ms();
    redraw(w);
}

int ext_panel_owns(const browser_window *w, uint32_t uid) {
    return w->xpanel != NULL && uid != 0 && w->xpanel->uid == uid;
}

void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL || p->t == NULL) return;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    if (tab_ws_event(p->t, id, kind, 0, data, len, &pg) == TAB_OK) panel_apply(w, p, &pg);
    tab_page_free(&pg);
}

int ext_panel_timeout(const browser_window *w, uint64_t now) {
    const struct ext_panel *p = w->xpanel;
    if (p == NULL || p->due_ms == 0) return -1;
    return p->due_ms > now ? (int)(p->due_ms - now) : 0;
}

void ext_panel_step(browser_window *w) {
    struct ext_panel *p = w->xpanel;
    uint64_t now = now_ms();
    if (p == NULL || p->due_ms == 0 || now < p->due_ms) return;
    int el = (int)(now - p->last_ms);
    p->last_ms = now;
    p->due_ms = 0;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    if (tab_tick(p->t, el, &pg) == TAB_OK) panel_apply(w, p, &pg);
    tab_page_free(&pg);
}

int ext_panel_press(browser_window *w, double px, double py) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL) return 0;
    double x, y, pw, ph;
    panel_rect(w, p, &x, &y, &pw, &ph);
    if (px < x || px >= x + pw || py < y || py >= y + ph) {
        chl_layout l = chrome_of(w);
        int k = -1;
        int own = chl_hit(&l, px, py, &k) == CHL_PART_ACTION && k == p->action;
        ext_panel_close(w);   /* a click outside dismisses it, like a Firefox popup */
        return own;           /* its own button: only the close (no reopen) */
    }
    if (p->view == NULL) return 1;
    int lx = (int)lround(px - x), ly = (int)lround(py - y);
    dom_node_id node = frame_node_at(p->view, p->url, (int)FC_EXT_POPUP_W, (int)ph, (double)lx, (double)ly);
    if (node == DOM_NODE_NONE) return 1;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    if (tab_click_at(p->t, node, lx, ly, &pg) == TAB_OK) panel_apply(w, p, &pg);
    tab_page_free(&pg);
    return 1;
}

void ext_panel_paint(cairo_t *cr, browser_window *w) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL) return;
    double x, y, pw, ph;
    panel_rect(w, p, &x, &y, &pw, &ph);
    cairo_save(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.18);   /* the panel's drop shadow */
    cairo_rectangle(cr, x + 1.0, y + 2.0, pw + 2.0, ph + 2.0);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_rectangle(cr, x, y, pw, ph);
    cairo_fill(cr);
    if (p->surf != NULL) {
        cairo_rectangle(cr, x, y, pw, ph);
        cairo_clip(cr);
        cairo_set_source_surface(cr, p->surf, x, y);
        cairo_paint(cr);
        cairo_reset_clip(cr);
    }
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.25);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, x + 0.5, y + 0.5, pw - 1.0, ph - 1.0);
    cairo_stroke(cr);
    cairo_restore(cr);
}
