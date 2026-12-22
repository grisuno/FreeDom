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
    gui_load        *load;     /* its worker and network context; NULL while the load runs */
    nt_token        *nav;      /* names the load in flight */
    doc_pane        *pane;
    char             url[2048];
    size_t           ext;
    int              action;   /* toolbar slot it hangs from */
    uint32_t         uid;
    cairo_surface_t *surf;     /* the pane painted at the panel's size */
    int              h;        /* panel height (content, clamped) */
    int              pw;       /* panel width: the painted content's, clamped */
    int              x0;       /* blank columns cut on the left: a page laid out from its right edge */
    iq_queue         inputs;   /* what its page has not seen yet; one job at a time takes it there */
    iq_item          now;      /* the event the running job carries */
    uint64_t         due_ms;   /* next timer tick, 0 = none */
    uint64_t         last_ms;
    uint64_t         geom_hash;
    int              geom_due; /* its layout or offsets changed since its script last saw them */
    dom_node_id      over;     /* node under the pointer */
    dom_node_id      down;     /* node a held press began on */
    int              pressed, inside, cursor;
};

/* Extension i of the store for toolbar slot k (the extensions with a toolbar button, in order). */
size_t action_ext(const browser_window *w, int k) {
    size_t n = wxs_count(w->webext);
    int seen = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!wxs_has_action(w->webext, i)) continue;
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

/* A popup is as wide as its content (Firefox): up to the rightmost column that is not the page's
 * background (its bottom right corner), plus the margin the content leaves on the left. Content laid
 * out from the right edge (uBlock Origin) keeps its right margin instead: *x0 is what is cut before it. */
static int painted_width(cairo_surface_t *s, int *x0) {
    int full = (int)FC_EXT_POPUP_W;
    *x0 = 0;
    if (s == NULL) return full;
    cairo_surface_flush(s);
    int sw = cairo_image_surface_get_width(s), sh = cairo_image_surface_get_height(s);
    int stride = cairo_image_surface_get_stride(s);
    const unsigned char *d = cairo_image_surface_get_data(s);
    if (d == NULL || sw <= 0 || sh <= 0) return full;
    uint32_t bg = ((const uint32_t *)(const void *)(d + (size_t)(sh - 1) * (size_t)stride))[sw - 1];
    int end = 0, margin = sw;
    for (int y = 0; y < sh; ++y) {
        const uint32_t *row = (const uint32_t *)(const void *)(d + (size_t)y * (size_t)stride);
        int right = sw, left = 0;
        while (right > 0 && row[right - 1] == bg) --right;
        if (right == 0) continue;
        while (row[left] == bg) ++left;
        if (right > end) end = right;
        if (left < margin) margin = left;
    }
    int wdt = end == 0 ? sw : end + margin;
    if (end != 0 && margin > sw - end) {
        *x0 = margin - (sw - end);
        if (sw - *x0 < (int)FC_EXT_POPUP_MIN_W) *x0 = sw > (int)FC_EXT_POPUP_MIN_W ? sw - (int)FC_EXT_POPUP_MIN_W : 0;
        return sw - *x0;
    }
    if (wdt < (int)FC_EXT_POPUP_MIN_W) wdt = (int)FC_EXT_POPUP_MIN_W;
    return wdt > sw ? sw : wdt;
}

static tab *panel_tab(const struct ext_panel *p) { return p->load != NULL ? p->load->l.t : NULL; }

static void panel_repaint(browser_window *w, struct ext_panel *p) {
    if (p->surf != NULL) cairo_surface_destroy(p->surf);
    p->surf = pane_paint(p->pane);
    p->h = pane_height(p->pane);
    if (p->h < (int)FC_EXT_POPUP_MIN_H) p->h = (int)FC_EXT_POPUP_MIN_H;
    p->pw = painted_width(p->surf, &p->x0);
    redraw(w);
}

static void panel_pump(struct ext_panel *p);
static int  panel_load(browser_window *w, struct ext_panel *p);

/* Where the popup asked to go: inside its package it is the panel's next document, anywhere else a tab. */
static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to) {
    char id[256], path[1024];
    const char *own = wxs_ext_id(w->webext, p->ext);
    if (own != NULL && strlen(to) < sizeof p->url && wx_ext_url(to, id, sizeof id, path, sizeof path) == 0
        && strcmp(id, own) == 0) {
        memcpy(p->url, to, strlen(to) + 1);
        if (panel_load(w, p) == 0) return;
        ext_panel_close(w);
        return;
    }
    win_enqueue(w, WIN_ACT_NEWTAB, 0, 0, 0, to, strlen(to));
}

