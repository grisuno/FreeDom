/*
 * web_audio -- the graph: nodes, connections, sources and the render loop (spec/web_audio.md).
 * See include/web_audio.h.
 */
#include "web_audio_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define WA_MAX_DEPTH 512            /* nodes in a row; deeper is silence */

wa_node *wa_get(const wau_ctx *c, int id) {
    return c != NULL && id > 0 && (size_t)id <= c->nv && c->v[id - 1].used ? &c->v[id - 1] : NULL;
}

double wau_time(const wau_ctx *c) { return c != NULL ? (double)c->frame / c->rate : 0.0; }

/* ---- samples ---- */

wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate) {
    if (ch < 1 || ch > WAU_MAX_CH || n == 0 || n > WAU_MAX_SAMPLES || (size_t)ch * n > WAU_MAX_SAMPLES - c->samples) return NULL;
    wa_buf *b = (wa_buf *)calloc(1, sizeof *b);
    if (b == NULL) return NULL;
    b->d = (float *)calloc((size_t)ch * n, sizeof *b->d);
    if (b->d == NULL) { free(b); return NULL; }
    b->refs = 1;
    b->ch = ch;
    b->n = n;
    b->rate = rate;
    c->samples += (size_t)ch * n;
    return b;
}

void wa_buf_drop(wau_ctx *c, wa_buf *b) {
    if (b == NULL || --b->refs > 0) return;
    c->samples -= (size_t)b->ch * b->n;
    free(b->d);
    free(b);
}

int wa_bus_size(wa_bus *b, int ch) {
    if (ch > b->cap) {
        float *d = (float *)realloc(b->d, (size_t)ch * Q * sizeof *d);
        if (d == NULL) return -1;
        b->d = d;
        b->cap = ch;
    }
    b->ch = ch;
    b->silent = 1;
    if (ch > 0) memset(b->d, 0, (size_t)ch * Q * sizeof *b->d);
    return 0;
}

static void add(float *d, const float *s, float k) { for (int i = 0; i < Q; ++i) d[i] += s[i] * k; }

/* Adds sch planes to dst with the up- and down-mixing of Web Audio 4.2. */
void wa_mix(wa_bus *dst, const float *src, int sch, int discrete) {
    float *d = dst->d;
    int dch = dst->ch;
    const float H = 0.70710678f;
    dst->silent = 0;
    if (!discrete && sch != dch) {
        if (sch == 1 && (dch == 2 || dch == 4)) { add(d, src, 1); add(d + Q, src, 1); return; }
        if (sch == 1 && dch == 6) { add(d + 2 * Q, src, 1); return; }
        if (sch == 2 && dch == 1) { add(d, src, 0.5f); add(d, src + Q, 0.5f); return; }
        if (sch == 4 && dch == 1) { for (int k = 0; k < 4; ++k) add(d, src + k * Q, 0.25f); return; }
        if (sch == 4 && dch == 2) { for (int k = 0; k < 4; ++k) add(d + (k & 1) * Q, src + k * Q, 0.5f); return; }
        if (sch == 4 && dch == 6) { add(d, src, 1); add(d + Q, src + Q, 1); add(d + 4 * Q, src + 2 * Q, 1); add(d + 5 * Q, src + 3 * Q, 1); return; }
        if (sch == 6 && dch == 1) {
            add(d, src, H); add(d, src + Q, H); add(d, src + 2 * Q, 1); add(d, src + 4 * Q, 0.5f); add(d, src + 5 * Q, 0.5f);
            return;
        }
        if (sch == 6 && (dch == 2 || dch == 4)) {
            float s = dch == 2 ? H : 0.0f;
            for (int k = 0; k < 2; ++k) {
                add(d + k * Q, src + k * Q, 1);
                add(d + k * Q, src + 2 * Q, H);
                if (dch == 2) add(d + k * Q, src + (4 + k) * Q, s);
                else add(d + (2 + k) * Q, src + (4 + k) * Q, 1);
            }
            return;
        }
    }
    for (int k = 0; k < sch && k < dch; ++k) add(d + k * Q, src + k * Q, 1);
}

