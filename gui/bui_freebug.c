/*
 * bui_freebug — Freebug, the developer console in its own Wayland window (spec/freebug.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"


/* y of the divider between the log pane and the editor. */
static double fbw_split_y(const freebug_window *fb) {
    double body = (double)fb->height - FBW_TOP;
    if (body < 0) body = 0;
    double s = fb->split;
    if (s < FBW_MIN_SPLIT) s = FBW_MIN_SPLIT;
    if (s > FBW_MAX_SPLIT) s = FBW_MAX_SPLIT;
    return FBW_TOP + body * s;
}

static int freebug_ensure_buffer(freebug_window *fb) {
    int stride = fb->width * 4;
    size_t size = (size_t)stride * (size_t)fb->height;
    if (fb->buffer && fb->shm_size == size && fb->cairo_surface) return 0;
    if (fb->cairo_surface) { cairo_surface_destroy(fb->cairo_surface); fb->cairo_surface = NULL; }
    if (fb->buffer) { wl_buffer_destroy(fb->buffer); fb->buffer = NULL; }
    if (fb->shm_data) { munmap(fb->shm_data, fb->shm_size); fb->shm_data = NULL; fb->shm_size = 0; }

    int fd = memfd_create("freedom-freebug", MFD_CLOEXEC);
    if (fd < 0) return -1;
    if (ftruncate(fd, (off_t)size) < 0) { close(fd); return -1; }
    void *data = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) { close(fd); return -1; }
    struct wl_shm_pool *pool = wl_shm_create_pool(fb->owner->shm, fd, (int32_t)size);
    fb->buffer = wl_shm_pool_create_buffer(pool, 0, fb->width, fb->height, stride, WL_SHM_FORMAT_ARGB8888);
    wl_shm_pool_destroy(pool);
    close(fd);
    if (fb->buffer == NULL) { munmap(data, size); return -1; }
    wl_buffer_add_listener(fb->buffer, &fb_buffer_listener, fb); /* release is a no-op */
    fb->shm_data = data;
    fb->shm_size = size;
    fb->cairo_surface = cairo_image_surface_create_for_data(
        (unsigned char *)data, CAIRO_FORMAT_ARGB32, fb->width, fb->height, stride);
    return (cairo_surface_status(fb->cairo_surface) == CAIRO_STATUS_SUCCESS) ? 0 : -1;
}

/* Color for a console level (dark devtools palette). */
static void fbw_level_rgb(int level, double *r, double *g, double *b) {
    switch (level) {
        case FB_ERROR: *r = 0.95; *g = 0.36; *b = 0.36; break;
        case FB_WARN:  *r = 0.93; *g = 0.78; *b = 0.36; break;
        case FB_INFO:  *r = 0.46; *g = 0.80; *b = 0.95; break;
        case FB_DEBUG: *r = 0.60; *g = 0.60; *b = 0.66; break;
        default:       *r = 0.86; *g = 0.88; *b = 0.91; break; /* log */
    }
}

/* The console Freebug shows: the page's transcript, then its frames' (spec/frame_broker.md
 * section 7), one index space. */
size_t con_count(const browser_window *w) {
    return fb_buffer_count(&w->live.console) + fb_buffer_count(fh_console(w->live.frames));
}

const fb_entry *con_at(const browser_window *w, size_t i) {
    size_t top = fb_buffer_count(&w->live.console);
    return (i < top) ? fb_buffer_at(&w->live.console, i) : fb_buffer_at(fh_console(w->live.frames), i - top);
}

int con_overflow(const browser_window *w) {
    const fb_buffer *fc = fh_console(w->live.frames);
    return w->live.console.overflow || (fc != NULL && fc->overflow);
}

/* Counts the visual lines the console occupies (entries split on '\n'). */
static size_t fbw_console_lines(const browser_window *w, int filter) {
    size_t lines = 0;
    for (size_t i = 0; i < con_count(w); ++i) {
        const fb_entry *e = con_at(w, i);
        if (!fbc_filter_passes(filter, e->level)) continue;
        lines += 1;
        for (size_t k = 0; k < e->len; ++k) if (e->text[k] == '\n') lines++;
    }
    return lines;
}

/* Width of one monospace cell at the panel font size (the tab bar's unit). */
static double fbw_cell_w(cairo_t *cr) {
    cairo_text_extents_t te;
    cairo_text_extents(cr, "M", &te);
    return te.x_advance > 1.0 ? te.x_advance : 8.0;
}

static size_t fbw_text_lines(const char *t) {
    if (t == NULL || *t == '\0') return 0;
    size_t n = 1;
    for (const char *p = t; *p != '\0'; ++p) if (*p == '\n') ++n;
    return n;
}

