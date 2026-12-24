/* css_motion (cmo_) -- implementation. Contract: include/css_motion.h, spec/motion.md. */
#include "css_motion.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define CMO_MAX_MS 2.0e9

static const struct { uint8_t from, to; } SPAN[4] = {
    { CMO_V_OPACITY, CMO_V_OPACITY }, { CMO_V_TX, CMO_V_SKY }, { CMO_V_BG_R, CMO_V_BG_A }, { CMO_V_BX, CMO_V_BYP } };

uint32_t cmo_hash(const char *s, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ (unsigned char)s[i]) * 16777619u;
    return h != 0 ? h : 1u;
}

static int blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

/* One item of a list, or one word of an item: up to sep outside parentheses and quotes, trimmed.
 * Returns where to go on (NULL: this was the last). */
static const char *cut(const char *s, char sep, const char **a, size_t *n) {
    int depth = 0;
    char q = 0;
    while (blank(*s)) ++s;
    const char *p = s;
    for (; *p != '\0'; ++p) {
        if (q) { if (*p == '\\' && p[1] != '\0') ++p; else if (*p == q) q = 0; continue; }
        if (*p == '"' || *p == '\'') q = *p;
        else if (*p == '(') ++depth;
        else if (*p == ')') { if (depth > 0) --depth; }
        else if (depth == 0 && (sep == ' ' ? blank(*p) : *p == sep)) break;
    }
    const char *e = p;
    while (e > s && blank(e[-1])) --e;
    *a = s;
    *n = (size_t)(e - s);
    if (*p == '\0') return NULL;
    ++p;
    if (sep == ' ') { while (blank(*p)) ++p; if (*p == '\0') return NULL; }
    return p;
}

static int is(const char *a, size_t n, const char *w) { return strlen(w) == n && strncasecmp(a, w, n) == 0; }

static int word(const char *a, size_t n, const char *const *w, int nw) {
    for (int i = 0; i < nw; ++i) if (is(a, n, w[i])) return i;
    return -1;
}

static int num(const char *a, size_t n, double *out, const char **rest) {
    char b[64], *e = NULL;
    if (n == 0 || !(strchr("+-.", a[0]) != NULL || (a[0] >= '0' && a[0] <= '9'))) return 0;
    size_t k = 0;
    /* strtod would also read hex, inf and nan, which CSS has not */
    while (k < n && k + 1 < sizeof b && (strchr("+-.eE", a[k]) != NULL || (a[k] >= '0' && a[k] <= '9'))) { b[k] = a[k]; ++k; }
    b[k] = '\0';
    *out = strtod(b, &e);
    if (e == b || !isfinite(*out)) return 0;
    *rest = a + (e - b);
    return 1;
}

static int time_ms(const char *a, size_t n, double *out) {
    const char *r;
    double d;
    if (!num(a, n, &d, &r)) return 0;
    size_t k = n - (size_t)(r - a);
    if (is(r, k, "s")) d *= 1000.0;
    else if (!is(r, k, "ms")) return 0;
    if (fabs(d) > CMO_MAX_MS) d = d < 0 ? -CMO_MAX_MS : CMO_MAX_MS;
    *out = d;
    return 1;
}