/* ---- life of a node ---- */

static void node_free(wau_ctx *c, wa_node *nd) {
    for (int i = 0; i < WAU_MAX_PARAMS; ++i) wa_param_free(&nd->p[i]);
    wa_buf_drop(c, nd->buf);
    c->nconn -= nd->nc;
    free(nd->c);
    free(nd->out.d);
    free(nd->mix.d);
    free(nd->ring);
    free(nd->fx);
    free(nd->iir);
    wa_conv_free(nd->cv);
    c->samples -= nd->charge;
    memset(nd, 0, sizeof *nd);
}

wau_ctx *wau_new(double rate, int ch) {
    if (!(rate >= WAU_MIN_RATE && rate <= WAU_MAX_RATE) || ch < 1 || ch > WAU_MAX_CH) return NULL;
    wau_ctx *c = (wau_ctx *)calloc(1, sizeof *c);
    if (c == NULL) return NULL;
    c->rate = rate;
    c->pv = (float *)calloc((size_t)(WA_MAX_DEPTH + 1) * WAU_MAX_PARAMS * Q, sizeof *c->pv);
    if (c->pv == NULL || wau_node(c, WAU_DESTINATION, ch, 0.0) != 1) { wau_free(c); return NULL; }
    return c;
}

void wau_free(wau_ctx *c) {
    if (c == NULL) return;
    for (size_t i = 0; i < c->nv; ++i) if (c->v[i].used) node_free(c, &c->v[i]);
    for (int i = 0; i < 3; ++i) free(c->wave[i]);
    for (int i = 0; i < 16; ++i) free(c->tw[i]);
    free(c->pv);
    free(c->v);
    free(c);
}

static void node_params(const wau_ctx *c, wa_node *nd, double x) {
    const double M = 3.4028234663852886e38, NY = c->rate / 2.0;
    wa_param *p = nd->p;
    switch (nd->kind) {
    case WAU_DESTINATION: {
        static const double L[9] = { 0, 0, 0, 0, 0, -1, 0, 1, 0 };
        for (int i = 0; i < 9; ++i) wa_param_init(&p[i], L[i], -M, M);
        break;
    }
    case WAU_GAIN:   wa_param_init(&p[0], 1, -M, M); break;
    case WAU_OSC:    wa_param_init(&p[0], 440, -NY, NY); wa_param_init(&p[1], 0, -153600, 153600); break;
    case WAU_BUFFER_SRC:
        wa_param_init(&p[0], 1, -M, M); wa_param_init(&p[1], 0, -M, M);
        p[0].krate = p[1].krate = 1;
        break;
    case WAU_CONST:  wa_param_init(&p[0], 1, -M, M); break;
    case WAU_BIQUAD:
        wa_param_init(&p[0], 350, 0, NY); wa_param_init(&p[1], 0, -153600, 153600);
        wa_param_init(&p[2], 1, -M, M); wa_param_init(&p[3], 0, -M, 1541);
        break;
    case WAU_DELAY:  wa_param_init(&p[0], 0, 0, x); break;
    case WAU_PAN:    wa_param_init(&p[0], 0, -1, 1); break;
    case WAU_COMPRESSOR:
        wa_param_init(&p[0], -24, -100, 0); wa_param_init(&p[1], 30, 0, 40); wa_param_init(&p[2], 12, 1, 20);
        wa_param_init(&p[3], 0.003, 0, 1); wa_param_init(&p[4], 0.25, 0, 1);
        for (int i = 0; i < 5; ++i) p[i].krate = 1;
        break;
    case WAU_PANNER:
        for (int i = 0; i < 6; ++i) wa_param_init(&p[i], i == 3 ? 1 : 0, -M, M);
        break;
    default: break;
    }
}

