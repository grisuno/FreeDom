/*
 * wa_param -- AudioParam automation (spec/web_audio.md; Web Audio 1.6): the value at a time is what
 * the events before it say, or the way to the ramp that ends after it.
 */
#include "web_audio_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

void wa_param_init(wa_param *p, double v, double lo, double hi) {
    memset(p, 0, sizeof *p);
    p->used = 1;
    p->value = v;
    p->lo = lo;
    p->hi = hi;
}

void wa_param_free(wa_param *p) {
    for (size_t i = 0; i < p->n; ++i) free(p->ev[i].curve);
    free(p->ev);
    memset(p, 0, sizeof *p);
}

static double clamp(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }

static double end_time(const wa_ev *e) { return e->type == WAU_EV_CURVE ? e->t + e->x : e->t; }

/* What event e holds at t >= e->t, once e->v0 is known. */
static double held(const wa_ev *e, double t) {
    if (e->type == WAU_EV_TARGET) {
        if (!(e->x > 0.0)) return e->v;
        return e->v + (e->v0 - e->v) * wad_exp(-(t - e->t) / e->x);
    }
    if (e->type == WAU_EV_CURVE) {
        if (t >= e->t + e->x || e->n < 2) return e->curve[e->n - 1];
        double at = (double)(e->n - 1) / e->x * (t - e->t), k = floor(at);
        if (k < 0.0) return e->curve[0];
        size_t i = (size_t)k;
        if (i + 1 >= e->n) return e->curve[e->n - 1];
        return e->curve[i] + ((double)e->curve[i + 1] - e->curve[i]) * (at - k);
    }
    return e->v;
}

/* The value at t with event i in force (-1: before the first). */
static double at_event(wa_param *p, long i, double t) {
    double base = i >= 0 ? held(&p->ev[i], t) : p->value;
    if ((size_t)(i + 1) >= p->n) return base;
    const wa_ev *nx = &p->ev[i + 1];
    if (nx->type != WAU_EV_LINEAR && nx->type != WAU_EV_EXP) return base;
    if (i < 0) return base;
    double t0 = end_time(&p->ev[i]);
    if (t <= t0) return base;
    double v0 = held(&p->ev[i], t0), v1 = nx->v, span = nx->t - t0;
    if (!(span > 0.0)) return v1;
    double k = (t - t0) / span;
    if (nx->type == WAU_EV_LINEAR) return v0 + (v1 - v0) * k;
    if (v0 == 0.0 || v0 * v1 <= 0.0) return v0;
    double r = wad_pow(v1 / v0, k);
    return v0 * r;
}

/* Moves to the last event at or before t, fixing the start value of each target on the way. */
static long advance(wa_param *p, long i, double t) {
    while ((size_t)(i + 1) < p->n && p->ev[i + 1].t <= t) {
        wa_ev *e = &p->ev[i + 1];
        if (!e->v0_ok) { e->v0 = at_event(p, i, e->t); e->v0_ok = 1; }
        ++i;
    }
    return i;
}

/* Drops the events before i: the one in force says it all. */
static void prune(wa_param *p, long i) {
    if (i <= 0) return;
    for (long k = 0; k < i; ++k) free(p->ev[k].curve);
    p->n -= (size_t)i;
    memmove(p->ev, p->ev + i, p->n * sizeof *p->ev);
}

void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat) {
    wa_param *p = &nd->p[pi];
    double t0 = (double)c->frame / c->rate;
    *flat = 1;
    if (p->n == 0 && p->nin == 0) {
        float v = (float)clamp(p->value, p->lo, p->hi);
        for (int i = 0; i < Q; ++i) out[i] = v;
        return;
    }
    if (p->n > 0) {
        long e = advance(p, -1, t0);
        double last = p->value;
        if (p->krate || (p->n == 1 && e == 0 && p->ev[0].type == WAU_EV_SET)) {
            last = at_event(p, e, t0);
            for (int i = 0; i < Q; ++i) out[i] = (float)last;
        } else {
            *flat = 0;
            for (int i = 0; i < Q; ++i) {
                double t = (double)(c->frame + (uint64_t)i) / c->rate;
                e = advance(p, e, t);
                last = at_event(p, e, t);
                out[i] = (float)last;
            }
        }
        prune(p, e);
        if (e >= 0) p->value = last;
    } else {
        for (int i = 0; i < Q; ++i) out[i] = (float)p->value;
    }
    if (p->nin > 0) {
        wa_bus in = { 0, 0, 1, NULL };
        if (wa_bus_size(&in, 1) == 0) {
            for (size_t k = 0; k < nd->nc; ++k) {
                const wa_conn *cn = &nd->c[k];
                const wa_node *s = cn->param == pi ? wa_get(c, cn->src) : NULL;
                if (s == NULL || s->done != c->quantum || s->out.silent) continue;
                if (s->kind == WAU_SPLITTER) {
                    if (cn->out < s->out.ch) wa_mix(&in, s->out.d + cn->out * Q, 1, 0);
                } else wa_mix(&in, s->out.d, s->out.ch, 0);
            }
            if (!in.silent) {
                *flat = p->krate && *flat;
                for (int i = 0; i < Q; ++i) out[i] += p->krate ? in.d[0] : in.d[i];
            }
        }
        free(in.d);
    }
    float lo = (float)p->lo, hi = (float)p->hi;
    for (int i = 0; i < Q; ++i) {
        if (!(out[i] >= lo)) out[i] = isnan(out[i]) ? (float)clamp(0.0, p->lo, p->hi) : lo;
        else if (out[i] > hi) out[i] = hi;
    }
}

