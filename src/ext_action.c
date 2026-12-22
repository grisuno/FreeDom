/* ext_action (xc_) -- the toolbar button of an extension. spec/ext_action.md. */
#include "ext_action.h"

#include <stdlib.h>
#include <string.h>

#include "css_color.h"
#include "data_url.h"
#include "ext_buf.h"
#include "webext.h"

enum { HAS_TITLE = 1, HAS_POPUP = 2, HAS_BADGE = 4, HAS_BG = 8, HAS_FG = 16, HAS_ENABLED = 32, HAS_ICON = 64 };

#define DEFAULT_BG 0xffd90000u   /* Firefox's */

typedef struct rec {
    uint32_t tab;
    unsigned has;               /* HAS_*: what this level declares */
    unsigned old;               /* ...and of it, what the document being left had */
    int      loading;
    char    *title, *popup, *badge, *icon;
    uint32_t bg, fg;
    int      enabled;
    uint8_t *rgba;              /* the icon, instead of a path */
    int      w, h;
    uint64_t serial;
} rec;

struct xc_action {
    rec      base, all;         /* the manifest's; the calls without a tab */
    rec     *tabs;
    size_t   n, cap;
    uint64_t serial;
};

static char *dup_n(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *c = (char *)malloc(n + 1);
    if (c != NULL) { memcpy(c, s, n); c[n] = '\0'; }
    return c;
}

/* s as text of the chrome: at most max bytes, no control bytes, no half character. */
static char *label(const char *s, size_t max) {
    size_t n = strlen(s);
    if (n > max) {
        n = max;
        while (n > 0 && ((unsigned char)s[n] & 0xc0u) == 0x80u) --n;
    }
    char *c = dup_n(s, n);
    for (size_t i = 0; c != NULL && i < n; ++i)
        if ((unsigned char)c[i] < 0x20 || c[i] == 0x7f) c[i] = ' ';
    return c;
}

/* A file of the package as the API names it: "a.png", "/a.png", "./a.png" or its extension URL. The
 * part after '?' or '#' is kept when query is set. NULL when it is not one (*oom set on OOM). */
static char *package_path(const char *s, int query, int *oom) {
    static const char *const schemes[] = { "moz-extension://", "chrome-extension://" };
    for (size_t i = 0; i < 2; ++i) {
        size_t l = strlen(schemes[i]);
        if (strncmp(s, schemes[i], l) != 0) continue;
        s = strchr(s + l, '/');
        if (s == NULL) return NULL;
    }
    if (s[0] == '/') ++s;
    if (s[0] == '.' && s[1] == '/') s += 2;
    size_t pl = strcspn(s, "?#"), n = query ? strlen(s) : pl;
    if (n > 1024) return NULL;
    for (size_t i = pl; i < n; ++i) if ((unsigned char)s[i] <= 0x20 || (unsigned char)s[i] >= 0x7f) return NULL;
    char *p = dup_n(s, pl);
    if (p == NULL) { *oom = 1; return NULL; }
    int ok = wx_path_ok(p);
    free(p);
    if (!ok) return NULL;
    p = dup_n(s, n);
    if (p == NULL) *oom = 1;
    return p;
}

/* A string without NUL inside. */
static const char *text_of(const jsl_doc *d, int node) {
    size_t n = 0;
    const char *s = jsl_str(d, node, &n);
    return s != NULL && strlen(s) == n ? s : NULL;
}

/* An icon given as a path or as {size: path}: the smallest of at least XC_ICON_PX, else the largest. */
static const char *pick_icon(const jsl_doc *d, int node) {
    if (jsl_type_of(d, node) != JSL_OBJECT) return text_of(d, node);
    const char *best = NULL;
    long bs = 0;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t kl = 0;
        const char *k = jsl_key_of(d, c, &kl), *p = text_of(d, c);
        if (k == NULL || p == NULL) continue;
        char *end = NULL;
        long sz = strtol(k, &end, 10);
        if (end == k || *end != '\0' || sz <= 0 || sz > 65536) continue;
        int big = sz >= (long)XC_ICON_PX, was = bs >= (long)XC_ICON_PX;
        if (best == NULL || (big && (!was || sz < bs)) || (!big && !was && sz > bs)) { best = p; bs = sz; }
    }
    return best;
}

static void icon_drop(rec *r) {
    free(r->icon);
    free(r->rgba);
    r->icon = NULL;
    r->rgba = NULL;
    r->w = r->h = 0;
    r->has &= ~(unsigned)HAS_ICON;
}

static void rec_clear(rec *r) {
    free(r->title);
    free(r->popup);
    free(r->badge);
    icon_drop(r);
    memset(r, 0, sizeof *r);
}

