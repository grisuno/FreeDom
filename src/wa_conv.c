/*
 * wa_conv -- convolution by partitioned FFT (spec/web_audio.md): the first 2048 taps in blocks of one
 * quantum, so nothing is late, and the rest in blocks of 2048, whose result is due one block later.
 */
#include "web_audio_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define BIG 2048u

typedef struct stage {
    size_t b, parts, at, fill;  /* block, partitions, newest spectrum, samples collected */
    float *h;                   /* ir channels x parts x (re, im) x (b + 1) */
    float *x;                   /* 2 x parts x (re, im) x (b + 1) */
    float *in;                  /* 2 x 2b: the block before and the one filling */
    float *out;                 /* 2 x b */
} stage;

typedef struct wa_conv { int ir_ch, wide, nstage; stage s[2]; float re[2 * BIG], im[2 * BIG]; } wa_conv;

void wa_conv_free(wa_conv *v) {
    if (v == NULL) return;
    for (int i = 0; i < 2; ++i) { free(v->s[i].h); free(v->s[i].x); free(v->s[i].in); free(v->s[i].out); }
    free(v);
}

static void spectrum(wa_conv *v, const float *src, size_t n, size_t b, const float *tw, float *dst) {
    memset(v->re, 0, 2 * b * sizeof(float));
    memset(v->im, 0, 2 * b * sizeof(float));
    memcpy(v->re, src, n * sizeof(float));
    wad_fft(v->re, v->im, 2 * b, tw, 0);
    memcpy(dst, v->re, (b + 1) * sizeof(float));
    memcpy(dst + b + 1, v->im, (b + 1) * sizeof(float));
}

/* Samples a convolver of this response holds. */
static size_t cost(int ch, size_t head, size_t tail) {
    size_t n = ((size_t)ch + 2) * head * 2 * (Q + 1) + 6 * Q;
    return n + (tail > 0 ? ((size_t)ch + 2) * tail * 2 * (BIG + 1) + 6 * BIG : 0);
}

int wa_ir_ready(wau_ctx *c, wa_node *nd) {
    const wa_buf *ir = nd->buf;
    wa_conv *v = NULL;
    size_t charge = 0;
    if (ir != NULL) {
        size_t head = ir->n < BIG ? ir->n : BIG, tail = ir->n - head;
        size_t np[2] = { (head + Q - 1) / Q, (tail + BIG - 1) / BIG };
        charge = cost(ir->ch, np[0], np[1]);
        if (charge > WAU_MAX_SAMPLES - c->samples) return -1;
        double sum = 0.0;
        for (size_t i = 0; i < ir->n * (size_t)ir->ch; ++i) sum += (double)ir->d[i] * ir->d[i];
        double power = sqrt(sum / ((double)ir->n * ir->ch)), k = 1.0;
        if (!(power > 0.000125) || !isfinite(power)) power = 0.000125;
        if (nd->key[WAU_K_NORMALIZE] != 0.0) k = 0.00125 / power * 44100.0 / ir->rate * (ir->ch == 4 ? 0.5 : 1.0);
        v = (wa_conv *)calloc(1, sizeof *v);
        if (v == NULL) return -1;
        v->ir_ch = ir->ch;
        v->wide = ir->ch > 1;
        v->nstage = tail > 0 ? 2 : 1;
        for (int s = 0; s < v->nstage; ++s) {
            stage *g = &v->s[s];
            g->b = s == 0 ? Q : BIG;
            g->parts = np[s];
            size_t bins = 2 * (g->b + 1);
            g->h = (float *)calloc((size_t)ir->ch * g->parts * bins, sizeof(float));
            g->x = (float *)calloc(2 * g->parts * bins, sizeof(float));
            g->in = (float *)calloc(4 * g->b, sizeof(float));
            g->out = (float *)calloc(2 * g->b, sizeof(float));
            const float *tw = wa_twiddle(c, 2 * g->b);
            if (g->h == NULL || g->x == NULL || g->in == NULL || g->out == NULL || tw == NULL) { wa_conv_free(v); return -1; }
            for (int ch = 0; ch < ir->ch; ++ch) {
                for (size_t p = 0; p < g->parts; ++p) {
                    size_t from = (s == 0 ? 0 : BIG) + p * g->b, n = ir->n - from < g->b ? ir->n - from : g->b;
                    float *h = g->h + ((size_t)ch * g->parts + p) * bins;
                    spectrum(v, ir->d + (size_t)ch * ir->n + from, n, g->b, tw, h);
                    for (size_t i = 0; i < bins; ++i) h[i] = (float)(h[i] * k / (2.0 * (double)g->b));
                }
            }
        }
    }
    wa_conv_free(nd->cv);
    nd->cv = v;
    c->samples = c->samples - nd->charge + charge;
    nd->charge = charge;
    nd->parts = ir != NULL ? ir->n / Q + 2 * BIG / Q + 2 : 0;
    return 0;
}