static const char *fbw_arg_hint(int which) {
    switch (which) {
    case FBP_HTML:   return "CSS selector (empty = whole page), Enter to inspect";
    case FBP_CSS:    return "CSS selector (empty = body), Enter to inspect";
    case FBP_SCRIPT: return "script number (empty = list), Enter to show";
    case FBP_NET:    return "URL filter (empty = all requests), Enter to refresh";
    default:         return "";
    }
}

/* Firebug-style tab bar under the header: one cell strip per fbp_tab, the active one lit. */
static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb) {
    double cw = fbw_cell_w(cr);
    cairo_set_source_rgb(cr, 0.15, 0.16, 0.19);
    cairo_rectangle(cr, 0, FBW_HEADER, fb->width, FBW_TABBAR);
    cairo_fill(cr);
    for (int t = 0; t < FBP_COUNT; ++t) {
        double x, w;
        fbp_tab_span(t, cw, FBW_TAB_PAD, &x, &w);
        int on = (t == fb->tab);
        if (on) {
            cairo_set_source_rgb(cr, 0.11, 0.12, 0.14);
            cairo_rectangle(cr, x, FBW_HEADER + 2.0, w, FBW_TABBAR - 2.0);
            cairo_fill(cr);
            cairo_set_source_rgb(cr, 0.38, 0.62, 0.92);
            cairo_rectangle(cr, x, FBW_HEADER + 2.0, w, 2.0);
            cairo_fill(cr);
        }
        cairo_set_source_rgb(cr, on ? 0.92 : 0.62, on ? 0.94 : 0.65, on ? 0.97 : 0.70);
        cairo_move_to(cr, x + cw * FBW_TAB_PAD, FBW_HEADER + FBW_TABBAR - 8.0);
        cairo_show_text(cr, fbp_tab_label(t));
    }
    if (fb->tab == FBP_CONSOLE) {
        char flt[40];
        snprintf(flt, sizeof flt, "Ctrl+F show: %s", fbc_filter_label(fb->filter));
        cairo_text_extents_t te;
        cairo_text_extents(cr, flt, &te);
        cairo_set_source_rgb(cr, fb->filter == FBC_FILTER_ALL ? 0.50 : 0.92, fb->filter == FBC_FILTER_ALL ? 0.53 : 0.74, 0.58);
        cairo_move_to(cr, fb->width - FBW_PAD - te.x_advance - 44.0, FBW_HEADER + FBW_TABBAR - 8.0);
        cairo_show_text(cr, flt);
    }
}

/* A panel's text, one monospace line per source line, from `y` (already scrolled). */
static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y) {
    const char *t = fb->pane_text[fb->tab];
    if (t == NULL) {
        cairo_set_source_rgb(cr, 0.55, 0.58, 0.64);
        cairo_move_to(cr, FBW_PAD, y);
        cairo_show_text(cr, "(nothing yet: press Enter in the box below to inspect)");
        return;
    }
    const char *p = t;
    for (;;) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        if (y > FBW_TOP && y < split_y + FBW_LINE) {
            char buf[1024];
            size_t cpy = (len < sizeof buf - 1) ? len : sizeof buf - 1;
            memcpy(buf, p, cpy);
            buf[cpy] = '\0';
            int dim = (buf[0] == '=' && buf[1] == '=');
            int lost = (buf[0] == ' ' && buf[1] == ' ' && buf[2] == '~');
            if (dim) cairo_set_source_rgb(cr, 0.45, 0.70, 0.95);
            else if (lost) cairo_set_source_rgb(cr, 0.50, 0.52, 0.56);   /* overridden declaration */
            else cairo_set_source_rgb(cr, 0.86, 0.88, 0.91);
            cairo_move_to(cr, FBW_PAD, y);
            cairo_show_text(cr, buf);
        }
        y += FBW_LINE;
        if (nl == NULL) break;
        p = nl + 1;
    }
}