static wa_param *param_of(const wau_ctx *c, int id, int p) {
    wa_node *nd = wa_get(c, id);
    return nd != NULL && p >= 0 && p < WAU_MAX_PARAMS && nd->p[p].used ? &nd->p[p] : NULL;
}

/* over: a hold may end a curve that is still running. */
static int insert(wa_param *p, wa_ev e, int over) {
    if (p->n >= WAU_MAX_EVENTS) return -1;
    size_t i = p->n;
    while (i > 0 && p->ev[i - 1].t > e.t) --i;
    for (size_t k = 0; !over && k < p->n; ++k) {
        const wa_ev *o = &p->ev[k];
        if (o->type == WAU_EV_CURVE && e.t > o->t && e.t < o->t + o->x) return -1;
        if (e.type == WAU_EV_CURVE && ((o->t > e.t && o->t < e.t + e.x) || (o->type == WAU_EV_CURVE && o->t == e.t))) return -1;
    }
    /* The same kind at the same time replaces. */
    if (i > 0 && p->ev[i - 1].t == e.t && p->ev[i - 1].type == e.type) {
        free(p->ev[i - 1].curve);
        p->ev[i - 1] = e;
        return 0;
    }
    if (p->n == p->cap) {
        size_t cap = p->cap ? p->cap * 2 : 8;
        wa_ev *n = (wa_ev *)realloc(p->ev, cap * sizeof *n);
        if (n == NULL) return -1;
        p->ev = n;
        p->cap = cap;
    }
    memmove(p->ev + i + 1, p->ev + i, (p->n - i) * sizeof *p->ev);
    p->ev[i] = e;
    p->n++;
    return 0;
}

int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const float *curve, size_t n) {
    wa_param *p = param_of(c, id, pi);
    if (p == NULL || (int)ev < 0 || ev > WAU_EV_CURVE || !isfinite(v) || !isfinite(t) || !isfinite(x) || t < 0.0 || x < 0.0) return -1;
    if (fabs(v) > 3.4028234663852886e38 || (ev == WAU_EV_EXP && v == 0.0)) return -1;
    double now = wau_time(c);
    if (t < now) t = now;
    wa_ev e = { .type = (int)ev, .v = v, .t = t, .x = x };
    if (ev == WAU_EV_CURVE) {
        if (curve == NULL || n < 2 || n > WAU_MAX_SAMPLES / 64 || !(x > 0.0)) return -1;
        for (size_t i = 0; i < n; ++i) if (!isfinite(curve[i])) return -1;
        e.curve = (float *)calloc(n, sizeof *e.curve);
        if (e.curve == NULL) return -1;
        memcpy(e.curve, curve, n * sizeof *curve);
        e.n = n;
    }
    if ((ev == WAU_EV_LINEAR || ev == WAU_EV_EXP) && (p->n == 0 || p->ev[0].t > t)) {
        wa_ev from = { .type = WAU_EV_SET, .v = p->value, .t = now };
        if (insert(p, from, 0) != 0) return -1;
    }
    if (insert(p, e, 0) != 0) { free(e.curve); return -1; }
    return 0;
}

int wau_param_set(wau_ctx *c, int id, int pi, double v) {
    wa_param *p = param_of(c, id, pi);
    if (p == NULL || !isfinite(v) || fabs(v) > 3.4028234663852886e38) return -1;
    if (p->n > 0 && wau_param_event(c, id, pi, WAU_EV_SET, v, wau_time(c), 0.0, NULL, 0) != 0) return -1;
    p->value = v;
    return 0;
}

double wau_param_get(const wau_ctx *c, int id, int pi) {
    const wa_param *p = param_of(c, id, pi);
    return p != NULL ? p->value : 0.0;
}

int wau_param_krate(wau_ctx *c, int id, int pi, int on) {
    wa_param *p = param_of(c, id, pi);
    if (p == NULL) return -1;
    p->krate = on != 0;
    return 0;
}

int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold) {
    wa_param *p = param_of(c, id, pi);
    if (p == NULL || !isfinite(t) || t < 0.0) return -1;
    double now = wau_time(c), v = 0.0;
    if (t < now) t = now;
    int have = 0;
    if (hold && p->n > 0) {
        long e = advance(p, -1, t);
        v = at_event(p, e, t);
        have = e >= 0;
        for (size_t i = 0; i < p->n; ++i) if (p->ev[i].t > now) p->ev[i].v0_ok = 0;   /* events may still land before it */
    }
    size_t k = 0;
    while (k < p->n && p->ev[k].t < t && !(!hold && p->ev[k].type == WAU_EV_CURVE && p->ev[k].t + p->ev[k].x > t)) ++k;
    int ramp = k < p->n && (p->ev[k].type == WAU_EV_LINEAR || p->ev[k].type == WAU_EV_EXP) ? p->ev[k].type : WAU_EV_SET;
    for (size_t i = k; i < p->n; ++i) free(p->ev[i].curve);
    p->n = k;
    if (!hold || !have) return 0;
    /* The way there stays as it was; from t on, the value it had. */
    if (k > 0 && ramp != WAU_EV_SET && !(ramp == WAU_EV_EXP && v == 0.0))
        return insert(p, (wa_ev){ .type = ramp, .v = v, .t = t }, 1);
    return insert(p, (wa_ev){ .type = WAU_EV_SET, .v = v, .t = t }, 1);
}