int wau_node(wau_ctx *c, wau_kind k, int n, double x) {
    if (c == NULL || (int)k < 0 || k >= WAU_KIND_END || !isfinite(x) || (k == WAU_DESTINATION && c->nv > 0)) return 0;
    if ((k == WAU_SPLITTER || k == WAU_MERGER || k == WAU_DESTINATION) && (n < 1 || n > WAU_MAX_CH)) return 0;
    if (k == WAU_SCRIPT && (n < 256 || n > 16384 || (n & (n - 1)) != 0)) return 0;
    if (k == WAU_DELAY && (!(x > 0.0) || x >= WAU_MAX_DELAY_S)) return 0;
    size_t i = 0;
    while (i < c->nv && c->v[i].used) ++i;
    if (i >= WAU_MAX_NODES) return 0;
    if (i == c->cap) {
        size_t cap = c->cap ? c->cap * 2 : 32;
        wa_node *v = (wa_node *)realloc(c->v, cap * sizeof *v);
        if (v == NULL) return 0;
        c->v = v;
        c->cap = cap;
    }
    if (i == c->nv) c->nv++;
    wa_node *nd = &c->v[i];
    memset(nd, 0, sizeof *nd);
    nd->used = 1;
    nd->kind = (int)k;
    nd->n = n;
    nd->done = c->quantum;
    nd->ch_count = k == WAU_DESTINATION || k == WAU_SPLITTER ? n : k == WAU_MERGER ? 1 : 2;
    nd->ch_mode = k == WAU_DESTINATION || k == WAU_SPLITTER || k == WAU_MERGER || k == WAU_SCRIPT ? 2
                : k == WAU_PAN || k == WAU_PANNER || k == WAU_COMPRESSOR || k == WAU_CONVOLVER ? 1 : 0;
    nd->discrete = k == WAU_SPLITTER;
    nd->when = nd->stop = INFINITY;
    nd->dur = -1.0;
    nd->key[WAU_K_FFT] = 2048;
    nd->key[WAU_K_SMOOTH] = 0.8;
    nd->key[WAU_K_MIN_DB] = -100;
    nd->key[WAU_K_MAX_DB] = -30;
    nd->key[WAU_K_NORMALIZE] = 1;
    nd->key[WAU_K_DIST_MODEL] = 1;
    nd->key[WAU_K_REF_DIST] = 1;
    nd->key[WAU_K_MAX_DIST] = 10000;
    nd->key[WAU_K_ROLLOFF] = 1;
    nd->key[WAU_K_CONE_IN] = nd->key[WAU_K_CONE_OUT] = 360;
    node_params(c, nd, x);
    if (wa_nodes_init(c, nd, x) != 0) { node_free(c, nd); return 0; }
    return (int)i + 1;
}

/* ---- connections ---- */

static int outputs(const wa_node *nd) { return nd->kind == WAU_SPLITTER ? nd->n : nd->kind == WAU_DESTINATION ? 0 : 1; }
static int inputs(const wa_node *nd) {
    if (nd->kind == WAU_OSC || nd->kind == WAU_BUFFER_SRC || nd->kind == WAU_CONST) return 0;
    return nd->kind == WAU_MERGER ? nd->n : 1;
}

static int link_nodes(wau_ctx *c, wa_conn k, int dst) {
    wa_node *s = wa_get(c, k.src), *d = wa_get(c, dst);
    if (s == NULL || d == NULL || k.out < 0 || k.out >= outputs(s)) return -1;
    if (k.param < 0 ? (k.in < 0 || k.in >= inputs(d)) : (k.param >= WAU_MAX_PARAMS || !d->p[k.param].used)) return -1;
    for (size_t i = 0; i < d->nc; ++i)
        if (d->c[i].src == k.src && d->c[i].out == k.out && d->c[i].in == k.in && d->c[i].param == k.param) return 0;
    if (c->nconn >= WAU_MAX_CONNS) return -1;
    if (d->nc == d->ccap) {
        size_t cap = d->ccap ? d->ccap * 2 : 4;
        wa_conn *n = (wa_conn *)realloc(d->c, cap * sizeof *n);
        if (n == NULL) return -1;
        d->c = n;
        d->ccap = cap;
    }
    d->c[d->nc++] = k;
    c->nconn++;
    if (k.param >= 0) d->p[k.param].nin++;
    d->quiet = 0;
    return 0;
}

