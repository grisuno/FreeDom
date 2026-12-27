/*
 * browser_ui — Wayland + Cairo + xkbcommon GUI for Freedom: the window orchestrator.
 *
 * Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the
 * seat/registry wiring and the public API (include/ui.h). Navigation state, fetching
 * and the tab sandbox live in src/; layout, painting and input handling live in the
 * gui/bui_*.c units that share gui/bui_window.h, gui/bui_layout.h and gui/bui_shared.h.
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "dom_debug.h"
#include "cert_log.h"

static void update_hover_inner(browser_window *w);


/* Monotonic millisecond clock for toast timing (caller of the pure browser API). */
uint64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

void apply_theme(browser_window *w) {
    w->theme = ui_theme_for(w->theme_mode);
    double s = zm_scale(w->zoom_pct);
    w->theme.body_font     = zm_apply(w->theme.body_font, w->zoom_pct);
    w->theme.paragraph_gap = w->theme.paragraph_gap * s;
    /* Distraction-free centering lives in content_margin_x (HORIZONTAL only); it must
     * NOT widen w->theme.content_margin, which is also the VERTICAL page margin
     * (content_geometry height + paint origin) -- inflating it there pushed the
     * content off-screen on wide windows. */
}

/* Applies a new zoom level: rebuild the theme and repaint. The page is laid out
 * fresh from w->theme on every paint, so no re-fetch and no worker round-trip are
 * needed -- the text simply reflows at the new size. */
void apply_zoom(browser_window *w) {
    apply_theme(w);
    char msg[48];
    snprintf(msg, sizeof msg, "Zoom %d%%", w->zoom_pct);
    browser_set_status(&w->bs, msg, now_ms());
    profile_sync(w);  /* the zoom level persists across sessions */
    redraw(w);
}

/* --- shm buffer (same pattern as ui_render.c) --- */

static void buffer_release(void *data, struct wl_buffer *wl_buffer) {
    browser_window *w = (browser_window *)data;
    for (int i = 0; i < SS_COUNT; ++i)
        if (w->slot[i].buf == wl_buffer && ss_released(&w->ss, i)) break;
    /* A repaint was postponed because the compositor held both buffers: do it now. */
    if (w->redraw_wanted) { w->redraw_wanted = 0; redraw(w); }
}
static const struct wl_buffer_listener buffer_listener = { buffer_release };

/* Freebug's window keeps its single buffer: its user data is the freebug window, not a
 * browser_window, so it must not share the browser's release handler. */
static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer) { (void)data; (void)wl_buffer; }
const struct wl_buffer_listener fb_buffer_listener = { fb_buffer_release };

static void destroy_buffer(browser_window *w) {
    for (int i = 0; i < SS_COUNT; ++i) {
        if (w->slot[i].surf) { cairo_surface_destroy(w->slot[i].surf); w->slot[i].surf = NULL; }
        if (w->slot[i].buf) { wl_buffer_destroy(w->slot[i].buf); w->slot[i].buf = NULL; }
        if (w->slot[i].data) { munmap(w->slot[i].data, w->shm_size); w->slot[i].data = NULL; }
    }
    ss_init(&w->ss);
    w->buffer = NULL; w->shm_data = NULL; w->cairo_surface = NULL; w->shm_size = 0;
}

static int make_slot(browser_window *w, int i, size_t size, int stride) {
    int fd = memfd_create("freedom-shm", MFD_CLOEXEC);
    if (fd < 0) return -1;
    if (ftruncate(fd, (off_t)size) < 0) { close(fd); return -1; }
    void *data = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) { close(fd); return -1; }
    struct wl_shm_pool *pool = wl_shm_create_pool(w->shm, fd, (int32_t)size);
    struct wl_buffer *buf = wl_shm_pool_create_buffer(pool, 0, w->width, w->height, stride,
                                                      WL_SHM_FORMAT_ARGB8888);
    wl_shm_pool_destroy(pool);
    close(fd);
    if (buf == NULL) { munmap(data, size); return -1; }
    cairo_surface_t *surf = cairo_image_surface_create_for_data(
        (unsigned char *)data, CAIRO_FORMAT_ARGB32, w->width, w->height, stride);
    if (cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(surf); wl_buffer_destroy(buf); munmap(data, size);
        return -1;
    }
    wl_buffer_add_listener(buf, &buffer_listener, w);
    w->slot[i].buf = buf; w->slot[i].data = data; w->slot[i].surf = surf;
    return 0;
}

/* Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface)
 * at it. Returns -1 when the buffers could not be made, -2 when the compositor holds both. */
int ensure_buffer(browser_window *w) {
    int stride = w->width * 4;
    size_t size = (size_t)stride * (size_t)w->height;
    if (w->shm_size != size || w->slot[0].buf == NULL || w->slot[1].buf == NULL) {
        destroy_buffer(w);
        w->shm_size = size;
        for (int i = 0; i < SS_COUNT; ++i)
            if (make_slot(w, i, size, stride) != 0) { destroy_buffer(w); return -1; }
    }
    int i = ss_pick(&w->ss);
    if (i < 0) { w->redraw_wanted = 1; return -2; }
    w->buffer = w->slot[i].buf;
    w->shm_data = w->slot[i].data;
    w->cairo_surface = w->slot[i].surf;
    return 0;
}

/* --- input --- */

#define CURSOR_STEP_MS    60
#define LOAD_FADE_STEP_MS 30

static int any_tab_loading(const browser_window *w) {
    if (w->loading) return 1;
    for (int i = 0; i < w->tab_count; ++i)
        if (i != w->active_tab && w->tab_slots[i].loading) return 1;
    return 0;
}

/* Applies the appropriate Wayland cursor for the given CSS cursor value.
 * A no-op when no themed cursor is available (the compositor keeps its own default). */
void set_cursor(browser_window *w, int cur_kind) {
    if (w->pointer == NULL || w->cursor_surface == NULL) return;
    struct wl_cursor *c = w->cursor_default;
    switch (cur_kind) {
        case CSS_CUR_POINTER:     c = w->cursor_hand; break;
        case CSS_CUR_TEXT:        c = w->cursor_text; break;
        case CSS_CUR_MOVE:        c = w->cursor_move; break;
        case CSS_CUR_WAIT:        c = w->cursor_wait; break;
        case CSS_CUR_PROGRESS:    c = w->cursor_progress; break;
        case CSS_CUR_NOT_ALLOWED: c = w->cursor_not_allowed; break;
        case CSS_CUR_CROSSHAIR:   /* fallback to default arrow */ break;
        case CSS_CUR_HELP:        /* fallback to default arrow */ break;
        case CSS_CUR_GRAB:        /* fallback to default arrow */ break;
        case CSS_CUR_ZOOM_IN:     /* fallback to default arrow */ break;
        case CSS_CUR_NONE:        return; /* hide cursor */
        default:                  c = w->cursor_default; break;
    }
    if (c == NULL || c->image_count == 0) return;
    w->cursor_shown = cur_kind;
    w->cursor_frame = c->image_count > 1 ? wl_cursor_frame(c, (uint32_t)now_ms()) : 0;
    struct wl_cursor_image *img = c->images[w->cursor_frame];
    struct wl_buffer *buf = wl_cursor_image_get_buffer(img);
    if (buf == NULL) return;
    wl_pointer_set_cursor(w->pointer, w->pointer_serial, w->cursor_surface,
                          (int32_t)img->hotspot_x, (int32_t)img->hotspot_y);
    wl_surface_attach(w->cursor_surface, buf, 0, 0);
    wl_surface_damage(w->cursor_surface, 0, 0, (int32_t)img->width, (int32_t)img->height);
    wl_surface_commit(w->cursor_surface);
}

/* Recomputes which link (if any) is under the pointer; on a change, updates the
 * cursor shape and repaints so the hover highlight follows. The author `cursor`
 * (css_cursor) at the point is folded into the hand-vs-arrow decision: a
 * cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without an href. v1 supports: default (arrow), pointer (hand), text (I-beam),
 * move, wait (watch), not-allowed, crosshair, help, grab, zoom-in, none. */
/* The pointer shape: the page's `cursor` when it set one, else a hand over a link or
 * an actionable chrome part, an I-beam over the URL pill, else the arrow. */
static int pointer_cursor(const browser_window *w, int css_cur, const char *href, ui_hot hot) {
    if (css_cur != CSS_CUR_UNSET && css_cur != CSS_CUR_AUTO) return css_cur;
    if (UI_HOT_PART(hot) == CHL_PART_URL) return CSS_CUR_TEXT;
    if (href != NULL || hot_actionable(w, hot)) return CSS_CUR_POINTER;
    return w->loading ? CSS_CUR_PROGRESS : CSS_CUR_DEFAULT;
}

/* The arrow carries a clock while the page loads and drops it when it is done; a cursor of several
 * frames turns. Ms until its next step, -1 none. */
static int cursor_step(browser_window *w) {
    if (w->pointer == NULL || w->ptr_focus != w->surface) return -1;
    int kind = pointer_cursor(w, w->hover_cursor, w->hover_href, w->hot);
    struct wl_cursor *c = kind == CSS_CUR_PROGRESS ? w->cursor_progress : kind == CSS_CUR_WAIT ? w->cursor_wait : NULL;
    int turns = c != NULL && c->image_count > 1;
    if (kind != w->cursor_shown || (turns && wl_cursor_frame(c, (uint32_t)now_ms()) != w->cursor_frame)) set_cursor(w, kind);
    return turns ? CURSOR_STEP_MS : -1;
}

/* Pointer moved: hit-test what is under it (link, cursor, chrome) and repaint on change. */
void update_hover(browser_window *w) {
    double t0 = gui_prof_now_ms();
    update_hover_inner(w);
    gui_prof_log("hover", gui_prof_now_ms() - t0);
}

static void update_hover_inner(browser_window *w) {
    if (pagemenu_motion(w, w->ptr_x, w->ptr_y)) return;
    if (select_motion(w, w->ptr_x, w->ptr_y)) return;
    if (inspect_motion(w, w->ptr_x, w->ptr_y)) return;
    if (picker_shown(w)) {
        int pc = picker_hover(w, w->ptr_x, w->ptr_y);
        w->hover_href = NULL;
        if (pc < 0) pc = CSS_CUR_DEFAULT;
        w->hover_cursor = pc;
        if (pc != w->cursor_shown) set_cursor(w, pc);
        return;
    }
    if (w->menu_open) {
        am_layout ml = menu_layout_of(w);
        am_part part = AM_PART_NONE;
        int row = am_hit(&ml, w->ptr_x, w->ptr_y, &part);
        if (part == AM_PART_NONE && row != am_row_of(AM_ZOOM)) row = -1;   /* separators, padding */
        if (row != w->menu_hot_row || part != w->menu_hot_part) {
            w->menu_hot_row = row;
            w->menu_hot_part = part;
            redraw(w);
        }
    }
    const char *h = (w->doc != NULL && !w->menu_open)
                    ? link_at_point(w, w->ptr_x, w->ptr_y) : NULL;
    int cur = (w->doc != NULL && !w->menu_open)
              ? cursor_at_point(w, w->ptr_x, w->ptr_y) : CSS_CUR_UNSET;
    ui_hot hot = chrome_hot_at(w, w->ptr_x, w->ptr_y);
    if (panel_shown(w) && !w->menu_open && !w->site_panel_open && w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H)
        cur = panel_hover(w, w->ptr_x, w->ptr_y);
    if (w->site_panel_open) {
        sp_panel sp;
        sp_geom sg;
        int sh = site_panel_now(w, &sp, &sg) ? sp_hit(&sg, w->ptr_x, w->ptr_y) : SP_HIT_OUTSIDE;
        int ah = (sh >= SP_HIT_ACTION0) ? sh : -1;
        if (sh != SP_HIT_OUTSIDE) { h = NULL; cur = CSS_CUR_UNSET; hot = UI_HOT_NONE; }
        if (ah >= 0) cur = CSS_CUR_POINTER;
        if (ah != w->site_panel_hot) { w->site_panel_hot = ah; redraw(w); }
    }
    chl_find_part fhot = fip_hot_at(w, w->ptr_x, w->ptr_y);
    if (fhot != CHL_FIND_NONE) { h = NULL; cur = CSS_CUR_UNSET; }
    if (fhot != w->fip_hot) { w->fip_hot = fhot; redraw(w); }
    int pcur = addons_hover(w, w->ptr_x, w->ptr_y);
    if (pcur < 0) pcur = star_hover(w, w->ptr_x, w->ptr_y);
    if (pcur < 0) pcur = ext_panel_cursor(w);
    if (pcur >= 0) { h = NULL; cur = pcur; hot = UI_HOT_NONE; }   /* the popup covers what is under it */
    if (h != NULL && h == w->hover_href &&
        bui_link_status_flips(w->ls_zone, w->ptr_x, w->ptr_y) != w->ls_flipped)
        redraw(w);   /* the status strip moves out from under the pointer */
    if (h == w->hover_href && cur == w->hover_cursor && hot == w->hot) return;

    int cursor_kind = pointer_cursor(w, cur, h, hot);
    w->hover_href = h;
    w->hover_cursor = cur;
    w->hot = hot;
    if (cursor_kind != w->cursor_shown) set_cursor(w, cursor_kind);
    redraw(w);
}

