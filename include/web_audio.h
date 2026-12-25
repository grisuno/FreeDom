#ifndef FREEDOM_WEB_AUDIO_H
#define FREEDOM_WEB_AUDIO_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * web_audio -- the Web Audio rendering engine (spec/web_audio.md): a graph of numbered nodes rendered
 * in quanta of 128 frames. Pure: no I/O, no clock, no libm function whose last bit depends on the
 * machine. Every call checks its ids; one that names nothing is refused and changes nothing.
 */

#include <stddef.h>
#include <stdint.h>

#define WAU_QUANTUM     128
#define WAU_MAX_NODES   4096
#define WAU_MAX_CH      32
#define WAU_MAX_EVENTS  2048u
#define WAU_MAX_CONNS   65536u
#define WAU_MAX_SAMPLES ((size_t)64u << 20)   /* floats held by one context: 256 MiB */
#define WAU_MAX_DELAY_S 180.0
#define WAU_MIN_RATE    3000.0
#define WAU_MAX_RATE    768000.0

typedef enum wau_kind {
    WAU_DESTINATION = 0, WAU_GAIN, WAU_OSC, WAU_BUFFER_SRC, WAU_CONST, WAU_BIQUAD, WAU_DELAY, WAU_PAN,
    WAU_ANALYSER, WAU_SHAPER, WAU_SPLITTER, WAU_MERGER, WAU_COMPRESSOR, WAU_CONVOLVER, WAU_PANNER, WAU_IIR,
    WAU_SCRIPT, WAU_KIND_END
} wau_kind;

/* Parameters by kind: GAIN gain; OSC frequency, detune; BUFFER_SRC playbackRate, detune; CONST offset;
 * BIQUAD frequency, detune, Q, gain; DELAY delayTime; PAN pan; COMPRESSOR threshold, knee, ratio,
 * attack, release; PANNER position x y z, orientation x y z. The destination holds the listener's
 * nine: position, forward, up. */
#define WAU_MAX_PARAMS 9

typedef enum wau_key {
    WAU_K_TYPE = 0,        /* OSC 0 sine 1 square 2 sawtooth 3 triangle 4 custom; BIQUAD 0 lowpass 1 highpass 2 bandpass
                            * 3 lowshelf 4 highshelf 5 peaking 6 notch 7 allpass */
    WAU_K_LOOP, WAU_K_LOOP_START, WAU_K_LOOP_END,
    WAU_K_CH_COUNT, WAU_K_CH_MODE,      /* 0 max, 1 clamped-max, 2 explicit */
    WAU_K_DISCRETE,
    WAU_K_FFT, WAU_K_SMOOTH, WAU_K_MIN_DB, WAU_K_MAX_DB,
    WAU_K_NORMALIZE,
    WAU_K_DIST_MODEL,      /* 0 linear 1 inverse 2 exponential */
    WAU_K_REF_DIST, WAU_K_MAX_DIST, WAU_K_ROLLOFF, WAU_K_CONE_IN, WAU_K_CONE_OUT, WAU_K_CONE_GAIN,
    WAU_K_ORPHAN,          /* the page can no longer name the node: free it once it is quiet */
    WAU_K_END
} wau_key;

typedef enum wau_event { WAU_EV_SET = 0, WAU_EV_LINEAR, WAU_EV_EXP, WAU_EV_TARGET, WAU_EV_CURVE } wau_event;

typedef struct wau_ctx wau_ctx;

/* A context whose node 1 is the destination with ch channels; NULL on a bad argument or OOM. */
wau_ctx *wau_new(double rate, int ch);
void     wau_free(wau_ctx *c);
double   wau_time(const wau_ctx *c);             /* seconds rendered */

/* A node, id > 0, or 0. n: outputs of a SPLITTER, inputs of a MERGER, frames of a SCRIPT, else 0;
 * x: the longest delay of a DELAY, seconds. */
int  wau_node(wau_ctx *c, wau_kind k, int n, double x);
int  wau_connect(wau_ctx *c, int src, int out, int dst, int in);
int  wau_connect_param(wau_ctx *c, int src, int out, int dst, int param);
/* Removes the connections of src that match; -1 matches any (dst 0 = any node). param -1 = node
 * inputs only when dst names one, -2 = everything. The number removed, or -1. */
int  wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param);
int  wau_set(wau_ctx *c, int id, wau_key k, double v);

/* AudioParam. Times are context seconds. 0, or -1 (bad argument, overlap with a curve, too many). */
int    wau_param_set(wau_ctx *c, int id, int p, double v);
double wau_param_get(const wau_ctx *c, int id, int p);
int    wau_param_krate(wau_ctx *c, int id, int p, int on);
int    wau_param_event(wau_ctx *c, int id, int p, wau_event e, double v, double t, double x, const float *curve, size_t n);
int    wau_param_cancel(wau_ctx *c, int id, int p, double t, int hold);

/* Samples: BUFFER_SRC and CONVOLVER (1, 2 or 4) take ch planes of n frames; SHAPER one curve; OSC two
 * planes of n coefficients (cosine, sine; ch 2). ch 0 clears. rate: the
 * buffer's. 0 or -1. A buffer may be shared: wau_share gives dst what src holds. */
int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate);
int wau_share(wau_ctx *c, int dst, int src);
/* The coefficients of an IIR, at most 20 each; feedback[0] != 0. */
int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb);

int wau_start(wau_ctx *c, int id, double when, double offset, double duration);   /* duration < 0 = all */
int wau_stop(wau_ctx *c, int id, double when);

/* Renders `quanta` quanta into planar out[ch][...] (out may be NULL: the sound is dropped). */
int wau_render(wau_ctx *c, float *const *out, size_t quanta);
/* The next source that finished since the last call, or 0. */
int wau_ended(wau_ctx *c);

/* ANALYSER: what 0 dB floats, 1 bytes, 2 time floats, 3 time bytes (as 0..255 floats). */
int    wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n);
double wau_reduction(const wau_ctx *c, int id);
int    wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n);
/* SCRIPT: 1 when a block of input is waiting; in/out are planar blocks of the node's frames, 2 channels. */
int    wau_script_due(const wau_ctx *c, int id);
int    wau_script_swap(wau_ctx *c, int id, float *in, const float *out);

#endif /* FREEDOM_WEB_AUDIO_H */
