/*
 * js_webaudio -- natives of src/shims/web_audio.js (spec/web_audio.md). See include/js_webaudio.h.
 */
#include "js_webaudio.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "js_native_internal.h"
#include "js_sandbox.h"
#include "js_web.h"
#include "quickjs.h"
#include "wa_dsp.h"
#include "web_audio.h"

#define PCM_FRAMES  (MW_MAX_PCM / 4u)       /* S16 stereo held between two flushes */
#define QUIET_S     2.0                     /* silence after which the player is let go */
#define RENDER_MAX  65536

typedef struct slot {
    wau_ctx *c;
    double   rate;
    int16_t *pcm;
    size_t   n;
    int      stream, sounding;              /* stream -1: none was free */
    double   quiet;
} slot;

struct jau_state {
    jme_request_fn play;
    jau_decode_fn  decode;
    void          *ctx;
    slot           s[JAU_MAX_CONTEXTS];
    unsigned       streams;                 /* bits taken */
};

jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx) {
    jau_state *s = (jau_state *)calloc(1, sizeof *s);
    if (s != NULL) { s->play = play; s->decode = decode; s->ctx = ctx; }
    return s;
}

static void slot_free(slot *s) {
    wau_free(s->c);
    free(s->pcm);
    memset(s, 0, sizeof *s);
}

void jau_state_free(jau_state *s) {
    if (s == NULL) return;
    for (int i = 0; i < JAU_MAX_CONTEXTS; ++i) slot_free(&s->s[i]);
    free(s);
}

/* The state rides as the native functions' own data, out of the page's reach. */
static jau_state *state_of(JSContext *ctx, JSValueConst *data) {
    size_t n = 0;
    uint8_t *b = JS_GetArrayBuffer(ctx, &n, data[0]);
    jau_state *s = NULL;
    if (b != NULL && n == sizeof s) memcpy(&s, b, sizeof s);
    return s;
}

static double num(JSContext *ctx, int argc, JSValueConst *argv, int i) {
    double d = 0.0;
    if (i >= argc || JS_IsUndefined(argv[i])) return 0.0;
    if (JS_ToFloat64(ctx, &d, argv[i]) != 0) { JS_FreeValue(ctx, JS_GetException(ctx)); return NAN; }
    return d;
}
static int integer(JSContext *ctx, int argc, JSValueConst *argv, int i) {
    double d = num(ctx, argc, argv, i);
    return d >= -1e9 && d <= 1e9 ? (int)d : -1;
}

static slot *slot_of(JSContext *ctx, JSValueConst *data, int argc, JSValueConst *argv, jau_state **out) {
    jau_state *s = state_of(ctx, data);
    int i = integer(ctx, argc, argv, 0);
    if (out != NULL) *out = s;
    return s != NULL && i >= 0 && i < JAU_MAX_CONTEXTS && s->s[i].c != NULL ? &s->s[i] : NULL;
}

/* The elements of a typed array of `size`-byte elements, or NULL. They stay valid while no script runs. */
static void *elements(JSContext *ctx, JSValueConst v, size_t size, size_t *n) {
    size_t off = 0, len = 0, bpe = 0, ablen = 0;
    *n = 0;
    if (JS_GetTypedArrayType(v) < 0) return NULL;
    JSValue ab = JS_GetTypedArrayBuffer(ctx, v, &off, &len, &bpe);
    if (JS_IsException(ab)) { JS_FreeValue(ctx, JS_GetException(ctx)); return NULL; }
    uint8_t *b = JS_GetArrayBuffer(ctx, &ablen, ab);
    JS_FreeValue(ctx, ab);                                     /* the view keeps it */
    if (b == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return NULL; }
    if (bpe != size || off > ablen || len > ablen - off || (off % size) != 0) return NULL;
    *n = len / size;
    return b + off;
}

