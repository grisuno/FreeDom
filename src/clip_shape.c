/* clip_shape -- see include/clip_shape.h and spec/clip_shape.md. */
#include "clip_shape.h"

#include <math.h>
#include <string.h>

#include "css_box.h"
#include "css_length.h"

#define COORD_MAX 1e6   /* px: past it a coordinate is off any page, and Cairo's fixed point would wrap */

static int blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

/* The next token of [*p, e): up to a blank or comma outside parentheses, lowercased. 0 at the end or when
 * it does not fit. */
static int token(const char **p, const char *e, char *out, size_t cap) {
    const char *s = *p;
    size_t n = 0;
    int depth = 0;
    while (s < e && blank(*s)) ++s;
    for (; s < e && (depth > 0 || (!blank(*s) && *s != ',')); ++s) {
        if (*s == '(') ++depth;
        if (*s == ')' && --depth < 0) return 0;
        if (n + 1 >= cap) return 0;
        out[n++] = (*s >= 'A' && *s <= 'Z') ? (char)(*s + 32) : *s;
    }
    out[n] = '\0';
    *p = s;
    return n > 0 && depth == 0;
}

static int length(const char *t, csh_len *out) {
    cl_ctx c = cl_ctx_initial();
    cl_lp v;
    int px, pm;
    if (strchr(t, '(') != NULL) {                        /* calc() over both halves */
        if (!cb_interp_lp(t, 0, 1, &px, &pm)) return 0;
        *out = (csh_len){ px, pm / 1000.0 };
        return 1;
    }
    if (cl_resolve_lp(t, &c, &v) != CL_OK || !isfinite(v.px) || !isfinite(v.pct)) return 0;
    out->px = fmax(-COORD_MAX, fmin(COORD_MAX, v.px));
    out->frac = v.has_pct ? fmax(-COORD_MAX, fmin(COORD_MAX, v.pct / 100.0)) : 0.0;
    return 1;
}

static int radius(const char *t, csh_side *side, csh_len *r) {
    if (strcmp(t, "closest-side") == 0) { *side = CSH_R_CLOSEST; return 1; }
    if (strcmp(t, "farthest-side") == 0) { *side = CSH_R_FARTHEST; return 1; }
    *side = CSH_R_LEN;
    return length(t, r) && r->px >= 0.0 && r->frac >= 0.0;
}

/* One word of a <position>. axis: 0 x, 1 y, 2 either; -1 when it is not one. */
static int place(const char *t, csh_len *out) {
    static const struct { const char *name; double frac; int axis; } KW[] = {
        { "left", 0.0, 0 }, { "right", 1.0, 0 }, { "top", 0.0, 1 }, { "bottom", 1.0, 1 }, { "center", 0.5, 2 },
    };
    for (size_t i = 0; i < sizeof KW / sizeof *KW; ++i)
        if (strcmp(t, KW[i].name) == 0) { *out = (csh_len){ 0.0, KW[i].frac }; return KW[i].axis; }
    return length(t, out) ? 2 : -1;
}

/* `at X Y`, `at X`, or the four-value form (`right 10px bottom 20px`). */
static int position(const char **p, const char *e, csh_shape *s) {
    char t[4][64];
    csh_len v[4];
    int ax[4], n = 0;
    while (n < 4 && token(p, e, t[n], sizeof t[n])) {
        ax[n] = place(t[n], &v[n]);
        if (ax[n] < 0) return 0;
        ++n;
    }
    s->cx = s->cy = (csh_len){ 0.0, 0.5 };
    if (n == 1) {
        if (ax[0] == 1) s->cy = v[0]; else s->cx = v[0];
        return 1;
    }
    if (n == 2) {
        int swapped = ax[0] == 1 || ax[1] == 0;
        if (swapped && (ax[0] == 0 || ax[1] == 1 || (ax[0] == 2 && strcmp(t[0], "center") != 0) ||
                        (ax[1] == 2 && strcmp(t[1], "center") != 0)))
            return 0;
        s->cx = v[swapped];
        s->cy = v[!swapped];
        return 1;
    }
    if (n != 4 || ax[0] > 1 || ax[2] > 1 || ax[0] == ax[2] || ax[1] != 2 || ax[3] != 2) return 0;
    for (int k = 0; k < 4; k += 2) {
        int far = v[k].frac > 0.0;
        csh_len at = far ? (csh_len){ -v[k + 1].px, 1.0 - v[k + 1].frac } : v[k + 1];
        if (ax[k] == 1) s->cy = at; else s->cx = at;
    }
    return 1;
}

static int round_shape(const char *p, const char *e, csh_shape *s) {
    char t[64];
    int n = 0;
    s->kind = CSH_ELLIPSE;
    s->rside[0] = s->rside[1] = CSH_R_CLOSEST;
    s->cx = s->cy = (csh_len){ 0.0, 0.5 };
    while (token(&p, e, t, sizeof t)) {
        if (strcmp(t, "at") == 0) { if (!position(&p, e, s)) return 0; break; }
        if (n == 2 - s->circle || !radius(t, &s->rside[n], &s->r[n])) return 0;
        ++n;
    }
    while (p < e && blank(*p)) ++p;
    return p == e && (s->circle || n != 1);
}