static int manifest_rec(rec *r, const jsl_doc *d, int root) {
    static const char *const keys[] = { "action", "browser_action", "page_action" };
    int oom = 0, a = -1;
    for (size_t i = 0; i < 3 && jsl_type_of(d, a) != JSL_OBJECT; ++i) a = jsl_get(d, root, keys[i]);
    if (jsl_type_of(d, a) != JSL_OBJECT) a = -1;
    const char *t = text_of(d, jsl_get(d, a, "default_title")), *p = text_of(d, jsl_get(d, a, "default_popup"));
    const char *i = pick_icon(d, jsl_get(d, a, "default_icon"));
    if (i == NULL) i = pick_icon(d, jsl_get(d, root, "icons"));
    if (t != NULL && strncmp(t, "__MSG_", 6) != 0 && (r->title = label(t, XC_TITLE_MAX)) == NULL) oom = 1;
    if (p != NULL && *p != '\0') r->popup = package_path(p, 1, &oom);
    if (i != NULL) r->icon = package_path(i, 0, &oom);
    r->has = HAS_TITLE | HAS_POPUP | HAS_BADGE | HAS_BG | HAS_ENABLED | HAS_ICON;
    r->bg = DEFAULT_BG;
    r->enabled = 1;
    return oom ? -1 : 0;
}

xc_action *xc_new(const jsl_doc *d, int root) {
    xc_action *a = (xc_action *)calloc(1, sizeof *a);
    if (a != NULL && manifest_rec(&a->base, d, root) != 0) { xc_free(a); a = NULL; }
    return a;
}

void xc_free(xc_action *a) {
    if (a == NULL) return;
    rec_clear(&a->base);
    rec_clear(&a->all);
    for (size_t i = 0; i < a->n; ++i) rec_clear(&a->tabs[i]);
    free(a->tabs);
    free(a);
}

static const rec *tab_rec(const xc_action *a, uint32_t tab) {
    for (size_t i = 0; tab != 0 && i < a->n; ++i) if (a->tabs[i].tab == tab) return &a->tabs[i];
    return NULL;
}

/* The level that declares what for tab; NULL when none does. */
static const rec *level(const xc_action *a, uint32_t tab, unsigned what) {
    const rec *t = tab_rec(a, tab);
    if (t != NULL && (t->has & what)) return t;
    if (a->all.has & what) return &a->all;
    return (a->base.has & what) ? &a->base : NULL;
}

/* The record a call writes: of its tab, made on first use. NULL: OOM or too many tabs. */
static rec *own_rec(xc_action *a, uint32_t tab) {
    if (tab == 0) return &a->all;
    rec *r = (rec *)(uintptr_t)tab_rec(a, tab);
    if (r != NULL) return r;
    if (a->n >= XC_MAX_TABS) return NULL;
    if (a->n == a->cap) {
        size_t c = a->cap ? a->cap * 2 : 8;
        rec *g = (rec *)realloc(a->tabs, c * sizeof *g);
        if (g == NULL) return NULL;
        a->tabs = g;
        a->cap = c;
    }
    r = &a->tabs[a->n++];
    memset(r, 0, sizeof *r);
    r->tab = tab;
    return r;
}

void xc_tab_load(xc_action *a, uint32_t tab) {
    rec *r = a != NULL ? (rec *)(uintptr_t)tab_rec(a, tab) : NULL;
    if (r == NULL) return;
    r->old = r->has;
    r->loading = 1;
}

int xc_tab_reset(xc_action *a, uint32_t tab, int gone) {
    for (size_t i = 0; a != NULL && tab != 0 && i < a->n; ++i) {
        rec *r = &a->tabs[i];
        if (r->tab != tab) continue;
        if (r->loading && !gone && (r->has & ~r->old) != 0) {
            int some = r->old != 0;
            r->has &= ~r->old;
            r->old = 0;
            r->loading = 0;
            return some;
        }
        rec_clear(&a->tabs[i]);
        a->tabs[i] = a->tabs[--a->n];
        return 1;
    }
    return 0;
}

/* r declares what from now on, or no longer. */
static void declare(rec *r, unsigned what, int on) {
    r->has = on ? r->has | what : r->has & ~what;
    r->old &= ~what;
}

/* White or black, the one that reads better on bg. */
static uint32_t contrast(uint32_t bg) {
    unsigned y = ((bg >> 16) & 255u) * 299u + ((bg >> 8) & 255u) * 587u + (bg & 255u) * 114u;
    return y >= 150000u ? 0xff000000u : 0xffffffffu;
}