/* The planes of an array of Float32Array of one length; the count, or -1. */
static int planes(JSContext *ctx, JSValueConst arr, float *p[WAU_MAX_CH], size_t *n) {
    int64_t len = 0;
    *n = 0;
    if (!JS_IsArray(arr) || JS_GetLength(ctx, arr, &len) != 0 || len > WAU_MAX_CH) return -1;
    for (int i = 0; i < (int)len; ++i) {
        size_t k = 0;
        JSValue v = JS_GetPropertyUint32(ctx, arr, (uint32_t)i);
        p[i] = (float *)elements(ctx, v, sizeof(float), &k);
        JS_FreeValue(ctx, v);                                  /* the array keeps it */
        if (p[i] == NULL || (i > 0 && k != *n)) return -1;
        *n = k;
    }
    return (int)len;
}

#define NATIVE(name) static JSValue name(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int magic, JSValueConst *data)
#define UNUSED (void)this_val, (void)magic

NATIVE(n_open) {
    UNUSED;
    jau_state *s = state_of(ctx, data);
    int i = 0;
    while (s != NULL && i < JAU_MAX_CONTEXTS && s->s[i].c != NULL) ++i;
    if (s == NULL || i == JAU_MAX_CONTEXTS) return JS_NewInt32(ctx, -1);
    double rate = num(ctx, argc, argv, 0);
    s->s[i].c = wau_new(rate, integer(ctx, argc, argv, 1));
    s->s[i].rate = rate;
    s->s[i].stream = -1;
    return JS_NewInt32(ctx, s->s[i].c != NULL ? i : -1);
}

static void hush(jau_state *s, slot *t) {
    t->n = 0;
    t->sounding = 0;
    t->quiet = 0.0;
    if (t->stream < 0) return;
    mw_req q = { .op = MW_HUSH, .player = (uint32_t)t->stream };
    mw_rep r;
    if (s->play != NULL) (void)s->play(s->ctx, &q, &r);
    s->streams &= ~(1u << t->stream);
    t->stream = -1;
}

NATIVE(n_hush) {
    UNUSED;
    jau_state *s;
    slot *t = slot_of(ctx, data, argc, argv, &s);
    if (t != NULL) hush(s, t);
    return JS_UNDEFINED;
}
NATIVE(n_close) {
    UNUSED;
    jau_state *s;
    slot *t = slot_of(ctx, data, argc, argv, &s);
    if (t != NULL) { hush(s, t); slot_free(t); }
    return JS_UNDEFINED;
}

enum { OP_NODE, OP_CONNECT, OP_CONNECT_P, OP_CUT, OP_SET, OP_PSET, OP_PGET, OP_KRATE, OP_CANCEL, OP_START, OP_STOP,
       OP_SHARE, OP_TIME, OP_ENDED, OP_REDUCTION, OP_DUE, OP_EVENT };

/* call(slot, op, ...numbers) -> number */
NATIVE(n_call) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL) return JS_NewInt32(ctx, -1);
    wau_ctx *c = t->c;
    #define I(k) integer(ctx, argc, argv, 2 + (k))
    #define F(k) num(ctx, argc, argv, 2 + (k))
    double r = -1.0;
    switch (integer(ctx, argc, argv, 1)) {
    case OP_NODE:      { int k = I(0); r = k >= 0 && k < WAU_KIND_END ? wau_node(c, (wau_kind)k, I(1), F(2)) : 0; break; }
    case OP_CONNECT:   r = wau_connect(c, I(0), I(1), I(2), I(3)); break;
    case OP_CONNECT_P: r = wau_connect_param(c, I(0), I(1), I(2), I(3)); break;
    case OP_CUT:       r = wau_disconnect(c, I(0), I(1), I(2), I(3), I(4)); break;
    case OP_SET:       { int k = I(1); r = k >= 0 && k < WAU_K_END ? wau_set(c, I(0), (wau_key)k, F(2)) : -1; break; }
    case OP_PSET:      r = wau_param_set(c, I(0), I(1), F(2)); break;
    case OP_PGET:      r = wau_param_get(c, I(0), I(1)); break;
    case OP_KRATE:     r = wau_param_krate(c, I(0), I(1), I(2)); break;
    case OP_CANCEL:    r = wau_param_cancel(c, I(0), I(1), F(2), I(3)); break;
    case OP_START:     r = wau_start(c, I(0), F(1), F(2), F(3)); break;
    case OP_STOP:      r = wau_stop(c, I(0), F(1)); break;
    case OP_SHARE:     r = wau_share(c, I(0), I(1)); break;
    case OP_TIME:      r = wau_time(c); break;
    case OP_ENDED:     r = wau_ended(c); break;
    case OP_REDUCTION: r = wau_reduction(c, I(0)); break;
    case OP_DUE:       r = wau_script_due(c, I(0)); break;
    case OP_EVENT:     { int k = I(2); r = k >= 0 && k < WAU_EV_CURVE ? wau_param_event(c, I(0), I(1), (wau_event)k, F(3), F(4), F(5), NULL, 0) : -1; break; }
    default: break;
    }
    return JS_NewFloat64(ctx, r);
}