static int polygon(const char *p, const char *e, csh_shape *s) {
    char t[64];
    s->kind = CSH_POLYGON;
    const char *q = p;
    if (token(&q, e, t, sizeof t) && (strcmp(t, "evenodd") == 0 || strcmp(t, "nonzero") == 0)) {
        s->evenodd = t[0] == 'e';
        while (q < e && blank(*q)) ++q;
        if (q == e || *q != ',') return 0;
        p = q + 1;
    }
    for (;;) {
        if (s->n == CSH_MAX_PTS) return 0;
        if (!token(&p, e, t, sizeof t) || !length(t, &s->pt[s->n].x)) return 0;
        if (!token(&p, e, t, sizeof t) || !length(t, &s->pt[s->n].y)) return 0;
        ++s->n;
        while (p < e && blank(*p)) ++p;
        if (p == e) return 1;
        if (*p++ != ',') return 0;
    }
}

/* One to four values spread as `margin` spreads them. */
static int four(const char *p, const char *e, int positive, csh_len out[4]) {
    static const int FROM[5][4] = { { 0 }, { 0, 0, 0, 0 }, { 0, 1, 0, 1 }, { 0, 1, 2, 1 }, { 0, 1, 2, 3 } };
    csh_len v[4];
    char t[64];
    int n = 0;
    while (token(&p, e, t, sizeof t)) {
        if (n == 4 || !length(t, &v[n]) || (positive && (v[n].px < 0.0 || v[n].frac < 0.0))) return 0;
        ++n;
    }
    while (p < e && blank(*p)) ++p;
    if (n == 0 || p != e) return 0;
    for (int k = 0; k < 4; ++k) out[k] = v[FROM[n][k]];
    return 1;
}

static csh_len from_far(csh_len v) { return (csh_len){ -v.px, 1.0 - v.frac }; }

/* The four values of rect() (`auto` is the box's own edge) or xywh(). */
static int four_exact(const char *p, const char *e, int edges, csh_len v[4]) {
    char t[64];
    for (int k = 0; k < 4; ++k) {
        if (!token(&p, e, t, sizeof t)) return 0;
        if (edges && strcmp(t, "auto") == 0) v[k] = (csh_len){ 0.0, (k == 1 || k == 2) ? 1.0 : 0.0 };
        else if (!length(t, &v[k]) || (!edges && k >= 2 && (v[k].px < 0.0 || v[k].frac < 0.0))) return 0;
    }
    while (p < e && blank(*p)) ++p;
    return p == e;
}

/* inset(), rect() and xywh(): a rectangle, then `round` and radii as border-radius writes them. */
static int rectangle(const char *p, const char *e, char kind, csh_shape *s) {
    const char *end = e, *q = p;
    char t[64];
    csh_len v[4];
    s->kind = CSH_INSET;
    for (const char *at = q; token(&q, e, t, sizeof t); at = q) {
        if (strcmp(t, "round") != 0) continue;
        end = at;
        const char *slash = NULL;
        int depth = 0;
        for (const char *c = q; c < e; ++c) {
            if (*c == '(') ++depth;
            if (*c == ')') --depth;
            if (*c != '/' || depth > 0) continue;
            if (slash != NULL) return 0;
            slash = c;
        }
        if (!four(q, slash != NULL ? slash : e, 1, s->round[0])) return 0;
        if (slash == NULL) memcpy(s->round[1], s->round[0], sizeof s->round[1]);
        else if (!four(slash + 1, e, 1, s->round[1])) return 0;
        break;
    }
    if (kind == 'i' ? !four(p, end, 0, v) : !four_exact(p, end, kind == 'r', v)) return 0;
    if (kind == 'x') {
        s->box[0] = v[0];
        s->box[1] = v[1];
        s->box[2] = (csh_len){ v[0].px + v[2].px, v[0].frac + v[2].frac };
        s->box[3] = (csh_len){ v[1].px + v[3].px, v[1].frac + v[3].frac };
        return 1;
    }
    s->box[0] = v[3];
    s->box[1] = v[0];
    s->box[2] = kind == 'i' ? from_far(v[1]) : v[1];
    s->box[3] = kind == 'i' ? from_far(v[2]) : v[2];
    return 1;
}

int csh_parse(const char *text, csh_shape *out) {
    memset(out, 0, sizeof *out);
    if (text == NULL) return 0;
    while (blank(*text)) ++text;
    size_t n = strlen(text);
    if (n == 0 || n >= CSH_TEXT_MAX) return 0;
    const char *open = memchr(text, '(', n), *e = open;
    if (open == NULL) return 0;
    int depth = 0;
    for (; *e != '\0'; ++e) {
        if (*e == '(') ++depth;
        if (*e == ')' && --depth == 0) break;
    }
    if (*e != ')') return 0;
    char name[16];
    const char *p = text;
    size_t nl = (size_t)(open - text);
    if (nl >= sizeof name || !token(&p, open, name, sizeof name) || p != open) return 0;
    int ok = 0;
    if (strcmp(name, "polygon") == 0) ok = polygon(open + 1, e, out);
    else if (strcmp(name, "ellipse") == 0) ok = round_shape(open + 1, e, out);
    else if (strcmp(name, "circle") == 0) { out->circle = 1; ok = round_shape(open + 1, e, out); }
    else if (strcmp(name, "inset") == 0 || strcmp(name, "rect") == 0 || strcmp(name, "xywh") == 0)
        ok = rectangle(open + 1, e, name[0], out);
    if (!ok) out->kind = CSH_NONE;
    return ok;
}