static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_surface *sf, wl_fixed_t x, wl_fixed_t y) {
    (void)p;
    browser_window *w = (browser_window *)d;
    w->pointer_serial = s;
    w->ptr_x = wl_fixed_to_double(x);
    w->ptr_y = wl_fixed_to_double(y);
    w->ptr_focus = sf; /* route later pointer events to the focused window */
    w->cursor_shown = -1;       /* a new serial: whatever was set is gone */
    set_cursor(w, 0);
    if (freebug_owns_surface(w, sf)) return;
    if (w->unlock != NULL) { unlock_hover(w); return; }
    update_hover(w);
    /* Dispatch mouseenter on the element under the pointer. */
    dom_node_id nid = event_node_at(w, w->ptr_x, w->ptr_y);
    if (nid != DOM_NODE_NONE) {
        w->live.mouse_hover_node = nid;
        dispatch_mouse_event(w, nid, IQ_T_OVER, (int)w->ptr_x, (int)w->ptr_y, -1);
    }
}
static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf) {
    (void)p; (void)s;
    browser_window *w = (browser_window *)d;
    if (w->ptr_focus == sf) w->ptr_focus = NULL;
    dispatch_mouse_release(w, DOM_NODE_NONE, 0, 0);   /* a press that never ends frees its click */
    /* Dispatch mouseleave on the last hovered node before clearing. */
    if (w->live.mouse_hover_node != DOM_NODE_NONE) {
        dispatch_mouse_event(w, w->live.mouse_hover_node, IQ_T_OUT,
                             (int)w->ptr_x, (int)w->ptr_y, TAB_POINTER_LEFT_PAGE);
        w->live.mouse_hover_node = DOM_NODE_NONE;
    }
    if (w->hover_href != NULL || w->hot != UI_HOT_NONE) {
        w->hover_href = NULL;
        w->hover_cursor = CSS_CUR_UNSET;
        w->hot = UI_HOT_NONE;
        redraw(w);
    }
}
static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y) {
    (void)p; (void)t;
    browser_window *w = (browser_window *)d;
    w->ptr_x = wl_fixed_to_double(x);
    w->ptr_y = wl_fixed_to_double(y);
    if (lock_used(w)) return;
    if (freebug_owns_surface(w, w->ptr_focus)) { freebug_pointer_motion(w); return; }
    if (w->unlock != NULL) { unlock_hover(w); return; }
    fullscreen_pointer(w);
    if (w->dragging_scroll) { scrollbar_drag_to(w); return; }
    if (scrollbar_hot(w) != w->scroll_hot) redraw(w);
    if (w->iscroll_drag) { iscroll_drag_to(w); return; }
    if (w->tab_press >= 0) { tab_drag_motion(w); return; }
    if (ext_panel_motion(w, w->ptr_x, w->ptr_y)) { update_hover(w); return; }
    if (frame_capture_move(w, w->ptr_x, w->ptr_y)) return;   /* a drag inside an iframe */
    if (!field_motion(w, w->ptr_x, w->ptr_y)) (void)textsel_motion(w, w->ptr_x, w->ptr_y);
    frame_hover(w, w->ptr_x, w->ptr_y);
    update_hover(w);
    /* The page sees the pointer as Firefox reports it: out/over on a node change, then the
     * move (merged in the queue, spec/input_queue.md). Only over the page, never the chrome. */
    if (w->caps.js && w->live.tab_worker != NULL) {
        dom_node_id nid = (w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H)
                              ? event_node_at(w, w->ptr_x, w->ptr_y) : DOM_NODE_NONE;
        if (nid != w->live.mouse_hover_node) {
            if (w->live.mouse_hover_node != DOM_NODE_NONE)
                dispatch_mouse_event(w, w->live.mouse_hover_node, IQ_T_OUT, (int)w->ptr_x, (int)w->ptr_y,
                                     nid != DOM_NODE_NONE ? -1 : TAB_POINTER_LEFT_PAGE);
            if (nid != DOM_NODE_NONE)
                dispatch_mouse_event(w, nid, IQ_T_OVER, (int)w->ptr_x, (int)w->ptr_y, -1);
            w->live.mouse_hover_node = nid;
        }
        if (nid != DOM_NODE_NONE)
            dispatch_mouse_event(w, nid, IQ_T_MOVE, (int)w->ptr_x, (int)w->ptr_y, -1);
    }
}

/* Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer
 * aborts at the next libcurl poll and its result is dropped by the generation check --
 * and the history returns to the page on screen. Returns 1 if a load was stopped. */
int stop_loading(browser_window *w) {
    if (!w->loading) return 0;
    w->net_gen++;
    nav_supersede(w);
    w->loading = 0;
    (void)browser_abort_pending(&w->bs);
    w->url_bar_focused = 0;
    w->omni_sugg_n = 0; w->omni_sel = -1;
    redraw(w);
    return 1;
}

void load_current(browser_window *w) {
    const char *url = browser_current_url(&w->bs);
    if (url != NULL) {
        browser_set_url_bar(&w->bs, url);
        do_load(w, url);
    }
}

/* Commits the URL bar like a real omnibox: an existing local file is opened as
 * before; otherwise url_omnibox_engine (pure) decides between navigating to a site and
 * running a search on the engine chosen in the settings, building the absolute https URL either way. So
 * "example.com" becomes https://example.com and "best linux distro" becomes a
 * search, instead of the old "cannot read file" dead end. */
void go_omnibox(browser_window *w) {
    const char *raw = w->bs.url_bar;
    if (raw == NULL || raw[0] == '\0') return;

    /* Internal pages navigate directly (url_omnibox would fail-closed a foreign
     * scheme into a web search, which is right for javascript:/file: but not for
     * the browser's own about: pages). */
    if (ab_classify(raw, NULL) != AB_NONE) {
        char typed[BROWSER_URL_MAX];
        snprintf(typed, sizeof typed, "%s", raw);   /* the bar is rewritten by the load */
        open_internal(w, typed);
        return;
    }

    /* A typed file:// URL navigates to its path (do_load rebuilds the file:// origin),
     * so the URL bar / history / link base stay a plain path that link_nav resolves. */
    if (url_is_file(raw)) {
        const char *p = url_file_path(raw);
        if (p != NULL && access(p, R_OK) == 0) {
            if (gui_navigate(w, p) == BROWSER_OK) load_current(w);
            return;
        }
    }

    /* A readable local path keeps the file-browsing capability (the start page is a
     * relative path), and must win over the host heuristic ("docs/index.html"). */
    if (!is_https_url(raw) && !is_overlay_http_url(raw) && access(raw, R_OK) == 0) {
        if (gui_navigate(w, raw) == BROWSER_OK) load_current(w);
        return;
    }

    /* An extension page address is an internal name: it opens (or says it does not exist) and
     * never leaves as a search (spec/ext_pages.md). */
    {
        char xurl[SF_MAX_URL];
        if (wx_ext_canonical(raw, xurl, sizeof xurl) == 0) {
            if (gui_navigate(w, xurl) == BROWSER_OK) do_load(w, xurl);
            return;
        }
    }
    char target[URL_MAX_LEN];
    url_omni_kind kind;
    if (url_omnibox_engine(raw, (url_search_engine)w->prefs.search_engine, &kind, target, sizeof target) == URL_OK &&
        gui_navigate(w, target) == BROWSER_OK) {
        do_load(w, target);
        return;
    }
    /* Fail closed to the legacy path (e.g. about:blank or an OOM in the bounded build). */
    browser_commit_url_bar(&w->bs);
    load_current(w);
}