/* curve(slot, node, param, time, duration, Float32Array) */
NATIVE(n_curve) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 6) return JS_NewInt32(ctx, -1);
    int id = I(-1), p = I(0);
    double at = F(1), dur = F(2);
    size_t n = 0;
    const float *v = (const float *)elements(ctx, argv[5], sizeof *v, &n);
    return JS_NewInt32(ctx, v != NULL ? wau_param_event(t->c, id, p, WAU_EV_CURVE, 0.0, at, dur, v, n) : -1);
}

/* data(slot, node, [Float32Array], rate) */
NATIVE(n_data) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 4) return JS_NewInt32(ctx, -1);
    int id = I(-1);
    double rate = F(1);
    float *p[WAU_MAX_CH];
    size_t n = 0;
    int ch = planes(ctx, argv[2], p, &n);
    const float *cp[WAU_MAX_CH];
    for (int i = 0; i < ch; ++i) cp[i] = p[i];
    return JS_NewInt32(ctx, ch < 0 ? -1 : wau_data(t->c, id, cp, ch, n, rate));
}

NATIVE(n_iir) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 4) return JS_NewInt32(ctx, -1);
    int id = I(-1);
    size_t nf = 0, nb = 0;
    const double *f = (const double *)elements(ctx, argv[2], sizeof *f, &nf), *b = (const double *)elements(ctx, argv[3], sizeof *b, &nb);
    return JS_NewInt32(ctx, f != NULL && b != NULL && nf <= 20 && nb <= 20 ? wau_iir(t->c, id, f, (int)nf, b, (int)nb) : -1);
}

/* render(slot, [Float32Array], first frame, quanta): offline */
NATIVE(n_render) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 4) return JS_UNDEFINED;
    int at = I(0), q = I(1);
    float *p[WAU_MAX_CH], tmp[WAU_MAX_CH][WAU_QUANTUM], *o[WAU_MAX_CH];
    size_t n = 0;
    int ch = planes(ctx, argv[1], p, &n);
    if (ch < 1 || at < 0 || q < 0 || q > RENDER_MAX) return JS_UNDEFINED;
    memset(tmp, 0, sizeof tmp);
    for (int i = 0; i < WAU_MAX_CH; ++i) o[i] = tmp[i];
    for (size_t f = (size_t)at; q > 0; --q, f += WAU_QUANTUM) {
        (void)wau_render(t->c, o, 1);
        size_t k = f >= n ? 0 : n - f < WAU_QUANTUM ? n - f : WAU_QUANTUM;
        for (int i = 0; i < ch && k > 0; ++i) memcpy(p[i] + f, tmp[i], k * sizeof(float));
    }
    return JS_UNDEFINED;
}

static int16_t to_s16(float v) {
    if (!(v > -1.0f)) return isnan(v) ? 0 : INT16_MIN;
    return v >= 1.0f ? INT16_MAX : (int16_t)lrintf(v * 32767.0f);
}

static void flush(jau_state *s, slot *t) {
    if (t->sounding && t->n > 0 && s->play != NULL) {
        for (int i = 0; i < MW_MAX_PLAYERS && t->stream < 0; ++i)
            if (!(s->streams & (1u << i))) { t->stream = i; s->streams |= 1u << i; }
        mw_req q = { .op = MW_PCM, .player = (uint32_t)t->stream, .a = (int64_t)t->rate, .b = 2,
                     .len = (uint32_t)(t->n * 4), .bytes = (uint8_t *)t->pcm };
        mw_rep r;
        if (t->stream >= 0) (void)s->play(s->ctx, &q, &r);
    }
    t->n = 0;
}

