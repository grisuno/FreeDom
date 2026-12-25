#ifndef FREEDOM_WEB_AUDIO_INTERNAL_H
#define FREEDOM_WEB_AUDIO_INTERNAL_H

/* Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and
 * wa_nodes.c (the nodes that transform). */

#include "wa_dsp.h"
#include "web_audio.h"

#define Q WAU_QUANTUM

typedef struct wa_buf { int refs, ch; size_t n; double rate; float *d; } wa_buf;   /* ch planes of n */
typedef struct wa_bus { int ch, cap, silent; float *d; } wa_bus;                   /* ch planes of Q */

typedef struct wa_ev { int type, v0_ok; double v, t, x, v0; float *curve; size_t n; } wa_ev;
typedef struct wa_param {
    double value;               /* the last computed, or set */
    double lo, hi;
    int    krate, used;
    int    nin;                 /* connections that feed it */
    wa_ev *ev;
    size_t n, cap, at;          /* at: the event in force */
} wa_param;

typedef struct wa_conn { int src, out, in, param; } wa_conn;    /* param -1: a node input */

typedef struct wa_node {
    int      used, kind, orphan, busy, looped;
    uint64_t done;              /* quantum last rendered */
    int      n;                 /* splitter outputs, merger inputs, script frames */
    wa_bus   out, mix;
    wa_param p[WAU_MAX_PARAMS];
    wa_conn *c;
    size_t   nc, ccap;
    int      ch_count, ch_mode, discrete, type;
    double   key[WAU_K_END];
    wa_buf  *buf;
    /* sources */
    int      started, stopped, finished, told;
    double   when, stop, offset, dur, pos, played;
    int      playing;
    /* state of a transformer */
    double   st[WAU_MAX_CH][4];
    float   *ring;              /* DELAY, ANALYSER, COMPRESSOR, SCRIPT */
    size_t   ring_n, ring_at;
    int      ring_ch;
    double   env, red;
    float   *fx;                /* analyser spectrum, waveform tables */
    uint64_t fx_q;              /* the quantum the spectrum is of */
    double  *iir;               /* 20 feedforward, 20 feedback, then 20 of state per channel */
    struct wa_conv *cv;
    size_t   parts;             /* quanta a CONVOLVER keeps sounding */
    size_t   charge;            /* samples held beyond buf */
    unsigned flat;              /* bit p: parameter p is constant in this quantum */
    int      primed;
    int      quiet;             /* quanta of silence in and out */
    int      due;
} wa_node;

struct wau_ctx {
    double   rate;
    uint64_t frame, quantum;
    wa_node *v;                 /* 1-based */
    size_t   nv, cap, nconn, samples;
    int      depth;
    float   *wave[3];           /* square, sawtooth, triangle tables */
    float   *tw[16];            /* twiddles of 2^i points */
    float   *pv;                /* scratch: parameter values, WAU_MAX_PARAMS planes per depth */
};

#define WA_WAVE   4096          /* samples of one table */
#define WA_BANDS  12            /* tables per waveform, each with half the partials of the one before */
#define WA_FFT    32768

wa_node *wa_get(const wau_ctx *c, int id);
int      wa_bus_size(wa_bus *b, int ch);             /* 0 or -1; planes zeroed */
void     wa_mix(wa_bus *dst, const float *src, int sch, int discrete);
wa_buf  *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate);
void     wa_buf_drop(wau_ctx *c, wa_buf *b);
const float *wa_twiddle(wau_ctx *c, size_t n);      /* n = 2^k <= WA_FFT; NULL on OOM */
float   *wa_hold(wau_ctx *c, wa_node *nd, size_t n);   /* n zeroed floats charged to the node, or NULL */

/* wa_param.c: Q values of parameter p for this quantum. *flat: they are all the same. */
void     wa_param_run(wau_ctx *c, wa_node *nd, int p, float *out, int *flat);
void     wa_param_init(wa_param *p, double v, double lo, double hi);
void     wa_param_free(wa_param *p);

/* wa_nodes.c: in = nd->mix, already summed; out = nd->out. pv: this node's parameter planes. */
int      wa_nodes_init(wau_ctx *c, wa_node *nd, double x);
void     wa_transform(wau_ctx *c, wa_node *nd, const float *pv);
void     wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle);
void     wa_delay_write(wau_ctx *c, wa_node *nd);
int      wa_wave_ready(wau_ctx *c, wa_node *nd);
void     wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b);
int      wa_ir_ready(wau_ctx *c, wa_node *nd);
void     wa_analyser_size(wa_node *nd);

/* wa_conv.c: partitioned convolution. */
void     wa_conv_free(struct wa_conv *v);
void     wa_conv_run(wau_ctx *c, wa_node *nd);

#endif /* FREEDOM_WEB_AUDIO_INTERNAL_H */