static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
                       uint32_t button, uint32_t state) {
    (void)p; (void)t;
    browser_window *w = (browser_window *)d;
    w->last_serial = serial; /* pointer.button serial is valid for set_selection */
    if (lock_used(w)) return;
    if (freebug_owns_surface(w, w->ptr_focus)) {
        freebug_pointer_button(w, serial, button, state);
        return;
    }
    if (w->unlock != NULL) {
        if (button == UI_BTN_LEFT && state == WL_POINTER_BUTTON_STATE_PRESSED) unlock_press(w, serial);
        return;
    }
    /* Middle-click (or Ctrl+click) on a link opens it in a background tab; middle-click
     * on a tab closes it (Firefox). The page does not see these presses. */
    if (state == WL_POINTER_BUTTON_STATE_PRESSED && !w->menu_open && !w->site_panel_open &&
        (button == UI_BTN_MIDDLE ||
         (button == UI_BTN_LEFT && w->xkb_state != NULL &&
          xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_CTRL,
                                       XKB_STATE_MODS_EFFECTIVE) > 0))) {
        chl_layout ml = chrome_of(w);
        int mtab = -1;
        chl_part mp = chl_hit(&ml, w->ptr_x, w->ptr_y, &mtab);
        if (button == UI_BTN_MIDDLE && (mp == CHL_PART_TAB || mp == CHL_PART_TAB_CLOSE) && mtab >= 0) {
            uitab_close(w, mtab);
            redraw(w);
            return;
        }
        if (mp == CHL_PART_CONTENT && !star_shown(w) && w->config_page == PANEL_BOOKMARKS
            && bookmarks_open_background(w, w->ptr_x, w->ptr_y)) return;
        if (mp == CHL_PART_CONTENT && !star_shown(w) && fip_hot_at(w, w->ptr_x, w->ptr_y) == CHL_FIND_NONE) {
            const char *h = link_at_point(w, w->ptr_x, w->ptr_y);
            char *own = (h != NULL) ? strdup(h) : NULL;
            if (own != NULL) {
                open_link_background(w, own);
                free(own);
                redraw(w);
                return;
            }
        }
        if (button == UI_BTN_MIDDLE) return;
    }
    if (button == UI_BTN_RIGHT) {
        if (state == WL_POINTER_BUTTON_STATE_PRESSED)
            pagemenu_open(w, w->ptr_x, w->ptr_y, w->xkb_state != NULL
                          && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT, XKB_STATE_MODS_EFFECTIVE) > 0);
        else pagemenu_release(w, w->ptr_x, w->ptr_y);
        return;
    }
    if (button != UI_BTN_LEFT) return;
    if (getenv("FREEDOM_TRACE_PTR") != NULL) fprintf(stderr, "ptr %s %.0f,%.0f\n", state == WL_POINTER_BUTTON_STATE_PRESSED ? "down" : "up", w->ptr_x, w->ptr_y);
    if (state == WL_POINTER_BUTTON_STATE_RELEASED) {
        if (w->dragging_scroll) { w->dragging_scroll = 0; redraw(w); }
        if (w->iscroll_drag) { w->iscroll_drag = 0; redraw(w); return; }
        if (w->tab_press >= 0) { w->tab_press = -1; w->tab_dragging = 0; update_hover(w); }
        if (select_release(w)) return;
        if (ext_panel_release(w, w->ptr_x, w->ptr_y)) return;
        field_release(w);
        (void)textsel_release(w);
        if (frame_capture_release(w, w->ptr_x, w->ptr_y)) { dispatch_mouse_release(w, DOM_NODE_NONE, 0, 0); return; }
        /* pointerup/mouseup on the element under the pointer -- content area only, like the
         * press: a release on the tab strip or the toolbar has no DOM element. Then the click. */
        dom_node_id up_nid = DOM_NODE_NONE;
        if (w->caps.js && w->live.tab_worker != NULL && !freebug_owns_surface(w, w->ptr_focus)
            && w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H && !w->site_panel_open
            && fip_hot_at(w, w->ptr_x, w->ptr_y) == CHL_FIND_NONE)
            up_nid = event_node_at(w, w->ptr_x, w->ptr_y);
        dispatch_mouse_release(w, up_nid, (int)w->ptr_x, (int)w->ptr_y);
        if (w->press_twice && up_nid != DOM_NODE_NONE)
            dispatch_mouse_event(w, up_nid, "dblclick", (int)w->ptr_x, (int)w->ptr_y, 0);
        w->press_twice = 0;
        return;
    }
    /* state == WL_POINTER_BUTTON_STATE_PRESSED below. An open extension popup takes the press:
     * inside it goes to its worker, outside it dismisses it (spec/ext_pages.md 7). */
    if (pagemenu_press(w, w->ptr_x, w->ptr_y)) return;
    if (select_press(w, w->ptr_x, w->ptr_y)) return;
    if (inspect_press(w, w->ptr_x, w->ptr_y)) return;
    if (picker_shown(w) && w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H) {
        int c = w->xkb_state != NULL && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_CTRL, XKB_STATE_MODS_EFFECTIVE) > 0;
        int s = w->xkb_state != NULL && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT, XKB_STATE_MODS_EFFECTIVE) > 0;
        w->sel_release = 1;                  /* the page never saw the press: nor its release */
        if (picker_press(w, w->ptr_x, w->ptr_y, c, s)) return;
    }
    if (addons_press(w, w->ptr_x, w->ptr_y)) return;
    if (star_press(w, w->ptr_x, w->ptr_y)) return;
    if (ext_panel_press(w, w->ptr_x, w->ptr_y)) { redraw(w); return; }
    /* Dispatch mousedown before any chrome logic so JS handlers see the press even
     * when the UI consumes the release (e.g. toolbar click). Only content-area
     * presses get dispatched (chrome has no DOM element). */
    if (w->caps.js && w->live.tab_worker != NULL && !freebug_owns_surface(w, w->ptr_focus)) {
        if (w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H && !w->site_panel_open && !w->menu_open
            && fip_hot_at(w, w->ptr_x, w->ptr_y) == CHL_FIND_NONE
            && frame_press(w, w->ptr_x, w->ptr_y)) return;   /* the frame's, never the top's */
        if (w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H && !w->site_panel_open
            && fip_hot_at(w, w->ptr_x, w->ptr_y) == CHL_FIND_NONE) {
            const rd_block *pressed = input_at_point(w, w->ptr_x, w->ptr_y);
            dom_node_id nid = (pressed != NULL) ? pressed->node_id : event_node_at(w, w->ptr_x, w->ptr_y);
            uint64_t at = now_ms();
            w->press_twice = at - w->press_ms < UI_DBLCLICK_MS && fabs(w->ptr_x - w->press_x) < 4.0 && fabs(w->ptr_y - w->press_y) < 4.0;
            w->press_ms = w->press_twice ? 0 : at;      /* a third press starts again */
            w->press_x = w->ptr_x;
            w->press_y = w->ptr_y;
            if (nid != DOM_NODE_NONE)
                dispatch_mouse_event(w, nid, IQ_T_DOWN, (int)w->ptr_x, (int)w->ptr_y, 0);
        }
    }

    /* Chrome hit-test: one geometry with the painter (spec/chrome_layout.md). */
    chl_layout cl = chrome_of(w);
    int hit_tab = -1;
    chl_part part = chl_hit(&cl, w->ptr_x, w->ptr_y, &hit_tab);
    if (part == CHL_PART_STAR && !bookmark_star_state(w)) part = CHL_PART_URL; /* hidden star */

    /* The open site panel captures the click: an action runs, a click inside stays, any
     * click elsewhere (the badge included) only dismisses it, like a Firefox popup. */
    if (w->site_panel_open) {
        sp_panel sp;
        sp_geom sg;
        int h = site_panel_now(w, &sp, &sg) ? sp_hit(&sg, w->ptr_x, w->ptr_y) : SP_HIT_OUTSIDE;
        if (h == SP_HIT_PANEL) return;
        w->site_panel_open = 0;
        w->site_panel_hot = -1;
        if (h >= SP_HIT_ACTION0 && h < sg.action_count) site_panel_act(w, sp.actions[h]);
        redraw(w);
        return;
    }

    /* Tabs: the "+" opens a tab, a tab's close button closes it, its body selects it and
     * arms a drag-reorder; the end indicators bring the next hidden tab into view. */
    if (part == CHL_PART_NEW_TAB) { tab_new(w, NULL); return; }
    if (part == CHL_PART_TAB_CLOSE && hit_tab >= 0) { uitab_close(w, hit_tab); return; }
    if (part == CHL_PART_TAB && hit_tab >= 0) {
        tab_switch(w, hit_tab);
        w->tab_press = (w->active_tab == hit_tab) ? hit_tab : -1;
        w->tab_press_x = w->ptr_x;
        w->tab_dragging = 0;
        return;
    }
    if (part == CHL_PART_TABS_LEFT)  { tab_switch(w, cl.tab_first - 1); return; }
    if (part == CHL_PART_TABS_RIGHT) { tab_switch(w, cl.tab_first + cl.tabs_visible); return; }

    if (fip_click(w, w->ptr_x, w->ptr_y)) return;

    /* While the application menu is open it captures the click: a row runs its action,
     * a click elsewhere in the panel does nothing, a click outside closes it. */
    if (w->menu_open) {
        am_layout ml = menu_layout_of(w);
        am_part mpart = AM_PART_NONE;
        int row = am_hit(&ml, w->ptr_x, w->ptr_y, &mpart);
        int inside = (w->ptr_x >= ml.panel.x && w->ptr_x < ml.panel.x + ml.panel.w
                   && w->ptr_y >= ml.panel.y && w->ptr_y < ml.panel.y + ml.panel.h);
        if (!inside) w->menu_open = 0;
        else if (row >= 0 && mpart != AM_PART_NONE) menu_activate(w, row, mpart);
        redraw(w);
        return;
    }

    /* Dragging a window border starts an interactive resize (CSD only; the
     * compositor owns the edges under server-side decorations). Checked before the
     * scrollbar so the extreme edge always resizes; the rest of the gutter drags. */
    if (w->use_csd && !w->maximized) {
        uint32_t edge = resize_edge_at(w, w->ptr_x, w->ptr_y);
        if (edge != XDG_TOPLEVEL_RESIZE_EDGE_NONE) {
            if (w->seat != NULL)
                xdg_toplevel_resize(w->xdg_toplevel, w->seat, serial, edge);
            return;
        }
    }

    /* The scrollbar captures the press: grabbing the thumb starts a drag; clicking
     * the track jumps the thumb under the cursor and then drags. */
    {
        double tx, ty, trh, thy, thh;
        if (scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)
            && w->ptr_x >= tx && w->ptr_x <= tx + UI_SCROLLBAR_W
            && w->ptr_y >= ty && w->ptr_y <= ty + trh) {
            w->scroll_grab_dy = (w->ptr_y >= thy && w->ptr_y <= thy + thh)
                                ? (w->ptr_y - thy)   /* grabbed the thumb */
                                : (thh / 2.0);       /* clicked the track: center on cursor */
            w->dragging_scroll = 1;
            scrollbar_drag_to(w);
            return;
        }
    }

    if (iscroll_press(w)) return;

    /* Row 1: window controls (CSD) and the free strip, which moves the window. */
    if (w->ptr_y < cl.toolbar_top) {
        switch (part) {
            case CHL_PART_WIN_CLOSE: w->running = 0; break;
            case CHL_PART_WIN_MAX:
                if (w->maximized) xdg_toplevel_unset_maximized(w->xdg_toplevel);
                else              xdg_toplevel_set_maximized(w->xdg_toplevel);
                break;
            case CHL_PART_WIN_MIN: xdg_toplevel_set_minimized(w->xdg_toplevel); break;
            case CHL_PART_DRAG:
                if (w->seat != NULL) xdg_toplevel_move(w->xdg_toplevel, w->seat, serial);
                break;
            default: break;
        }
        return;
    }

    if (w->ptr_y < cl.content_top) {
        switch (part) {
            case CHL_PART_MENU:
                w->menu_open = 1;
                w->menu_hot_row = -1;
                w->menu_hot_part = AM_PART_NONE;
                w->url_bar_focused = 0;
                break;
            case CHL_PART_RELOAD: /* the button is Stop while loading (Firefox) */
                if (!stop_loading(w)) load_current(w); /* full TLS/PQ policy re-applied (F5/Ctrl+R) */
                break;
            case CHL_PART_FWD:    history_step(w, 1); break;
            case CHL_PART_BACK:   history_step(w, -1); break;
            case CHL_PART_OFFER:        /* a store page: add or remove its extension */
                addons_store_click(w);
                break;
            case CHL_PART_STAR:         /* keeps the page (same as Ctrl+B) */
                star_open(w);
                break;
            case CHL_PART_ACTION:       /* an extension's popup, anchored under its button */
                if (hit_tab >= 0) ext_panel_open(w, hit_tab);
                break;
            case CHL_PART_IDENTITY:     /* the site identity panel (spec/site_panel.md) */
                open_site_panel(w);
                break;
            case CHL_PART_URL: {
                if (!w->url_bar_focused) {
                    /* The first click selects the whole address so typing replaces it. */
                    w->url_bar_focused = 1;
                    w->focused_input = -1;
                    w->bs.url_bar_anchor = 0;
                    w->bs.url_bar_cursor = w->bs.url_bar_len;
                    break;
                }
                w->focused_input = -1; /* the URL bar takes the keyboard */
                const char *titles[UI_MAX_TABS];
                int loading[UI_MAX_TABS];
                bui_chrome_view v;
                chrome_view_fill(w, &cl, titles, loading, &v);
                cairo_t *cr = cairo_create(w->cairo_surface);
                w->bs.url_bar_cursor = bui_url_index_at(cr, &v, w->ptr_x);
                cairo_destroy(cr);
                w->bs.url_bar_anchor = w->bs.url_bar_cursor;  /* a click collapses any selection */
                break;
            }
            default: w->url_bar_focused = 0; break;
        }
    } else {
        /* Omnibox autocomplete dropdown: a click on a favorite row commits it (the
         * dropdown overlays the content top, so this is checked before content). */
        if (w->url_bar_focused && w->omni_sugg_n > 0) {
            double dtop = cl.content_top;
            if (w->ptr_x >= cl.url.x && w->ptr_x < cl.url.x + cl.url.w &&
                w->ptr_y >= dtop && w->ptr_y < dtop + UI_OMNI_ROW_H * (double)w->omni_sugg_n) {
                int row = (int)((w->ptr_y - dtop) / UI_OMNI_ROW_H);
                if (row >= 0 && row < w->omni_sugg_n) {
                    browser_set_url_bar(&w->bs, w->omni_sugg[row]);
                    w->omni_sugg_n = 0;
                    w->omni_sel = -1;
                    go_omnibox(w);
                    w->url_bar_focused = 0;
                    redraw(w);
                    return;
                }
            }
        }
        if (panel_shown(w)) {
            w->url_bar_focused = 0;
            panel_press(w, w->ptr_x, w->ptr_y);
            redraw(w);
            return;
        }
        /* Content area. A click first hit-tests the form controls: an editable box
         * takes focus, a submit button submits its form. Otherwise a hyperlink is
         * followed (the security decision lives in the pure ln_resolve).
         * Before clearing focus, dispatch blur on the old focused input so JS sees
         * the loss of focus. */
        dom_node_id old_nid = DOM_NODE_NONE;
        if (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count) {
            const rd_block *b = w->inputs[w->focused_input].blk;
            if (b != NULL) old_nid = b->node_id;
        }
        w->url_bar_focused = 0;
        w->focused_input = -1;
        const rd_block *ctl = input_at_point(w, w->ptr_x, w->ptr_y);
        if (ctl != NULL) {
            if (ctl->input_type == PV_IN_SUBMIT) {
                /* Dispatch blur before submit. */
                if (old_nid != DOM_NODE_NONE)
                    dispatch_js_event(w, old_nid, "blur", NULL, 0, NULL);
                submit_form(w, ctl);
            } else if (ctl->input_type == PV_IN_CHECKBOX || ctl->input_type == PV_IN_RADIO) {
                toggle_choice(w, ctl);
                click_control(w, ctl);           /* the page's own state and listeners */
            } else if (ctl->input_type == PV_IN_SELECT) {
                click_control(w, ctl);
                select_open(w, ctl);
            } else if (ctl->input_type == PV_IN_FILE) {
                click_control(w, ctl);
                files_press(w, ctl);
            } else if (input_is_editable(ctl->input_type) && ctl->ctl_lock != 2) {
                field_focus(w, ctl, old_nid);
                field_press(w, w->ptr_x, w->ptr_y, w->xkb_state != NULL
                            && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT,
                                                            XKB_STATE_MODS_EFFECTIVE) > 0);
            }
            if (input_is_editable(ctl->input_type) || ctl->input_type == PV_IN_BUTTON) click_control(w, ctl);
        } else {
            /* Clicking non-input: dispatch blur on old if any. */
            if (old_nid != DOM_NODE_NONE)
                dispatch_js_event(w, old_nid, "blur", NULL, 0, NULL);
            /* Resolved BEFORE the click: a handler may replace the document. */
            int hit_bid = -1;
            (void)frag_at_point(w, w->ptr_x, w->ptr_y, &hit_bid);
            const rd_block *proxy = submit_proxy_for_box(w->doc, hit_bid);
            /* A link or a button is pressed, not selected. */
            if (proxy == NULL && link_at_point(w, w->ptr_x, w->ptr_y) == NULL)
                textsel_press(w, w->ptr_x, w->ptr_y, w->xkb_state != NULL
                              && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT,
                                                              XKB_STATE_MODS_EFFECTIVE) > 0);
            else
                textsel_clear(w);
            dispatch_click(w, w->ptr_x, w->ptr_y, (proxy != NULL) ? (int)proxy->node_id : -1);
        }
    }
    redraw(w);
}

