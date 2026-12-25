/*
 * wa_nodes -- the nodes that make or change sound, one quantum at a time (spec/web_audio.md).
 */
#include "web_audio_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define LOG2_10 3.32192809488736234787
#define ANALYSER_BINS (WA_FFT / 2)
#define IIR_MAX 20

static double db_to_gain(double db) { return wad_exp2(db / 20.0 * LOG2_10); }
static double gain_to_db(double g) { return g > 0.0 ? 20.0 / LOG2_10 * wad_log2(g) : -1000.0; }

int wa_nodes_init(wau_ctx *c, wa_node *nd, double x) {
    switch (nd->kind) {
    case WAU_DELAY:
        nd->ring_n = ((size_t)ceil(x * c->rate) / Q + 3) * Q;
        nd->ring_ch = 1;
        nd->ring = wa_hold(c, nd, nd->ring_n);
        return nd->ring != NULL ? 0 : -1;
    case WAU_ANALYSER:
        nd->ring = wa_hold(c, nd, WA_FFT);
        nd->fx = wa_hold(c, nd, ANALYSER_BINS);
        return nd->ring != NULL && nd->fx != NULL ? 0 : -1;
    case WAU_COMPRESSOR:
        nd->ring_n = (size_t)(0.006 * c->rate) + 1;
        nd->env = 1.0;
        nd->ring = wa_hold(c, nd, 2 * nd->ring_n);
        return nd->ring != NULL ? 0 : -1;
    case WAU_SCRIPT:
        nd->ring = wa_hold(c, nd, 4 * (size_t)nd->n);
        return nd->ring != NULL ? 0 : -1;
    default: return 0;
    }
}

/* ---- oscillator ---- */

/* The tables of a waveform: band b holds the partials below WA_WAVE / 2 >> b. */
static int build_wave(wau_ctx *c, float *t, const float *cosine, const float *sine, size_t n, int kind, int normalize) {
    const float *tw = wa_twiddle(c, WA_WAVE);
    float *im = (float *)calloc(WA_WAVE, sizeof *im);
    if (tw == NULL || im == NULL) { free(im); return -1; }
    double k = 1.0;
    for (int b = 0; b < WA_BANDS; ++b) {
        float *re = t + b * WA_WAVE;
        size_t top = (size_t)(WA_WAVE / 2) >> b;
        memset(re, 0, WA_WAVE * sizeof *re);
        memset(im, 0, WA_WAVE * sizeof *im);
        for (size_t i = 1; i <= top && i < WA_WAVE / 2; ++i) {
            double a = 0.0, s = 0.0, np = (double)i * WAD_PI;
            if (cosine != NULL) { if (i >= n) break; a = cosine[i]; s = sine[i]; }
            else if (kind == 1) s = i & 1 ? 4.0 / np : 0.0;
            else if (kind == 2) s = (i & 1 ? 2.0 : -2.0) / np;
            else s = i & 1 ? ((i & 2) ? -8.0 : 8.0) / (np * np) : 0.0;
            re[i] = re[WA_WAVE - i] = (float)(a / 2.0);
            im[i] = (float)(-s / 2.0);
            im[WA_WAVE - i] = (float)(s / 2.0);
        }
        wad_fft(re, im, WA_WAVE, tw, 1);
        if (b == 0 && normalize) {
            float m = 0.0f;
            for (int i = 0; i < WA_WAVE; ++i) m = fmaxf(m, fabsf(re[i]));
            if (m > 0.0f) k = 1.0 / m;
        }
        for (int i = 0; i < WA_WAVE; ++i) re[i] = (float)(re[i] * k);
    }
    free(im);
    return 0;
}

int wa_wave_ready(wau_ctx *c, wa_node *nd) {
    const wa_buf *b = nd->buf;
    if (nd->fx == NULL) nd->fx = wa_hold(c, nd, (size_t)WA_BANDS * WA_WAVE);
    if (nd->fx == NULL) return -1;
    return build_wave(c, nd->fx, b->d, b->d + b->n, b->n, 0, nd->key[WAU_K_NORMALIZE] != 0.0);
}

