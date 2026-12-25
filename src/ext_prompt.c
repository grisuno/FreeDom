/* ext_prompt -- see include/ext_prompt.h and spec/ext_prompt.md. */
#include "ext_prompt.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "utf8_step.h"

#define PAD        18.0
#define MARGIN     8.0
#define GAP        6.0
#define TITLE_H    24.0
#define LINE_H     20.0
#define ROW_GAP    4.0
#define BULLET_W   16.0
#define BTN_H      32.0
#define BTN_W      104.0
#define BTN_GAP    8.0
#define BAR_H      4.0
#define MAX_SIZE   16384.0
#define MAX_PERMS  64u

/* Firefox's own announcements (webext-perms-description-*); the ones left out are not announced. */
static const struct { const char *perm, *text; } SAYS[] = {
    { "bookmarks", "Read and modify bookmarks" },
    { "browserSettings", "Read and modify browser settings" },
    { "browsingData", "Clear recent browsing history, cookies, and related data" },
    { "clipboardRead", "Get data from the clipboard" },
    { "clipboardWrite", "Input data to the clipboard" },
    { "cookies", "Read and modify cookies of the sites it can access" },
    { "declarativeNetRequest", "Block content on any page" },
    { "declarativeNetRequestFeedback", "Read your browsing history" },
    { "devtools", "Extend developer tools to access your data in open tabs" },
    { "downloads", "Download files and read and modify the browser's download history" },
    { "downloads.open", "Open files downloaded to your computer" },
    { "find", "Read the text of all open tabs" },
    { "geolocation", "Access your location" },
    { "history", "Access browsing history" },
    { "management", "Monitor extension usage and manage themes" },
    { "nativeMessaging", "Exchange messages with programs other than the browser" },
    { "notifications", "Display notifications to you" },
    { "privacy", "Read and modify privacy settings" },
    { "proxy", "Control browser proxy settings" },
    { "sessions", "Access recently closed tabs" },
    { "tabHide", "Hide and show browser tabs" },
    { "tabs", "Access browser tabs" },
    { "topSites", "Access browsing history" },
    { "webNavigation", "Access browser activity during navigation" },
};

#define SITE_DATA "Access your data for "
static const char ALL_SITES[] = SITE_DATA "all websites";

static size_t put(char *out, size_t cap, const char *s, size_t n) {
    if (cap == 0) return 0;
    if (n >= cap) {
        n = cap - 1;
        while (n > 0 && u8_cont(s[n])) --n;
    }
    memcpy(out, s, n);
    out[n] = '\0';
    return n;
}

/* s as a label, with "..." when it does not fit. */
static void clean(const char *s, char *out, size_t cap) {
    int cut = 0;
    size_t n = u8_label(s, out, cap - 3, &cut);
    if (cut) memcpy(out + n, "...", 4);
}

static int host_byte(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_' || c == ':';
}

/* A match pattern as Firefox announces its host. */
static size_t host_text(const char *p, size_t n, char *out, size_t cap) {
    const char *s = NULL;
    for (size_t i = 0; i + 3 <= n; ++i)
        if (memcmp(p + i, "://", 3) == 0) { s = p + i + 3; break; }
    if (s == NULL) return 0;
    size_t l = n - (size_t)(s - p), h = 0;
    while (h < l && s[h] != '/') ++h;
    if (h == 0) return 0;
    if (h == 1 && s[0] == '*') return put(out, cap, ALL_SITES, sizeof ALL_SITES - 1);
    int any = h > 2 && s[0] == '*' && s[1] == '.';
    if (any) { s += 2; h -= 2; }
    if (h > 100) h = 100;
    for (size_t i = 0; i < h; ++i)
        if (!host_byte((unsigned char)s[i])) return put(out, cap, SITE_DATA "some websites", sizeof SITE_DATA + 12);
    int r = any ? snprintf(out, cap, SITE_DATA "sites in the %.*s domain", (int)h, s)
                : snprintf(out, cap, SITE_DATA "%.*s", (int)h, s);
    if (r < 0 || (size_t)r >= cap) { out[0] = '\0'; return 0; }
    return (size_t)r;
}