int cmo_parse_ease(const char *a, size_t n, cmo_ease *out) {
    static const char *const W[] = { "ease", "linear", "ease-in", "ease-out", "ease-in-out", "step-start", "step-end" };
    static const cmo_ease V[] = {
        { CMO_E_BEZIER, 0, 0, .25f, .1f, .25f, 1.f }, { CMO_E_LINEAR, 0, 0, 0, 0, 0, 0 },
        { CMO_E_BEZIER, 0, 0, .42f, 0.f, 1.f, 1.f }, { CMO_E_BEZIER, 0, 0, 0.f, 0.f, .58f, 1.f },
        { CMO_E_BEZIER, 0, 0, .42f, 0.f, .58f, 1.f }, { CMO_E_STEPS, CMO_S_START, 1, 0, 0, 0, 0 },
        { CMO_E_STEPS, CMO_S_END, 1, 0, 0, 0, 0 } };
    int w = word(a, n, W, 7);
    if (w >= 0) { *out = V[w]; return 1; }
    const char *open = memchr(a, '(', n);
    if (open == NULL || a[n - 1] != ')') return 0;
    size_t fn = (size_t)(open - a), in = n - fn - 2;
    char body[CMO_TEXT];
    if (in >= sizeof body) return 0;
    memcpy(body, open + 1, in);
    body[in] = '\0';
    const char *arg[5], *r;
    size_t len[5], k = 0;
    for (const char *p = body; p != NULL && k < 5; ++k) p = cut(p, ',', &arg[k], &len[k]);
    cmo_ease e = { 0 };
    if (is(a, fn, "cubic-bezier")) {
        double c[4];
        if (k != 4) return 0;
        for (int i = 0; i < 4; ++i) if (!num(arg[i], len[i], &c[i], &r) || r != arg[i] + len[i] || fabs(c[i]) > 1e4) return 0;
        if (c[0] < 0 || c[0] > 1 || c[2] < 0 || c[2] > 1) return 0;
        e = (cmo_ease){ .kind = CMO_E_BEZIER, .x1 = (float)c[0], .y1 = (float)c[1], .x2 = (float)c[2], .y2 = (float)c[3] };
    } else if (is(a, fn, "steps")) {
        static const char *const J[] = { "end", "start", "jump-none", "jump-both", "jump-end", "jump-start" };
        double c;
        if (k < 1 || k > 2 || !num(arg[0], len[0], &c, &r) || r != arg[0] + len[0] || c != floor(c) || c < 1) return 0;
        int j = k == 2 ? word(arg[1], len[1], J, 6) : 0;
        if (j < 0 || (j == CMO_S_NONE && c < 2)) return 0;
        e = (cmo_ease){ .kind = CMO_E_STEPS, .jump = (uint8_t)(j & 3), .steps = (uint16_t)(c > 10000 ? 10000 : c) };
    } else if (is(a, fn, "linear")) {
        e.kind = CMO_E_LINEAR;              /* its points are not kept: the straight line */
        if (in == 0) return 0;
    } else return 0;
    *out = e;
    return 1;
}

static double bez(double a, double b, double t) {
    double u = 1.0 - t;
    return 3.0 * u * u * t * a + 3.0 * u * t * t * b + t * t * t;
}

double cmo_ease_at(const cmo_ease *e, double t) {
    if (!(t > 0.0)) t = 0.0;
    if (t > 1.0) t = 1.0;
    if (e == NULL || e->kind == CMO_E_LINEAR) return t;
    if (e->kind == CMO_E_STEPS) {
        double n = e->steps > 0 ? e->steps : 1, s = floor(t * n + 1e-9);
        if (e->jump == CMO_S_START || e->jump == CMO_S_BOTH) s += 1;
        double d = e->jump == CMO_S_NONE ? (n > 1 ? n - 1 : 1) : e->jump == CMO_S_BOTH ? n + 1 : n;
        if (s > d) s = d;
        return s / d;
    }
    if (t == 0.0 || t == 1.0) return t;
    double lo = 0.0, hi = 1.0, m = t;      /* x is monotonic: its control points are within 0..1 */
    for (int i = 0; i < 30; ++i) {
        double x = bez(e->x1, e->x2, m);
        if (fabs(x - t) < 1e-6) break;
        if (x < t) lo = m; else hi = m;
        m = (lo + hi) / 2;
    }
    return bez(e->y1, e->y2, m);
}

/* ---- longhands ---- */

int cmo_longhand(const char *p) {
    static const char *const A[] = { "name", "duration", "delay", "timing-function", "iteration-count", "direction", "fill-mode", "play-state" };
    static const char *const T[] = { "property", "duration", "delay", "timing-function" };
    if (strncmp(p, "animation-", 10) == 0) return word(p + 10, strlen(p + 10), A, 8);
    if (strncmp(p, "transition-", 11) == 0) { int i = word(p + 11, strlen(p + 11), T, 4); return i < 0 ? -1 : CMO_TPROP + i; }
    return -1;
}

