/* motion (mo_) -- implementation. Contract: include/motion.h, spec/motion.md. */
#include "motion.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { GROUPS = 4, MO_MAX_ITER_EVENTS = 64 };

typedef struct mo_run {         /* one group on its way */
    cmo_vals from, to;
    double   start, dur, share; /* start: after the delay; share: the part of the way a reversal has left */
    cmo_ease ease;
} mo_run;

typedef struct mo_el {
    int32_t  node, spec;
    cmo_vals base, now;
    int32_t  x[CMO_NX];
    double   xend[CMO_NX];      /* when the transition the page was told about ends, 0 = none */
    uint32_t running;           /* groups of run[] in use */
    mo_run   run[GROUPS];
    double   astart[CMO_ANIMS], ahold[CMO_ANIMS];   /* ahold >= 0: paused at that local time */
    uint32_t aname[CMO_ANIMS];
} mo_el;

struct mo_state {
    cmo_table t;
    mo_el    *el;               /* ascending node */
    size_t    n;
};

mo_state *mo_new(void) { return (mo_state *)calloc(1, sizeof(mo_state)); }

void mo_reset(mo_state *s) {
    if (s == NULL) return;
    cmo_table_free(&s->t);
    free(s->el);
    memset(s, 0, sizeof *s);
}

void mo_free(mo_state *s) { mo_reset(s); free(s); }

static int by_node(const void *a, const void *b) {
    int32_t x = ((const mo_el *)a)->node, y = ((const mo_el *)b)->node;
    return (x > y) - (x < y);
}

static mo_el *find(const mo_state *s, int32_t node) {
    size_t lo = 0, hi = s->n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (s->el[m].node < node) lo = m + 1; else hi = m;
    }
    return lo < s->n && s->el[lo].node == node ? &s->el[lo] : NULL;
}

static double progress(const mo_run *r, double now) {
    double t = r->dur > 0 ? (now - r->start) / r->dur : 1.0;
    return t <= 0 ? 0.0 : t >= 1 ? 1.0 : cmo_ease_at(&r->ease, t);
}

/* The transitioned values, then the animations over them (Animations 1 section 3: a later name wins). */
static uint32_t sample(const mo_state *s, const mo_el *e, double now, cmo_vals *out, int *moving) {
    const cmo_css *c = &s->t.spec[e->spec];
    out->mask = 0;
    for (int g = 0; g < GROUPS; ++g) {
        if (!(e->running >> g & 1u) || now >= e->run[g].start + e->run[g].dur) continue;
        cmo_mix(out, &e->run[g].from, &e->run[g].to, progress(&e->run[g], now));
        *moving = 1;
    }
    for (int i = 0; i < c->n[CMO_NAME]; ++i) {
        const cmo_kf *k = cmo_table_kf(&s->t, c->name[i]);
        if (k == NULL || k->n == 0) continue;
        double dur = c->n[CMO_DUR] ? c->dur[i % c->n[CMO_DUR]] : 0, it = c->n[CMO_ITERS] ? c->iters[i % c->n[CMO_ITERS]] : 1;
        int dir = c->n[CMO_DIR] ? c->dir[i % c->n[CMO_DIR]] : 0, fill = c->n[CMO_FILL] ? c->fill[i % c->n[CMO_FILL]] : 0;
        double delay = c->n[CMO_DELAY] ? c->delay[i % c->n[CMO_DELAY]] : 0;
        double t = (e->ahold[i] >= 0 ? e->ahold[i] : now - e->astart[i]) - delay, end = it < 0 ? INFINITY : dur * it;
        if (e->ahold[i] < 0 && t < end) *moving = 1;
        double pos;                          /* iterations done, with the fraction */
        if (t < 0) { if (!(fill & 2)) continue; pos = 0; }
        else if (t >= end) { if (!(fill & 1)) continue; pos = it; }
        else pos = dur > 0 ? t / dur : 0;
        double n = floor(pos), f = pos - n;
        if (t >= end && f == 0 && it > 0) { n -= 1; f = 1; }
        int odd = fmod(n, 2) >= 1;
        if (dir == 1 || (dir == 2 && odd) || (dir == 3 && !odd)) f = 1 - f;
        const cmo_ease *def = c->n[CMO_EASE] ? &c->ease[i % c->n[CMO_EASE]] : NULL;
        static const cmo_ease EASE = { CMO_E_BEZIER, 0, 0, .25f, .1f, .25f, 1.f };
        if (def == NULL) def = &EASE;
        for (int g = 0; g < GROUPS; ++g) {
            const cmo_stop *a = NULL, *b = NULL;
            uint32_t bit = 1u << g;
            for (uint32_t j = 0; j < k->n; ++j) {
                if (!(k->stop[j].vals.mask & bit)) continue;
                if (k->stop[j].at <= f) a = &k->stop[j];
                else { b = &k->stop[j]; break; }
            }
            if (a == NULL && b == NULL) continue;
            double x0 = a ? a->at : 0, x1 = b ? b->at : 1, p = x1 > x0 ? (f - x0) / (x1 - x0) : 1;
            cmo_vals va = { 0 }, vb = { 0 };
            cmo_take(&va, a ? &a->vals : &e->base, bit);     /* a missing end is the element's own value */
            cmo_take(&vb, b ? &b->vals : (a->at >= 1 ? &a->vals : &e->base), bit);
            cmo_mix(out, &va, &vb, cmo_ease_at(a && a->has_ease ? &a->ease : def, p));
        }
    }
    return out->mask;
}