size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap) {
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (p == NULL || n == 0) return 0;
    if (n == 10 && memcmp(p, "<all_urls>", 10) == 0) return put(out, cap, ALL_SITES, sizeof ALL_SITES - 1);
    for (size_t i = 0; i < sizeof SAYS / sizeof SAYS[0]; ++i)
        if (strlen(SAYS[i].perm) == n && memcmp(SAYS[i].perm, p, n) == 0)
            return put(out, cap, SAYS[i].text, strlen(SAYS[i].text));
    return host_text(p, n, out, cap);
}

/* --- layout --- */

typedef struct build {
    xpr_panel  *o;
    xpr_measure measure;
    void       *ctx;
    double      x, y, w, max_y;   /* rows may not pass max_y */
} build;

static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent) {
    double h = f == XPR_FONT_TITLE ? TITLE_H : LINE_H;
    if (b->o->n_rows >= XPR_MAX_ROWS || b->y + h > b->max_y) return NULL;
    xpr_row *r = &b->o->rows[b->o->n_rows++];
    (void)put(r->text, sizeof r->text, s, n);
    r->font = f;
    r->bullet = 0;
    r->x = b->x + indent;
    r->y = b->y;
    r->h = h;
    b->y += h;
    return r;
}

/* Bytes of s that fit in w: whole words, or whole characters when one word does not. */
static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w) {
    size_t good = 0, chars = 0;
    for (size_t i = 0; i < n;) {
        size_t k = 1;
        while (i + k < n && u8_cont(s[i + k])) ++k;
        i += k;
        if (!(b->measure(b->ctx, s, i, f) <= w)) break;
        chars = i;
        if (i == n || s[i] == ' ') good = i;
    }
    if (good > 0) return good;
    if (chars > 0) return chars;
    size_t k = 1;                      /* always advance */
    while (k < n && u8_cont(s[k])) ++k;
    return k;
}

/* s over as many lines as it takes, all or nothing. 0 when it does not fit. */
static int text(build *b, xpr_font f, const char *s, int bullet) {
    build was = *b;
    int rows = b->o->n_rows;
    double in = bullet ? BULLET_W : 0.0;
    size_t n = strlen(s);
    for (int first = 1; n > 0; first = 0) {
        size_t k = fit(b, f, s, n, b->w - in);
        xpr_row *r = line(b, f, s, k, in);
        if (r == NULL) {
            *b = was;
            b->o->n_rows = rows;
            return 0;
        }
        r->bullet = bullet && first;
        s += k;
        n -= k;
        while (n > 0 && *s == ' ') { ++s; --n; }
    }
    return 1;
}

/* A row that has to be there: it takes the place of the last one when no more fit. */
static int must(build *b, const char *s) {
    if (text(b, XPR_FONT_BODY, s, 1)) return 1;
    if (b->o->n_rows == 0) return 0;
    xpr_row *r = &b->o->rows[b->o->n_rows - 1];
    (void)put(r->text, sizeof r->text, s, strlen(s));
    r->font = XPR_FONT_BODY;
    return 1;
}

static int more_row(build *b, size_t n) {
    char t[64];
    snprintf(t, sizeof t, "And %zu more permission%s", n, n == 1 ? "" : "s");
    return must(b, t);
}