static int ident(const char *a, size_t n) {
    if (n == 0 || (a[0] >= '0' && a[0] <= '9')) return 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)a[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '\\' || c >= 0x80)) return 0;
    }
    return 1;
}

static uint32_t group_of(const char *a, size_t n) {
#define X(p) (CMO_G_X << CMO_X_##p)
#define X4(p) (X(p##_TOP) | X(p##_RIGHT) | X(p##_BOTTOM) | X(p##_LEFT))
    static const char *const W[] = { "all", "opacity", "transform", "translate", "scale", "rotate", "background-color", "background", "background-position", "none",
        "color", "width", "height", "min-width", "min-height", "max-width", "max-height", "top", "right", "bottom", "left",
        "margin-top", "margin-right", "margin-bottom", "margin-left", "padding-top", "padding-right", "padding-bottom", "padding-left",
        "visibility", "box-shadow", "border-color", "border-radius", "filter", "margin", "padding", "inset", "border" };
    static const uint32_t G[] = { CMO_ANY, CMO_G_OPACITY, CMO_G_TRANSFORM, CMO_G_TRANSFORM, CMO_G_TRANSFORM, CMO_G_TRANSFORM,
        CMO_G_BG, CMO_G_BG | CMO_G_BGPOS, CMO_G_BGPOS, 0, X(COLOR), X(WIDTH), X(HEIGHT), X(MIN_WIDTH), X(MIN_HEIGHT), X(MAX_WIDTH), X(MAX_HEIGHT),
        X(TOP), X(RIGHT), X(BOTTOM), X(LEFT), X(MARGIN_TOP), X(MARGIN_RIGHT), X(MARGIN_BOTTOM), X(MARGIN_LEFT),
        X(PADDING_TOP), X(PADDING_RIGHT), X(PADDING_BOTTOM), X(PADDING_LEFT), X(VISIBILITY), X(BOX_SHADOW), X(BORDER_COLOR),
        X(BORDER_RADIUS), X(FILTER), X4(MARGIN), X4(PADDING), X(TOP) | X(RIGHT) | X(BOTTOM) | X(LEFT), X(BORDER_COLOR) };
#undef X
#undef X4
    int i = word(a, n, W, (int)(sizeof W / sizeof *W));
    return i < 0 ? 0 : G[i];
}

static const char *const DIRS[] = { "normal", "reverse", "alternate", "alternate-reverse" };
static const char *const FILLS[] = { "none", "forwards", "backwards", "both" };
static const char *const PLAYS[] = { "running", "paused" };

static void keep(char dst[CMO_IDENT], const char *a, size_t n) {
    memset(dst, 0, CMO_IDENT);
    memcpy(dst, a, n < CMO_IDENT - 1 ? n : CMO_IDENT - 1);
}