int wau_connect(wau_ctx *c, int src, int out, int dst, int in) {
    return link_nodes(c, (wa_conn){ src, out, in, -1 }, dst);
}
int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param) {
    return param < 0 ? -1 : link_nodes(c, (wa_conn){ src, out, 0, param }, dst);
}

int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param) {
    if (wa_get(c, src) == NULL || (dst != 0 && wa_get(c, dst) == NULL)) return -1;
    int gone = 0;
    for (size_t i = dst != 0 ? (size_t)dst - 1 : 0; i < (dst != 0 ? (size_t)dst : c->nv); ++i) {
        wa_node *d = &c->v[i];
        size_t keep = 0;
        for (size_t k = 0; k < d->nc; ++k) {
            const wa_conn *q = &d->c[k];
            int hit = q->src == src && (out < 0 || q->out == out) && (in < 0 || q->in == in)
                      && (param == -2 || (param < 0 ? q->param < 0 : q->param == param));
            if (!hit) { d->c[keep++] = *q; continue; }
            if (q->param >= 0) d->p[q->param].nin--;
            c->nconn--;
            ++gone;
        }
        d->nc = keep;
    }
    return gone;
}

/* ---- settings ---- */

int wau_set(wau_ctx *c, int id, wau_key k, double v) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || (int)k < 0 || k >= WAU_K_END || !isfinite(v)) return -1;
    int iv = fabs(v) < 1e9 ? (int)v : -1;
    switch (k) {
    case WAU_K_TYPE:
        if (iv < 0 || iv > (nd->kind == WAU_OSC ? 4 : nd->kind == WAU_BIQUAD ? 7 : -1) || (nd->kind == WAU_OSC && iv == 4)) return -1;
        nd->type = iv;
        return 0;
    case WAU_K_CH_COUNT: if (iv < 1 || iv > WAU_MAX_CH) return -1; nd->ch_count = iv; return 0;
    case WAU_K_CH_MODE:  if (iv < 0 || iv > 2) return -1; nd->ch_mode = iv; return 0;
    case WAU_K_DISCRETE: nd->discrete = iv != 0; return 0;
    case WAU_K_ORPHAN:   nd->orphan = iv != 0 && nd->kind != WAU_DESTINATION; nd->quiet = 0; return 0;
    case WAU_K_FFT:
        if (nd->kind != WAU_ANALYSER || iv < 32 || iv > WA_FFT || (iv & (iv - 1)) != 0) return -1;
        wa_analyser_size(nd);
        break;
    case WAU_K_SMOOTH: if (v < 0.0 || v > 1.0) return -1; break;
    case WAU_K_DIST_MODEL: if (iv < 0 || iv > 2) return -1; break;
    default: break;
    }
    nd->key[k] = v;
    return 0;
}

int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL) return -1;
    if (nd->kind != WAU_BUFFER_SRC && nd->kind != WAU_CONVOLVER && nd->kind != WAU_SHAPER && nd->kind != WAU_OSC)
        return -1;
    wa_buf *b = NULL;
    if (ch > 0) {
        if (plane == NULL || !(rate > 0.0) || !isfinite(rate)) return -1;
        if (nd->kind == WAU_OSC && ch != 2) return -1;
        if (nd->kind == WAU_CONVOLVER && ch != 1 && ch != 2 && ch != 4) return -1;
        b = wa_buf_new(c, ch, n, rate);
        if (b == NULL) return -1;
        for (int k = 0; k < ch; ++k)
            for (size_t i = 0; i < n; ++i) b->d[(size_t)k * n + i] = isfinite(plane[k][i]) ? plane[k][i] : 0.0f;
    } else if (nd->kind == WAU_OSC) return -1;
    wa_buf *old = nd->buf;
    nd->buf = b;
    int ok = 1;
    if (b != NULL && nd->kind == WAU_OSC) ok = wa_wave_ready(c, nd) == 0;
    if (nd->kind == WAU_CONVOLVER) ok = wa_ir_ready(c, nd) == 0;
    if (!ok) { nd->buf = old; wa_buf_drop(c, b); return -1; }
    if (nd->kind == WAU_OSC) nd->type = 4;
    wa_buf_drop(c, old);
    return 0;
}

