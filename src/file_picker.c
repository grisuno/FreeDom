/*
 * file_picker (fpk_) -- implementation. No I/O, no allocation, no state. Contract: spec/file_picker.md.
 */
#include "file_picker.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "utf8_step.h"

#define PANEL_W   760.0
#define PANEL_H   540.0
#define MARGIN    16.0         /* kept free around the panel */
#define PAD       16.0
#define TITLE_H   40.0
#define PATH_H    32.0
#define PLACES_W  150.0
#define GAP       10.0
#define FOOT_H    56.0
#define BTN_W     92.0
#define BTN_H     32.0
#define MIN_W     420.0
#define MIN_ROWS  3u

/* --- names --- */

static const char *ext_of(const char *name) {
    const char *base = name != NULL ? strrchr(name, '/') : NULL;
    base = base != NULL ? base + 1 : name;
    const char *dot = base != NULL ? strrchr(base, '.') : NULL;
    return (dot != NULL && dot != base) ? dot : "";
}

const char *fpk_mime(const char *name) {
    static const struct { const char *ext, *type; } T[] = {
        { ".png", "image/png" }, { ".jpg", "image/jpeg" }, { ".jpeg", "image/jpeg" }, { ".gif", "image/gif" },
        { ".webp", "image/webp" }, { ".svg", "image/svg+xml" }, { ".bmp", "image/bmp" }, { ".ico", "image/x-icon" },
        { ".avif", "image/avif" }, { ".tif", "image/tiff" }, { ".tiff", "image/tiff" },
        { ".txt", "text/plain" }, { ".md", "text/markdown" }, { ".csv", "text/csv" }, { ".html", "text/html" },
        { ".htm", "text/html" }, { ".css", "text/css" }, { ".js", "text/javascript" }, { ".mjs", "text/javascript" },
        { ".json", "application/json" }, { ".xml", "text/xml" }, { ".pdf", "application/pdf" },
        { ".zip", "application/zip" }, { ".gz", "application/gzip" }, { ".tar", "application/x-tar" },
        { ".7z", "application/x-7z-compressed" }, { ".xpi", "application/x-xpinstall" },
        { ".wasm", "application/wasm" }, { ".doc", "application/msword" },
        { ".docx", "application/vnd.openxmlformats-officedocument.wordprocessingml.document" },
        { ".xlsx", "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet" },
        { ".pptx", "application/vnd.openxmlformats-officedocument.presentationml.presentation" },
        { ".odt", "application/vnd.oasis.opendocument.text" }, { ".epub", "application/epub+zip" },
        { ".mp3", "audio/mpeg" }, { ".ogg", "audio/ogg" }, { ".opus", "audio/ogg" }, { ".wav", "audio/x-wav" },
        { ".flac", "audio/x-flac" }, { ".m4a", "audio/mp4" }, { ".mp4", "video/mp4" }, { ".webm", "video/webm" },
        { ".mov", "video/quicktime" }, { ".mkv", "video/x-matroska" }, { ".avi", "video/x-msvideo" },
    };
    const char *e = ext_of(name);
    for (size_t i = 0; e[0] != '\0' && i < sizeof T / sizeof T[0]; ++i)
        if (strcasecmp(e, T[i].ext) == 0) return T[i].type;
    return "";
}

static int blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

static int token_ok(const char *t, size_t n, const char *name) {
    if (t[0] == '.') {
        const char *e = ext_of(name);
        return strlen(e) == n && strncasecmp(e, t, n) == 0;
    }
    if (n == 3 && memcmp(t, "*/*", 3) == 0) return 1;
    const char *m = fpk_mime(name), *sl = (const char *)memchr(t, '/', n);
    if (sl == NULL || m[0] == '\0') return 0;
    if (n >= 2 && t[n - 1] == '*' && t[n - 2] == '/') return strncasecmp(m, t, n - 1) == 0;
    return strlen(m) == n && strncasecmp(m, t, n) == 0;
}

int fpk_accepts(const char *accept, const char *name) {
    int any = 0;
    if (name == NULL) return 0;
    for (const char *p = accept; p != NULL && *p != '\0';) {
        while (blank(*p) || *p == ',') ++p;
        size_t n = strcspn(p, ","), k = n;
        while (k > 0 && blank(p[k - 1])) --k;
        if (k > 0) {
            any = 1;
            if (token_ok(p, k, name)) return 1;
        }
        p += n;
    }
    return !any;
}