/* One body line of scroll, in pixels (the common step unit). */
double scroll_line_px(const browser_window *w) {
    return w->theme.body_font * w->theme.line_spacing;
}

/* Largest scroll offset of the current document (0 when it fits). */
double scroll_max(const browser_window *w) {
    double top, h;
    content_geometry(w, &top, &h);
    double m = w->content_total_h - h;
    return m > 0.0 ? m : 0.0;
}

/* Cancel by observation (spec/smooth_scroll.md): a scroll offset the animation did not
 * write means another path moved the page (find, scrollbar, anchor, script, clamp at the
 * end), and the animation is dropped where the page now is. */
static void smooth_scroll_sync(browser_window *w) {
    if (sms_active(&w->sscroll) && fabs(w->scroll - w->sscroll.pos) > 0.5)
        sms_jump(&w->sscroll, w->scroll);
}

/* One animation frame; returns 1 while still animating. */
static int smooth_scroll_step(browser_window *w) {
    smooth_scroll_sync(w);
    if (!sms_active(&w->sscroll)) return 0;
    /* On whole pixels: between two, every glyph and picture of the page is resampled in each frame. */
    w->scroll = round(sms_sample(&w->sscroll, (double)now_ms()));
    redraw(w);
    smooth_scroll_sync(w); /* paint clamped it at the end of the page */
    return sms_active(&w->sscroll);
}

/* Where the page is heading: a running animation's target, else where it is. Steps
 * accumulate on it, so three presses of Down are three lines. */
double scroll_goal(browser_window *w) {
    smooth_scroll_sync(w);
    return sms_active(&w->sscroll) ? sms_goal(&w->sscroll) : w->scroll;
}

/* Scrolls the page to target (clamped to the document) over dur_ms, animated unless
 * disabled. */
void scroll_animate_to_ms(browser_window *w, double target, double dur_ms) {
    double mx = scroll_max(w);
    target = round(target);
    if (target > mx) target = mx;
    if (target < 0.0) target = 0.0;
    if (w->smooth_off) {
        sms_jump(&w->sscroll, target);
        w->scroll = target;
        redraw(w);
        return;
    }
    if (!sms_active(&w->sscroll)) sms_jump(&w->sscroll, w->scroll);
    sms_retarget(&w->sscroll, target, (double)now_ms(), dur_ms);
    if (!smooth_scroll_step(w) && w->scroll != target) { /* jumped (same instant) */
        w->scroll = target;
        redraw(w);
    }
}

void scroll_animate_to(browser_window *w, double target) {
    scroll_animate_to_ms(w, target, FC_SMOOTH_SCROLL_MS);
}

static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32_t axis, wl_fixed_t value) {
    (void)p; (void)time;
    if (axis != WL_POINTER_AXIS_VERTICAL_SCROLL) return;
    browser_window *w = (browser_window *)data;
    if (lock_used(w)) return;
    if (freebug_owns_surface(w, w->ptr_focus)) { freebug_pointer_axis(w, value); return; }
    if (w->unlock != NULL) return;
    if (w->ptr_y < toolbar_top(w) + UI_TOOLBAR_H) return; /* the wheel scrolls the page, not the chrome */

    double v = wl_fixed_to_double(value);
    int finger = w->axis_source == WL_POINTER_AXIS_SOURCE_FINGER || w->axis_source == WL_POINTER_AXIS_SOURCE_CONTINUOUS;
    double notch = w->theme.scroll_step_lines * scroll_line_px(w);
    if (pagemenu_shown(w)) return;
    if (picker_wheel(w, finger ? v : v < 0.0 ? -3.0 * FPK_ROW_H : 3.0 * FPK_ROW_H)) return;
    if (select_wheel(w, finger ? v : v < 0.0 ? -notch : notch)) return;
    if (ext_panel_wheel(w, w->ptr_x, w->ptr_y, finger ? v : v < 0.0 ? -notch : notch)) return;
    if (field_wheel(w, w->ptr_x, w->ptr_y, finger ? v : v < 0.0 ? -notch : notch)) return;
    if (finger) {
        /* A touchpad reports surface pixels many times per gesture: the finger is the
         * animation. Before seat v5 every one of these advanced a whole wheel step. */
        if (!iscroll_by(w, w->ptr_x, w->ptr_y, v, 0)) {
            double t = scroll_goal(w) + v;
            if (t < 0.0) t = 0.0;
            sms_jump(&w->sscroll, t);
            w->scroll = t;      /* the upper bound is clamped during paint */
            redraw(w);
        }
    } else {
        double step = v < 0.0 ? -notch : notch;
        if (!iscroll_by(w, w->ptr_x, w->ptr_y, step, 1)) scroll_animate_to(w, scroll_goal(w) + step);
    }

    /* Dispatch wheel + scroll events to the element under the pointer. */
    if (w->caps.js && w->live.tab_worker != NULL) {
        dom_node_id nid = event_node_at(w, w->ptr_x, w->ptr_y);
        if (nid != DOM_NODE_NONE) {
            dispatch_mouse_event(w, nid, "wheel", (int)w->ptr_x, (int)w->ptr_y, -1);
            if (nid != DOM_NODE_PAGE) dispatch_js_event(w, nid, "scroll", NULL, 0, NULL);
        }
    }
}

static void ptr_frame(void *d, struct wl_pointer *p) {
    (void)p;
    ((browser_window *)d)->axis_source = WL_POINTER_AXIS_SOURCE_WHEEL; /* per frame (v5) */
}

/* Seat v5: the source of the axis events of this pointer frame (wheel vs touchpad). */
static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source) {
    (void)p;
    ((browser_window *)d)->axis_source = source;
}

static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis) {
    (void)d; (void)p; (void)time; (void)axis;
}

static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete) {
    (void)d; (void)p; (void)axis; (void)discrete;
}

static const struct wl_pointer_listener pointer_listener = {
    .enter = ptr_enter,
    .leave = ptr_leave,
    .motion = ptr_motion,
    .button = ptr_button,
    .axis = ptr_axis,
    .frame = ptr_frame,
    .axis_source = ptr_axis_source,
    .axis_stop = ptr_axis_stop,
    .axis_discrete = ptr_axis_discrete,
};

/* --- seat --- */

static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps) {
    browser_window *w = (browser_window *)data;
    if ((caps & WL_SEAT_CAPABILITY_POINTER) && w->pointer == NULL) {
        w->pointer = wl_seat_get_pointer(seat);
        wl_pointer_add_listener(w->pointer, &pointer_listener, w);
    }
    if ((caps & WL_SEAT_CAPABILITY_KEYBOARD) && w->keyboard == NULL) {
        w->keyboard = wl_seat_get_keyboard(seat);
        wl_keyboard_add_listener(w->keyboard, &keyboard_listener, w);
    }
}
static void seat_name(void *d, struct wl_seat *s, const char *name) {
    (void)d; (void)s; (void)name;
}
static const struct wl_seat_listener seat_listener = { seat_caps, seat_name };

/* --- registry --- */