float *wa_hold(wau_ctx *c, wa_node *nd, size_t n) {
    if (n == 0 || n > WAU_MAX_SAMPLES - c->samples) return NULL;
    float *f = (float *)calloc(n, sizeof *f);
    if (f == NULL) return NULL;
    c->samples += n;
    nd->charge += n;
    return f;
}

const float *wa_twiddle(wau_ctx *c, size_t n) {
    int k = 0;
    while (((size_t)1 << k) < n) ++k;
    if (k < 1 || k > 15) return NULL;
    if (c->tw[k] == NULL) {
        c->tw[k] = (float *)calloc(n, sizeof(float));
        if (c->tw[k] != NULL) wad_twiddle(c->tw[k], n);
    }
    return c->tw[k];
}

int wau_share(wau_ctx *c, int dst, int src) {
    wa_node *d = wa_get(c, dst), *s = wa_get(c, src);
    if (d == NULL || s == NULL || d->kind != WAU_BUFFER_SRC || s->kind != WAU_BUFFER_SRC || s->buf == NULL) return -1;
    if (d == s) return 0;
    s->buf->refs++;
    wa_buf_drop(c, d->buf);
    d->buf = s->buf;
    return 0;
}

/* ---- sources ---- */

int wau_start(wau_ctx *c, int id, double when, double offset, double duration) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || inputs(nd) != 0 || nd->started || !isfinite(when) || !isfinite(offset) || !isfinite(duration)
        || when < 0.0 || offset < 0.0) return -1;
    nd->started = 1;
    nd->when = when > wau_time(c) ? when : wau_time(c);
    nd->offset = offset;
    nd->dur = duration;
    return 0;
}

int wau_stop(wau_ctx *c, int id, double when) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || !nd->started || !isfinite(when) || when < 0.0) return -1;
    if (!nd->finished) nd->stop = when;
    return 0;
}

int wau_ended(wau_ctx *c) {
    for (size_t i = 0; c != NULL && i < c->nv; ++i)
        if (c->v[i].used && c->v[i].finished && !c->v[i].told) { c->v[i].told = 1; return (int)i + 1; }
    return 0;
}

static float sample_at(const float *d, size_t n, double pos, double lo, double hi, int loop) {
    double k = floor(pos), f = pos - k;
    size_t i = (size_t)k;
    if (i >= n) return 0.0f;
    if (f < 1e-9) return d[i];
    size_t j = i + 1;
    if (loop && (double)j >= hi) j = (size_t)lo;
    float b = j < n ? d[j] : 0.0f;
    return (float)(d[i] + (b - (double)d[i]) * f);
}