/* The announced permissions, each once; left_out: how many the list has no room for. 0 when there is no room even to say how many they are. */
static int permissions(build *b, const char *perms, size_t left_out) {
    char said[MAX_PERMS][XPR_ROW_MAX];
    size_t n = 0;
    for (const char *p = perms != NULL ? perms : ""; *p != '\0';) {
        while (*p == ',' || *p == ' ') ++p;
        size_t l = strcspn(p, ",");
        while (l > 0 && p[l - 1] == ' ') --l;
        if (l == 0) break;
        if (n < MAX_PERMS) {
            size_t t = xpr_permission_text(p, l, said[n], sizeof said[n]);
            for (size_t i = 0; t > 0 && i < n; ++i)
                if (strcmp(said[i], said[n]) == 0) t = 0;
            if (t > 0) ++n;
        } else {
            ++left_out;
        }
        p += strcspn(p, ",");
    }
    if (n == 0 && left_out == 0) {
        (void)text(b, XPR_FONT_DIM, "It asks for no special permissions.", 0);
        return 1;
    }
    /* As Firefox: every site first, and then no single one of them is named. */
    int all = 0;
    for (size_t i = 0; i < n; ++i) all |= strcmp(said[i], ALL_SITES) == 0;
    if (all) {
        size_t kept = 1;
        char t[MAX_PERMS][XPR_ROW_MAX];
        memcpy(t, said, sizeof t);
        (void)snprintf(said[0], sizeof said[0], "%s", ALL_SITES);
        for (size_t i = 0; i < n; ++i)
            if (strncmp(t[i], SITE_DATA, sizeof SITE_DATA - 1) != 0) memcpy(said[kept++], t[i], sizeof t[i]);
        n = kept;
    }
    (void)text(b, XPR_FONT_BODY, "Required permissions:", 0);
    double end = b->max_y;
    for (size_t i = 0; i < n; ++i) {
        int last = i + 1 == n && left_out == 0;
        b->max_y = last ? end : end - LINE_H - ROW_GAP;   /* room for "And N more" */
        int slots = b->o->n_rows + (last ? 0 : 1) < XPR_MAX_ROWS;
        b->y += ROW_GAP;
        if (slots && text(b, XPR_FONT_BODY, said[i], 1) && (last || b->o->n_rows < XPR_MAX_ROWS)) continue;
        b->y -= ROW_GAP;
        b->max_y = end;
        if (b->o->n_rows >= XPR_MAX_ROWS) b->o->n_rows = XPR_MAX_ROWS - 1;   /* the count matters more */
        return more_row(b, n - i + left_out);
    }
    b->max_y = end;
    return left_out == 0 || more_row(b, left_out);
}

static double clampd(double v, double lo, double hi) {
    if (!isfinite(v) || v < lo) return lo;
    return v > hi ? hi : v;
}

static void button(xpr_panel *o, xpr_act a, const char *label, int primary) {
    o->buttons[o->n_buttons++] = (xpr_button){ .act = a, .label = label, .primary = primary };
}