/* One item into slot i of its list. */
static int item(cmo_css *c, int list, int i, const char *a, size_t n) {
    double d;
    const char *r;
    int w;
    switch (list) {
        case CMO_NAME:
            if (n >= 2 && (a[0] == '"' || a[0] == '\'')) { if (a[n - 1] != a[0]) return 0; ++a; n -= 2; }
            else if (!ident(a, n)) return 0;
            c->name[i] = n == 0 || is(a, n, "none") ? 0 : cmo_hash(a, n);
            keep(c->name_txt[i], a, n);
            return 1;
        case CMO_DUR: case CMO_TDUR:
            if (list == CMO_DUR && is(a, n, "auto")) d = 0;
            else if (!time_ms(a, n, &d) || d < 0) return 0;
            (list == CMO_DUR ? c->dur : c->tdur)[i] = (int32_t)(d + .5);
            return 1;
        case CMO_DELAY: case CMO_TDELAY:
            if (!time_ms(a, n, &d)) return 0;
            (list == CMO_DELAY ? c->delay : c->tdelay)[i] = (int32_t)lround(d);
            return 1;
        case CMO_EASE: case CMO_TEASE:
            return cmo_parse_ease(a, n, list == CMO_EASE ? &c->ease[i] : &c->tease[i]);
        case CMO_ITERS:
            if (is(a, n, "infinite")) { c->iters[i] = -1.f; return 1; }
            if (!num(a, n, &d, &r) || r != a + n || d < 0) return 0;
            c->iters[i] = d > 1e7 ? -1.f : (float)d;
            return 1;
        case CMO_DIR:  if ((w = word(a, n, DIRS, 4)) < 0) return 0; c->dir[i] = (uint8_t)w; return 1;
        case CMO_FILL: if ((w = word(a, n, FILLS, 4)) < 0) return 0; c->fill[i] = (uint8_t)w; return 1;
        case CMO_PLAY: if ((w = word(a, n, PLAYS, 2)) < 0) return 0; c->paused[i] = (uint8_t)w; return 1;
        case CMO_TPROP: if (!ident(a, n)) return 0; c->tprop[i] = group_of(a, n); keep(c->prop_txt[i], a, n); return 1;
        default: return 0;
    }
}

int cmo_set(cmo_css *c, int list, const char *val) {
    if (list < 0 || list >= CMO_LISTS || val == NULL) return 0;
    cmo_css t;
    if (c != NULL) t = *c; else memset(&t, 0, sizeof t);
    int cap = list < CMO_TPROP ? CMO_ANIMS : CMO_TRANS, n = 0;
    for (const char *p = val; p != NULL; ++n) {
        const char *a;
        size_t len;
        p = cut(p, ',', &a, &len);
        cmo_css spare;                      /* items past the bound are checked and left out */
        if (n < cap) { if (!item(&t, list, n, a, len)) return 0; }
        else if (memset(&spare, 0, sizeof spare), !item(&spare, list, 0, a, len)) return 0;
    }
    t.n[list] = (uint8_t)(n < cap ? n : cap);
    if (c != NULL) *c = t;
    return 1;
}

static int append(char *out, int first, const char *a, size_t n) {
    size_t k = strlen(out);
    if (k + n + 2 > CMO_TEXT) return 0;
    if (!first) out[k++] = ',';
    memcpy(out + k, a, n);
    out[k + n] = '\0';
    return 1;
}

int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT]) {
    static const char *const INIT[CMO_LISTS] = { "none", "0s", "0s", "ease", "1", "normal", "none", "running", "all", "0s", "0s", "ease" };
    int lo = transition ? CMO_TPROP : 0, hi = transition ? CMO_LISTS : CMO_TPROP;
    memset(out, 0, (size_t)CMO_LISTS * CMO_TEXT);
    int k = 0;
    for (const char *p = val; p != NULL; ++k) {
        const char *it, *tok[CMO_LISTS] = { 0 };
        size_t n, len[CMO_LISTS] = { 0 };
        p = cut(p, ',', &it, &n);
        if (n == 0 || n >= CMO_TEXT) return 0;
        char one[CMO_TEXT];
        memcpy(one, it, n);
        one[n] = '\0';
        for (const char *q = one; q != NULL;) {
            const char *a;
            size_t al;
            q = cut(q, ' ', &a, &al);
            cmo_css t;
            memset(&t, 0, sizeof t);
            int got = -1;
            /* A keyword goes to the first longhand that takes it; the name comes last (Animations 1 4.10). */
            static const int AO[] = { CMO_DUR, CMO_DELAY, CMO_EASE, CMO_ITERS, CMO_DIR, CMO_FILL, CMO_PLAY, CMO_NAME };
            static const int TO[] = { CMO_TDUR, CMO_TDELAY, CMO_TEASE, CMO_TPROP };
            for (int i = 0; i < (transition ? 4 : 8) && got < 0; ++i) {
                int l = transition ? TO[i] : AO[i];
                if (tok[l] == NULL && item(&t, l, 0, a, al)) got = l;
            }
            if (got < 0 && transition && is(a, al, "allow-discrete")) continue;
            if (got < 0) return 0;
            tok[got] = a;
            len[got] = al;
        }
        for (int l = lo; l < hi; ++l)
            if (!append(out[l], k == 0, tok[l] != NULL ? tok[l] : INIT[l], tok[l] != NULL ? len[l] : strlen(INIT[l]))) return 0;
    }
    return 1;
}