static void render_buffer(wau_ctx *c, wa_node *nd, const float *pv) {
    const wa_buf *b = nd->buf;
    if (b == NULL) { nd->finished |= (double)c->frame / c->rate >= nd->when; return; }
    if (wa_bus_size(&nd->out, b->ch) != 0) return;
    double cents = pv[Q], rate = pv[0] * (cents != 0.0 ? wad_exp2(cents / 1200.0) : 1.0);
    if (!isfinite(rate)) rate = 0.0;
    double step = rate * b->rate / c->rate, len = (double)b->n;
    double lo = nd->key[WAU_K_LOOP_START] * b->rate, hi = nd->key[WAU_K_LOOP_END] * b->rate;
    int loop = nd->key[WAU_K_LOOP] != 0.0;
    if (!(lo >= 0.0 && hi > 0.0 && lo < hi) || lo >= len) { lo = 0.0; hi = len; }
    if (hi > len) hi = len;
    lo = floor(lo + 0.5); hi = floor(hi + 0.5);
    if (hi <= lo) { lo = 0.0; hi = len; }
    for (int i = 0; i < Q && !nd->finished; ++i) {
        double t = (double)(c->frame + (uint64_t)i) / c->rate;
        if (t < nd->when - 0.5e-9) continue;
        if (t >= nd->stop - 0.5e-9 || (nd->dur >= 0.0 && nd->played >= nd->dur * b->rate - 1e-6)) { nd->finished = 1; break; }
        if (!nd->playing) {
            nd->playing = 1;
            double off = nd->offset * b->rate;
            if (loop && off >= hi) off = lo;
            nd->pos = fmin(off, len) + fmax(0.0, t - nd->when) * c->rate * step;
            if (fabs(nd->pos - floor(nd->pos + 0.5)) < 1e-4) nd->pos = floor(nd->pos + 0.5);
        }
        if (loop) {
            if (!nd->looped && nd->pos >= lo && nd->pos < hi) nd->looped = 1;
            if (nd->looped || nd->pos >= hi || nd->pos < 0.0) {
                double span = hi - lo, r = nd->pos - lo;
                r -= span * floor(r / span);
                nd->pos = lo + (r < span ? r : 0.0);
                nd->looped = 1;
            }
        } else if (nd->pos >= len || nd->pos < 0.0) { nd->finished = 1; break; }
        for (int k = 0; k < b->ch; ++k) nd->out.d[k * Q + i] = sample_at(b->d + (size_t)k * b->n, b->n, nd->pos, lo, hi, loop);
        nd->out.silent = 0;
        nd->pos += step;
        nd->played += fabs(step);
    }
}

static void render_source(wau_ctx *c, wa_node *nd, const float *pv) {
    if (wa_bus_size(&nd->out, 1) != 0 || !nd->started || nd->finished) return;
    if (nd->kind == WAU_BUFFER_SRC) { render_buffer(c, nd, pv); return; }
    int a = Q, b = Q;
    for (int i = 0; i < Q; ++i) {
        double t = (double)(c->frame + (uint64_t)i) / c->rate;
        if (a == Q && t >= nd->when - 0.5e-9) a = i;
        if (t >= nd->stop - 0.5e-9) { b = i; nd->finished = 1; break; }
    }
    if (a >= b) return;
    nd->out.silent = 0;
    if (nd->kind == WAU_CONST) memcpy(nd->out.d + a, pv + a, (size_t)(b - a) * sizeof *pv);
    else wa_osc(c, nd, pv, pv + Q, a, b);
}

/* ---- render ---- */

static void run_node(wau_ctx *c, wa_node *nd);

static void pull(wau_ctx *c, wa_node *nd, int params) {
    for (size_t k = 0; k < nd->nc; ++k) {
        if ((nd->c[k].param >= 0) != params) continue;
        wa_node *s = wa_get(c, nd->c[k].src);
        if (s != NULL) run_node(c, s);
    }
}

/* Planes one connection brings; NULL when it is silent. */
static const float *brought(const wau_ctx *c, const wa_conn *k, int *ch) {
    const wa_node *s = wa_get(c, k->src);
    if (s == NULL || s->done != c->quantum || s->out.silent || s->out.ch == 0) return NULL;
    if (s->kind == WAU_SPLITTER) {
        *ch = 1;
        return k->out < s->out.ch ? s->out.d + k->out * Q : NULL;
    }
    *ch = s->out.ch;
    return s->out.d;
}

static int sum_input(wau_ctx *c, wa_node *nd, int in, wa_bus *to) {
    int ch = 1, sch = 0;
    for (size_t k = 0; k < nd->nc; ++k)
        if (nd->c[k].param < 0 && nd->c[k].in == in && brought(c, &nd->c[k], &sch) != NULL && sch > ch) ch = sch;
    if (nd->ch_mode == 2) ch = nd->ch_count;
    else if (nd->ch_mode == 1 && ch > nd->ch_count) ch = nd->ch_count;
    if (wa_bus_size(to, ch) != 0) return -1;
    for (size_t k = 0; k < nd->nc; ++k) {
        if (nd->c[k].param >= 0 || nd->c[k].in != in) continue;
        const float *s = brought(c, &nd->c[k], &sch);
        if (s != NULL) wa_mix(to, s, sch, nd->discrete);
    }
    return 0;
}