static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                            const char *iface, uint32_t version) {
    browser_window *w = (browser_window *)data;
    if (strcmp(iface, wl_compositor_interface.name) == 0) {
        w->compositor = wl_registry_bind(reg, name, &wl_compositor_interface, 4);
    } else if (strcmp(iface, wl_shm_interface.name) == 0) {
        w->shm = wl_registry_bind(reg, name, &wl_shm_interface, 1);
    } else if (strcmp(iface, xdg_wm_base_interface.name) == 0) {
        w->wm_base = wl_registry_bind(reg, name, &xdg_wm_base_interface, 1);
        xdg_wm_base_add_listener(w->wm_base, &wm_base_listener, w);
    } else if (strcmp(iface, wl_seat_interface.name) == 0) {
        /* v5: wl_pointer.axis_source tells a touchpad from a wheel, and wl_keyboard
         * repeat_info (v4) delivers the compositor's key repeat. Every v5 event has a
         * listener; never bind above what the compositor offers. */
        w->seat = wl_registry_bind(reg, name, &wl_seat_interface, version < 5 ? version : 5);
        wl_seat_add_listener(w->seat, &seat_listener, w);
    } else if (strcmp(iface, wl_data_device_manager_interface.name) == 0) {
        w->data_device_manager = wl_registry_bind(reg, name, &wl_data_device_manager_interface, 1);
    } else if (strcmp(iface, zxdg_decoration_manager_v1_interface.name) == 0) {
        w->deco_mgr = wl_registry_bind(reg, name, &zxdg_decoration_manager_v1_interface, 1);
    }
}
static void registry_remove(void *d, struct wl_registry *r, uint32_t name) {
    (void)d; (void)r; (void)name;
}
static const struct wl_registry_listener registry_listener = {
    .global = registry_global,
    .global_remove = registry_remove,
};

/* --- public API --- */

static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc) {
    for (size_t i = 0; i < fb_buffer_count(fc); ++i) {
        const fb_entry *e = fb_buffer_at(fc, i);
        fprintf(fp, "%s [%s] %s:%d:%d  %s\n", who, fb_level_name(e->level), e->file != NULL ? e->file : "",
                e->line, e->col, e->text);
    }
}

/* The page has nothing left to do: loaded, no background job, no JS tick due, no deferred
 * repaint. A video or animation keeps repainting and so is never idle (correctly: it is not
 * "finished rendering"). */
static int gui_is_idle(const browser_window *w) {
    if (w->loading || w->doc == NULL || w->redraw_wanted) return 0;
    if (w->live.tab_worker != NULL && tab_async_busy(w->live.tab_worker)) return 0;
    if (w->live.js_tick_due_ms != 0 || w->live.imgs_pending != 0 || w->fonts_pending) return 0;
    return w->last_paint_ms >= w->nav_start_ms;
}
static int gui_timing_step(browser_window *w, uint64_t now) {
    if (w->timing_path[0] == '\0' || w->timing_done || w->nav_start_ms == 0) return -1;
    if (!gui_is_idle(w)) { w->idle_paint_ms = 0; return 50; }
    if (w->idle_paint_ms != w->last_paint_ms) { w->idle_paint_ms = w->last_paint_ms; w->idle_seen_ms = now; }
    if (now - w->idle_seen_ms < TIMING_QUIET_MS) return 50;
    FILE *fp = fopen(w->timing_path, "w");
    if (fp != NULL) {
        unsigned long long first = (w->first_doc_paint_ms >= w->nav_start_ms && w->first_doc_paint_ms != 0)
                                   ? (unsigned long long)(w->first_doc_paint_ms - w->nav_start_ms) : 0ull;
        fprintf(fp, "{\"ms\":%llu,\"first_ms\":%llu}\n",
                (unsigned long long)(w->last_paint_ms - w->nav_start_ms), first);
        fclose(fp);
    }
    w->timing_done = 1;
    if (getenv("FREEDOM_GUI_EXIT_AT_IDLE") != NULL) w->running = 0;
    return -1;
}
/* FREEDOM_GUI_DUMP_DOM=<file>: the live window's paint-ready tree and layout, as --dump-dom and --dump-layout print them for a page
 * loaded headless (a page that needs its own scripts and frames only exists here). */
static void eval_dump_render_tree(const browser_window *w) {
    const char *path = getenv("FREEDOM_GUI_DUMP_DOM");
    if (path == NULL || path[0] == '\0' || w->doc == NULL) return;
    size_t cap = dd_format(w->doc, NULL, 0) + 1;
    char *buf = (char *)malloc(cap);
    if (buf == NULL) return;
    (void)dd_format(w->doc, buf, cap);
    FILE *fp = fopen(path, "w");
    if (fp != NULL) {
        fputs(buf, fp);
        if (w->lc_layout != NULL) print_layout(fp, w->doc, w->lc_layout, content_width(w));
        fclose(fp);
    }
    free(buf);
}

static uint64_t env_ms(const char *name, uint64_t dflt) {
    const char *am = getenv(name);
    char *end = NULL;
    unsigned long v = am != NULL ? strtoul(am, &end, 10) : 0;
    return am != NULL && end != am && *end == '\0' && v <= 600000ul ? (uint64_t)v : dflt;
}

/* FREEDOM_GUI_EVAL runs once after the load; FREEDOM_GUI_EVAL2, when set, once more later, to read what the first one left
 * running in the page. The consoles are written after the last. */
static int gui_eval_step(browser_window *w, uint64_t now) {
    if (w->gui_eval_done >= 2) return -1;
    int second = w->gui_eval_done;
    const char *expr = getenv(second ? "FREEDOM_GUI_EVAL2" : "FREEDOM_GUI_EVAL"), *later = getenv("FREEDOM_GUI_EVAL2");
    const char *out = getenv("FREEDOM_GUI_EVAL_OUT");
    if (expr == NULL || expr[0] == '\0' || out == NULL || out[0] == '\0') {
        w->gui_eval_done = 2;
        return -1;
    }
    uint64_t after = env_ms("FREEDOM_GUI_EVAL_AFTER_MS", GUI_EVAL_DEFAULT_AFTER_MS);
    if (second) after = env_ms("FREEDOM_GUI_EVAL2_AFTER_MS", after + GUI_EVAL_DEFAULT_AFTER_MS);
    if (w->page_load_mono_ms == 0 || w->live.tab_worker == NULL) return 100;
    if (now < w->page_load_mono_ms || now - w->page_load_mono_ms < after) return 100;
    w->gui_eval_done = second + 1;
    tab_eval_result r;
    FILE *fp = fopen(out, second ? "a" : "w");
    if (fp == NULL) return -1;
    tab_status es = tab_eval(w->live.tab_worker, expr, strlen(expr), &r);
    if (es == TAB_OK) {
        fprintf(fp, "%s%s\n", r.is_exception ? "EXCEPTION: " : "", r.value != NULL ? r.value : "");
        tab_eval_result_free(&r);
        freebug_touch_page(w);
    } else {
        fprintf(fp, "(evaluation failed: tab status %d)\n", (int)es);
    }
    if (second || later == NULL || later[0] == '\0') {
        /* The page's console and its frames' (spec/frame_broker.md section 7): an error on a live site is
         * otherwise invisible outside the Freebug window. */
        eval_dump_console(fp, "page", &w->live.console);
        eval_dump_console(fp, "frame", fh_console(w->live.frames));
        eval_dump_render_tree(w);
    }
    fclose(fp);
    return -1;
}

/* The sealed HTTP cache on or off (the setting, and the start). Off empties it and detaches it;
 * the store itself is closed at exit, when no fetch thread can be reading it. */
void http_cache_enable(browser_window *w, int on) {
    if (!on) {
        cf_attach_redirect_memory(NULL);
        cf_set_store(NULL);
        if (w->http_cache != NULL) hc_clear(w->http_cache);
        return;
    }
    if (getenv("FREEDOM_NO_CACHE") != NULL || !w->profile_rw) return;
    char dir[PATH_MAX], cache_dir[PATH_MAX + 8];
    if (w->http_cache == NULL) {
        if (freedom_write_dir(dir, sizeof dir) != 0) return;
        int n = snprintf(cache_dir, sizeof cache_dir, "%s/cache", dir);
        if (n <= 0 || (size_t)n >= sizeof cache_dir || hc_open(&w->http_cache, cache_dir, w->profile.key) != HC_OK) return;
    }
    cf_set_store(w->http_cache);
    cf_attach_redirect_memory(w->http_cache);
}

/* Release what ui_run_browser opened before the window exists (profile, sealed cache, prefs) so a
 * failed start -- no compositor, no xkb -- exits without leaking them. */
static void startup_abort_release(browser_window *w) {
    mkc_free(w->mask_cache);
    w->mask_cache = NULL;
    bbc_free(w->blur_cache);
    w->blur_cache = NULL;
    prefs_free(&w->prefs);
    cf_attach_redirect_memory(NULL);
    cf_set_store(NULL);
    hc_close(w->http_cache);
    w->http_cache = NULL;
    profile_close(&w->profile);
}

/* A relative local path on the command line becomes its canonical absolute path, as in
 * Firefox: the URL bar, the link status strip and every relative reference then name a
 * real location instead of one that only means something in the launch directory. A
 * URL, or a path realpath cannot resolve, is returned unchanged. */
static const char *absolute_start(const char *start, char *abs, size_t cap) {
    if (start == NULL || strstr(start, "://") != NULL || start[0] == '/' || cap < PATH_MAX)
        return start;
    return realpath(start, abs) != NULL ? abs : start;
}

/* The remembered choices, or the safe defaults of prefs_init, on the window. */
static void prefs_to_window(browser_window *w) {
    const char *ssv = getenv("FREEDOM_SMOOTH_SCROLL");
    w->theme_mode  = w->prefs.theme_mode;
    w->force_theme = w->prefs.force_theme;
    w->reader      = w->prefs.reader;
    w->caps.images = w->prefs.images != 0;
    w->caps.css    = w->prefs.css != 0;
    w->zoom_pct    = zm_clamp(w->prefs.zoom_pct); /* Ctrl +/-/0 steps the ladder */
    w->smooth_off  = !w->prefs.smooth || (ssv != NULL && strcmp(ssv, "0") == 0);
    idn_defaults(&w->identity);
    identity_load(w);          /* the persisted identity override ("" => anti_fp default) */
    apply_theme(w);
}

/* What the profile holds. Fail closed: an unreadable/foreign prefs.bin leaves the safe defaults AND
 * disables saving (never clobber); opened = 0 (no directory, or the user went on without the
 * password) means memory-only. */
static void profile_start(browser_window *w, int opened) {
    if (opened && profile_load(&w->profile, &w->prefs) == PROFILE_OK) {
        w->profile_rw = 1;
        /* Sealed HTTP cache + permanent-redirect memory next to the profile: the cache
         * is keyed by the profile key, so a foreign key empties it (spec/http_cache.md). */
        if (w->prefs.disk_cache) http_cache_enable(w, 1);
    }
    bookmarks_load(w);
}