/* What one worker call returned: messages to route, the new view, the next timer. */
static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg) {
    ext_route_page(w, p->uid, 0, p->url, NULL, 0, pg);
    clipboard_from_page(w, pg);
    if (w->xpanel != p) return;   /* routing may not close it, but never trust a stale pointer */
    p->due_ms = pg->next_timer_ms >= 0 ? now_ms() + (uint64_t)(pg->next_timer_ms < 16 ? 16 : pg->next_timer_ms) : 0;
    if (!pg->unchanged && pg->view != NULL) {
        if (pane_set(p->pane, pg->view, p->url, panel_tab(p), gui_async_fetch, p->load->nctx, pg->focus_node) == 0) {
            p->geom_due = 1;
            panel_repaint(w, p);
        }
    } else if (pane_ready(p->pane) && pg->focus_node != pane_focused(p->pane)) {
        pane_focus(p->pane, pg->focus_node);
        panel_repaint(w, p);
    }
    for (size_t i = 0; i < pg->nopen; ++i)
        win_enqueue(w, WIN_ACT_NEWTAB, 0, 0, 0, pg->open_urls[i], strlen(pg->open_urls[i]));
    if (pg->nav_url == NULL || pg->nav_url[0] == '\0') return;
    size_t base = strcspn(p->url, "#");
    int same_doc = pg->nav_fragment != NULL && strncmp(pg->nav_url, p->url, base) == 0
                && (pg->nav_url[base] == '#' || pg->nav_url[base] == '\0');
    if (!same_doc) panel_navigate(w, p, pg->nav_url);
    else if (strlen(pg->nav_url) < sizeof p->url) {      /* location.hash = …: hashchange, no load */
        tab_anchor an;
        tab_page next;
        memset(&an, 0, sizeof an);
        memset(&next, 0, sizeof next);
        memcpy(p->url, pg->nav_url, strlen(pg->nav_url) + 1);
        if (tab_anchor_query_ex(panel_tab(p), pg->nav_fragment, p->url,
                                pg->nav_replace ? TAB_ANCHOR_REPLACE : 0u, &an, &next) == TAB_OK) {
            next.nav_url = (free(next.nav_url), NULL);   /* one step per answer: never a loop here */
            if (next.view != NULL) panel_apply(w, p, &next);
        }
        tab_page_free(&next);
        tab_anchor_free(&an);
    }
}

/* Ends the panel's current document (and the load on its way). */
static void panel_unload(struct ext_panel *p) {
    nt_cancel(p->nav);
    nt_unref(&p->nav);
    iq_clear(&p->inputs);
    iq_item_free(&p->now);
    gui_load_free(p->load);
    p->load = NULL;
    pane_free(p->pane);
    p->pane = NULL;
    if (p->surf != NULL) cairo_surface_destroy(p->surf);
    p->surf = NULL;
    p->due_ms = 0;
    p->pressed = p->geom_due = 0;
    p->geom_hash = 0;
    p->over = p->down = DOM_NODE_NONE;
    p->cursor = CSS_CUR_UNSET;
}

void ext_panel_close(browser_window *w) {
    select_close(w);
    struct ext_panel *p = w->xpanel;
    if (p == NULL) return;
    w->xpanel = NULL;
    ext_window_gone(w, p->uid);   /* its requests and ports end with it */
    panel_unload(p);
    free(p);
    redraw(w);
}

/* Starts loading p->url in a worker of its own, off this thread (spec/page_load.md). */
static int panel_load(browser_window *w, struct ext_panel *p) {
    char id[256], path[1024];
    panel_unload(p);
    size_t hl = 0;
    char *html = wx_ext_url(p->url, id, sizeof id, path, sizeof path) == 0 ? wxs_read(w->webext, p->ext, path, &hl) : NULL;
    if (html == NULL || (p->nav = nt_new()) == NULL) { free(html); return -1; }
    if ((p->pane = pane_new((int)FC_EXT_POPUP_W, (int)FC_EXT_POPUP_MAX_H)) == NULL) { free(html); return -1; }
    return panel_launch(w, p->nav, p->url, html, hl, (int)FC_EXT_POPUP_W, (int)FC_EXT_POPUP_MAX_H);
}