static void run_merger(wau_ctx *c, wa_node *nd) {
    if (wa_bus_size(&nd->out, nd->n) != 0) return;
    for (int in = 0; in < nd->n; ++in) {
        if (sum_input(c, nd, in, &nd->mix) != 0 || nd->mix.silent) continue;
        memcpy(nd->out.d + in * Q, nd->mix.d, Q * sizeof(float));
        nd->out.silent = 0;
    }
}

static void run_node(wau_ctx *c, wa_node *nd) {
    if (nd->done == c->quantum) return;
    if (nd->busy) {                              /* a cycle: only a delay may close one */
        if (nd->kind == WAU_DELAY && nd->busy == 1) {
            nd->busy = 2;
            float *pv = c->pv + (size_t)c->depth * WAU_MAX_PARAMS * Q;
            if (c->depth < WA_MAX_DEPTH) { int flat; wa_param_run(c, nd, 0, pv, &flat); wa_delay_read(c, nd, pv, 1); }
            nd->done = c->quantum;
        }
        return;
    }
    if (c->depth >= WA_MAX_DEPTH - 1) { nd->done = c->quantum; nd->out.silent = 1; return; }
    c->depth++;
    nd->busy = 1;
    pull(c, nd, 1);
    pull(c, nd, 0);
    float *pv = c->pv + (size_t)c->depth * WAU_MAX_PARAMS * Q;
    int in_cycle = nd->busy == 2;
    nd->flat = 0;
    for (int i = 0; i < WAU_MAX_PARAMS && !in_cycle; ++i) {
        int flat = 0;
        if (nd->p[i].used) wa_param_run(c, nd, i, pv + i * Q, &flat);
        if (flat) nd->flat |= 1u << i;
    }
    if (inputs(nd) == 0) render_source(c, nd, pv);
    else if (nd->kind == WAU_MERGER) run_merger(c, nd);
    else if (sum_input(c, nd, 0, &nd->mix) == 0) {
        if (nd->kind == WAU_DELAY) {
            wa_delay_write(c, nd);
            if (!in_cycle) wa_delay_read(c, nd, pv, 0);
        } else wa_transform(c, nd, pv);
    } else nd->out.silent = 1;
    nd->busy = 0;
    nd->done = c->quantum;
    c->depth--;
}

/* Frees what the page can no longer name, once it is heard no more. */
static void sweep(wau_ctx *c) {
    for (size_t i = 0; i < c->nv; ++i) {
        wa_node *nd = &c->v[i];
        if (!nd->used || !nd->orphan) continue;
        if (inputs(nd) == 0) { if (nd->started && !(nd->finished && nd->told)) continue; }
        else {
            int fed = 0;
            for (size_t k = 0; k < nd->nc && !fed; ++k) fed = nd->c[k].param < 0;
            nd->quiet = !fed && nd->out.silent ? nd->quiet + 1 : 0;
            size_t tail = nd->ring_n / Q + nd->parts + 2;
            if ((size_t)nd->quiet <= tail) continue;
        }
        (void)wau_disconnect(c, (int)i + 1, -1, 0, -1, -2);
        node_free(c, nd);
    }
}

int wau_render(wau_ctx *c, float *const *out, size_t quanta) {
    if (c == NULL) return -1;
    for (size_t q = 0; q < quanta; ++q) {
        c->quantum++;
        c->depth = 0;
        run_node(c, &c->v[0]);
        for (size_t i = 1; i < c->nv; ++i) if (c->v[i].used) run_node(c, &c->v[i]);
        const wa_bus *b = &c->v[0].out;
        for (int k = 0; out != NULL && k < c->v[0].n; ++k) {
            float *d = out[k] + q * Q;
            if (b->silent || k >= b->ch) memset(d, 0, Q * sizeof *d);
            else memcpy(d, b->d + k * Q, Q * sizeof *d);
        }
        c->frame += Q;
        sweep(c);
    }
    return 0;
}