/* The transition longhands for one group: the last item that names it (Transitions 1 section 2). */
static int trans_of(const cmo_css *c, uint32_t bit, double *dur, double *delay, cmo_ease *ease) {
    static const cmo_ease EASE = { CMO_E_BEZIER, 0, 0, .25f, .1f, .25f, 1.f };
    if (c->n[CMO_TDUR] == 0) return 0;
    for (int i = c->n[CMO_TPROP] > 0 ? c->n[CMO_TPROP] : 1; i-- > 0;) {
        if (c->n[CMO_TPROP] > 0 && !(c->tprop[i] & bit)) continue;
        *dur = c->tdur[i % c->n[CMO_TDUR]];
        *delay = c->n[CMO_TDELAY] ? c->tdelay[i % c->n[CMO_TDELAY]] : 0;
        *ease = c->n[CMO_TEASE] ? c->tease[i % c->n[CMO_TEASE]] : EASE;
        return *dur + *delay > 0;
    }
    return 0;
}

static void trans_events(int32_t node, uint32_t bit, double dur, double delay, mo_event_fn fn, void *user) {
    double w = delay > 0 ? delay : 0, el = delay < 0 ? -delay : 0;
    fn(user, node, MO_TRANS_RUN, 0, bit, 0, el);
    fn(user, node, MO_TRANS_START, 0, bit, w, el);
    fn(user, node, MO_TRANS_END, 0, bit, delay + dur, dur);
}

static void transitions(const mo_state *s, const mo_el *o, mo_el *e, double now, mo_event_fn fn, void *user) {
    const cmo_css *c = &s->t.spec[e->spec];
    uint32_t moved = cmo_diff(&o->base, &e->base, CMO_G_ALL);
    for (int g = 0; g < GROUPS; ++g) {
        uint32_t bit = 1u << g;
        const mo_run *r = &o->run[g];
        int live = (o->running & bit) && now < r->start + r->dur;
        if (!(moved & bit)) {
            if (live) { e->run[g] = *r; e->running |= bit; }
            continue;
        }
        if (live && fn != NULL) fn(user, e->node, MO_CANCEL, 0, bit, 0, 0);
        double dur, delay;
        cmo_ease ease;
        if (!trans_of(c, bit, &dur, &delay, &ease)) continue;
        cmo_vals from = { 0 };
        double share = 1;
        if (live) {
            double p = progress(r, now);
            cmo_mix(&from, &r->from, &r->to, p);
            if (cmo_diff(&r->from, &e->base, bit) == 0) {    /* turned back half way: only the way walked */
                share = fabs(p) * r->share + 1 - r->share;
                if (share > 1) share = 1;
                dur *= share;
                if (delay < 0) delay *= share;
            }
        } else cmo_take(&from, &o->base, bit);
        e->run[g] = (mo_run){ .from = from, .start = now + delay, .dur = dur, .share = share, .ease = ease };
        cmo_take(&e->run[g].to, &e->base, bit);
        e->running |= bit;
        if (fn != NULL) trans_events(e->node, bit, dur, delay, fn, user);
    }
    for (int i = 0; fn != NULL && i < CMO_NX; ++i) {      /* shown at once; the page still waits for its events */
        uint32_t bit = (uint32_t)CMO_G_X << i;
        double dur, delay;
        cmo_ease ease;
        e->xend[i] = now < o->xend[i] ? o->xend[i] : 0;
        if (o->x[i] == e->x[i]) continue;
        if (e->xend[i] > 0) fn(user, e->node, MO_CANCEL, 0, bit, 0, 0);
        e->xend[i] = 0;
        if (o->x[i] == CMO_X_NONE || e->x[i] == CMO_X_NONE || !trans_of(c, bit, &dur, &delay, &ease)) continue;
        e->xend[i] = now + delay + dur;
        trans_events(e->node, bit, dur, delay, fn, user);
    }
}

static void anim_events(const cmo_css *c, int i, const mo_el *e, double now, mo_event_fn fn, void *user) {
    double dur = c->n[CMO_DUR] ? c->dur[i % c->n[CMO_DUR]] : 0, it = c->n[CMO_ITERS] ? c->iters[i % c->n[CMO_ITERS]] : 1;
    double delay = c->n[CMO_DELAY] ? c->delay[i % c->n[CMO_DELAY]] : 0, t0 = e->astart[i] + delay - now;
    uint32_t w = e->aname[i];
    if (t0 >= 0) fn(user, e->node, MO_ANIM_START, 1, w, t0, 0);
    if (dur > 0)
        for (int k = 1; k < MO_MAX_ITER_EVENTS && (it < 0 || k < it); ++k)
            if (t0 + dur * k >= 0) fn(user, e->node, MO_ANIM_ITER, 1, w, t0 + dur * k, dur * k);
    if (it >= 0 && t0 + dur * it >= 0) fn(user, e->node, MO_ANIM_END, 1, w, t0 + dur * it, dur * it);
}