/* play(slot, quanta, last): renders and, when sound was heard lately, sends it to the parent */
NATIVE(n_play) {
    UNUSED;
    jau_state *s;
    slot *t = slot_of(ctx, data, argc, argv, &s);
    if (t == NULL) return JS_UNDEFINED;
    int q = integer(ctx, argc, argv, 1);
    if (t->pcm == NULL) t->pcm = (int16_t *)calloc(PCM_FRAMES, 4);
    if (t->pcm == NULL || q < 0 || q > RENDER_MAX) return JS_UNDEFINED;
    float l[WAU_QUANTUM], r[WAU_QUANTUM], *o[2] = { l, r };
    for (; q > 0; --q) {
        (void)wau_render(t->c, o, 1);
        int loud = 0;
        for (int i = 0; i < WAU_QUANTUM; ++i) {
            int16_t a = to_s16(l[i]), b = to_s16(r[i]);
            loud |= a | b;
            t->pcm[2 * (t->n + (size_t)i)] = a;
            t->pcm[2 * (t->n + (size_t)i) + 1] = b;
        }
        t->quiet = loud ? 0.0 : t->quiet + WAU_QUANTUM / t->rate;
        if (loud) t->sounding = 1;
        else if (t->sounding && t->quiet > QUIET_S) hush(s, t);
        if (!t->sounding) continue;
        t->n += WAU_QUANTUM;
        if (t->n + WAU_QUANTUM > PCM_FRAMES) flush(s, t);
    }
    if (argc > 2 && JS_ToBool(ctx, argv[2]) > 0) flush(s, t);
    return JS_UNDEFINED;
}

/* analyse(slot, node, what, typed array) */
NATIVE(n_analyse) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 4) return JS_UNDEFINED;
    int id = I(-1), what = I(0);
    size_t n = 0, cap = what == 0 || what == 1 ? 16384 : 32768;
    if (what == 0 || what == 2) {
        float *f = (float *)elements(ctx, argv[3], sizeof *f, &n);
        if (f != NULL) (void)wau_analyse(t->c, id, what, f, n);
        return JS_UNDEFINED;
    }
    uint8_t *b = (uint8_t *)elements(ctx, argv[3], 1, &n);
    if (n > cap) n = cap;
    float *f = b != NULL && n > 0 ? (float *)malloc(n * sizeof *f) : NULL;
    for (size_t i = 0; f != NULL && i < n; ++i) f[i] = b[i];       /* what the engine leaves, stays */
    if (f != NULL && wau_analyse(t->c, id, what, f, n) == 0) for (size_t i = 0; i < n; ++i) b[i] = (uint8_t)f[i];
    free(f);
    return JS_UNDEFINED;
}

NATIVE(n_response) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 5) return JS_UNDEFINED;
    int id = I(-1);
    size_t a = 0, b = 0, c = 0;
    const float *hz = (const float *)elements(ctx, argv[2], 4, &a);
    float *m = (float *)elements(ctx, argv[3], 4, &b), *p = (float *)elements(ctx, argv[4], 4, &c);
    if (hz != NULL && m != NULL && p != NULL && a == b && a == c) (void)wau_response(t->c, id, hz, m, p, a);
    return JS_UNDEFINED;
}

/* script(slot, node, [in, in] | null, [out, out] | null) */
NATIVE(n_script) {
    UNUSED;
    slot *t = slot_of(ctx, data, argc, argv, NULL);
    if (t == NULL || argc < 4) return JS_UNDEFINED;
    int id = I(-1), in = !JS_IsNull(argv[2]);
    float *p[WAU_MAX_CH];
    size_t n = 0;
    if (planes(ctx, argv[in ? 2 : 3], p, &n) != 2 || n < 256 || n > 16384) return JS_UNDEFINED;
    /* The engine copies its own block size: this buffer always holds the largest. */
    float *b = (float *)calloc(2 * 16384, sizeof *b);
    if (b == NULL) return JS_UNDEFINED;
    if (in) {
        if (wau_script_swap(t->c, id, b, NULL) == 0) { memcpy(p[0], b, n * sizeof *b); memcpy(p[1], b + n, n * sizeof *b); }
    } else {
        memcpy(b, p[0], n * sizeof *b);
        memcpy(b + n, p[1], n * sizeof *b);
        (void)wau_script_swap(t->c, id, NULL, b);
    }
    free(b);
    return JS_UNDEFINED;
}