static double used(csh_len v, double basis) { return fmax(-COORD_MAX, fmin(COORD_MAX, v.px + v.frac * basis)); }

static double side(csh_side s, double at, double size) {
    double a = fabs(at), b = fabs(size - at);
    return s == CSH_R_CLOSEST ? fmin(a, b) : fmax(a, b);
}

void csh_resolve(const csh_shape *s, double w, double h, csh_path *out) {
    memset(out, 0, sizeof *out);
    out->kind = s->kind;
    if (s->kind == CSH_POLYGON) {
        out->evenodd = s->evenodd;
        out->n = s->n;
        for (int i = 0; i < s->n; ++i) { out->x[i] = used(s->pt[i].x, w); out->y[i] = used(s->pt[i].y, h); }
        return;
    }
    if (s->kind == CSH_INSET) {
        double fit = 1.0;
        for (int k = 0; k < 2; ++k) {
            out->x[k] = used(s->box[2 * k], w);
            out->y[k] = used(s->box[2 * k + 1], h);
        }
        double bw = out->x[1] - out->x[0], bh = out->y[1] - out->y[0];
        for (int k = 0; k < 4; ++k) {
            out->round[0][k] = used(s->round[0][k], w);
            out->round[1][k] = used(s->round[1][k], h);
        }
        const double *rx = out->round[0], *ry = out->round[1];
        const double sum[4] = { rx[0] + rx[1], ry[1] + ry[2], rx[2] + rx[3], ry[3] + ry[0] };
        for (int k = 0; k < 4; ++k) {                     /* corners that overlap shrink together */
            double side_len = (k & 1) ? bh : bw;
            if (sum[k] > side_len && sum[k] > 0.0) fit = fmin(fit, fmax(side_len, 0.0) / sum[k]);
        }
        for (int k = 0; k < 4; ++k) { out->round[0][k] *= fit; out->round[1][k] *= fit; }
        return;
    }
    if (s->kind != CSH_ELLIPSE) return;
    out->cx = used(s->cx, w);
    out->cy = used(s->cy, h);
    double sx = side(s->rside[0], out->cx, w), sy = side(s->rside[!s->circle], out->cy, h);
    if (s->circle) {
        out->rx = s->rside[0] == CSH_R_LEN ? used(s->r[0], sqrt((w * w + h * h) / 2.0))
                : s->rside[0] == CSH_R_CLOSEST ? fmin(sx, sy) : fmax(sx, sy);
        out->ry = out->rx;
    } else {
        out->rx = s->rside[0] == CSH_R_LEN ? used(s->r[0], w) : sx;
        out->ry = s->rside[1] == CSH_R_LEN ? used(s->r[1], h) : sy;
    }
}

int csh_holds(const csh_path *p, double x, double y) {
    if (p->kind == CSH_ELLIPSE) {
        if (!(p->rx > 0.0) || !(p->ry > 0.0)) return 0;
        double dx = (x - p->cx) / p->rx, dy = (y - p->cy) / p->ry;
        return dx * dx + dy * dy <= 1.0;
    }
    if (p->kind == CSH_INSET) {
        if (!(x >= p->x[0] && x < p->x[1] && y >= p->y[0] && y < p->y[1])) return 0;
        for (int k = 0; k < 4; ++k) {
            double rx = p->round[0][k], ry = p->round[1][k];
            if (!(rx > 0.0) || !(ry > 0.0)) continue;
            double dx = (k == 0 || k == 3) ? p->x[0] + rx - x : x - (p->x[1] - rx);
            double dy = k < 2 ? p->y[0] + ry - y : y - (p->y[1] - ry);
            if (dx > 0.0 && dy > 0.0 && (dx / rx) * (dx / rx) + (dy / ry) * (dy / ry) > 1.0) return 0;
        }
        return 1;
    }
    int wind = 0, cross = 0;
    for (int i = 0, j = p->n - 1; i < p->n; j = i++) {
        int up = p->y[j] <= y && p->y[i] > y, down = p->y[i] <= y && p->y[j] > y;
        if (!up && !down) continue;
        double at = p->x[j] + (y - p->y[j]) / (p->y[i] - p->y[j]) * (p->x[i] - p->x[j]);
        if (at > x) { wind += up ? 1 : -1; ++cross; }
    }
    return p->evenodd ? (cross & 1) : wind != 0;
}

int csh_text_holds(const char *text, double w, double h, double x, double y) {
    csh_shape s;
    csh_path p;
    if (text == NULL || text[0] == '\0' || !csh_parse(text, &s)) return 1;
    csh_resolve(&s, w, h, &p);
    return csh_holds(&p, x, y);
}