void ext_panel_open(browser_window *w, int action) {
    int again = (w->xpanel != NULL && w->xpanel->action == action);
    ext_panel_close(w);
    if (again) return;   /* a second click on the open popup's button closes it (Firefox) */
    size_t e = action_ext(w, action);
    const char *id = e != (size_t)-1 ? wxs_ext_id(w->webext, e) : NULL;
    xc_view av;
    xa_action_view(w->xapi, (uint16_t)(e == (size_t)-1 ? UINT16_MAX : e), w->live.uid, &av);
    if (!av.enabled) return;
    const char *pp = av.popup;
    if (id != NULL && pp == NULL) ext_action_clicked(w, e);   /* no popup: action.onClicked */
    if (id == NULL || pp == NULL) return;
    struct ext_panel *p = (struct ext_panel *)calloc(1, sizeof *p);
    if (p == NULL) return;
    p->ext = e;
    p->action = action;
    p->h = (int)FC_EXT_POPUP_MIN_H;
    p->pw = (int)FC_EXT_POPUP_W;
    p->uid = ++w->next_tab_uid;
    if (p->uid == 0) p->uid = ++w->next_tab_uid;
    int r = snprintf(p->url, sizeof p->url, "moz-extension://%s/%s", id, pp);
    if (r < 0 || (size_t)r >= sizeof p->url || panel_load(w, p) != 0) {
        fprintf(stderr, "freedom: extension popup of '%s' not opened\n", id);
        panel_unload(p);
        free(p);
        return;
    }
    w->xpanel = p;
    ext_grant_active(w, e);   /* the user's click: activeTab for the page in front (Chrome) */
    redraw(w);
}

/* The load of the open popup landed. 1 when j was the panel's (current or not). */
int ext_panel_deliver(browser_window *w, fetch_job *j) {
    struct ext_panel *p = w->xpanel;
    if (!j->panel) return 0;
    if (p == NULL || p->nav == NULL || j->nav != p->nav || j->load == NULL) return 1;   /* closed meanwhile */
    if (j->load->l.status != TAB_OK) {
        fprintf(stderr, "freedom: extension popup '%s' did not load\n", p->url);
        ext_panel_close(w);
        return 1;
    }
    p->load = j->load;
    j->load = NULL;
    pane_set_fonts(p->pane, j->fonts);
    j->fonts = NULL;
    p->last_ms = now_ms();
    tab_page pg = p->load->l.page;
    memset(&p->load->l.page, 0, sizeof p->load->l.page);
    panel_apply(w, p, &pg);
    tab_page_free(&pg);
    if (w->xpanel == p) panel_pump(p);
    return 1;
}

uint32_t ext_panel_uid(const browser_window *w, size_t ext) {
    return w->xpanel != NULL && w->xpanel->ext == ext ? w->xpanel->uid : 0;
}

int ext_panel_owns(const browser_window *w, uint32_t uid) {
    return w->xpanel != NULL && uid != 0 && w->xpanel->uid == uid;
}

/* Hands the page its next job when none runs: input first, then what moved, then its timers. */
static void panel_pump(struct ext_panel *p) {
    tab *t = panel_tab(p);
    if (t == NULL || tab_async_busy(t)) return;
    iq_item_free(&p->now);
    if (iq_pop(&p->inputs, &p->now)) {
        if (tab_input_async(t, &p->now) != TAB_OK) iq_item_free(&p->now);
        return;
    }
    if (p->geom_due) {
        jg_table g;
        jg_init(&g);
        pane_geometry(p->pane, &g);
        uint64_t h = jg_hash(&g);
        p->geom_due = 0;
        int sent = h != p->geom_hash && tab_geometry_async(t, &g) == TAB_OK;
        if (sent) p->geom_hash = h;
        jg_free(&g);
        if (sent) return;
    }
    uint64_t now = now_ms();
    if (p->due_ms == 0 || now < p->due_ms) return;
    int el = (int)(now - p->last_ms);
    p->last_ms = now;
    p->due_ms = 0;
    (void)tab_tick_async(t, el);
}

static void panel_post(struct ext_panel *p, iq_item *it) {
    (void)iq_push(&p->inputs, it);
    panel_pump(p);
}

void ext_panel_select(browser_window *w, dom_node_id node, int option) {
    if (w->xpanel == NULL || node == DOM_NODE_NONE) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)node);
    (void)snprintf(it.type, sizeof it.type, "hostselect");
    it.key_code = option;
    panel_post(w->xpanel, &it);
}

void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL || len == (size_t)-1) return;
    iq_item it;
    iq_item_init(&it, IQ_MESSAGE, 0);
    it.msg_id = id;
    it.msg_kind = kind;
    if ((it.value = (char *)malloc(len + 1)) == NULL) return;
    if (len != 0) memcpy(it.value, data, len);
    it.value[len] = '\0';
    it.value_len = len;
    panel_post(p, &it);
}