static const float *wave_of(wau_ctx *c, const wa_node *nd) {
    if (nd->type == 4) return nd->fx;
    float **w = &c->wave[nd->type - 1];
    if (*w == NULL) {
        *w = (float *)calloc((size_t)WA_BANDS * WA_WAVE, sizeof **w);
        if (*w != NULL && build_wave(c, *w, NULL, NULL, 0, nd->type, 1) != 0) { free(*w); *w = NULL; }
    }
    return *w;
}

void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b) {
    const float *t = nd->type != 0 ? wave_of(c, nd) : NULL;
    if (nd->type != 0 && t == NULL) return;
    double ny = c->rate / 2.0, last_c = 0.0, mul = 1.0;
    if (!nd->playing) {
        nd->playing = 1;
        nd->pos = fmax(0.0, (double)(c->frame + (uint64_t)a) - nd->when * c->rate) * hz[a] / c->rate;
        nd->pos -= floor(nd->pos);
    }
    for (int i = a; i < b; ++i) {
        if (cents[i] != last_c) { last_c = cents[i]; mul = last_c != 0.0 ? wad_exp2(last_c / 1200.0) : 1.0; }
        double f = hz[i] * mul, af = fabs(f);
        float v = 0.0f;
        if (af < ny) {
            if (t == NULL) v = (float)wad_sin(2.0 * WAD_PI * nd->pos);
            else {
                int band = 0;
                while (band < WA_BANDS - 1 && (double)((WA_WAVE / 2) >> band) * af > ny) ++band;
                double p = nd->pos * WA_WAVE, k = floor(p);
                size_t j = (size_t)k & (WA_WAVE - 1);
                const float *w = t + band * WA_WAVE;
                v = (float)(w[j] + ((double)w[(j + 1) & (WA_WAVE - 1)] - w[j]) * (p - k));
            }
        }
        nd->out.d[i] = v;
        nd->pos += f / c->rate;
        nd->pos -= floor(nd->pos);
    }
}

/* ---- delay ---- */

static int widen(wau_ctx *c, wa_node *nd, int ch) {
    float *n = wa_hold(c, nd, (size_t)ch * nd->ring_n);
    if (n == NULL) return -1;
    size_t had = (size_t)nd->ring_ch * nd->ring_n;
    memcpy(n, nd->ring, had * sizeof *n);
    if (nd->ring_ch == 1 && ch == 2) memcpy(n + nd->ring_n, nd->ring, nd->ring_n * sizeof *n);
    free(nd->ring);
    c->samples -= had;
    nd->charge -= had;
    nd->ring = n;
    nd->ring_ch = ch;
    return 0;
}

void wa_delay_write(wau_ctx *c, wa_node *nd) {
    if (nd->mix.ch > nd->ring_ch) (void)widen(c, nd, nd->mix.ch);
    wa_bus b = { 0, 0, 1, NULL };
    if (wa_bus_size(&b, nd->ring_ch) == 0) {
        if (!nd->mix.silent) wa_mix(&b, nd->mix.d, nd->mix.ch, 0);
        for (int k = 0; k < b.ch; ++k) memcpy(nd->ring + (size_t)k * nd->ring_n + nd->ring_at, b.d + k * Q, Q * sizeof(float));
    }
    free(b.d);
    nd->env = nd->mix.silent ? nd->env + 1 : 0;          /* quanta since anything came in */
    nd->ring_at = (nd->ring_at + Q) % nd->ring_n;
}

/* in_cycle: this quantum's input is not written yet, so the shortest delay is a quantum. */
void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle) {
    if (wa_bus_size(&nd->out, nd->ring_ch) != 0) return;
    if (nd->env > (double)(nd->ring_n / Q)) return;
    size_t n = nd->ring_n, start = in_cycle ? nd->ring_at : (nd->ring_at + n - Q) % n;
    nd->out.silent = 0;
    for (int i = 0; i < Q; ++i) {
        double d = pv[i] * c->rate;
        if (in_cycle && d < Q) d = Q;
        if (d > (double)(n - 2 * Q)) d = (double)(n - 2 * Q);
        if (!(d > 0.0)) d = 0.0;
        double k = floor(d + 0.5);                          /* a whole delay asked for as a float stays whole */
        if (fabs(d - k) < 1e-3) d = k;
        k = floor(d);
        float f = (float)(d - k);
        size_t a = (start + (size_t)i + n - (size_t)k) % n, b = (a + n - 1) % n;
        for (int ch = 0; ch < nd->ring_ch; ++ch) {
            const float *r = nd->ring + (size_t)ch * n;
            nd->out.d[ch * Q + i] = f == 0.0f ? r[a] : r[a] + (r[b] - r[a]) * f;
        }
    }
}