static int digit(char c) { return c >= '0' && c <= '9'; }
static int low(char c) { return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : (unsigned char)c; }

static int natural(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (digit(*a) && digit(*b)) {
            while (*a == '0') ++a;
            while (*b == '0') ++b;
            size_t na = strspn(a, "0123456789"), nb = strspn(b, "0123456789");
            if (na != nb) return na < nb ? -1 : 1;
            int d = strncmp(a, b, na);
            if (d != 0) return d;
            a += na;
            b += nb;
            continue;
        }
        if (low(*a) != low(*b)) return low(*a) - low(*b);
        ++a;
        ++b;
    }
    return (*a != '\0') - (*b != '\0');
}

int fpk_cmp(const fpk_entry *a, const fpk_entry *b) {
    if (!a->dir != !b->dir) return a->dir ? -1 : 1;
    int d = natural(a->name, b->name);
    return d != 0 ? d : strcmp(a->name, b->name);
}

int fpk_join(const char *dir, const char *name, char *out, size_t cap) {
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (dir == NULL || name == NULL || dir[0] != '/' || name[0] == '\0' || strchr(name, '/') != NULL
        || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) return -1;
    size_t n = strlen(dir);
    int r = snprintf(out, cap, "%s%s%s", dir, dir[n - 1] == '/' ? "" : "/", name);
    if (r > 0 && (size_t)r < cap) return 0;
    out[0] = '\0';
    return -1;
}

int fpk_parent(const char *path, char *out, size_t cap) {
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (path == NULL || path[0] != '/') return -1;
    size_t n = strlen(path);
    while (n > 1 && path[n - 1] == '/') --n;
    while (n > 0 && path[n - 1] != '/') --n;
    while (n > 1 && path[n - 1] == '/') --n;
    if (n >= cap) return -1;
    memcpy(out, path, n);
    out[n] = '\0';
    return 0;
}

/* The code point of the well-formed sequence s[0..n), or -1. */
static long decode(const char *s, size_t n) {
    static const long least[5] = { 0, 0, 0x80, 0x800, 0x10000 };
    const unsigned char *u = (const unsigned char *)s;
    if (n == 1) return u[0] < 0x80 ? u[0] : -1;
    if (n > 4 || (u[0] & (0xFFu << (7 - n) & 0xFFu)) != (0xFFu << (8 - n) & 0xFFu)) return -1;
    long c = u[0] & (0x7F >> n);
    for (size_t i = 1; i < n; ++i) c = c << 6 | (u[i] & 0x3F);
    return (c < least[n] || c > 0x10FFFF || (c >= 0xD800 && c <= 0xDFFF)) ? -1 : c;
}

static int unshowable(long c) {
    return c < 0x20 || (c >= 0x7F && c < 0xA0) || c == 0x061C || (c >= 0x200B && c <= 0x200F)
        || (c >= 0x2028 && c <= 0x202E) || (c >= 0x2060 && c <= 0x206F) || c == 0xFEFF;
}

size_t fpk_label(const char *name, char *out, size_t cap) {
    size_t o = 0, len = name != NULL ? strlen(name) : 0;
    if (out == NULL || cap == 0) return 0;
    for (size_t i = 0; i < len;) {
        size_t nx = u8_next(name, len, i), n = nx - i;
        long c = decode(name + i, n);
        if (c < 0 || unshowable(c)) {
            if (o + 1 >= cap) break;
            out[o++] = '_';
            i += c < 0 ? 1 : n;
            continue;
        }
        if (o + n >= cap) break;
        memcpy(out + o, name + i, n);
        o += n;
        i = nx;
    }
    out[o] = '\0';
    return o;
}

void fpk_size_text(uint64_t bytes, char *out, size_t cap) {
    static const char *const unit[] = { "KB", "MB", "GB", "TB" };
    if (out == NULL || cap == 0) return;
    if (bytes < 1024u) { (void)snprintf(out, cap, "%u byte%s", (unsigned)bytes, bytes == 1 ? "" : "s"); return; }
    double v = (double)bytes / 1024.0;
    size_t u = 0;
    while (v >= 1023.95 && u + 1 < sizeof unit / sizeof unit[0]) { v /= 1024.0; ++u; }
    (void)snprintf(out, cap, "%.1f %s", v, unit[u]);
}