int ext_panel_fd(const browser_window *w) {
    tab *t = w->xpanel != NULL ? panel_tab(w->xpanel) : NULL;
    return t != NULL ? tab_async_fd(t) : -1;
}

/* A link the page let through opens a tab, and the popup goes (Firefox). */
static void panel_follow(browser_window *w, struct ext_panel *p, const char *href) {
    char to[2048];
    if (href[0] == '#' || url_resolve_page(p->url, href, to, sizeof to) != URL_OK) return;
    win_enqueue(w, WIN_ACT_NEWTAB, 0, 0, 0, to, strlen(to));
}

void ext_panel_async(browser_window *w) {
    struct ext_panel *p = w->xpanel;
    tab *t = p != NULL ? panel_tab(p) : NULL;
    tab_page pg;
    tab_status st = TAB_ERR_IO;
    int kind = 0;
    if (t == NULL || tab_async_finish(t, &pg, &st, &kind) != TAB_OK) return;
    if (!tab_alive(t)) {
        tab_page_free(&pg);
        fprintf(stderr, "freedom: extension popup '%s' stopped\n", p->url);
        ext_panel_close(w);
        return;
    }
    if (kind != 0 && st == TAB_OK) {
        char *href = NULL;
        if (kind == TAB_JOB_INPUT && p->now.kind == IQ_CLICK && !pg.default_prevented) {
            href = p->now.href;
            p->now.href = NULL;
        }
        panel_apply(w, p, &pg);
        if (href != NULL && w->xpanel == p) panel_follow(w, p, href);
        free(href);
    } else if (kind == 0 && p->due_ms == 0) {
        p->due_ms = now_ms();             /* what its observers did to the page comes with a tick */
    }
    tab_page_free(&pg);
    if (w->xpanel == p) panel_pump(p);
}

int ext_panel_timeout(const browser_window *w, uint64_t now) {
    const struct ext_panel *p = w->xpanel;
    if (p == NULL || p->due_ms == 0 || p->load == NULL || tab_async_busy(panel_tab(p))) return -1;
    return p->due_ms > now ? (int)(p->due_ms - now) : 0;
}

void ext_panel_step(browser_window *w) {
    if (w->xpanel != NULL) panel_pump(w->xpanel);
}

/* Where (px, py) falls in the panel's page; 0 when outside the panel. */
static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, double *lx, double *ly) {
    double x, y, pw, ph;
    panel_rect(w, p, &x, &y, &pw, &ph);
    *lx = px - x + p->x0;
    *ly = py - y;
    return px >= x && px < x + pw && py >= y && py < y + ph;
}

static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, double ly, int button) {
    if (node == DOM_NODE_NONE) return;
    iq_item it;
    iq_item_init(&it, IQ_MOUSE, (int)node);
    (void)snprintf(it.type, sizeof it.type, "%s", types);
    it.x = (int)lround(lx);
    it.y = (int)lround(ly);
    it.button = button;
    panel_post(p, &it);
}

int ext_panel_press(browser_window *w, double px, double py) {
    struct ext_panel *p = w->xpanel;
    double lx, ly;
    if (p == NULL) return 0;
    if (!panel_at(w, p, px, py, &lx, &ly)) {
        chl_layout l = chrome_of(w);
        int k = -1;
        int own = chl_hit(&l, px, py, &k) == CHL_PART_ACTION && k == p->action;
        ext_panel_close(w);   /* a click outside dismisses it, like a Firefox popup */
        return own;           /* its own button: only the close (no reopen) */
    }
    if (!pane_ready(p->pane)) return 1;
    doc_hit at;
    pane_hit(p->pane, lx, ly, &at);
    p->pressed = 1;
    w->activation_ms = now_ms();
    p->down = at.node;
    post_mouse(p, at.node, IQ_T_DOWN, lx, ly, 0);
    double x, y, pw, ph, sx, sy, sw, sh;
    const rd_block *s = pane_select(p->pane, at.node, &sx, &sy, &sw, &sh);
    if (s != NULL) {
        panel_rect(w, p, &x, &y, &pw, &ph);
        select_open_panel(w, s, x + sx - p->x0, y + sy, sw, sh);
    }
    return 1;
}