static void freebug_paint(freebug_window *fb) {
    browser_window *w = fb->owner;
    cairo_t *cr = cairo_create(fb->cairo_surface);
    cairo_set_source_rgb(cr, 0.11, 0.12, 0.14);
    cairo_paint(cr);
    cairo_select_font_face(cr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 13.0);

    /* header */
    cairo_set_source_rgb(cr, 0.18, 0.19, 0.22);
    cairo_rectangle(cr, 0, 0, fb->width, FBW_HEADER);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.80, 0.82, 0.86);
    cairo_move_to(cr, FBW_PAD, FBW_HEADER - 8.0);
    cairo_set_font_size(cr, 11.5);
    char hdr[160];
    snprintf(hdr, sizeof hdr, "Freebug - F12 close - Ctrl+Tab tabs - Ctrl+Enter run - Up/Dn history - Tab complete");
    cairo_show_text(cr, hdr);
    cairo_set_font_size(cr, 13.0);

    /* copy button (right side of header) */
    double cbx = fb->width - FBW_PAD - FBW_COPY_BTN_W;
    double cby = (FBW_HEADER - FBW_COPY_BTN_H) / 2.0;
    uint64_t now = now_ms();
    int copied = (fb->copy_ts > 0 && now - fb->copy_ts < 2000);
    if (copied) {
        if (fb->copy_status == 1)
            cairo_set_source_rgb(cr, 0.50, 0.15, 0.15); /* red: no clipboard */
        else
            cairo_set_source_rgb(cr, 0.20, 0.50, 0.25); /* green: success */
    } else if (fb->hover_copy) {
        cairo_set_source_rgb(cr, 0.30, 0.45, 0.65);
    } else {
        cairo_set_source_rgb(cr, 0.25, 0.27, 0.30);
    }
    cairo_rectangle(cr, cbx, cby, FBW_COPY_BTN_W, FBW_COPY_BTN_H);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.75, 0.78, 0.82);
    cairo_set_font_size(cr, 10.0);
    cairo_move_to(cr, cbx + 4.0, cby + 12.0);
    cairo_show_text(cr, copied ? "OK" : "[C]");
    /* clipboard icon: a small rectangle with a handle on top */
    double icx = cbx + FBW_COPY_BTN_W - 18.0;
    double icy = cby + 2.0;
    cairo_set_line_width(cr, 1.2);
    cairo_rectangle(cr, icx, icy + 4.0, 10.0, 11.0);
    cairo_stroke(cr);
    cairo_move_to(cr, icx + 2.0, icy + 4.0);
    cairo_line_to(cr, icx + 2.0, icy + 1.0);
    cairo_line_to(cr, icx + 8.0, icy + 1.0);
    cairo_line_to(cr, icx + 8.0, icy + 4.0);
    cairo_stroke(cr);
    cairo_set_font_size(cr, 13.0);
    fbw_paint_tabs(cr, fb);

    double split_y = fbw_split_y(fb);
    double logh = split_y - FBW_TOP;

    /* clamp the scroll against the content height */
    double total = (double)((fb->tab == FBP_CONSOLE) ? fbw_console_lines(w, fb->filter)
                                                     : fbw_text_lines(fb->pane_text[fb->tab])) * FBW_LINE;
    double view = logh - 2 * FBW_PAD;
    double maxs = (total > view) ? (total - view) : 0.0;
    if (fb->scroll > maxs) fb->scroll = maxs;
    if (fb->scroll < 0) fb->scroll = 0;

    /* log pane (clipped) */
    cairo_save(cr);
    cairo_rectangle(cr, 0, FBW_TOP, fb->width, logh);
    cairo_clip(cr);
    double y = FBW_TOP + FBW_PAD + FBW_LINE - fb->scroll;
    if (fb->tab != FBP_CONSOLE) {
        fbw_paint_pane(cr, fb, y, split_y);
        cairo_restore(cr);
        goto divider;
    }
    for (size_t i = 0; i < con_count(w); ++i) {
        const fb_entry *e = con_at(w, i);
        if (!fbc_filter_passes(fb->filter, e->level)) continue;
        double r, g, b; fbw_level_rgb(e->level, &r, &g, &b);
        cairo_set_source_rgb(cr, r, g, b);
        const char *p = e->text;
        size_t rem = e->len;
        int first = 1;
        for (;;) {
            const char *nl = (rem > 0) ? (const char *)memchr(p, '\n', rem) : NULL;
            size_t linelen = nl ? (size_t)(nl - p) : rem;
            if (y > FBW_TOP && y < split_y + FBW_LINE) {
                double textx = FBW_PAD + FBW_GUTTER;
                if (first) {
                    const char *mk = (e->level == FB_ERROR) ? "x"
                                   : (e->level == FB_WARN)  ? "!" : ">";
                    cairo_move_to(cr, FBW_PAD, y);
                    cairo_show_text(cr, mk);
                    /* Source location of an error (file:line:col) in a muted tone,
                     * then the message in the level colour -- like a devtools link. */
                    if (e->file != NULL && e->file[0] != '\0') {
                        char locbuf[160];
                        if (e->col > 0)
                            snprintf(locbuf, sizeof locbuf, "%s:%d:%d  ", e->file, e->line, e->col);
                        else if (e->line > 0)
                            snprintf(locbuf, sizeof locbuf, "%s:%d  ", e->file, e->line);
                        else
                            snprintf(locbuf, sizeof locbuf, "%s  ", e->file);
                        cairo_set_source_rgb(cr, 0.55, 0.58, 0.64);
                        cairo_move_to(cr, textx, y);
                        cairo_show_text(cr, locbuf);
                        cairo_text_extents_t lext;
                        cairo_text_extents(cr, locbuf, &lext);
                        textx += lext.x_advance;
                        cairo_set_source_rgb(cr, r, g, b);
                    }
                }
                char buf[1024];
                size_t cpy = (linelen < sizeof buf - 1) ? linelen : sizeof buf - 1;
                memcpy(buf, p, cpy);
                buf[cpy] = '\0';
                cairo_move_to(cr, textx, y);
                cairo_show_text(cr, buf);
            }
            y += FBW_LINE;
            first = 0;
            if (nl == NULL) break;
            rem -= (linelen + 1);
            p = nl + 1;
        }
    }
    if (con_overflow(w)) {
        static const char notice[] = "[console output was truncated]";
        cairo_set_source_rgb(cr, 0.55, 0.58, 0.64);
        cairo_move_to(cr, FBW_PAD, y);
        cairo_show_text(cr, notice);
    }
    cairo_restore(cr);