int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,
              xpr_measure measure, void *ctx, xpr_panel *out) {
    if (out == NULL) return -1;
    memset(out, 0, sizeof *out);
    if (in == NULL || measure == NULL || in->stage <= XPR_NONE || in->stage > XPR_FAILED) return -1;
    win_w = clampd(win_w, 1.0, MAX_SIZE);
    win_h = clampd(win_h, 1.0, MAX_SIZE);
    top = clampd(top, 0.0, win_h);
    double w = XPR_WIDTH < win_w - 2.0 * MARGIN ? XPR_WIDTH : win_w - 2.0 * MARGIN;
    if (w < 4.0 * PAD) return -1;
    double x = clampd(anchor_x, MARGIN, win_w - MARGIN - w), y = top + GAP;
    double foot = 2.0 * PAD + BTN_H;                    /* the buttons and the space around them */
    build b = { out, measure, ctx, x + PAD, y + PAD - 4.0, w - 2.0 * PAD, win_h - MARGIN - foot };

    char name[XPR_NAME_MAX], ver[40], buf[XPR_ROW_MAX];
    clean(in->name, name, sizeof name);
    clean(in->version, ver, sizeof ver);
    if (name[0] == '\0') memcpy(name, "extension", 10);
    out->frac = -1.0;
    switch (in->stage) {
        case XPR_DOWNLOADING:
            (void)text(&b, XPR_FONT_TITLE, "Downloading the extension...", 0);
            if (b.y + 3.0 * BAR_H <= b.max_y) {
                out->bar = (chl_rect){ b.x, b.y + BAR_H, b.w, BAR_H };
                b.y += 3.0 * BAR_H;
            }
            if (in->total > 0 && in->now >= 0) out->frac = in->now >= in->total ? 1.0 : (double)in->now / (double)in->total;
            button(out, XPR_ACT_CANCEL, "Cancel", 0);
            break;
        case XPR_ASK:
            snprintf(buf, sizeof buf, in->update ? "Update \"%s\"?" : "Add \"%s\"?", name);
            (void)text(&b, XPR_FONT_TITLE, buf, 0);
            clean(in->from, name, sizeof name);
            snprintf(buf, sizeof buf, "Version %s%s%s", ver[0] != '\0' ? ver : "?", name[0] != '\0' ? ", from " : "", name);
            (void)text(&b, XPR_FONT_DIM, buf, 0);
            if (in->sha256 != NULL && in->sha256[0] != '\0') {
                snprintf(buf, sizeof buf, "SHA-256 %.64s", in->sha256);
                (void)text(&b, XPR_FONT_DIM, buf, 0);
            }
            b.y += ROW_GAP;
            button(out, XPR_ACT_CANCEL, "Cancel", 0);
            /* A warning that does not fit takes Add with it: nothing is agreed to unread. */
            if (in->warn != NULL && in->warn[0] != '\0' && !text(&b, XPR_FONT_WARN, in->warn, 0)) break;
            if (permissions(&b, in->perms, in->perms_more)) button(out, XPR_ACT_ADD, in->update ? "Update" : "Add", 1);
            break;
        case XPR_DONE:
            snprintf(buf, sizeof buf, in->update ? "\"%s\" was updated" : "\"%s\" was added", name);
            (void)text(&b, XPR_FONT_TITLE, buf, 0);
            (void)text(&b, XPR_FONT_BODY, "It is on now, for the pages you open next.", 0);
            (void)text(&b, XPR_FONT_DIM, "Manage or remove it in Settings > Extensions.", 0);
            button(out, XPR_ACT_OK, "OK", 1);
            break;
        case XPR_FAILED:
        default:
            (void)text(&b, XPR_FONT_TITLE, "The extension was not added", 0);
            clean(in->why, buf, sizeof buf);
            (void)text(&b, XPR_FONT_BODY, buf, 0);
            button(out, XPR_ACT_OK, "OK", 1);
            break;
    }
    double by = b.y + PAD;
    if (by + BTN_H + PAD > win_h - MARGIN) by = win_h - MARGIN - PAD - BTN_H;
    if (by < y) by = y;
    double bx = x + w - PAD;
    for (int i = out->n_buttons - 1; i >= 0; --i) {
        double bw = BTN_W < (w - 2.0 * PAD - BTN_GAP) / 2.0 ? BTN_W : (w - 2.0 * PAD - BTN_GAP) / 2.0;
        bx -= bw;
        out->buttons[i].r = (chl_rect){ bx, by, bw, BTN_H };
        bx -= BTN_GAP;
    }
    out->panel = (chl_rect){ x, y, w, by + BTN_H + PAD - y };
    return 0;
}

static int inside(chl_rect r, double x, double y) {
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

int xpr_hit(const xpr_panel *p, double x, double y) {
    if (p == NULL || !inside(p->panel, x, y)) return XPR_HIT_OUTSIDE;
    for (int i = 0; i < p->n_buttons; ++i)
        if (inside(p->buttons[i].r, x, y)) return i;
    return XPR_HIT_PANEL;
}

int xpr_armed(uint64_t shown_ms, uint64_t now_ms) { return now_ms >= shown_ms && now_ms - shown_ms >= XPR_ARM_MS; }