ui_status ui_run_browser(const char *start_url_arg) {
    char start_abs[PATH_MAX];
    const char *start_url = absolute_start(start_url_arg, start_abs, sizeof start_abs);
    browser_window w;
    memset(&w, 0, sizeof w);
    /* The worker's fork + exec + sandbox setup (~14 ms) runs while the profile key is derived and
     * the window comes up, instead of in front of the first render (spec/tab.md). */
    tab_prewarm();
    w.decoder_cmd_fd = -1;
    w.decoder_out_fd = -1;
    aus_init(&w.audio, AUS_PIPE_HLS);
    /* The window opens wide enough that its CONTENT is the benchmark viewport
     * (FC_PNG_PAGE_W): the headless PNG, `make parity` and the GUI then evaluate the same
     * `@media` queries, give or take a dozen px. At 900 a site like Slashdot crossed its 919px breakpoint and the GUI
     * showed the icon-only mobile nav that no benchmark image ever shows. */
    w.width = (int)FC_PNG_PAGE_W + 12;
    w.height = 780;
    w.running = 1;
    w.use_csd = 1;
    w.mask_cache = mkc_new(FC_MASK_CACHE_BYTES, FC_MASK_CACHE_ENTRIES);
    w.blur_cache = bbc_new(FC_BLUR_CACHE_BYTES, FC_BLUR_CACHE_ENTRIES);
    w.caps = rdp_caps_safe();   /* Privacy by Default: images/CSS/JS off */

    /* Persisted profile (Hito 10): the remembered choices apply before the first paint. One with a
     * master password waits for it until there is a window to ask in. */
    prefs_init(&w.prefs);
    char profile_dir[PATH_MAX];
    profile_status opened = freedom_write_dir(profile_dir, sizeof profile_dir) == 0
                          ? profile_open(&w.profile, profile_dir) : PROFILE_ERR_DIR;
    if (opened != PROFILE_ERR_LOCKED) profile_start(&w, opened == PROFILE_OK);
    prefs_to_window(&w);
    w.scroll = 0.0;
    w.focused_input = -1;       /* no form control focused */
    w.tab_count = 1;            /* the foreground tab lives in the window's own fields */
    w.live.uid = ++w.next_tab_uid;
    w.live.mouse_hover_node = DOM_NODE_NONE;
    w.pm_node = DOM_NODE_NONE;
    inspect_reset(&w);
    pl_init(&w.popups);
    mp_init(&w.ports);
    w.tab_press = -1;
    w.site_panel_hot = -1;
    w.active_tab = 0;
    fc_init(&w.fc);             /* animation frame scheduler (Phase R1) */
    w.axis_source = WL_POINTER_AXIS_SOURCE_WHEEL;

    /* Key auto-repeat: a monotonic timerfd polled alongside the Wayland fd. Defaults
     * apply until the compositor sends keyboard_repeat_info. A failed create (-1) just
     * disables repeat -- one event per press, as before. */
    w.repeat_timer_fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    w.repeat_key = 0;
    w.repeat_rate = 25;         /* repeats/second */
    w.repeat_delay = 600;       /* ms before the first repeat */

    /* A clipboard paster that closes the pipe early would otherwise SIGPIPE us out of
     * data_source_send; ignore it process-wide (curl is also happier this way). A
     * fetch worker writing to a closed result pipe at shutdown benefits too. */
    signal(SIGPIPE, SIG_IGN);

    /* Async fetch: thread-safe global transport init on the main thread (before any
     * worker), and the non-blocking result pipe the loop polls. If the pipe cannot be
     * created, fetch_launch fails closed and loads report an error rather than block. */
    sf_global_init();
    w.img_pipe[0] = w.img_pipe[1] = -1;
    if (pipe2(w.img_pipe, O_CLOEXEC) == 0) fcntl(w.img_pipe[0], F_SETFL, O_NONBLOCK);
    w.fetch_pipe[0] = w.fetch_pipe[1] = -1;
    if (pipe(w.fetch_pipe) == 0) {
        fcntl(w.fetch_pipe[0], F_SETFL, O_NONBLOCK); /* drain without blocking the loop */
        fcntl(w.fetch_pipe[0], F_SETFD, FD_CLOEXEC);
        fcntl(w.fetch_pipe[1], F_SETFD, FD_CLOEXEC);
    }
    /* Streaming progressive render: eventfd the fetch thread signals when new
     * body data arrives; the main loop picks it up and re-renders the page. */
    pthread_mutex_init(&w.aa_lock, NULL);
    w.video_evfd = -1;
    w.video_thread = 0;

    if (browser_init(&w.bs) != BROWSER_OK) { startup_abort_release(&w); return UI_ERR_OOM; }

    if (start_url != NULL) {
        /* Strip userinfo (user:password@) before storing in history so
         * credentials never leak into the URL bar or the history list. */
        char clean_url[SF_MAX_URL];
        if (url_extract_userinfo(start_url, clean_url, sizeof clean_url,
                                 NULL, NULL) == URL_OK)
            browser_navigate(&w.bs, clean_url);
        else
            browser_navigate(&w.bs, start_url);
    }

    w.xkb_ctx = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    if (w.xkb_ctx == NULL) { browser_free(&w.bs); startup_abort_release(&w); return UI_ERR_OOM; }

    w.display = wl_display_connect(NULL);
    if (w.display == NULL) {
        browser_free(&w.bs); xkb_context_unref(w.xkb_ctx); startup_abort_release(&w);
        return UI_ERR_DISPLAY;
    }

    /* Raise the Wayland output buffer from the default (4096 on this version)
     * so a large page with frequent redraws (spinner, JS ticks, video frames)
     * never hits "Data too big for buffer". A 4 KiB buffer overflows when
     * accumulated messages exceed that, since manual flushes don't always drain
     * before the next redraw queues more. 1 MiB is generous for any page.
     * MUST be called BEFORE any protocol message (get_registry etc.) and
     * force-flushed so the buffer is allocated at the larger size. */
    wl_display_set_max_buffer_size(w.display, 1024u * 1024u);
    wl_display_flush(w.display);  /* allocate the larger buffer now */

    w.registry = wl_display_get_registry(w.display);
    wl_registry_add_listener(w.registry, &registry_listener, &w);
    wl_display_roundtrip(w.display);
    /* The GUI thread blocks on loads, image fetches and big layouts; a compositor disconnects a
     * client that stops reading its socket while the pointer moves (spec/wl_guard.md). */
    if (getenv("FREEDOM_NO_WL_GUARD") == NULL) w.wl_guard = wlg_start(w.display);

    if (w.compositor == NULL || w.shm == NULL || w.wm_base == NULL) {
        wl_display_disconnect(w.display);
        browser_free(&w.bs);
        xkb_context_unref(w.xkb_ctx);
        startup_abort_release(&w);
        return UI_ERR_INTERNAL;
    }

    /* Clipboard wiring (optional: a compositor without wl_data_device_manager simply
     * has no copy/paste). The seat and the manager are both bound by the roundtrip. */
    if (w.data_device_manager != NULL && w.seat != NULL) {
        w.data_device = wl_data_device_manager_get_data_device(w.data_device_manager, w.seat);
        wl_data_device_add_listener(w.data_device, &data_device_listener, &w);
    }

    w.surface = wl_compositor_create_surface(w.compositor);
    w.xdg_surface = xdg_wm_base_get_xdg_surface(w.wm_base, w.surface);
    xdg_surface_add_listener(w.xdg_surface, &xdg_surface_listener, &w);
    w.xdg_toplevel = xdg_surface_get_toplevel(w.xdg_surface);
    xdg_toplevel_add_listener(w.xdg_toplevel, &toplevel_listener, &w);
    xdg_toplevel_set_title(w.xdg_toplevel, "Freedom");
    xdg_toplevel_set_app_id(w.xdg_toplevel, "org.freedom.browser");

    w.use_csd = 1;
    if (w.deco_mgr != NULL) {
        w.deco = zxdg_decoration_manager_v1_get_toplevel_decoration(w.deco_mgr, w.xdg_toplevel);
        zxdg_toplevel_decoration_v1_add_listener(w.deco, &deco_listener, &w);
        zxdg_toplevel_decoration_v1_set_mode(w.deco,
            ZXDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE);
    }

    /* Themed cursors from the system theme (no absolute paths); if a cursor is
     * unavailable its slot stays NULL and the compositor's own default is used. */
    w.cursor_theme = wl_cursor_theme_load(NULL, UI_CURSOR_SIZE, w.shm);
    if (w.cursor_theme != NULL) {
        w.cursor_default = wl_cursor_theme_get_cursor(w.cursor_theme, "left_ptr");
        w.cursor_hand    = wl_cursor_theme_get_cursor(w.cursor_theme, "pointer");
        if (w.cursor_hand == NULL) w.cursor_hand = wl_cursor_theme_get_cursor(w.cursor_theme, "hand2");
        if (w.cursor_hand == NULL) w.cursor_hand = wl_cursor_theme_get_cursor(w.cursor_theme, "hand1");
        w.cursor_text   = wl_cursor_theme_get_cursor(w.cursor_theme, "xterm");
        if (w.cursor_text == NULL) w.cursor_text = wl_cursor_theme_get_cursor(w.cursor_theme, "ibeam");
        w.cursor_move   = wl_cursor_theme_get_cursor(w.cursor_theme, "move");
        w.cursor_wait   = wl_cursor_theme_get_cursor(w.cursor_theme, "watch");
        static const char *const busy[] = { "progress", "left_ptr_watch", "half-busy", "watch" };
        for (size_t i = 0; i < sizeof busy / sizeof busy[0] && w.cursor_progress == NULL; ++i)
            w.cursor_progress = wl_cursor_theme_get_cursor(w.cursor_theme, busy[i]);
        if (w.cursor_progress == NULL) w.cursor_progress = w.cursor_default;
        w.cursor_not_allowed = wl_cursor_theme_get_cursor(w.cursor_theme, "not-allowed");
        if (w.cursor_not_allowed == NULL) w.cursor_not_allowed = wl_cursor_theme_get_cursor(w.cursor_theme, "crossed_circle");
    }
    w.cursor_surface = wl_compositor_create_surface(w.compositor);

    wl_surface_commit(w.surface);

    if (opened == PROFILE_ERR_LOCKED) {
        profile_start(&w, unlock_run(&w, profile_dir));
        prefs_to_window(&w);
    }

    /* Host filter (blocklist + allowlist) ready before the first fetch. Placed after
     * the fallible Wayland setup so its error returns above never leak it. */
    sites_start(&w);
    {   /* the user's WebExtensions (spec/webext.md): <dir>/extensions/<name>/ */
        hcf_dirs wd;
        hcf_search_dirs_from_env(&wd);
        w.webext = wxs_load_dirs(&wd);
        if (w.running) ext_bg_start(&w);
    }
    w.impersonate_optin = w.prefs.impersonate || build_impersonate_optin(); /* setting or session flag */
    w.omni_sel = -1;
    /* JS policy: an explicit FREEDOM_JS env wins for this session; otherwise the
     * persisted choice applies (prefs_parse already clamped it to a valid mode). */
    {
        const char *tp = getenv("FREEDOM_GUI_TIMING");
        if (tp != NULL && tp[0] != '\0' && strlen(tp) < sizeof w.timing_path)
            memcpy(w.timing_path, tp, strlen(tp) + 1);
        const char *ah = getenv("FREEDOM_AS_HOST");
        if (ah != NULL && ah[0] != '\0' && strlen(ah) < sizeof w.as_host)
            memcpy(w.as_host, ah, strlen(ah) + 1);
    }
    const char *js_env = getenv("FREEDOM_JS");
    w.js_mode = (js_env != NULL && js_env[0] != '\0') ? jsp_mode_from_str(js_env)
                                                      : (jsp_mode)w.prefs.js_mode;
    init_net_config(&w);  /* Tor/I2P routing config from the environment (opt-in) */
    /* Remembered routing choices apply where the environment did not opt in
     * (the env stays a per-session override; both are explicit user opt-ins). */
    if (w.prefs.tor && !w.net_cfg.tor_enabled) w.net_cfg.tor_enabled = 1;
    if (w.prefs.i2p && !w.net_cfg.i2p_enabled) w.net_cfg.i2p_enabled = 1;
    if (w.prefs.torify && w.net_cfg.tor_enabled) w.net_cfg.torify_clearnet = 1;

    /* Optionally start in distraction-free (reader) mode: set FREEDOM_READER to any
     * value (like a startup affordance for the Ctrl+D toggle). Set before the first
     * load so the worker drops boilerplate and the paint centers the reading column. */
    if (getenv("FREEDOM_READER") != NULL) w.reader = 1;

    /* Optionally start with images enabled: set FREEDOM_IMAGES to any value (a
     * startup affordance for the Ctrl+I toggle, for agent-verifiable sessions --
     * images remain opt-in by default, Privacy by Default). */
    if (getenv("FREEDOM_IMAGES") != NULL) w.caps.images = true;

    /* Initial page. Provide instructions because the strict TLS policy means
       many public sites will be rejected. */
    if (w.running) {   /* an entry of the history like any other: its address shows, and Back returns to it */
        const char *first = start_url != NULL ? start_url : "docs/index.html", *path = url_is_file(first) ? url_file_path(first) : NULL;
        if (path != NULL && access(path, R_OK) == 0) first = path;
        if (gui_navigate(&w, first) == BROWSER_OK) load_current(&w);
        else do_load(&w, first);
    }

    /* The home page starts with an empty, focused address bar, ready for typing. A page the
     * user asked for keeps its address visible and the focus on the page, like any browser. */
    if (start_url == NULL) {
        w.url_bar_focused = 1;
        browser_url_bar_clear(&w.bs);
    }

    /* Optionally open the Freebug console on launch (like a browser's
     * auto-open-devtools): set FREEDOM_FREEBUG to any value. F12 / the hamburger
     * toggle it at any time. */
    if (getenv("FREEDOM_FREEBUG") != NULL && w.running) freebug_show(&w);
    char aged[256];
    if (clg_days_left(clg_known(), time(NULL)) == 0) browser_set_status(&w.bs, logs_note(aged, sizeof aged), now_ms());

    /* Event loop using the prepare_read/read_events pattern so a poll timeout can
     * fire the toast's auto-hide without racing the Wayland queue. The timeout is
     * the remaining lifetime of an active toast, or infinite when there is none. */
    double busy_from = 0.0;
    while (w.running) {
        /* The render that consumed the spare is under way; start the next one now so a re-render
         * (zoom, theme, reload, a link) does not wait for a fork either. Cheap when one exists. */
        if (!tab_prewarmed()) tab_prewarm();
        /* Hosts that lazy loads queued for auto-allow. Every fetch pool is joined by now, and
         * aa_commit quiesces the async tick before it touches the lists. */
        aa_commit(&w);
        ext_tabs_sync(&w);
        /* Before the read is prepared: the probe may end the session, and the loop must notice. */
        int tw_step = gui_timing_step(&w, now_ms());
        {
            int ev_step = gui_eval_step(&w, now_ms());
            if (ev_step >= 0 && (tw_step < 0 || ev_step < tw_step)) tw_step = ev_step;
            int xs_step = ext_storage_flush(&w, now_ms(), 0);
            if (xs_step >= 0 && (tw_step < 0 || xs_step < tw_step)) tw_step = xs_step;
            int lk_step = lock_step(&w);
            if (lk_step >= 0 && (tw_step < 0 || lk_step < tw_step)) tw_step = lk_step;
        }
        if (!w.running) break;
        while (wl_display_prepare_read(w.display) != 0) {
            wl_display_dispatch_pending(w.display);
        }
        wl_display_flush(w.display);

        uint64_t t = now_ms();
        int timeout = -1;
        if (browser_status_text(&w.bs, t) != NULL) {
            uint64_t exp = w.bs.status_expiry_ms;
            timeout = (exp > t) ? (int)(exp - t) : 0;
        }
        {
            int fs = fullscreen_step(&w), vw = viewport_step(&w);
            if (fs >= 0 && (timeout < 0 || fs < timeout)) timeout = fs;
            if (vw >= 0 && (timeout < 0 || vw < timeout)) timeout = vw;
            int pv = preview_step(&w, t), kw = key_wait_step(&w, t), ts = textsel_step(&w), pm = pagemenu_step(&w, t);
            if (pm >= 0 && (timeout < 0 || pm < timeout)) timeout = pm;
            if (ts >= 0 && (timeout < 0 || ts < timeout)) timeout = ts;
            if (pv >= 0 && (timeout < 0 || pv < timeout)) timeout = pv;
            if (kw >= 0 && (timeout < 0 || kw < timeout)) timeout = kw;
        }
        /* While a fetch is in flight, wake ~12 fps to animate the spinner. */
        if (any_tab_loading(&w) && (timeout < 0 || timeout > 80)) timeout = 80;
        if (!w.loading && w.load_bar_drawn && (timeout < 0 || timeout > LOAD_FADE_STEP_MS)) timeout = LOAD_FADE_STEP_MS;
        {
            int cs = cursor_step(&w), as = addons_step(&w, t), aw = addons_arm_wait(&w, t);
            if (cs >= 0 && (timeout < 0 || cs < timeout)) timeout = cs;
            if (as >= 0 && (timeout < 0 || as < timeout)) timeout = as;
            if (aw >= 0 && (timeout < 0 || aw < timeout)) timeout = aw;
        }
        /* The timing probe's own wake-ups must not repaint (that would perturb what it measures
         * and the page could never be seen quiet): remember when it alone set the timeout. */
        int timing_wake_only = 0;
        {
            int tw = tw_step;
            if (tw >= 0 && (timeout < 0 || tw < timeout)) { timeout = tw; timing_wake_only = 1; }
        }
        /* Frame timers (hidden iframe documents of a trusted page) bound the wait too. */
        if (w.live.frames != NULL && w.live.frames_due_ms != 0) {
            int tk = (w.live.frames_due_ms > t) ? (int)(w.live.frames_due_ms - t) : 0;
            if (timeout < 0 || tk < timeout) timeout = tk;
        }
        {   /* the extension popup's own timers */
            int pk = ext_panel_timeout(&w, t);
            if (pk >= 0 && (timeout < 0 || pk < timeout)) timeout = pk;
        }
        /* A pending JS timer tick bounds the wait too (real async timers). */
        if (w.live.js_tick_due_ms != 0) {
            int tk = (w.live.js_tick_due_ms > t) ? (int)(w.live.js_tick_due_ms - t) : 0;
            if (timeout < 0 || tk < timeout) timeout = tk;
        }
        /* While video is playing, wake at ~30 fps to check for new frames —
         * or sooner if the already-read frame comes due before that (PTS
         * pacing: the consumer is the regulator, see spec/media_decoder.md). */
        if (w.video_active && !w.video_paused && w.decoder_out_fd >= 0) {
            int vt = 33;
            if (w.video_due_ms > t && w.video_due_ms - t < 33u)
                vt = (int)(w.video_due_ms - t);
            if (timeout < 0 || vt < timeout) timeout = vt;
        }
        {
            int mt = mse_timeout(&w, t);
            if (mt >= 0 && (timeout < 0 || mt < timeout)) timeout = mt;
        }
        /* If CSS animations are active (frame_clock is ticking), wake up at the
         * animation interval so painted animations advance smoothly. */
        if (fc_needs_tick(&w.fc)) {
            int ai = fc_interval_ms(&w.fc);
            if (timeout < 0 || ai < timeout) timeout = ai;
        }
        /* An animated scroll in flight wakes the loop for its next frame. */
        if ((sms_active(&w.sscroll) || sms_active(&w.iscroll_anim)) && (timeout < 0 || FC_SMOOTH_SCROLL_FRAME_MS < timeout))
            timeout = FC_SMOOTH_SCROLL_FRAME_MS;
        /* Cross-window actions recorded by the last page operation run now (spec/popup_link.md). */
        {
            int bt = win_background_ticks(&w, now_ms());
            if (bt >= 0 && (timeout < 0 || bt < timeout)) timeout = bt;
        }
        {
            int wt = win_drain(&w);
            if (wt >= 0 && (timeout < 0 || wt < timeout)) timeout = wt;
        }

        /* Poll the Wayland fd, the key-repeat timer, the async-fetch result pipe,
         * and the video decoder + feeder-thread eventfds together. */
        struct pollfd pfds[11 + WH_MAX];
        int ws_ids[WH_MAX];
        int nfds = 0;
        pfds[nfds].fd = wl_display_get_fd(w.display); pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
        int timer_idx = -1, fetch_idx = -1, img_idx = -1,
            video_idx = -1, video_ev_idx = -1, async_idx = -1;
        if (w.live.tab_worker != NULL) {
            int afd = tab_async_fd(w.live.tab_worker);
            if (afd >= 0) {
                async_idx = nfds;
                pfds[nfds].fd = afd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
            }
        }
        if (w.repeat_timer_fd >= 0) {
            pfds[nfds].fd = w.repeat_timer_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            timer_idx = nfds++;
        }
        if (w.fetch_pipe[0] >= 0) {
            pfds[nfds].fd = w.fetch_pipe[0]; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            fetch_idx = nfds++;
        }
        if (w.img_pipe[0] >= 0) {
            pfds[nfds].fd = w.img_pipe[0]; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            img_idx = nfds++;
        }
        /* The decoder fd only enters the poll set once the frame already read
         * is due on screen: not reading is what throttles the pipeline (pipe
         * backpressure blocks the decoder, which blocks the feeder). */
        if (w.decoder_out_fd >= 0 && w.video_active && !w.video_paused && t >= w.video_due_ms) {
            pfds[nfds].fd = w.decoder_out_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            video_idx = nfds++;
        }
        if (w.video_evfd >= 0 && w.video_active) {
            pfds[nfds].fd = w.video_evfd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            video_ev_idx = nfds++;
        }
        int xh_idx = -1;
        if (xh_group_fd(w.xhosts) >= 0) {   /* extension backgrounds spoke (spec/ext_background.md) */
            pfds[nfds].fd = xh_group_fd(w.xhosts); pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            xh_idx = nfds++;
        }
        int xp_idx = -1;
        if (ext_panel_fd(&w) >= 0) {        /* the extension popup's worker answered */
            pfds[nfds].fd = ext_panel_fd(&w); pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            xp_idx = nfds++;
        }
        int dbg_idx = -1;
        if (debug_fd(&w) >= 0) {
            pfds[nfds].fd = debug_fd(&w); pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            dbg_idx = nfds++;
        }
        int ws_notify_idx = -1, ws_first = nfds;
        size_t ws_n = 0;
        if (w.live.ws_hub != NULL) {
            pfds[nfds].fd = wh_notify_fd(w.live.ws_hub); pfds[nfds].events = POLLIN; pfds[nfds].revents = 0;
            ws_notify_idx = nfds++;
            ws_first = nfds;
            ws_n = wh_poll_fds(w.live.ws_hub, &pfds[nfds], ws_ids, WH_MAX);
            nfds += (int)ws_n;
        }
        if (busy_from > 0.0) {   /* how long the window did not answer (make gstall) */
            double busy = gui_prof_now_ms() - busy_from;
            if (busy >= FC_GUI_STALL_LOG_MS) gui_prof_log("stall", busy);
        }
        int pr = poll(pfds, (nfds_t)nfds, timeout);
        busy_from = gui_prof_now_ms();
        if (pr > 0 && xh_idx >= 0 && (pfds[xh_idx].revents & POLLIN)) ext_from_bg(&w);

        if (pr > 0 && (pfds[0].revents & POLLIN)) {
            if (wl_display_read_events(w.display) == -1) break;
            if (wl_display_dispatch_pending(w.display) == -1) break;
        } else {
            wl_display_cancel_read(w.display);
            if (pr < 0) { if (errno != EINTR) break; }       /* a real poll error */
            else if (pr == 0 && !timing_wake_only) redraw(&w);  /* toast/spinner/animation tick: repaint */
            else if (pfds[0].revents & (POLLHUP | POLLERR)) break; /* the display is gone */
        }
        /* If CSS animations are active (frame_clock ticking), poll already timed
         * out at the animation interval and redraw fired above. Nothing else to do:
         * the next poll() will again use fc_interval_ms and the animation painter
         * will recompute the current keyframe value from elapsed wall time. */

        /* A held key fired: re-apply it (read drains the expiration count so the timer
         * re-arms cleanly). Only acts while a repeat key is set. */
        if (pr > 0 && timer_idx >= 0 && (pfds[timer_idx].revents & POLLIN)) {
            uint64_t expirations;
            if (read(w.repeat_timer_fd, &expirations, sizeof expirations) > 0)
                key_repeat_fire(&w);
        }

        /* WebSockets (trusted pages): finished opens, then readable sockets. The ids
         * were captured before poll; wh_on_readable re-looks each one up, so a socket
         * a handler closed meanwhile is simply skipped. */
        if (pr > 0 && ws_notify_idx >= 0 && (pfds[ws_notify_idx].revents & POLLIN))
            wh_on_notify(w.live.ws_hub, gui_ws_emit, &w);
        for (size_t k = 0; pr > 0 && k < ws_n; ++k)
            if (pfds[ws_first + (int)k].revents & (POLLIN | POLLHUP | POLLERR))
                wh_on_readable(w.live.ws_hub, ws_ids[k], gui_ws_emit, &w);

        /* The background tick/geometry job finished: apply it on this (main) thread. */
        if (pr > 0 && async_idx >= 0 && (pfds[async_idx].revents & POLLIN)) on_tab_async(&w);

        if (pr > 0 && dbg_idx >= 0 && (pfds[dbg_idx].revents & POLLIN)) debug_wake(&w);

        if (pr > 0 && xp_idx >= 0 && (pfds[xp_idx].revents & POLLIN)) ext_panel_async(&w);

        /* One or more fetches completed: render them on this (main) thread. */
        if (pr > 0 && fetch_idx >= 0 && (pfds[fetch_idx].revents & POLLIN))
            drain_fetch_results(&w);

        input_pump(&w);   /* the user's events go before the page's timers */

        /* A JS timer came due: advance the worker's virtual clock (OP_TICK), apply
         * the refreshed view and schedule the next tick from its report. Bounded
         * per load by js_ticks_left; skipped while a page load is in flight. */
        if (w.live.js_tick_due_ms != 0 && now_ms() >= w.live.js_tick_due_ms &&
            !w.loading && w.live.tab_worker != NULL) {
            w.live.js_tick_due_ms = 0;
            if (w.live.js_ticks_left > 0) {
                w.live.js_ticks_left--;
                /* Runs on a background thread: the window keeps painting and scrolling while a
                 * script's XHR waits on the network; the result lands in on_tab_async. */
                if (tab_tick_async(w.live.tab_worker, w.live.js_tick_elapsed) == TAB_ERR_BUSY) {
                    w.live.js_ticks_left++;                      /* a job is running: retry shortly */
                    w.live.js_tick_due_ms = now_ms() + 30;
                }
            }
        }

        freebug_idle(&w);
        debug_idle(&w);
        if (sms_active(&w.iscroll_anim)) iscroll_step(&w);
        smooth_scroll_step(&w); /* animated scroll: next frame (no-op when idle) */

        /* Frame timers: advance each iframe worker's virtual clock, route what they posted. */
        if (w.live.frames != NULL && w.live.frames_due_ms != 0 && now_ms() >= w.live.frames_due_ms && !w.loading) {
            uint64_t nowv = now_ms();
            int el = (nowv > w.live.frames_last_ms) ? (int)(nowv - w.live.frames_last_ms) : 0;
            w.live.frames_last_ms = nowv;
            int nx = fh_tick(w.live.frames, el);
            frames_drain(&w);
            refresh_frame_images(&w);
            if (w.live.frames != NULL)
                w.live.frames_due_ms = (nx < 0) ? 0 : nowv + (uint64_t)(nx < 20 ? 20 : nx);
        }

        ext_panel_step(&w);   /* the extension popup's timers (spec/ext_pages.md 7) */
        mse_step(&w);   /* the pictures of its MediaSources (spec/mse.md) */

        /* Images of the page (or of a parked tab's) arrived decoded. */
        if (pr > 0 && img_idx >= 0 && (pfds[img_idx].revents & POLLIN)) images_land(&w);

        /* A decoded video frame arrived from the media decoder process, or the
         * feeder thread signalled that it sent one or more new TS segments.
         * Drain the eventfd counter, read all available frames, and repaint. */
        if (pr > 0 && video_ev_idx >= 0 && (pfds[video_ev_idx].revents & POLLIN)) {
            uint64_t cnt = 0;
            ssize_t rd = read(w.video_evfd, &cnt, sizeof cnt);
            (void)rd;
        }
        if (pr > 0 && video_idx >= 0 && (pfds[video_idx].revents & POLLIN)) {
            /* Drain decoder messages. Only VIDEO frames count toward the
             * catch-up cap — audio/info messages are small and must always
             * flow (counting them starved aplay). A video frame read while
             * overdue overwrites the held slot (standard player frame drop);
             * the drain stops at the first frame scheduled in the future. */
            int got_frame = 0, vcount = 0;
            for (;;) {
                int vr = video_read_frame(&w);
                if (vr < 0 || vr == 0) break;
                if (vr == 2) {
                    got_frame = 1;
                    vcount++;
                    if (w.video_due_ms > now_ms()) break; /* caught up */
                    if (vcount >= MD_MAX_CATCHUP_READS) break;
                }
                struct pollfd vp = { .fd = w.decoder_out_fd,
                                     .events = POLLIN, .revents = 0 };
                if (poll(&vp, 1, 0) <= 0 || !(vp.revents & POLLIN)) break;
            }
            /* Paint decoupled from the drain: a full-window software repaint
             * can cost several frame intervals, and repainting per received
             * frame made the repaint dominate wall time — the whole pipeline
             * (audio included) then ran far below real time, which the user
             * hears as silence. At most one video repaint per 3x its own
             * measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at full rate, heavy pages degrade to a
             * slideshow while audio and the paced timeline stay real-time. */
            if (got_frame) {
                uint64_t pnow = now_ms();
                uint64_t gap = w.video_paint_cost_ms * 3;
                if (gap < 33) gap = 33;
                if (pnow - w.video_last_paint_ms >= gap) {
                    redraw(&w);
                    w.video_paint_cost_ms = now_ms() - pnow;
                    w.video_last_paint_ms = pnow;
                }
            }
        }
    }

    video_stop(&w);    /* stop the video decoder if running */
    profile_sync(&w);  /* final state (zoom/toggles) sealed before teardown */

    destroy_buffer(&w);
    debug_watch(&w, 0);
    freebug_destroy(&w);                       /* tear down the console window if open */
    net_ctx_lock(&w);
    g_net_closed = 1;                          /* no fetch thread touches the closing window */
    net_ctx_unlock(&w);
    preview_drop(&w);
    live_release(&w.live);
    wst_free(w.web_store);
    wst_free(w.session_store);
    if (w.copy_source) wl_data_source_destroy(w.copy_source);
    free(w.copy_text);
    free(w.copy_png);
    if (w.selection_offer) wl_data_offer_destroy(w.selection_offer);
    if (w.data_device) wl_data_device_destroy(w.data_device);
    if (w.data_device_manager) wl_data_device_manager_destroy(w.data_device_manager);
    if (w.deco) zxdg_toplevel_decoration_v1_destroy(w.deco);
    if (w.deco_mgr) zxdg_decoration_manager_v1_destroy(w.deco_mgr);
    if (w.xdg_toplevel) xdg_toplevel_destroy(w.xdg_toplevel);
    if (w.xdg_surface) xdg_surface_destroy(w.xdg_surface);
    if (w.surface) wl_surface_destroy(w.surface);
    if (w.keyboard) wl_keyboard_destroy(w.keyboard);
    if (w.pointer) wl_pointer_destroy(w.pointer);
    if (w.seat) wl_seat_destroy(w.seat);
    if (w.cursor_surface) wl_surface_destroy(w.cursor_surface);
    if (w.cursor_theme) wl_cursor_theme_destroy(w.cursor_theme);
    if (w.wm_base) xdg_wm_base_destroy(w.wm_base);
    if (w.shm) wl_shm_destroy(w.shm);
    if (w.compositor) wl_compositor_destroy(w.compositor);
    if (w.registry) wl_registry_destroy(w.registry);
    wlg_stop(w.wl_guard);
    w.wl_guard = NULL;
    tab_shutdown_spare();
    wl_display_disconnect(w.display);

    if (w.repeat_timer_fd >= 0) close(w.repeat_timer_fd);
    /* Close the result pipe. Any still-running detached fetch worker that posts after
     * this gets a write error (SIGPIPE ignored) and frees its own job; the process is
     * exiting, so the OS reclaims the rest. */
    if (w.fetch_pipe[0] >= 0) close(w.fetch_pipe[0]);
    /* The write ends stay open until the process ends: a thread still running must never find its
     * descriptor number naming another file. */
    if (w.img_pipe[0] >= 0) close(w.img_pipe[0]);
    if (w.xkb_keymap) xkb_keymap_unref(w.xkb_keymap);
    if (w.xkb_state) xkb_state_unref(w.xkb_state);
    xkb_context_unref(w.xkb_ctx);

    /* Release background tabs (parked in slots); the foreground tab is freed via the
     * live fields just below. */
    for (int i = 0; i < w.tab_count; ++i) {
        if (i != w.active_tab) tab_ctx_release(&w.tab_slots[i]);
    }
    nav_supersede(&w);

    clear_doc(&w);
    hb_free(w.hosts);
    hb_free(w.js_hosts);
    slt_close(&w.sites);
    ext_panel_close(&w);
    settings_free(&w);
    bookmarks_free(&w);
    addons_free(&w);
    picker_free(&w);
    ext_bg_stop(&w);          /* before the store its hosts read */
    wxs_free(w.webext);
    for (size_t i = 0; i < w.n_webext_retired; ++i) wxs_free(w.webext_retired[i]);
    free(w.webext_retired);
    /* impersonate_optin is a plain int flag: nothing to free. */
    tf_free(&w.fip_field);
    free(w.favorites);
    free(w.cur_html);
    free(w.cur_top);
    free(w.cur_csp);
    free(w.auth_host);
    free(w.auth_user);
    free(w.auth_pass);
    browser_free(&w.bs);
    prefs_free(&w.prefs);
    cf_attach_redirect_memory(NULL);
    cf_set_store(NULL);
    hc_close(w.http_cache);
    w.http_cache = NULL;
    mkc_free(w.mask_cache);
    w.mask_cache = NULL;
    bbc_free(w.blur_cache);
    w.blur_cache = NULL;
    layout_cache_free(&w);
    profile_close(&w.profile);

    /* Release the process-wide font caches so a leak checker sees a clean exit.
     * tsh_shutdown drops the HarfBuzz shaper's cached FT/cairo faces first, then
     * cairo's static font cache (which holds FcPattern references), then let
     * fontconfig free its global config. All other cairo objects have already
     * been destroyed above, so this ordering is safe. */
    tsh_shutdown();
    cairo_debug_reset_static_data();
    FcFini();
    return UI_OK;
}