static const struct { const char *name; float p[4]; } NAMED[] = {
    { "ease", { .25f, .1f, .25f, 1.f } }, { "ease-in", { .42f, 0.f, 1.f, 1.f } }, { "ease-out", { 0.f, 0.f, .58f, 1.f } },
    { "ease-in-out", { .42f, 0.f, .58f, 1.f } } };

static int ease_text(const cmo_ease *e, char *o, size_t cap) {
    if (e->kind == CMO_E_LINEAR) return snprintf(o, cap, "linear");
    static const char *const J[] = { "", ", start", ", jump-none", ", jump-both" };
    if (e->kind == CMO_E_STEPS) return snprintf(o, cap, "steps(%d%s)", (int)e->steps, J[e->jump & 3]);
    for (size_t i = 0; i < sizeof NAMED / sizeof *NAMED; ++i)
        if (memcmp(NAMED[i].p, &e->x1, sizeof NAMED[i].p) == 0) return snprintf(o, cap, "%s", NAMED[i].name);
    return snprintf(o, cap, "cubic-bezier(%g, %g, %g, %g)", (double)e->x1, (double)e->y1, (double)e->x2, (double)e->y2);
}

size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap) {
    static const char *const INITIAL[CMO_LISTS] = { "none", "0s", "0s", "ease", "1", "normal", "none", "running", "all", "0s", "0s", "ease" };
    size_t n = 0;
    if (list < 0 || list >= CMO_LISTS || cap == 0) return 0;
    for (int i = 0; i < (c->n[list] > 0 ? c->n[list] : 1); ++i) {
        char t[80];
        int k;
        if (c->n[list] == 0) k = snprintf(t, sizeof t, "%s", INITIAL[list]);
        else switch (list) {
            case CMO_NAME:  k = snprintf(t, sizeof t, "%s", c->name[i] == 0 ? "none" : c->name_txt[i]); break;
            case CMO_TPROP: k = snprintf(t, sizeof t, "%s", c->prop_txt[i]); break;
            case CMO_DUR: case CMO_DELAY: case CMO_TDUR: case CMO_TDELAY:
                k = snprintf(t, sizeof t, "%gs", (list == CMO_DUR ? c->dur : list == CMO_DELAY ? c->delay : list == CMO_TDUR ? c->tdur : c->tdelay)[i] / 1000.0);
                break;
            case CMO_EASE: case CMO_TEASE: k = ease_text(list == CMO_EASE ? &c->ease[i] : &c->tease[i], t, sizeof t); break;
            case CMO_ITERS: k = c->iters[i] < 0 ? snprintf(t, sizeof t, "infinite") : snprintf(t, sizeof t, "%g", (double)c->iters[i]); break;
            default: k = snprintf(t, sizeof t, "%s", list == CMO_DIR ? DIRS[c->dir[i] & 3] : list == CMO_FILL ? FILLS[c->fill[i] & 3] : PLAYS[c->paused[i] & 1]); break;
        }
        if (k < 0 || (size_t)k >= sizeof t || n + (size_t)k + 3 > cap) { out[0] = '\0'; return 0; }
        if (i > 0) { out[n++] = ','; out[n++] = ' '; }
        memcpy(out + n, t, (size_t)k + 1);
        n += (size_t)k;
    }
    return n;
}

uint32_t cmo_trans_groups(const cmo_css *c) {
    uint32_t g = 0;
    int np = c->n[CMO_TPROP], nd = c->n[CMO_TDUR];
    if (nd == 0) return 0;
    for (int i = 0; i < (np > 0 ? np : 1); ++i)
        if (c->tdur[i % nd] > 0) g |= np > 0 ? c->tprop[i] : (uint32_t)CMO_ANY;
    return g;
}

