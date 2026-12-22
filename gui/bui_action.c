/*
 * bui_action -- what the extensions' toolbar buttons show (spec/ext_action.md 4). State and rules are
 * ext_action's; this decodes the icons, in a confined worker, and hands everything to the painter.
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ICON_ENTRIES   64u
#define ICON_BYTES     ((size_t)8u << 20)
#define ICON_FILE_MAX  ((size_t)1u << 20)
#define ICON_KEY_MAX   2048u

/* One icon of the cache: NULL surface = asked for, or it does not decode. */
typedef struct icon { cairo_surface_t *s; } icon;

static void icon_free(void *p) {
    icon *ic = (icon *)p;
    if (ic->s != NULL) cairo_surface_destroy(ic->s);
    free(ic);
}

/* Takes s. */
static void keep(browser_window *w, const char *key, cairo_surface_t *s) {
    icon *ic = (icon *)calloc(1, sizeof *ic);
    if (ic == NULL) { if (s != NULL) cairo_surface_destroy(s); return; }
    ic->s = s;
    size_t bytes = s != NULL ? (size_t)cairo_image_surface_get_stride(s) * (size_t)cairo_image_surface_get_height(s) : 1u;
    (void)imc_put(w->icons, key, ic, 0, 0, bytes);
}

/* RGBA as setIcon gives it, into Cairo's premultiplied ARGB. */
static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih) {
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, iw, ih);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); return NULL; }
    unsigned char *d = cairo_image_surface_get_data(s);
    int st = cairo_image_surface_get_stride(s);
    for (int y = 0; y < ih; ++y) {
        uint32_t *row = (uint32_t *)(void *)(d + (size_t)y * (size_t)st);
        for (int x = 0; x < iw; ++x, px += 4) {
            uint32_t a = px[3];
            row[x] = a << 24 | (px[0] * a + 127u) / 255u << 16 | (px[1] * a + 127u) / 255u << 8 | (px[2] * a + 127u) / 255u;
        }
    }
    cairo_surface_mark_dirty(s);
    return s;
}

/* Every icon travels as a data: URL: the loader never fetches for it. */
static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                    int *st, char **out, size_t *len, char **ct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)body_len; (void)st; (void)out; (void)len; (void)ct;
    return -1;
}

static void no_ctx(void *ctx) { (void)ctx; }

static char *data_url_of(const uint8_t *b, size_t n) {
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    static const char head[] = "data:image/png;base64,";
    size_t h = sizeof head - 1;
    if (n > ICON_FILE_MAX) return NULL;
    char *o = (char *)malloc(h + (n + 2) / 3 * 4 + 1), *p = o;
    if (o == NULL) return NULL;
    memcpy(p, head, h);
    p += h;
    for (size_t i = 0; i < n; i += 3) {
        uint32_t v = (uint32_t)b[i] << 16 | (i + 1 < n ? (uint32_t)b[i + 1] << 8 : 0u) | (i + 2 < n ? b[i + 2] : 0u);
        *p++ = T[v >> 18];
        *p++ = T[v >> 12 & 63u];
        *p++ = i + 1 < n ? T[v >> 6 & 63u] : '=';
        *p++ = i + 2 < n ? T[v & 63u] : '=';
    }
    *p = '\0';
    return o;
}

/* The icon v names, once decoded; the first question starts that. */
static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v) {
    char key[ICON_KEY_MAX];
    int r;
    if (v->icon == NULL && v->rgba == NULL) return NULL;
    if (w->icons == NULL && (w->icons = imc_new(ICON_ENTRIES, ICON_BYTES, icon_free)) == NULL) return NULL;
    if (v->rgba != NULL) r = snprintf(key, sizeof key, "%zu#%llu", ext, (unsigned long long)v->icon_serial);
    else r = snprintf(key, sizeof key, "%zu/%s", ext, v->icon);
    if (r < 0 || (size_t)r >= sizeof key) return NULL;
    icon *ic = (icon *)imc_get(w->icons, key, NULL, NULL);
    if (ic != NULL) return ic->s;
    if (v->rgba != NULL) {
        keep(w, key, from_rgba(v->rgba, v->icon_w, v->icon_h));
        ic = (icon *)imc_get(w->icons, key, NULL, NULL);
        return ic != NULL ? ic->s : NULL;
    }
    keep(w, key, NULL);
    size_t n = 0;
    char *b = wxs_read(w->webext, ext, v->icon, &n);
    char *u = b != NULL ? data_url_of((const uint8_t *)b, n) : NULL;
    if (w->icon_loader == NULL && u != NULL) w->icon_loader = il_new(no_fetch, NULL, no_ctx, w->img_pipe[1]);
    if (u == NULL || w->icon_loader == NULL || il_request(w->icon_loader, key, u) != 0)
        fprintf(stderr, "freedom: extension %zu: icon '%s' not loaded\n", ext, v->icon);
    free(u);
    free(b);
    return NULL;
}

int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf) {
    if (w->icon_loader == NULL || w->icons == NULL || il_uid(w->icon_loader) != r->uid) return 0;
    if (surf != NULL) keep(w, r->href, cairo_surface_reference(surf));
    return 1;
}

void ext_icons_free(browser_window *w) {
    il_close(w->icon_loader);
    w->icon_loader = NULL;
    imc_free(w->icons);
    w->icons = NULL;
}

void ext_action_fill(browser_window *w, int k, bui_chrome_view *v) {
    size_t e = action_ext(w, k);
    if (e > UINT16_MAX) return;
    xc_view a;
    xa_action_view(w->xapi, (uint16_t)e, w->live.uid, &a);
    v->actions[k].name = ext_action_name(w, k);
    v->actions[k].icon = icon_of(w, e, &a);
    v->actions[k].badge = a.badge;
    v->actions[k].badge_bg = a.badge_bg;
    v->actions[k].badge_fg = a.badge_fg;
    v->actions[k].off = !a.enabled;
}

int ext_action_tip(browser_window *w, lp_preview *p) {
    if (UI_HOT_PART(w->hot) != CHL_PART_ACTION || w->xpanel != NULL) return 0;
    size_t e = action_ext(w, UI_HOT_TAB(w->hot));
    if (e > UINT16_MAX) return 0;
    xc_view a;
    xa_action_view(w->xapi, (uint16_t)e, w->live.uid, &a);
    const char *t = a.title != NULL && *a.title != '\0' ? a.title : wxs_name(w->webext, e);
    memset(p, 0, sizeof *p);
    if (t == NULL) return 0;
    size_t n = strlen(t);
    if (n >= sizeof p->text) {
        n = sizeof p->text - 1;
        while (n > 0 && ((unsigned char)t[n] & 0xc0u) == 0x80u) --n;
    }
    memcpy(p->text, t, n);
    return n > 0;
}