static void animations(const mo_state *s, const mo_state *old, const mo_el *o, mo_el *e, double now, mo_event_fn fn, void *user) {
    const cmo_css *c = &s->t.spec[e->spec];
    for (int i = 0; i < CMO_ANIMS; ++i) { e->ahold[i] = -1; e->aname[i] = i < c->n[CMO_NAME] ? c->name[i] : 0; }
    for (int i = 0; o != NULL && fn != NULL && i < CMO_ANIMS; ++i) {
        int kept = 0;
        for (int j = 0; j < CMO_ANIMS; ++j) kept |= o->aname[i] != 0 && e->aname[j] == o->aname[i];
        if (o->aname[i] != 0 && !kept) fn(user, e->node, MO_CANCEL, 1, o->aname[i], 0, 0);
    }
    for (int i = 0; i < c->n[CMO_NAME]; ++i) {
        if (c->name[i] == 0) continue;
        int paused = c->n[CMO_PLAY] ? c->paused[i % c->n[CMO_PLAY]] : 0, j = CMO_ANIMS;
        for (j = 0; o != NULL && j < CMO_ANIMS && o->aname[j] != c->name[i]; ++j) { }
        int known = o != NULL && j < CMO_ANIMS && cmo_table_kf(&old->t, c->name[i]) != NULL;
        if (known) {
            double local = o->ahold[j] >= 0 ? o->ahold[j] : now - o->astart[j];
            e->astart[i] = o->ahold[j] >= 0 ? now - local : o->astart[j];
            if (paused) e->ahold[i] = local;
            if (fn != NULL && paused != (o->ahold[j] >= 0)) {
                fn(user, e->node, MO_CANCEL, 1, c->name[i], 0, 0);
                if (!paused) anim_events(c, i, e, now, fn, user);
            }
        } else {
            e->astart[i] = now;
            if (paused) e->ahold[i] = 0;
            else if (fn != NULL && cmo_table_kf(&s->t, c->name[i]) != NULL) anim_events(c, i, e, now, fn, user);
        }
    }
}

int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user) {
    if (s == NULL) return -1;
    mo_state nw = { 0 };
    if (t != NULL && t->nnode > 0) {
        nw.el = (mo_el *)calloc(t->nnode, sizeof *nw.el);
        if (nw.el == NULL || cmo_table_copy(&nw.t, t) != 0) { free(nw.el); mo_reset(s); return -1; }
        for (size_t i = 0; i < t->nnode; ++i) {
            nw.el[i].node = t->node[i].node;
            nw.el[i].spec = t->node[i].spec;
            nw.el[i].base = t->node[i].base;
            memcpy(nw.el[i].x, t->node[i].x, sizeof nw.el[i].x);
        }
        qsort(nw.el, t->nnode, sizeof *nw.el, by_node);
        for (size_t i = 0; i < t->nnode; ++i)             /* one per element */
            if (nw.n == 0 || nw.el[nw.n - 1].node != nw.el[i].node) nw.el[nw.n++] = nw.el[i];
    }
    for (size_t i = 0; i < nw.n; ++i) {
        const mo_el *o = find(s, nw.el[i].node);
        if (o != NULL) transitions(&nw, o, &nw.el[i], now, fn, user);
        animations(&nw, s, o, &nw.el[i], now, fn, user);
    }
    for (size_t i = 0; fn != NULL && i < s->n; ++i) {     /* gone: what was pending does not happen */
        const mo_el *o = &s->el[i];
        if (find(&nw, o->node) != NULL) continue;
        for (int g = 0; g < GROUPS; ++g)
            if ((o->running >> g & 1u) && now < o->run[g].start + o->run[g].dur) fn(user, o->node, MO_CANCEL, 0, 1u << g, 0, 0);
        for (int k = 0; k < CMO_NX; ++k) if (now < o->xend[k]) fn(user, o->node, MO_CANCEL, 0, (uint32_t)CMO_G_X << k, 0, 0);
        for (int k = 0; k < CMO_ANIMS; ++k) if (o->aname[k] != 0) fn(user, o->node, MO_CANCEL, 1, o->aname[k], 0, 0);
    }
    mo_reset(s);
    *s = nw;
    (void)mo_frame(s, now);
    return 0;
}

int mo_frame(mo_state *s, double now) {
    int moving = 0;
    for (size_t i = 0; s != NULL && i < s->n; ++i) (void)sample(s, &s->el[i], now, &s->el[i].now, &moving);
    return moving;
}

const cmo_vals *mo_get(const mo_state *s, int32_t node) {
    const mo_el *e = s != NULL && s->n > 0 ? find(s, node) : NULL;
    return e != NULL && e->now.mask != 0 ? &e->now : NULL;
}