int cmo_has_anim(const cmo_css *c) {
    for (int i = 0; i < c->n[CMO_NAME]; ++i) if (c->name[i] != 0) return 1;
    return 0;
}

/* ---- values ---- */

void cmo_take(cmo_vals *d, const cmo_vals *s, uint32_t g) {
    g &= s->mask;
    for (int k = 0; k < 4; ++k)
        if (g >> k & 1u) for (int i = SPAN[k].from; i <= SPAN[k].to; ++i) d->v[i] = s->v[i];
    d->mask |= g;
}

void cmo_mix(cmo_vals *o, const cmo_vals *a, const cmo_vals *b, double p) {
    uint32_t g = a->mask & b->mask;
    for (int k = 0; k < 4; ++k)
        if (g >> k & 1u) for (int i = SPAN[k].from; i <= SPAN[k].to; ++i) o->v[i] = (float)(a->v[i] + (b->v[i] - a->v[i]) * p);
    o->mask |= g;
}

uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g) {
    uint32_t r = 0;
    g &= a->mask & b->mask;
    for (int k = 0; k < 4; ++k)
        if (g >> k & 1u) for (int i = SPAN[k].from; i <= SPAN[k].to; ++i) if (fabsf(a->v[i] - b->v[i]) > 1e-4f) r |= 1u << k;
    return r;
}

void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e) {
    if (!(at >= 0.0 && at <= 1.0)) return;
    uint32_t i = 0;
    while (i < kf->n && kf->stop[i].at < (float)at) ++i;
    if (i == kf->n || kf->stop[i].at != (float)at) {
        if (kf->n >= CMO_STOPS) return;
        memmove(&kf->stop[i + 1], &kf->stop[i], (kf->n - i) * sizeof kf->stop[0]);
        memset(&kf->stop[i], 0, sizeof kf->stop[i]);
        kf->stop[i].at = (float)at;
        ++kf->n;
    }
    cmo_take(&kf->stop[i].vals, v, CMO_G_ALL);
    if (e != NULL) { kf->stop[i].ease = *e; kf->stop[i].has_ease = 1; }
}

/* ---- table ---- */

static int room(void **p, size_t *cap, size_t n, size_t max, size_t size) {
    if (n < *cap) return 1;
    if (n >= max) return 0;
    size_t c = *cap ? *cap * 2 : 16;
    if (c > max) c = max;
    void *g = realloc(*p, c * size);
    if (g == NULL) return 0;
    *p = g;
    *cap = c;
    return 1;
}

const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name) {
    for (size_t i = 0; name != 0 && i < t->nkf; ++i) if (t->kf[i].name == name) return &t->kf[i];
    return NULL;
}

int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const cmo_kf *kfs, size_t nkfs) {
    size_t s = t->nspec;
    while (s > 0 && memcmp(&t->spec[s - 1], c, sizeof *c) != 0) --s;
    if (s > 0) --s;
    else {
        for (int i = 0; i < c->n[CMO_NAME]; ++i) {
            if (c->name[i] == 0 || cmo_table_kf(t, c->name[i]) != NULL) continue;
            for (size_t k = nkfs; k-- > 0;) {
                if (kfs[k].name != c->name[i]) continue;
                if (!room((void **)&t->kf, &t->capkf, t->nkf, CMO_MAX_KF, sizeof *t->kf)) return -1;
                t->kf[t->nkf++] = kfs[k];
                break;
            }
        }
        if (!room((void **)&t->spec, &t->capspec, t->nspec, CMO_MAX_SPECS, sizeof *t->spec)) return -1;
        s = t->nspec++;
        t->spec[s] = *c;
    }
    if (!room((void **)&t->node, &t->capnode, t->nnode, CMO_MAX_NODES, sizeof *t->node)) return -1;
    t->node[t->nnode] = (cmo_node){ .node = node, .spec = (int32_t)s, .base = *base };
    memcpy(t->node[t->nnode++].x, x, sizeof t->node->x);
    return 0;
}