/* ---- filters ---- */

static int is_flat(const wa_node *nd, unsigned mask) { return (nd->flat & mask) == mask; }

static void coeffs(const wau_ctx *c, const wa_node *nd, const float *pv, int i, double k[5]) {
    double f = pv[i], cents = pv[Q + i];
    if (cents != 0.0) f *= wad_exp2(cents / 1200.0);
    wad_biquad(nd->type, f / (c->rate / 2.0), pv[2 * Q + i], pv[3 * Q + i], k);
}

static double settle(double v) { return !isfinite(v) || fabs(v) < 1e-30 ? 0.0 : v; }

static void run_biquad(wau_ctx *c, wa_node *nd, const float *pv) {
    double tail = 0.0, k[Q][5];
    for (int ch = 0; ch < WAU_MAX_CH && nd->mix.silent; ++ch) tail += fabs(nd->st[ch][0]) + fabs(nd->st[ch][1]);
    if (nd->mix.silent && tail < 1e-9) { memset(nd->st, 0, sizeof nd->st); (void)wa_bus_size(&nd->out, nd->mix.ch); return; }
    if (nd->mix.silent && nd->ring_ch > nd->mix.ch && wa_bus_size(&nd->mix, nd->ring_ch) != 0) return;   /* the tail keeps its channels */
    nd->ring_ch = nd->mix.ch;
    if (wa_bus_size(&nd->out, nd->mix.ch) != 0) return;
    int flat = is_flat(nd, 15u);
    for (int i = 0; i < (flat ? 1 : Q); ++i) coeffs(c, nd, pv, i, k[i]);
    for (int ch = 0; ch < nd->mix.ch; ++ch) {
        const float *x = nd->mix.d + ch * Q;
        float *y = nd->out.d + ch * Q;
        double a = nd->st[ch][0], b = nd->st[ch][1];
        for (int i = 0; i < Q; ++i) {
            const double *q = k[flat ? 0 : i];
            double v = q[0] * x[i] + a;
            a = q[1] * x[i] - q[3] * v + b;
            b = q[2] * x[i] - q[4] * v;
            y[i] = (float)v;
        }
        nd->st[ch][0] = settle(a);
        nd->st[ch][1] = settle(b);
    }
    nd->out.silent = 0;
}

int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || nd->kind != WAU_IIR || nd->iir != NULL || ff == NULL || fb == NULL || nff < 1 || nfb < 1
        || nff > IIR_MAX || nfb > IIR_MAX || fb[0] == 0.0) return -1;
    double *d = (double *)calloc((2 + WAU_MAX_CH) * IIR_MAX, sizeof *d);
    if (d == NULL) return -1;
    for (int i = 0; i < nff; ++i) d[i] = ff[i] / fb[0];
    for (int i = 0; i < nfb; ++i) d[IIR_MAX + i] = fb[i] / fb[0];
    for (int i = 0; i < 2 * IIR_MAX; ++i) if (!isfinite(d[i])) { free(d); return -1; }
    nd->iir = d;
    return 0;
}

static void run_iir(wa_node *nd) {
    if (nd->mix.silent && nd->ring_ch > nd->mix.ch && wa_bus_size(&nd->mix, nd->ring_ch) != 0) return;
    if (wa_bus_size(&nd->out, nd->mix.ch) != 0 || nd->iir == NULL) return;
    double tail = 0.0;
    for (int i = 0; i < WAU_MAX_CH * IIR_MAX && nd->mix.silent; ++i) tail += fabs(nd->iir[2 * IIR_MAX + i]);
    if (nd->mix.silent && tail < 1e-9) { nd->ring_ch = 0; return; }
    nd->ring_ch = nd->mix.ch;
    const double *b = nd->iir, *a = b + IIR_MAX;
    for (int ch = 0; ch < nd->mix.ch; ++ch) {
        double *s = nd->iir + (2 + ch) * IIR_MAX;
        for (int i = 0; i < Q; ++i) {
            double x = nd->mix.d[ch * Q + i], y = b[0] * x + s[0];
            for (int k = 1; k < IIR_MAX; ++k) s[k - 1] = b[k] * x - a[k] * y + (k + 1 < IIR_MAX ? s[k] : 0.0);
            nd->out.d[ch * Q + i] = (float)y;
        }
        for (int k = 0; k < IIR_MAX; ++k) s[k] = settle(s[k]);
    }
    nd->out.silent = 0;
}