divider:
    /* divider */
    cairo_set_source_rgb(cr, 0.30, 0.32, 0.36);
    cairo_rectangle(cr, 0, split_y, fb->width, 3.0);
    cairo_fill(cr);

    /* editor pane */
    double ey0 = split_y + 3.0;
    cairo_set_source_rgb(cr, 0.07, 0.08, 0.09);
    cairo_rectangle(cr, 0, ey0, fb->width, fb->height - ey0);
    cairo_fill(cr);
    cairo_save(cr);
    cairo_rectangle(cr, 0, ey0, fb->width, fb->height - ey0);
    cairo_clip(cr);

    const char *etext = tf_text(&fb->editor);
    size_t elen = tf_len(&fb->editor);
    size_t ecur = tf_cursor(&fb->editor);
    if (elen == 0) {
        cairo_set_source_rgb(cr, 0.45, 0.47, 0.50);
        cairo_move_to(cr, FBW_PAD + FBW_GUTTER, ey0 + FBW_PAD + FBW_LINE);
        cairo_show_text(cr, fb->tab == FBP_CONSOLE ? "type JS here, Ctrl+Enter to run" : fbw_arg_hint(fb->tab));
        /* still draw the prompt + caret at the start */
        cairo_set_source_rgb(cr, 0.55, 0.85, 0.55);
        cairo_move_to(cr, FBW_PAD, ey0 + FBW_PAD + FBW_LINE);
        cairo_show_text(cr, ">");
        cairo_set_source_rgb(cr, 0.95, 0.95, 0.45);
        cairo_rectangle(cr, FBW_PAD + FBW_GUTTER, ey0 + FBW_PAD + 4.0, 1.5, FBW_LINE);
        cairo_fill(cr);
    } else {
        cairo_set_source_rgb(cr, 0.86, 0.88, 0.91);
        double yy = ey0 + FBW_PAD + FBW_LINE;
        double caret_x = -1, caret_y = -1;
        size_t line_start = 0;
        for (size_t k = 0; k <= elen; ++k) {
            if (k == elen || etext[k] == '\n') {
                size_t ll = k - line_start;
                char buf[1024];
                size_t cpy = (ll < sizeof buf - 1) ? ll : sizeof buf - 1;
                memcpy(buf, etext + line_start, cpy);
                buf[cpy] = '\0';
                if (line_start == 0) {
                    cairo_set_source_rgb(cr, 0.55, 0.85, 0.55);
                    cairo_move_to(cr, FBW_PAD, yy);
                    cairo_show_text(cr, ">");
                    cairo_set_source_rgb(cr, 0.86, 0.88, 0.91);
                }
                cairo_move_to(cr, FBW_PAD + FBW_GUTTER, yy);
                cairo_show_text(cr, buf);
                if (caret_x < 0 && ecur >= line_start && ecur <= k) {
                    char cbuf[1024];
                    size_t cc = ecur - line_start;
                    if (cc > sizeof cbuf - 1) cc = sizeof cbuf - 1;
                    memcpy(cbuf, etext + line_start, cc);
                    cbuf[cc] = '\0';
                    cairo_text_extents_t te;
                    cairo_text_extents(cr, cbuf, &te);
                    caret_x = FBW_PAD + FBW_GUTTER + te.x_advance;
                    caret_y = yy;
                }
                yy += FBW_LINE;
                line_start = k + 1;
                if (k == elen) break;
            }
        }
        if (caret_x >= 0) {
            cairo_set_source_rgb(cr, 0.95, 0.95, 0.45);
            cairo_rectangle(cr, caret_x, caret_y - FBW_LINE + 4.0, 1.5, FBW_LINE);
            cairo_fill(cr);
        }
    }
    cairo_restore(cr);

    cairo_surface_flush(fb->cairo_surface);
    cairo_destroy(cr);
}

static void freebug_redraw_fb(freebug_window *fb) {
    if (fb == NULL || !fb->visible || !fb->configured) return;
    if (freebug_ensure_buffer(fb) != 0) return;
    freebug_paint(fb);
    wl_surface_attach(fb->surface, fb->buffer, 0, 0);
    wl_surface_damage_buffer(fb->surface, 0, 0, fb->width, fb->height);
    wl_surface_commit(fb->surface);
}

void freebug_redraw(browser_window *w) {
    if (w->freebug != NULL) freebug_redraw_fb(w->freebug);
}