/* decode(Uint8Array, rate) -> [Float32Array per channel] at that rate, or null */
NATIVE(n_decode) {
    UNUSED;
    jau_state *s = state_of(ctx, data);
    double rate = num(ctx, argc, argv, 1);
    size_t len = 0;
    const uint8_t *b = argc > 1 ? (const uint8_t *)elements(ctx, argv[0], 1, &len) : NULL;
    mpc_set pcm;
    mpc_init(&pcm);
    if (s == NULL || s->decode == NULL || b == NULL || len == 0 || !(rate >= WAU_MIN_RATE && rate <= WAU_MAX_RATE)
        || s->decode(s->ctx, b, len, &pcm) != 0 || pcm.bytes == 0) { mpc_free(&pcm); return JS_NULL; }
    size_t n = pcm.bytes / 2 / pcm.ch, m = wad_resampled(n, pcm.rate, rate);
    float *x = (float *)malloc(n * sizeof *x), *y = m <= WAU_MAX_SAMPLES / pcm.ch ? (float *)malloc(m * sizeof *y) : NULL;
    JSValue out = x != NULL && y != NULL ? JS_NewArray(ctx) : JS_NULL;
    for (uint32_t ch = 0; JS_IsArray(out) && ch < pcm.ch; ++ch) {
        for (size_t i = 0; i < n; ++i) x[i] = (float)pcm.pcm[i * pcm.ch + ch] / 32768.0f;
        int ok = wad_resample(x, n, pcm.rate, y, m, rate) == 0;
        JSValue ab = ok ? JS_NewArrayBufferCopy(ctx, (const uint8_t *)y, m * sizeof *y) : JS_EXCEPTION;
        JSValue fa = JS_IsException(ab) ? JS_EXCEPTION : JS_NewTypedArray(ctx, 3, (JSValueConst[3]){ ab, JS_UNDEFINED, JS_UNDEFINED }, JS_TYPED_ARRAY_FLOAT32);
        JS_FreeValue(ctx, ab);
        if (JS_IsException(fa) || JS_DefinePropertyValueUint32(ctx, out, ch, fa, JS_PROP_C_W_E) < 0) {
            JS_FreeValue(ctx, JS_GetException(ctx));
            JS_FreeValue(ctx, out);
            out = JS_NULL;
        }
    }
    free(x);
    free(y);
    mpc_free(&pcm);
    return out;
}

jd_status jau_install(js_context *jc, jau_state *s) {
    static const struct { const char *name; JSCFunctionData *fn; int argc; } T[] = {
        { "open", n_open, 2 }, { "close", n_close, 1 }, { "hush", n_hush, 1 }, { "call", n_call, 8 }, { "curve", n_curve, 6 },
        { "data", n_data, 4 }, { "iir", n_iir, 4 }, { "render", n_render, 4 }, { "play", n_play, 3 }, { "analyse", n_analyse, 4 },
        { "response", n_response, 5 }, { "script", n_script, 4 }, { "decode", n_decode, 2 },
    };
    if (jc == NULL || s == NULL) return JD_ERR_NULL_ARG;
    JSContext *ctx = (JSContext *)js_context_raw(jc);
    if (ctx == NULL) return JD_ERR_INTERNAL;
    JSValue hd = JS_NewArrayBufferCopy(ctx, (const uint8_t *)&s, sizeof s);
    JSValue n = JS_NewObject(ctx), g = JS_GetGlobalObject(ctx);
    for (size_t i = 0; i < sizeof T / sizeof T[0]; ++i)
        JS_DefinePropertyValueStr(ctx, n, T[i].name, JS_NewCFunctionData(ctx, T[i].fn, T[i].argc, 0, 1, (JSValueConst *)&hd), JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, hd);
    JS_DefinePropertyValueStr(ctx, g, "__waN", n, JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, g);
    return jwb_install_audio(jc) == 0 ? JD_OK : JD_ERR_INTERNAL;
}