static void *dup_of(const void *p, size_t n, size_t size, int *bad) {
    if (n == 0) return NULL;
    void *g = calloc(n, size);
    if (g == NULL) { *bad = 1; return NULL; }
    memcpy(g, p, n * size);
    return g;
}

int cmo_table_copy(cmo_table *d, const cmo_table *s) {
    int bad = 0;
    cmo_table t = { .nspec = s->nspec, .nkf = s->nkf, .nnode = s->nnode, .capspec = s->nspec, .capkf = s->nkf, .capnode = s->nnode };
    t.spec = dup_of(s->spec, s->nspec, sizeof *t.spec, &bad);
    t.kf = dup_of(s->kf, s->nkf, sizeof *t.kf, &bad);
    t.node = dup_of(s->node, s->nnode, sizeof *t.node, &bad);
    if (bad) { cmo_table_free(&t); return -1; }
    *d = t;
    return 0;
}

void cmo_table_free(cmo_table *t) {
    if (t == NULL) return;
    free(t->spec);
    free(t->kf);
    free(t->node);
    memset(t, 0, sizeof *t);
}

static int ease_ok(const cmo_ease *e) {
    return e->kind <= CMO_E_STEPS && e->jump <= CMO_S_BOTH && isfinite(e->x1) && isfinite(e->x2) && isfinite(e->y1) && isfinite(e->y2) &&
           e->x1 >= 0 && e->x1 <= 1 && e->x2 >= 0 && e->x2 <= 1 && fabsf(e->y1) <= 1e4f && fabsf(e->y2) <= 1e4f;
}

static int vals_ok(const cmo_vals *v) {
    if (v->mask & ~(uint32_t)CMO_G_ALL) return 0;
    for (int i = 0; i < CMO_NV; ++i) if (!(fabsf(v->v[i]) <= 1e7f)) return 0;
    return 1;
}

int cmo_table_ok(const cmo_table *t) {
    if (t->nspec > CMO_MAX_SPECS || t->nkf > CMO_MAX_KF || t->nnode > CMO_MAX_NODES) return 0;
    for (size_t i = 0; i < t->nspec; ++i) {
        const cmo_css *c = &t->spec[i];
        for (int l = 0; l < CMO_LISTS; ++l) if (c->n[l] > (l < CMO_TPROP ? CMO_ANIMS : CMO_TRANS)) return 0;
        for (int k = 0; k < CMO_ANIMS; ++k) if (memchr(c->name_txt[k], '\0', CMO_IDENT) == NULL) return 0;
        for (int k = 0; k < CMO_TRANS; ++k) if (memchr(c->prop_txt[k], '\0', CMO_IDENT) == NULL) return 0;
        for (int k = 0; k < CMO_ANIMS; ++k)
            if (c->dir[k] > 3 || c->fill[k] > 3 || c->paused[k] > 1 || c->dur[k] < 0 || !isfinite(c->iters[k]) || !ease_ok(&c->ease[k])) return 0;
        for (int k = 0; k < CMO_TRANS; ++k)
            if (c->tprop[k] > CMO_ANY || c->tdur[k] < 0 || !ease_ok(&c->tease[k])) return 0;
    }
    for (size_t i = 0; i < t->nkf; ++i) {
        const cmo_kf *k = &t->kf[i];
        if (k->n > CMO_STOPS) return 0;
        for (uint32_t s = 0; s < k->n; ++s)
            if (!(k->stop[s].at >= (s > 0 ? k->stop[s - 1].at : 0.f) && k->stop[s].at <= 1.f) || !ease_ok(&k->stop[s].ease) || !vals_ok(&k->stop[s].vals)) return 0;
    }
    for (size_t i = 0; i < t->nnode; ++i)
        if (t->node[i].node == -1 || t->node[i].spec < 0 || (size_t)t->node[i].spec >= t->nspec || !vals_ok(&t->node[i].base)) return 0;
    return 1;
}