void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out) {
    memset(out, 0, sizeof *out);
    out->badge = "";
    out->badge_bg = DEFAULT_BG;
    out->badge_fg = contrast(DEFAULT_BG);
    out->enabled = 1;
    if (a == NULL) return;
    out->title = level(a, tab, HAS_TITLE)->title;
    const char *p = level(a, tab, HAS_POPUP)->popup, *b = level(a, tab, HAS_BADGE)->badge;
    out->popup = p != NULL && *p != '\0' ? p : NULL;
    if (b != NULL) out->badge = b;
    out->badge_bg = level(a, tab, HAS_BG)->bg;
    const rec *fg = level(a, tab, HAS_FG);
    out->badge_fg = fg != NULL ? fg->fg : contrast(out->badge_bg);
    out->enabled = level(a, tab, HAS_ENABLED)->enabled;
    const rec *ic = level(a, tab, HAS_ICON);
    out->icon = ic->icon;
    out->rgba = ic->rgba;
    out->icon_w = ic->w;
    out->icon_h = ic->h;
    out->icon_serial = ic->serial;
}

static int takes_id(const char *what) {   /* enable(tabId), not enable({tabId}) */
    static const char *const v[] = { "enable", "disable", "show", "hide" };
    for (size_t i = 0; i < 4; ++i) if (strcmp(what, v[i]) == 0) return 1;
    return 0;
}

uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args) {
    int a0 = jsl_at(d, args, 0), t = takes_id(what) ? a0 : jsl_get(d, a0, "tabId");
    if (jsl_type_of(d, t) == JSL_NULL) return 0;
    double v = jsl_num(d, t);
    if (jsl_type_of(d, t) != JSL_NUMBER || !(v >= 1.0 && v < 4294967295.0) || v != (double)(uint32_t)v) return UINT32_MAX;
    return (uint32_t)v;
}

/* A colour: CSS text or [r,g,b,a]. */
static int color_of(const jsl_doc *d, int node, uint32_t *out) {
    if (jsl_type_of(d, node) == JSL_ARRAY) {
        size_t n = jsl_len(d, node);
        if (n != 3 && n != 4) return -1;
        uint32_t v = 0;
        for (size_t i = 0; i < 4; ++i) {
            int e = jsl_at(d, node, i);
            double c = i < n ? jsl_num(d, e) : 255.0;
            if ((i < n && jsl_type_of(d, e) != JSL_NUMBER) || !(c >= 0.0 && c <= 255.0)) return -1;
            v |= (uint32_t)c << (i == 3 ? 24 : 16 - 8 * i);
        }
        *out = v;
        return 0;
    }
    const char *s = text_of(d, node);
    cc_rgb c;
    if (s == NULL) return -1;
    cc_status st = cc_parse(s, &c);
    if (st == CC_TRANSPARENT) { *out = 0; return 0; }
    if (st != CC_OK) return -1;
    *out = 0xff000000u | ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
    return 0;
}

static int set_text(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const char **why) {
    char *s = NULL;
    int oom = 0;
    int reset = jsl_type_of(d, v) == JSL_NULL;
    if (!reset) {
        const char *t = text_of(d, v);
        if (t == NULL) { *why = "action: the value must be a string"; return -1; }
        s = what == HAS_POPUP && *t != '\0' ? package_path(t, 1, &oom) : label(t, what == HAS_BADGE ? XC_BADGE_MAX : XC_TITLE_MAX);
        if (s == NULL) { *why = what == HAS_POPUP && !oom ? "action: the popup must be a page of the extension" : NULL; return -1; }
    }
    rec *r = own_rec(a, tab);
    if (r == NULL) { free(s); return -1; }
    char **slot = what == HAS_TITLE ? &r->title : what == HAS_POPUP ? &r->popup : &r->badge;
    free(*slot);
    *slot = s;
    declare(r, what, !reset);
    return 0;
}

static int set_color(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const char **why) {
    uint32_t c = 0;
    int reset = jsl_type_of(d, v) == JSL_NULL;
    if (!reset && color_of(d, v, &c) != 0) { *why = "action: not a colour"; return -1; }
    rec *r = own_rec(a, tab);
    if (r == NULL) return -1;
    if (what == HAS_BG) r->bg = c; else r->fg = c;
    declare(r, what, !reset);
    return 0;
}

/* {w, h, data: base64 of w*h*4 bytes}. */
static uint8_t *pixels_of(const jsl_doc *d, int node, int *w, int *h) {
    double dw = jsl_num(d, jsl_get(d, node, "w")), dh = jsl_num(d, jsl_get(d, node, "h"));
    size_t bl = 0, n = 0;
    const char *b = jsl_str(d, jsl_get(d, node, "data"), &bl);
    if (b == NULL || !(dw >= 1.0 && dw <= (double)XC_ICON_MAX && dh >= 1.0 && dh <= (double)XC_ICON_MAX)) return NULL;
    uint8_t *px = NULL;
    *w = (int)dw;
    *h = (int)dh;
    if (du_base64_decode(b, bl, &px, &n) != DU_OK) return NULL;
    if (n != (size_t)*w * (size_t)*h * 4u) { free(px); return NULL; }
    return px;
}