static void freebug_hide(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL || !fb->visible) return;
    if (w->kbd_focus == fb->surface) w->kbd_focus = NULL;
    if (w->ptr_focus == fb->surface) w->ptr_focus = NULL;
    if (fb->cairo_surface) { cairo_surface_destroy(fb->cairo_surface); fb->cairo_surface = NULL; }
    if (fb->buffer) { wl_buffer_destroy(fb->buffer); fb->buffer = NULL; }
    if (fb->shm_data) { munmap(fb->shm_data, fb->shm_size); fb->shm_data = NULL; fb->shm_size = 0; }
    if (fb->deco) { zxdg_toplevel_decoration_v1_destroy(fb->deco); fb->deco = NULL; }
    if (fb->xdg_toplevel) { xdg_toplevel_destroy(fb->xdg_toplevel); fb->xdg_toplevel = NULL; }
    if (fb->xdg_surface) { xdg_surface_destroy(fb->xdg_surface); fb->xdg_surface = NULL; }
    if (fb->surface) { wl_surface_destroy(fb->surface); fb->surface = NULL; }
    fb->visible = 0;
    fb->configured = 0;
}

static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial) {
    freebug_window *fb = (freebug_window *)data;
    xdg_surface_ack_configure(s, serial);
    fb->configured = 1;
    freebug_redraw_fb(fb);
}
static const struct xdg_surface_listener fbw_xdg_surface_listener = { fbw_xdg_surface_configure };

static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                                   int32_t width, int32_t height, struct wl_array *states) {
    (void)t; (void)states;
    freebug_window *fb = (freebug_window *)data;
    if (width > 0) fb->width = width;
    if (height > 0) fb->height = height;
    if (fb->width < 240) fb->width = 240;
    if (fb->height < 160) fb->height = 160;
}
static void fbw_toplevel_close(void *data, struct xdg_toplevel *t) {
    (void)t;
    freebug_window *fb = (freebug_window *)data;
    freebug_hide(fb->owner); /* the window's close button hides it, never quits the app */
}
static const struct xdg_toplevel_listener fbw_toplevel_listener = {
    .configure = fbw_toplevel_configure,
    .close = fbw_toplevel_close,
};

void freebug_show(browser_window *w) {
    if (w->compositor == NULL || w->wm_base == NULL || w->shm == NULL) return;
    if (w->freebug == NULL) {
        w->freebug = (freebug_window *)calloc(1, sizeof *w->freebug);
        if (w->freebug == NULL) return;
        w->freebug->owner = w;
        w->freebug->width = FBW_W;
        w->freebug->height = FBW_H;
        w->freebug->split = 0.68;
        tf_init(&w->freebug->editor);
    }
    freebug_window *fb = w->freebug;
    if (fb->visible) return;
    fb->surface = wl_compositor_create_surface(w->compositor);
    if (fb->surface == NULL) return;
    fb->xdg_surface = xdg_wm_base_get_xdg_surface(w->wm_base, fb->surface);
    xdg_surface_add_listener(fb->xdg_surface, &fbw_xdg_surface_listener, fb);
    fb->xdg_toplevel = xdg_surface_get_toplevel(fb->xdg_surface);
    xdg_toplevel_add_listener(fb->xdg_toplevel, &fbw_toplevel_listener, fb);
    xdg_toplevel_set_title(fb->xdg_toplevel, "Freebug - Freedom DevTools");
    xdg_toplevel_set_app_id(fb->xdg_toplevel, "org.freedom.freebug");
    if (w->deco_mgr != NULL) {
        fb->deco = zxdg_decoration_manager_v1_get_toplevel_decoration(w->deco_mgr, fb->xdg_toplevel);
        zxdg_toplevel_decoration_v1_set_mode(fb->deco, ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE);
    }
    fb->configured = 0;
    fb->visible = 1;
    wl_surface_commit(fb->surface); /* trigger the initial configure -> first paint */
}

void freebug_toggle(browser_window *w) {
    if (w->freebug != NULL && w->freebug->visible) freebug_hide(w);
    else freebug_show(w);
}

void freebug_destroy(browser_window *w) {
    if (w->freebug == NULL) return;
    freebug_hide(w);
    for (int t = 0; t < FBP_COUNT; ++t) { free(w->freebug->pane_text[t]); free(w->freebug->saved_arg[t]); }
    fbc_history_free(&w->freebug->hist);
    tf_free(&w->freebug->editor);
    free(w->freebug);
    w->freebug = NULL;
}

int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf) {
    return w->freebug != NULL && w->freebug->visible && w->freebug->surface == sf;
}

int freebug_is_open(const browser_window *w) {
    return w->freebug != NULL && w->freebug->visible;
}

/* Returns the live page worker for the REPL, lazily (re)opening one bound to the
 * active page's cache if none is kept alive (e.g. just after a tab switch). NULL if
 * there is no page to bind to. */