/* y += x * h over the partitions, newest input against the first. */
static void gather(const stage *g, const float *h, const float *x, float *yr, float *yi) {
    size_t m = g->b + 1;
    for (size_t p = 0; p < g->parts; ++p) {
        const float *hr = h + 2 * p * m, *hi = hr + m, *xr = x + 2 * ((g->at + g->parts - p) % g->parts) * m, *xi = xr + m;
        for (size_t i = 0; i < m; ++i) {
            yr[i] += xr[i] * hr[i] - xi[i] * hi[i];
            yi[i] += xr[i] * hi[i] + xi[i] * hr[i];
        }
    }
}

/* The collected block goes in; out holds what it and its past give. */
static void turn(wau_ctx *c, wa_conv *v, stage *g) {
    size_t b = g->b, m = b + 1, bins = 2 * m, n = 2 * b;
    const float *tw = wa_twiddle(c, n);
    if (tw == NULL) return;
    g->at = (g->at + 1) % g->parts;
    for (int k = 0; k < 2; ++k) {
        spectrum(v, g->in + (size_t)k * n, n, b, tw, g->x + ((size_t)k * g->parts + g->at) * bins);
        memmove(g->in + (size_t)k * n, g->in + (size_t)k * n + b, b * sizeof(float));
    }
    float y[2][2 * (BIG + 1)];
    memset(y, 0, sizeof y);
    const float *xl = g->x, *xr = g->x + g->parts * bins;
    #define H(i) (g->h + (size_t)(i) * g->parts * bins)
    int last = v->ir_ch == 1 ? 0 : v->ir_ch - 1;
    gather(g, H(0), xl, y[0], y[0] + m);
    if (v->ir_ch == 4) { gather(g, H(1), xl, y[1], y[1] + m); gather(g, H(2), xr, y[0], y[0] + m); }
    if (v->wide) gather(g, H(last), xr, y[1], y[1] + m);
    #undef H
    /* One transform for both: left + i right. */
    for (size_t i = 0; i <= b; ++i) {
        float lr = y[0][i], li = y[0][m + i], rr = y[1][i], ri = y[1][m + i];
        v->re[i] = lr - ri; v->im[i] = li + rr;
        if (i > 0 && i < b) { v->re[n - i] = lr + ri; v->im[n - i] = rr - li; }
    }
    wad_fft(v->re, v->im, n, tw, 1);
    memcpy(g->out, v->re + b, b * sizeof(float));
    memcpy(g->out + b, v->im + b, b * sizeof(float));
}

void wa_conv_run(wau_ctx *c, wa_node *nd) {
    wa_conv *v = nd->cv;
    if (v == NULL) { (void)wa_bus_size(&nd->out, 1); return; }
    const wa_bus *in = &nd->mix;
    if (in->ch > 1) v->wide = 1;
    if (wa_bus_size(&nd->out, v->wide ? 2 : 1) != 0) return;
    nd->quiet = in->silent ? nd->quiet + 1 : 0;
    if (in->silent && (size_t)nd->quiet > nd->parts) { nd->quiet = (int)nd->parts + 1; return; }
    nd->out.silent = 0;
    for (int s = 0; s < v->nstage; ++s) {
        stage *g = &v->s[s];
        for (int k = 0; k < 2; ++k)
            memcpy(g->in + (size_t)k * 2 * g->b + g->b + g->fill, in->d + (in->ch > 1 ? k : 0) * Q, Q * sizeof(float));
        if (s == 0) turn(c, v, g);
        for (int k = 0; k < nd->out.ch; ++k) {
            const float *o = g->out + (size_t)k * g->b + (s == 0 ? 0 : g->fill);
            for (int i = 0; i < Q; ++i) nd->out.d[k * Q + i] += o[i];
        }
        if (s == 0) continue;
        g->fill += Q;
        if (g->fill == g->b) { g->fill = 0; turn(c, v, g); }
    }
}