/* --- geometry --- */

int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l) {
    if (l == NULL) return -1;
    memset(l, 0, sizeof *l);
    if (!isfinite(win_w) || !isfinite(win_h) || !isfinite(top)) return -1;
    double w = fmin(PANEL_W, win_w - 2.0 * MARGIN), h = fmin(PANEL_H, win_h - top - 2.0 * MARGIN);
    double list_h = floor((h - TITLE_H - PATH_H - GAP - FOOT_H) / FPK_ROW_H) * FPK_ROW_H;
    if (w < MIN_W || list_h < MIN_ROWS * FPK_ROW_H) return -1;
    h = TITLE_H + PATH_H + GAP + list_h + FOOT_H;
    double x = floor((win_w - w) / 2.0), y = floor(top + (win_h - top - h) / 2.0), in = w - 2.0 * PAD;
    l->panel = (chl_rect){ x, y, w, h };
    l->title = (chl_rect){ x + PAD, y, in, TITLE_H };
    l->up = (chl_rect){ x + PAD, y + TITLE_H, PATH_H, PATH_H };
    l->path = (chl_rect){ x + PAD + PATH_H + 6.0, y + TITLE_H, in - PATH_H - 6.0, PATH_H };
    double ly = y + TITLE_H + PATH_H + GAP;
    l->places = (chl_rect){ x + PAD, ly, PLACES_W, list_h };
    l->list = (chl_rect){ x + PAD + PLACES_W + GAP, ly, in - PLACES_W - GAP, list_h };
    double by = ly + list_h + (FOOT_H - BTN_H) / 2.0;
    l->open = (chl_rect){ x + w - PAD - BTN_W, by, BTN_W, BTN_H };
    l->cancel = (chl_rect){ l->open.x - 8.0 - BTN_W, by, BTN_W, BTN_H };
    l->all = (chl_rect){ x + PAD, by, l->cancel.x - GAP - x - PAD, BTN_H };
    l->rows = (size_t)(list_h / FPK_ROW_H + 0.5);
    l->n_rows = n_rows;
    l->n_places = n_places < l->rows ? n_places : l->rows;
    return 0;
}

static int in_rect(const chl_rect *r, double x, double y) {
    return x >= r->x && y >= r->y && x < r->x + r->w && y < r->y + r->h;
}

fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index) {
    size_t i = 0;
    fpk_part p = FPK_PANEL;
    if (l == NULL || !in_rect(&l->panel, x, y)) return FPK_OUTSIDE;
    if (in_rect(&l->up, x, y)) p = FPK_UP;
    else if (in_rect(&l->path, x, y)) p = FPK_PATH;
    else if (in_rect(&l->open, x, y)) p = FPK_OPEN;
    else if (in_rect(&l->cancel, x, y)) p = FPK_CANCEL;
    else if (in_rect(&l->all, x, y)) p = FPK_ALL;
    else if (in_rect(&l->places, x, y)) {
        i = (size_t)((y - l->places.y) / FPK_ROW_H);
        if (i < l->n_places) p = FPK_PLACE;
    } else if (in_rect(&l->list, x, y)) {
        size_t k = (size_t)((y - l->list.y) / FPK_ROW_H);
        if (first < l->n_rows && k < l->n_rows - first) { i = first + k; p = FPK_ROW; }
    }
    if (index != NULL && (p == FPK_ROW || p == FPK_PLACE)) *index = i;
    return p;
}

size_t fpk_scroll(const fpk_layout *l, size_t first, long row) {
    if (l == NULL || l->n_rows <= l->rows) return 0;
    if (row >= 0) {
        size_t r = (size_t)row;
        if (r < first) first = r;
        else if (r - first >= l->rows) first = r - l->rows + 1;
    }
    size_t max = l->n_rows - l->rows;
    return first < max ? first : max;
}

long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len) {
    for (size_t k = 0; e != NULL && prefix != NULL && len > 0 && k < n; ++k) {
        size_t i = (from % n + k) % n;
        if (strncasecmp(e[i].name, prefix, len) == 0) return (long)i;
    }
    return -1;
}