static tab *freebug_repl_worker(browser_window *w) {
    if (w->live.tab_worker != NULL) return w->live.tab_worker;
    if (w->cur_html == NULL) return NULL;
    tab *t = NULL;
    if (tab_open(&t) != TAB_OK) return NULL;
    /* Same unified per-host caps as the visible render (webcaps): the REPL worker
     * evaluates against THIS page, so its network / author-CSS / cookie grants match
     * what the user already sees (present-trust included). */
    wc_caps wc = page_wc(w);
    tab_set_fetcher(t, gui_subresource_fetch, w);
    tab_set_text(t, cvt_layout);
    tab_set_media_decoder(t, mf_decode_media);
    (void)tab_set_webgl(t, 1, "/proc/self/exe");
    tab_set_net_allowed(t, wc.net);
    tab_set_identity(t, w->prefs.identity);
    tab_set_css_allowed(t, wc.css);
    gui_seed_extensions(w, t, w->cur_top, 0);
    tab_set_cookie_jar(t, wc.cookies ? sf_document_cookie : NULL);
    seed_local_storage(w, t, wc.cookies);
    tab_set_viewport_w(t, gui_viewport_w(w));
    int prefers_dark = (!w->reader && w->theme_mode == UI_THEME_DARK);
    tab_page page;
    memset(&page, 0, sizeof page);
    if (tab_load_full(t, w->cur_html, w->cur_html_len, w->cur_top,
                      compute_page_js(w), w->reader, prefers_dark, &page) != TAB_OK) {
        tab_close(t);
        return NULL;
    }
    fb_buffer_free(&w->live.console);
    w->live.console = page.console;
    fb_buffer_init(&page.console);
    tab_page_free(&page);
    w->live.tab_worker = t;
    return t;
}

/* Runs the active panel's expression (fb_panes) in the page's REPL worker and stores the text it
 * returns. The editor holds the panel's argument (selector / script number / URL filter). The
 * expression is built from the argument as a string LITERAL, never as code (fbp_js_quote). */
static void freebug_pane_refresh(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL || !fbp_is_pane(fb->tab)) return;
    char expr[FBP_EXPR_MAX];
    const char *arg = tf_text(&fb->editor);
    size_t alen = tf_len(&fb->editor);
    /* The argument is one line: a newline can only come from a paste. */
    for (size_t i = 0; i < alen; ++i) if (arg[i] == '\n') { alen = i; break; }
    const char *msg = NULL;
    char *text = NULL;
    if (fbp_expr(fb->tab, arg, alen, expr, sizeof expr) == 0) {
        msg = "(argument too long or invalid)";
    } else {
        tab *t = freebug_repl_worker(w);
        if (t == NULL) {
            msg = "(no live page to inspect: reload the page first)";
        } else {
            tab_eval_result r;
            if (tab_eval(t, expr, strlen(expr), &r) != TAB_OK) {
                if (w->live.tab_worker == t) close_page_worker(w);
                msg = "(the page worker is gone: reload the page)";
            } else {
                text = strdup(r.value != NULL ? r.value : "");
                tab_eval_result_free(&r);
                if (text == NULL) msg = "(out of memory)";
            }
        }
    }
    if (text == NULL) text = strdup(msg != NULL ? msg : "");
    free(fb->pane_text[fb->tab]);
    fb->pane_text[fb->tab] = text;
    fb->scroll = 0;
    freebug_redraw_fb(fb);
}

/* Activates `tab`: each tab keeps its own editor text and scroll, so switching back finds the
 * argument and position left behind. A panel never fetched is fetched on first display. */
static void freebug_set_tab(browser_window *w, int which) {
    freebug_window *fb = w->freebug;
    if (fb == NULL || which < 0 || which >= FBP_COUNT || which == fb->tab) return;
    int old = fb->tab;
    free(fb->saved_arg[old]);
    fb->saved_arg[old] = strndup(tf_text(&fb->editor), tf_len(&fb->editor));
    fb->saved_scroll[old] = fb->scroll;
    tf_clear(&fb->editor);
    const char *keep = fb->saved_arg[which];
    for (const char *p = keep; p != NULL && *p != '\0'; ++p) tf_insert(&fb->editor, *p);
    fb->scroll = fb->saved_scroll[which];
    fb->tab = which;
    if (fbp_is_pane(which) && fb->pane_text[which] == NULL) freebug_pane_refresh(w);
    else freebug_redraw_fb(fb);
}

/* A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the
 * window shows one, fetch it again. */
void freebug_panes_invalidate(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    for (int t = 0; t < FBP_COUNT; ++t) { free(fb->pane_text[t]); fb->pane_text[t] = NULL; }
    if (fb->visible && fbp_is_pane(fb->tab) && w->live.tab_worker != NULL) freebug_pane_refresh(w);
}