static int set_icon(xc_action *a, uint32_t tab, const jsl_doc *d, int det, const char **why) {
    int p = jsl_get(d, det, "path"), q = jsl_get(d, det, "rgba"), oom = 0, w = 0, h = 0;
    char *path = NULL;
    uint8_t *px = NULL;
    if (jsl_type_of(d, q) == JSL_OBJECT) {
        if ((px = pixels_of(d, q, &w, &h)) == NULL) { *why = "action.setIcon: not an image of a size it takes"; return -1; }
    } else if (jsl_type_of(d, p) != JSL_NULL) {
        const char *s = pick_icon(d, p);
        if (s != NULL) path = package_path(s, 0, &oom);
        if (path == NULL) { *why = oom ? NULL : "action.setIcon: the path must be a file of the extension"; return -1; }
    }
    rec *r = own_rec(a, tab);
    if (r == NULL) { free(path); free(px); return -1; }
    icon_drop(r);
    if (path == NULL && px == NULL) return 0;
    r->icon = path;
    r->rgba = px;
    r->w = w;
    r->h = h;
    r->serial = ++a->serial;
    declare(r, HAS_ICON, 1);
    return 0;
}

static int done(char **json, xb *b) {
    if (b->bad) { free(b->p); return -1; }
    *json = b->p;
    return 0;
}

static int say(char **json, const char *text, int quoted) {
    xb b = { 0 };
    if (quoted) xb_str(&b, text, strlen(text));
    else xb_puts(&b, text);
    return done(json, &b);
}

static int say_color(char **json, uint32_t c) {
    char t[32];
    (void)snprintf(t, sizeof t, "[%u,%u,%u,%u]", (c >> 16) & 255u, (c >> 8) & 255u, c & 255u, c >> 24);
    return say(json, t, 0);
}

int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why) {
    *json = NULL;
    *changed = 0;
    *why = NULL;
    uint32_t tab = xc_call_tab(what, d, args);
    if (tab == UINT32_MAX) { *why = "action: tabId is not a tab"; return -1; }
    int det = jsl_at(d, args, 0), rc = -1;
    if (strncmp(what, "get", 3) == 0 || strcmp(what, "isEnabled") == 0) {
        xc_view v;
        xc_view_of(a, tab, &v);
        if (strcmp(what, "getTitle") == 0) return say(json, v.title ? v.title : "", 1);
        if (strcmp(what, "getPopup") == 0) return say(json, v.popup ? v.popup : "", 1);
        if (strcmp(what, "getBadgeText") == 0) return say(json, v.badge, 1);
        if (strcmp(what, "getBadgeBackgroundColor") == 0) return say_color(json, v.badge_bg);
        if (strcmp(what, "getBadgeTextColor") == 0) return say_color(json, v.badge_fg);
        if (strcmp(what, "isEnabled") == 0) return say(json, v.enabled ? "true" : "false", 0);
        *why = "action: no such method";
        return -1;
    }
    if (takes_id(what)) {
        rec *r = own_rec(a, tab);
        if (r == NULL) return -1;
        r->enabled = strcmp(what, "enable") == 0 || strcmp(what, "show") == 0;
        declare(r, HAS_ENABLED, 1);
        rc = 0;
    } else if (jsl_type_of(d, det) != JSL_OBJECT) {
        *why = "action: the details must be an object";
    } else if (strcmp(what, "setTitle") == 0) rc = set_text(a, tab, HAS_TITLE, d, jsl_get(d, det, "title"), why);
    else if (strcmp(what, "setPopup") == 0) rc = set_text(a, tab, HAS_POPUP, d, jsl_get(d, det, "popup"), why);
    else if (strcmp(what, "setBadgeText") == 0) rc = set_text(a, tab, HAS_BADGE, d, jsl_get(d, det, "text"), why);
    else if (strcmp(what, "setBadgeBackgroundColor") == 0) rc = set_color(a, tab, HAS_BG, d, jsl_get(d, det, "color"), why);
    else if (strcmp(what, "setBadgeTextColor") == 0) rc = set_color(a, tab, HAS_FG, d, jsl_get(d, det, "color"), why);
    else if (strcmp(what, "setIcon") == 0) rc = set_icon(a, tab, d, det, why);
    else *why = "action: no such method";
    if (rc != 0) return -1;
    *changed = 1;
    return say(json, "null", 0);
}