int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n) {
    const wa_node *nd = wa_get(c, id);
    if (nd == NULL || (nd->kind != WAU_BIQUAD && nd->kind != WAU_IIR) || hz == NULL || mag == NULL || phase == NULL) return -1;
    double b[IIR_MAX] = { 0 }, a[IIR_MAX] = { 1.0 }, ny = c->rate / 2.0;
    int m = IIR_MAX;
    if (nd->kind == WAU_IIR) {
        if (nd->iir == NULL) return -1;
        memcpy(b, nd->iir, sizeof b);
        memcpy(a, nd->iir + IIR_MAX, sizeof a);
    } else {
        double k[5];
        wad_biquad(nd->type, nd->p[0].value * wad_exp2(nd->p[1].value / 1200.0) / ny, nd->p[2].value, nd->p[3].value, k);
        b[0] = k[0]; b[1] = k[1]; b[2] = k[2]; a[1] = k[3]; a[2] = k[4];
        m = 3;
    }
    for (size_t i = 0; i < n; ++i) {
        double f = hz[i] / ny;
        if (!(f >= 0.0 && f <= 1.0)) { mag[i] = phase[i] = NAN; continue; }
        double nr = 0, ni = 0, dr = 0, di = 0;
        for (int k = 0; k < m; ++k) {
            double cs = wad_cos(WAD_PI * f * k), sn = -wad_sin(WAD_PI * f * k);
            nr += b[k] * cs; ni += b[k] * sn; dr += a[k] * cs; di += a[k] * sn;
        }
        double d = dr * dr + di * di;
        if (!(d > 0.0)) d = 1e-300;
        double re = (nr * dr + ni * di) / d, im = (ni * dr - nr * di) / d;
        mag[i] = (float)sqrt(re * re + im * im);
        phase[i] = (float)wad_atan2(im, re);
    }
    return 0;
}

/* ---- panning ---- */

/* Equal-power gains of x in 0..1, over a mono or stereo input (Web Audio 5.2). */
static void pan_sample(const wa_bus *in, float *l, float *r, int i, double pan, int stereo) {
    double x = !stereo ? (pan + 1.0) / 2.0 : pan <= 0.0 ? pan + 1.0 : pan;
    double gl = wad_cos(x * WAD_PI / 2.0), gr = wad_sin(x * WAD_PI / 2.0);
    float a = in->d[i], b = stereo ? in->d[Q + i] : a;
    if (!stereo) { l[i] = (float)(a * gl); r[i] = (float)(a * gr); }
    else if (pan <= 0.0) { l[i] = (float)(a + b * gl); r[i] = (float)(b * gr); }
    else { l[i] = (float)(a * gl); r[i] = (float)(a * gr + b); }
}

static void run_pan(wa_node *nd, const float *pan) {
    if (wa_bus_size(&nd->out, 2) != 0 || nd->mix.silent) return;
    nd->out.silent = 0;
    for (int i = 0; i < Q; ++i) pan_sample(&nd->mix, nd->out.d, nd->out.d + Q, i, pan[i], nd->mix.ch > 1);
}