static void freebug_eval(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    if (fbp_is_pane(fb->tab)) { freebug_pane_refresh(w); return; }
    const char *code = tf_text(&fb->editor);
    size_t clen = tf_len(&fb->editor);
    if (clen == 0) return;

    (void)fbc_history_push(&fb->hist, code, clen);
    char line[1100];
    int n = snprintf(line, sizeof line, "> %.1000s", code);
    if (n > 0) fb_buffer_push(&w->live.console, FB_LOG, line, strlen(line));

    tab *t = freebug_repl_worker(w);
    if (t == NULL) {
        fb_buffer_push(&w->live.console, FB_ERROR,
                       "Freebug: no live page to evaluate (reload the page first).", 56);
    } else {
        tab_eval_result r;
        if (tab_eval(t, code, clen, &r) != TAB_OK) {
            if (w->live.tab_worker == t) close_page_worker(w);
            fb_buffer_push(&w->live.console, FB_ERROR,
                           "Freebug: evaluation failed (the page worker is gone).", 52);
        } else {
            for (size_t i = 0; i < fb_buffer_count(&r.console); ++i) {
                const fb_entry *e = fb_buffer_at(&r.console, i);
                fb_buffer_push_loc(&w->live.console, e->level, e->text, e->len,
                                   e->file, e->line, e->col);
            }
            char out[1100];
            int m = snprintf(out, sizeof out, "%s %.1000s",
                             r.is_exception ? "x" : "=", r.value ? r.value : "undefined");
            if (m > 0) fb_buffer_push(&w->live.console, r.is_exception ? FB_ERROR : FB_INFO,
                                      out, strlen(out));
            tab_eval_result_free(&r);
        }
    }
    tf_clear(&fb->editor);
    fb->scroll = 1e9; /* jump to the bottom; paint clamps it */
    freebug_redraw_fb(fb);
}

/* Replaces the editor text (history navigation). */
static void freebug_set_editor(freebug_window *fb, const char *s) {
    tf_clear(&fb->editor);
    for (const char *p = s; p != NULL && *p != '\0'; ++p) tf_insert(&fb->editor, *p);
}

/* Tab in the console: completes the property path before the cursor. The names come from the
 * page's REPL through descriptors (fbc_names_expr runs no page getter); one candidate is
 * inserted, several insert their common prefix and list themselves in the log. */
static void freebug_complete(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    char base[FBC_BASE_MAX];
    size_t poff = 0;
    size_t cur = tf_cursor(&fb->editor);
    long plen = fbc_complete_split(tf_text(&fb->editor), cur, base, sizeof base, &poff);
    if (plen < 0) return;
    char expr[2048];
    if (fbc_names_expr(base, expr, sizeof expr) == 0) return;
    tab *t = freebug_repl_worker(w);
    if (t == NULL) return;
    tab_eval_result r;
    if (tab_eval(t, expr, strlen(expr), &r) != TAB_OK) {
        if (w->live.tab_worker == t) close_page_worker(w);
        return;
    }
    char ins[256], list[1024];
    size_t count = 0;
    size_t n = fbc_complete_pick(r.value != NULL ? r.value : "", tf_text(&fb->editor) + poff, (size_t)plen,
                                 ins, sizeof ins, list, sizeof list, &count);
    tab_eval_result_free(&r);
    for (size_t i = 0; i < n; ++i) tf_insert(&fb->editor, ins[i]);
    if (count > 1 && list[0] != '\0') {
        fb_buffer_push(&w->live.console, FB_INFO, list, strlen(list));
        fb->scroll = 1e9;
    }
    freebug_redraw_fb(fb);
}

