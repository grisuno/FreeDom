#include "select_menu.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SEP_VALUE '\x1f'
#define SEP_LABEL '\x1e'
#define SM_MAX_BYTES ((size_t)8u << 20)

static void put_clean(char *o, const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) o[i] = ((unsigned char)s[i] < 0x20) ? ' ' : s[i];
}

int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen) {
    if (vlen > SM_MAX_BYTES || llen > SM_MAX_BYTES) return -1;
    size_t need = b->n + vlen + llen + 4;                /* flags, two separators, NUL */
    if (need > SM_MAX_BYTES) return -1;
    if (need > b->cap) {
        size_t cap = need * 2;
        char *g = (char *)realloc(b->s, cap);
        if (g == NULL) return -1;
        b->s = g;
        b->cap = cap;
    }
    char *o = b->s + b->n;
    *o++ = (char)('0' + (flags & SM_FLAGS));
    put_clean(o, value, vlen);
    o += vlen;
    *o++ = SEP_VALUE;
    put_clean(o, label, llen);
    o += llen;
    *o++ = SEP_LABEL;
    *o = '\0';
    b->n = (size_t)(o - b->s);
    return 0;
}

/* The record at *p; 0 at the end of the string. A malformed one is skipped. */
static int next_record(const char **p, sm_opt *o) {
    const char *s = *p;
    while (s != NULL && *s != '\0') {
        const char *end = strchr(s, SEP_LABEL);
        if (end == NULL) break;
        const char *mid = memchr(s, SEP_VALUE, (size_t)(end - s));
        unsigned f = (unsigned)(unsigned char)*s - '0';
        const char *from = s;
        s = end + 1;
        if (mid == NULL || mid == from || f > SM_FLAGS) continue;
        *o = (sm_opt){ from + 1, mid + 1, (size_t)(mid - from - 1), (size_t)(end - mid - 1), f, -1 };
        *p = s;
        return 1;
    }
    return 0;
}

size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap) {
    size_t n = 0;
    int index = 0;
    sm_opt o;
    for (const char *p = opts; n < SM_MAX_ROWS && next_record(&p, &o);) {
        if (!(o.flags & SM_GROUP)) o.index = index++;
        if (visible && (o.flags & SM_HIDDEN)) continue;
        if (out != NULL && n < cap) out[n] = o;
        ++n;
    }
    return n;
}

int sm_current(const char *opts, int choice, sm_opt *out) {
    int index = 0, have = 0;
    sm_opt o, first = { 0 }, marked = { 0 };
    for (const char *p = opts; next_record(&p, &o);) {
        if (o.flags & SM_GROUP) continue;
        o.index = index++;
        if (o.index == choice) { *out = o; return 1; }
        if (o.flags & SM_SELECTED) { marked = o; have |= 2; }
        else if (!(have & 1) && !(o.flags & SM_DISABLED)) { first = o; have |= 1; }
    }
    if (have == 0) return 0;
    *out = (have & 2) ? marked : first;
    return 1;
}

int sm_pickable(const sm_opt *o) { return (o->flags & (SM_GROUP | SM_DISABLED | SM_HIDDEN)) == 0; }

int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps) {
    int at = from;
    long i = from;
    while (steps > 0) {
        i += dir < 0 ? -1 : 1;
        if (i < 0 || (size_t)i >= n) break;
        if (!sm_pickable(&o[i])) continue;
        at = (int)i;
        --steps;
    }
    return at;
}

static char low(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len) {
    if (n == 0 || len == 0) return -1;
    size_t start = (from < 0 || (size_t)from >= n) ? 0 : (size_t)from;
    for (size_t k = 0; k < n; ++k) {
        const sm_opt *r = &o[(start + k) % n];
        if (!sm_pickable(r)) continue;
        const char *l = r->label;
        size_t ll = r->llen, i = 0;
        while (ll > 0 && *l == ' ') { ++l; --ll; }
        while (i < len && i < ll && low(l[i]) == low(prefix[i])) ++i;
        if (i == len) return (int)((start + k) % n);
    }
    return -1;
}

int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,
             double vx, double vy, double vw, double vh, sm_box *out) {
    if (!isfinite(ax) || !isfinite(ay) || !isfinite(aw) || !isfinite(ah) || !isfinite(want_w) || !isfinite(row_h)
        || !isfinite(vx) || !isfinite(vy) || !isfinite(vw) || !isfinite(vh)) return -1;
    if (n == 0 || row_h < 1.0 || vw < 1.0 || vh < row_h) return -1;
    double top = fmin(fmax(ay, vy), vy + vh), bottom = fmin(fmax(ay + ah, vy), vy + vh);
    double below = vy + vh - bottom, above = top - vy;
    double all = row_h * (double)n;
    int down = all <= below || below >= above;
    double room = down ? below : above;
    if (room < row_h) { down = 1; bottom = vy; room = vh; }         /* the control fills the view */
    size_t rows = (all <= room) ? n : (size_t)(room / row_h);
    if (rows < 1) rows = 1;
    out->row_h = row_h;
    out->rows = rows;
    out->h = row_h * (double)rows;
    out->w = fmin(fmax(fmax(aw, want_w), 1.0), vw);
    out->x = fmax(vx, fmin(ax, vx + vw - out->w));
    out->y = down ? bottom : top - out->h;
    return 0;
}

size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row) {
    size_t max = n > b->rows ? n - b->rows : 0;
    if (row >= 0 && (size_t)row < first) first = (size_t)row;
    if (row >= 0 && (size_t)row >= first + b->rows) first = (size_t)row + 1 - b->rows;
    return first > max ? max : first;
}

int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py) {
    if (!(px >= b->x && px < b->x + b->w && py >= b->y && py < b->y + b->h)) return -1;
    size_t row = first + (size_t)((py - b->y) / b->row_h);
    return (row < n && row < first + b->rows) ? (int)row : -1;
}