typedef struct v3 { double x, y, z; } v3;
static v3 cross(v3 a, v3 b) { return (v3){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static double dot(v3 a, v3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static v3 unit(v3 a) {
    double m = sqrt(dot(a, a));
    return m > 0.0 && isfinite(m) ? (v3){ a.x / m, a.y / m, a.z / m } : (v3){ 0, 0, 0 };
}

static double azimuth(v3 rel, v3 fwd, v3 up) {
    v3 s = unit(rel), right = unit(cross(fwd, up)), f = unit(fwd), u = cross(right, f);
    if (dot(s, s) == 0.0 || dot(right, right) == 0.0) return 0.0;
    double h = dot(s, u);
    v3 p = unit((v3){ s.x - u.x * h, s.y - u.y * h, s.z - u.z * h });
    if (dot(p, p) == 0.0) return 0.0;
    double az = wad_atan2(dot(p, f), dot(p, right)) * 180.0 / WAD_PI;   /* 0 right, 90 ahead */
    az = 90.0 - az;
    if (az > 180.0) az -= 360.0;
    if (az < -90.0) az = -180.0 - az;
    if (az > 90.0) az = 180.0 - az;
    return az;
}

static double distance_gain(const wa_node *nd, double d) {
    double ref = nd->key[WAU_K_REF_DIST], max = nd->key[WAU_K_MAX_DIST], k = nd->key[WAU_K_ROLLOFF];
    int model = (int)nd->key[WAU_K_DIST_MODEL];
    if (model == 0) {
        double lo = fmin(ref, max), hi = fmax(ref, max), r = fmin(fmax(k, 0.0), 1.0);
        return lo == hi ? 1.0 - r : 1.0 - r * (fmax(lo, fmin(d, hi)) - lo) / (hi - lo);
    }
    if (ref <= 0.0) return 0.0;
    d = fmax(d, ref);
    return model == 1 ? ref / (ref + k * (d - ref)) : wad_pow(d / ref, -k);
}

static double cone_gain(const wa_node *nd, v3 orient, v3 to) {
    double in = fabs(nd->key[WAU_K_CONE_IN]) / 2.0, out = fabs(nd->key[WAU_K_CONE_OUT]) / 2.0, g = nd->key[WAU_K_CONE_GAIN];
    v3 o = unit(orient), t = unit(to);
    if (dot(o, o) == 0.0 || (in >= 180.0 && out >= 180.0)) return 1.0;
    double cs = dot(o, t), a = wad_atan2(sqrt(fmax(0.0, 1.0 - cs * cs)), cs) * 180.0 / WAD_PI;
    if (a <= in) return 1.0;
    if (a >= out) return g;
    double x = (a - in) / (out - in);
    return 1.0 - x + g * x;
}

static void run_panner(wau_ctx *c, wa_node *nd, const float *pv) {
    if (wa_bus_size(&nd->out, 2) != 0) return;
    const wa_param *l = c->v[0].p;
    #define P(i) pv[(i) * Q + Q - 1]
    v3 src = { P(0), P(1), P(2) }, dir = { P(3), P(4), P(5) };
    #undef P
    v3 ear = { l[0].value, l[1].value, l[2].value }, fwd = { l[3].value, l[4].value, l[5].value }, up = { l[6].value, l[7].value, l[8].value };
    v3 rel = { src.x - ear.x, src.y - ear.y, src.z - ear.z };
    double pan = azimuth(rel, fwd, up) / 90.0;
    double g = distance_gain(nd, sqrt(dot(rel, rel))) * cone_gain(nd, dir, (v3){ -rel.x, -rel.y, -rel.z });
    if (!isfinite(g)) g = 0.0;
    if (!nd->primed) { nd->st[0][0] = pan; nd->st[0][1] = g; nd->primed = 1; }
    double p0 = nd->st[0][0], g0 = nd->st[0][1];
    nd->st[0][0] = pan;
    nd->st[0][1] = g;
    if (nd->mix.silent) return;
    nd->out.silent = 0;
    for (int i = 0; i < Q; ++i) {
        double k = (double)(i + 1) / Q;
        float gi = (float)(g0 + (g - g0) * k);
        pan_sample(&nd->mix, nd->out.d, nd->out.d + Q, i, p0 + (pan - p0) * k, nd->mix.ch > 1);
        nd->out.d[i] *= gi;
        nd->out.d[Q + i] *= gi;
    }
}

/* ---- compressor ---- */

/* Output level for an input level, both in dB: straight, a knee, then the ratio. */
static double curve_db(double x, double thr, double knee, double ratio) {
    if (x <= thr) return x;
    if (x >= thr + knee) return thr + knee / 2.0 * (1.0 + 1.0 / ratio) + (x - thr - knee) / ratio;
    double o = x - thr;
    return x + (1.0 / ratio - 1.0) * o * o / (2.0 * knee);
}

static void run_compressor(wau_ctx *c, wa_node *nd, const float *pv) {
    if (wa_bus_size(&nd->out, 2) != 0) return;
    if (nd->mix.silent && (size_t)nd->primed > nd->ring_n / Q + 1) { nd->env = 1.0; nd->red = 0.0; return; }
    nd->primed = nd->mix.silent ? nd->primed + 1 : 0;
    double thr = pv[0], knee = pv[Q], ratio = pv[2 * Q];
    double up = 1.0 - wad_exp(-1.0 / (fmax(pv[3 * Q], 0.0001) * c->rate)), down = 1.0 - wad_exp(-1.0 / (fmax(pv[4 * Q], 0.0001) * c->rate));
    double makeup = wad_pow(1.0 / db_to_gain(curve_db(0.0, thr, knee, ratio)), 0.6);
    nd->out.silent = 0;
    for (int i = 0; i < Q; ++i) {
        float a = nd->mix.d[i], b = nd->mix.ch > 1 ? nd->mix.d[Q + i] : a;
        double lv = fmax(fabs((double)a), fabs((double)b)), want = 1.0;
        if (lv > 0.0001) {
            double x = gain_to_db(lv);
            if (x > thr) want = db_to_gain(curve_db(x, thr, knee, ratio) - x);
        }
        nd->env = settle(nd->env + (want - nd->env) * (want < nd->env ? up : down));
        float *r = nd->ring + 2 * nd->ring_at;
        float g = (float)(nd->env * makeup);
        nd->out.d[i] = r[0] * g;
        nd->out.d[Q + i] = r[1] * g;
        r[0] = a; r[1] = b;
        nd->ring_at = (nd->ring_at + 1) % nd->ring_n;
    }
    nd->red = gain_to_db(nd->env);
}

double wau_reduction(const wau_ctx *c, int id) {
    const wa_node *nd = wa_get(c, id);
    return nd != NULL && nd->kind == WAU_COMPRESSOR ? nd->red : 0.0;
}

/* ---- analyser ---- */

void wa_analyser_size(wa_node *nd) {
    memset(nd->fx, 0, ANALYSER_BINS * sizeof *nd->fx);
    nd->fx_q = 0;
}

static void run_analyser(wa_node *nd) {
    wa_bus m = { 0, 0, 1, NULL };
    if (wa_bus_size(&m, 1) == 0) {
        if (!nd->mix.silent) wa_mix(&m, nd->mix.d, nd->mix.ch, 0);
        memcpy(nd->ring + nd->ring_at, m.d, Q * sizeof(float));
        nd->ring_at = (nd->ring_at + Q) % WA_FFT;
    }
    free(m.d);
}

static int refresh_spectrum(wau_ctx *c, wa_node *nd) {
    size_t n = (size_t)nd->key[WAU_K_FFT];
    if (nd->fx_q == c->quantum + 1) return 0;            /* one block, one smoothing */
    const float *tw = wa_twiddle(c, n);
    float *re = (float *)calloc(2 * n, sizeof *re), *im = re != NULL ? re + n : NULL;
    if (tw == NULL || re == NULL) { free(re); return -1; }
    for (size_t i = 0; i < n; ++i) {
        double x = (double)i / (double)n, w = 0.42 - 0.5 * wad_cos(2.0 * WAD_PI * x) + 0.08 * wad_cos(4.0 * WAD_PI * x);
        float s = nd->ring[(nd->ring_at + WA_FFT - n + i) % WA_FFT];
        re[i] = isfinite(s) ? (float)(s * w) : 0.0f;
    }
    wad_fft(re, im, n, tw, 0);
    double k = nd->key[WAU_K_SMOOTH];
    for (size_t i = 0; i < n / 2; ++i) {
        double m = sqrt((double)re[i] * re[i] + (double)im[i] * im[i]) / (double)n;
        nd->fx[i] = (float)settle(k * nd->fx[i] + (1.0 - k) * m);
    }
    free(re);
    nd->fx_q = c->quantum + 1;
    return 0;
}

int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || nd->kind != WAU_ANALYSER || out == NULL || what < 0 || what > 3) return -1;
    size_t fft = (size_t)nd->key[WAU_K_FFT];
    if (what < 2) {
        if (refresh_spectrum(c, nd) != 0) return -1;
        double lo = nd->key[WAU_K_MIN_DB], hi = nd->key[WAU_K_MAX_DB];
        for (size_t i = 0; i < n && i < fft / 2; ++i) {
            double db = nd->fx[i] > 0.0f ? gain_to_db(nd->fx[i]) : -INFINITY;
            out[i] = what == 0 ? (float)db : (float)fmin(255.0, fmax(0.0, floor(255.0 / (hi - lo) * (db - lo))));
        }
        return 0;
    }
    for (size_t i = 0; i < n && i < fft; ++i) {
        float s = nd->ring[(nd->ring_at + WA_FFT - fft + i) % WA_FFT];
        out[i] = what == 2 ? s : isfinite(s) ? fminf(255.0f, fmaxf(0.0f, floorf(128.0f * (1.0f + s)))) : 128.0f;
    }
    return 0;
}

/* ---- shaper, script ---- */

static void run_shaper(wa_node *nd) {
    const wa_buf *b = nd->buf;
    if (wa_bus_size(&nd->out, nd->mix.ch) != 0) return;
    nd->out.silent = 0;                                  /* a curve may lift silence */
    for (int i = 0; i < nd->mix.ch * Q; ++i) {
        double x = nd->mix.d[i], v = (double)(b->n - 1) / 2.0 * (x + 1.0);
        if (!(v > 0.0)) nd->out.d[i] = b->d[0];
        else if (v >= (double)(b->n - 1)) nd->out.d[i] = b->d[b->n - 1];
        else {
            size_t k = (size_t)v;
            nd->out.d[i] = (float)(b->d[k] + ((double)b->d[k + 1] - b->d[k]) * (v - (double)k));
        }
    }
}

static void run_script(wa_node *nd) {
    size_t n = (size_t)nd->n;
    if (wa_bus_size(&nd->out, 2) != 0) return;
    nd->out.silent = 0;
    for (int k = 0; k < 2; ++k) {
        memcpy(nd->ring + (size_t)k * n + nd->ring_at, nd->mix.d + (nd->mix.ch > 1 ? k : 0) * Q, Q * sizeof(float));
        memcpy(nd->out.d + k * Q, nd->ring + (size_t)(2 + k) * n + nd->ring_at, Q * sizeof(float));
    }
    nd->ring_at += Q;
    if (nd->ring_at < n) return;
    nd->ring_at = 0;
    nd->due = 1;
    memset(nd->ring + 2 * n, 0, 2 * n * sizeof(float));  /* unanswered: silence */
}

int wau_script_due(const wau_ctx *c, int id) {
    const wa_node *nd = wa_get(c, id);
    return nd != NULL && nd->kind == WAU_SCRIPT && nd->due;
}

int wau_script_swap(wau_ctx *c, int id, float *in, const float *out) {
    wa_node *nd = wa_get(c, id);
    if (nd == NULL || nd->kind != WAU_SCRIPT || !nd->due) return -1;
    size_t n = (size_t)nd->n;
    if (in != NULL) memcpy(in, nd->ring, 2 * n * sizeof(float));
    if (out == NULL) return 0;
    memcpy(nd->ring + 2 * n, out, 2 * n * sizeof(float));
    nd->due = 0;
    return 0;
}

/* ---- one quantum ---- */

static void run_gain(wa_node *nd, const float *g) {
    if (nd->mix.silent) { (void)wa_bus_size(&nd->out, nd->mix.ch); return; }
    for (int k = 0; k < nd->mix.ch; ++k) for (int i = 0; i < Q; ++i) nd->mix.d[k * Q + i] *= g[i];
    wa_bus t = nd->out; nd->out = nd->mix; nd->mix = t;
}

void wa_transform(wau_ctx *c, wa_node *nd, const float *pv) {
    switch (nd->kind) {
    case WAU_GAIN:       run_gain(nd, pv); return;
    case WAU_BIQUAD:     run_biquad(c, nd, pv); return;
    case WAU_IIR:        run_iir(nd); return;
    case WAU_PAN:        run_pan(nd, pv); return;
    case WAU_PANNER:     run_panner(c, nd, pv); return;
    case WAU_COMPRESSOR: run_compressor(c, nd, pv); return;
    case WAU_CONVOLVER:  wa_conv_run(c, nd); return;
    case WAU_SCRIPT:     run_script(nd); return;
    case WAU_SHAPER:     if (nd->buf != NULL) { run_shaper(nd); return; } break;
    case WAU_ANALYSER:   run_analyser(nd); break;
    default: break;
    }
    wa_bus t = nd->out; nd->out = nd->mix; nd->mix = t;
}