void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const char *utf8, int n, int ctrl, int shift) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    if (sym == XKB_KEY_F12 || sym == XKB_KEY_Escape) { freebug_hide(w); redraw(w); return; }
    if (ctrl && (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter)) { freebug_eval(w); return; }
    if (ctrl && (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab)) {
        freebug_set_tab(w, fbp_tab_wrap(fb->tab, (shift || sym == XKB_KEY_ISO_Left_Tab) ? -1 : 1));
        return;
    }
    if (ctrl && sym >= XKB_KEY_1 && sym < XKB_KEY_1 + FBP_COUNT) {
        freebug_set_tab(w, (int)(sym - XKB_KEY_1));
        return;
    }
    if (ctrl && (sym == XKB_KEY_c || sym == XKB_KEY_C)) {
        freebug_copy_console(w); freebug_redraw_fb(fb); return;
    }
    if (ctrl && (sym == XKB_KEY_l || sym == XKB_KEY_L)) {
        tf_clear(&fb->editor); freebug_redraw_fb(fb); return;
    }
    if (ctrl && (sym == XKB_KEY_f || sym == XKB_KEY_F)) {
        fb->filter = fbc_filter_next(fb->filter); fb->scroll = 1e9; freebug_redraw_fb(fb); return;
    }
    if (!ctrl && fb->tab == FBP_CONSOLE && sym == XKB_KEY_Tab) { freebug_complete(w); return; }
    if (!ctrl && fb->tab == FBP_CONSOLE && (sym == XKB_KEY_Up || sym == XKB_KEY_Down)) {
        const char *h = (sym == XKB_KEY_Up) ? fbc_history_prev(&fb->hist, tf_text(&fb->editor), tf_len(&fb->editor))
                                            : fbc_history_next(&fb->hist);
        if (h != NULL) { freebug_set_editor(fb, h); freebug_redraw_fb(fb); }
        return;
    }
    if (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter) {
        if (fbp_is_pane(fb->tab)) { freebug_pane_refresh(w); return; }  /* one-line argument */
        tf_insert(&fb->editor, '\n'); freebug_redraw_fb(fb); return;
    }
    if (sym == XKB_KEY_BackSpace) { tf_backspace(&fb->editor); freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Delete)    { tf_delete(&fb->editor);    freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Left)      { tf_move(&fb->editor, -1);  freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Right)     { tf_move(&fb->editor, 1);   freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Home)      { tf_home(&fb->editor);      freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_End)       { tf_end(&fb->editor);       freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Up)        { fb->scroll -= FBW_LINE * 3; if (fb->scroll < 0) fb->scroll = 0; freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Down)      { fb->scroll += FBW_LINE * 3; freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Page_Up)   { fb->scroll -= 200; if (fb->scroll < 0) fb->scroll = 0; freebug_redraw_fb(fb); return; }
    if (sym == XKB_KEY_Page_Down) { fb->scroll += 200; freebug_redraw_fb(fb); return; }
    if (!ctrl && n > 0) {
        for (int i = 0; i < n; ++i) {
            char c = utf8[i];
            if (c == '\t' || (unsigned char)c >= 0x20) tf_insert(&fb->editor, c);
        }
        freebug_redraw_fb(fb);
    }
}

void freebug_pointer_button(browser_window *w, uint32_t serial,
                                    uint32_t button, uint32_t state) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    if (button != UI_BTN_LEFT) return;
    if (state == WL_POINTER_BUTTON_STATE_RELEASED) { fb->dragging_split = 0; return; }
    w->last_serial = serial;
    if (w->ptr_y >= FBW_HEADER && w->ptr_y < FBW_TOP) {
        cairo_t *mcr = cairo_create(fb->cairo_surface);
        cairo_select_font_face(mcr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_set_font_size(mcr, 13.0);
        double cw = fbw_cell_w(mcr);
        cairo_destroy(mcr);
        int hit = fbp_tab_at(w->ptr_x, cw, FBW_TAB_PAD);
        if (hit >= 0) freebug_set_tab(w, hit);
        return;
    }
    double sy = fbw_split_y(fb);
    if (w->ptr_y >= sy - 4.0 && w->ptr_y <= sy + 7.0) { fb->dragging_split = 1; return; }
    /* copy button hit-test */
    double cbx = fb->width - FBW_PAD - FBW_COPY_BTN_W;
    double cby = (FBW_HEADER - FBW_COPY_BTN_H) / 2.0;
    if (w->ptr_x >= cbx && w->ptr_x < cbx + FBW_COPY_BTN_W &&
        w->ptr_y >= cby && w->ptr_y < cby + FBW_COPY_BTN_H) {
        freebug_copy_console(w);
        return;
    }
}

void freebug_pointer_motion(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    /* Track hover over the copy button for the visual highlight. */
    double cbx = fb->width - FBW_PAD - FBW_COPY_BTN_W;
    double cby = (FBW_HEADER - FBW_COPY_BTN_H) / 2.0;
    int over = (w->ptr_x >= cbx && w->ptr_x < cbx + FBW_COPY_BTN_W &&
                w->ptr_y >= cby && w->ptr_y < cby + FBW_COPY_BTN_H);
    if (over != fb->hover_copy) {
        fb->hover_copy = over;
        freebug_redraw_fb(fb);
    }
    if (!fb->dragging_split) return;
    double body = (double)fb->height - FBW_TOP;
    if (body < 1.0) body = 1.0;
    double s = (w->ptr_y - FBW_TOP) / body;
    if (s < FBW_MIN_SPLIT) s = FBW_MIN_SPLIT;
    if (s > FBW_MAX_SPLIT) s = FBW_MAX_SPLIT;
    fb->split = s;
    freebug_redraw_fb(fb);
}

void freebug_pointer_axis(browser_window *w, wl_fixed_t value) {
    freebug_window *fb = w->freebug;
    if (fb == NULL) return;
    double v = wl_fixed_to_double(value);
    fb->scroll += (v > 0.0) ? (FBW_LINE * 3) : -(FBW_LINE * 3);
    if (fb->scroll < 0) fb->scroll = 0;
    freebug_redraw_fb(fb);
}