int ext_panel_release(browser_window *w, double px, double py) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL || !p->pressed) return 0;
    double lx, ly;
    doc_hit at;
    int in = panel_at(w, p, px, py, &lx, &ly);
    p->pressed = 0;
    w->activation_ms = now_ms();
    if (!pane_ready(p->pane)) return 1;
    pane_hit(p->pane, lx, ly, &at);
    post_mouse(p, in ? at.node : p->down, IQ_T_UP, lx, ly, 0);
    if (!in || at.node != p->down || at.node == DOM_NODE_NONE) return 1;
    iq_item it;
    iq_item_init(&it, IQ_CLICK, (int)at.node);
    it.x = (int)lround(lx);
    it.y = (int)lround(ly);
    it.href = at.href != NULL ? strdup(at.href) : NULL;
    panel_post(p, &it);
    return 1;
}

int ext_panel_motion(browser_window *w, double px, double py) {
    struct ext_panel *p = w->xpanel;
    double lx, ly;
    if (p == NULL) return 0;
    int in = panel_at(w, p, px, py, &lx, &ly);
    if (!in && !p->pressed && !p->inside) return 0;
    p->inside = in;
    if (!pane_ready(p->pane)) return in;
    doc_hit at = { DOM_NODE_NONE, -1, NULL, CSS_CUR_UNSET };
    if (in) pane_hit(p->pane, lx, ly, &at);
    p->cursor = (at.cursor != CSS_CUR_UNSET && at.cursor != CSS_CUR_AUTO) ? at.cursor
              : at.href != NULL ? CSS_CUR_POINTER : CSS_CUR_DEFAULT;
    if (at.node != p->over) {
        post_mouse(p, p->over, IQ_T_OUT, lx, ly, -1);
        post_mouse(p, at.node, IQ_T_OVER, lx, ly, -1);
        p->over = at.node;
    }
    post_mouse(p, in ? at.node : p->pressed ? p->down : DOM_NODE_NONE, IQ_T_MOVE, lx, ly, -1);
    return in || p->pressed;
}

int ext_panel_cursor(const browser_window *w) {
    return (w->xpanel != NULL && w->xpanel->inside) ? w->xpanel->cursor : -1;
}

int ext_panel_wheel(browser_window *w, double px, double py, double delta) {
    struct ext_panel *p = w->xpanel;
    double lx, ly;
    if (p == NULL || !panel_at(w, p, px, py, &lx, &ly)) return 0;
    if (!pane_ready(p->pane)) return 1;
    post_mouse(p, p->over, "wheel", lx, ly, -1);
    if (pane_wheel(p->pane, lx, ly, delta)) {
        p->geom_due = 1;
        panel_repaint(w, p);
        panel_pump(p);
    }
    return 1;
}

int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL) return 0;
    if (!pane_ready(p->pane) || key == NULL || key[0] == '\0') return 1;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)DOM_NODE_NONE);
    (void)snprintf(it.type, sizeof it.type, "%s", text != NULL ? "hostkey" : "hostkeyup");
    int r = snprintf(it.key, sizeof it.key, "%s", key);
    if (r < 0 || (size_t)r >= sizeof it.key) return 1;
    it.key_code = key_code;
    if (text != NULL) {
        w->activation_ms = now_ms();
        if ((it.value = strdup(text)) == NULL) return 1;
        it.value_len = strlen(text);
        int edge = strcmp(key, "Home") == 0 ? -1 : strcmp(key, "End") == 0 ? 1 : 0;
        int step = strcmp(key, "ArrowLeft") == 0 ? -1 : strcmp(key, "ArrowRight") == 0 ? 1 : 0;
        if (edge != 0 || step != 0) {
            pane_caret(p->pane, step, edge);
            panel_repaint(w, p);
        }
    }
    panel_post(p, &it);
    return 1;
}

int ext_panel_editing(const browser_window *w) {
    return w->xpanel != NULL && w->xpanel->pane != NULL && pane_focused(w->xpanel->pane) != DOM_NODE_NONE;
}

void ext_panel_paint(cairo_t *cr, browser_window *w) {
    struct ext_panel *p = w->xpanel;
    if (p == NULL || p->surf == NULL) return;   /* it appears with its content */
    double x, y, pw, ph;
    panel_rect(w, p, &x, &y, &pw, &ph);
    cairo_save(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.18);   /* the panel's drop shadow */
    cairo_rectangle(cr, x + 1.0, y + 2.0, pw + 2.0, ph + 2.0);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_rectangle(cr, x, y, pw, ph);
    cairo_fill(cr);
    cairo_save(cr);
    cairo_rectangle(cr, x, y, pw, ph);
    cairo_clip(cr);
    cairo_set_source_surface(cr, p->surf, x - p->x0, y);
    cairo_paint(cr);
    cairo_restore(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.25);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, x + 0.5, y + 0.5, pw - 1.0, ph - 1.0);
    cairo_stroke(cr);
    cairo_restore(cr);
}
