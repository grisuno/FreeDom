/*
 * libFuzzer harness for web_audio (spec/web_audio.md): a program of engine calls with hostile numbers,
 * as a page could make them, rendered twice.
 *
 * Oracle: the two renders are the same bytes (one answer on every run), what a context holds is given
 * back when its nodes go, and time only moves by the quanta rendered.
 *
 * Build & run: make fuzz-wau
 */
#include "web_audio_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct in { const uint8_t *p; size_t n, i; } in;
static unsigned u8(in *s) { return s->i < s->n ? s->p[s->i++] : 0; }
static double number(in *s) {
    static const double K[] = { 0, 1, -1, 0.5, 1e-3, 440, 22050, 1e9, -1e9, 3.4e38, -3.4e38, 1e-40, 128 / 8000.0, INFINITY, NAN, 2, 12, 0.1 };
    unsigned a = u8(s);
    if (a < 160) return K[a % (sizeof K / sizeof K[0])];
    return ((int)u8(s) - 128) * (a < 200 ? 0.01 : a < 230 ? 1.0 : 100.0);
}
static double at(in *s) { return u8(s) / 2048.0; }

static uint64_t run(const uint8_t *d, size_t n) {
    in s = { d, n, 0 };
    static float data[4][4096], out[2][64 * WAU_QUANTUM];
    float *o[2] = { out[0], out[1] };
    const float *p[4] = { data[0], data[1], data[2], data[3] };
    for (int k = 0; k < 4; ++k) for (int i = 0; i < 4096; ++i) data[k][i] = (float)((i * (k + 3)) % 97) / 48.0f - 1.0f;
    wau_ctx *c = wau_new(8000, 2);
    if (c == NULL) return 0;
    uint64_t h = 1469598103934665603ull, frames = 0;
    size_t quanta = 0;
    for (int step = 0; s.i < s.n && step < 400; ++step) {
        unsigned op = u8(&s) % 20;
        int a = (int)(u8(&s) % 24), b = (int)(u8(&s) % 24), k = (int)(u8(&s) % 9);
        switch (op) {
        case 0: case 1: case 2:
            (void)wau_node(c, (wau_kind)(1 + u8(&s) % (WAU_KIND_END - 1)), a % 5 == 4 ? 256 : a % 5, at(&s) + 0.001); break;
        case 3: case 4: (void)wau_connect(c, a, k % 3, b % 5 == 0 ? 1 : b, (int)(u8(&s) % 3)); break;
        case 5: (void)wau_connect_param(c, a, k % 2, b, k); break;
        case 6: (void)wau_disconnect(c, a, k % 3 - 1, b, -1, k % 4 - 2); break;
        case 7: (void)wau_set(c, a, (wau_key)(u8(&s) % WAU_K_END), number(&s)); break;
        case 8: (void)wau_param_set(c, a, k, number(&s)); break;
        case 9: { double v = number(&s), t = at(&s), x = number(&s); (void)wau_param_event(c, a, k, (wau_event)(b % 4), v, t, x, NULL, 0); break; }
        case 10: { double t = at(&s); (void)wau_param_event(c, a, k, WAU_EV_CURVE, 0, t, at(&s), data[b % 4], (size_t)b + 1); break; }
        case 11: (void)wau_param_cancel(c, a, k, at(&s), b & 1); break;
        case 12: { double r = number(&s); (void)wau_data(c, a, p, k % 5, (size_t)u8(&s) * 16 + (unsigned)b, r); break; }
        case 13: { double w = at(&s), f = number(&s); (void)wau_start(c, a, w, f, number(&s)); break; }
        case 14: (void)wau_stop(c, a, at(&s)); break;
        case 15: (void)wau_share(c, a, b); break;
        case 16: { double f[3] = { number(&s), 0.5, 0.1 }, g[3] = { number(&s), number(&s), -0.2 }; (void)wau_iir(c, a, f, 3, g, 3); break; }
        case 17: { float x[64]; memset(x, 0, sizeof x); (void)wau_analyse(c, a, k % 4, x, 64); float hz[4] = { 0, 100, 4000, NAN }, m[4], q[4]; (void)wau_response(c, a, hz, m, q, 4); break; }
        case 18: { float *x = (float *)calloc(2 * 16384, sizeof *x); if (x) { (void)wau_script_swap(c, a, x, b & 1 ? x : NULL); free(x); } break; }
        default: {
            size_t q = u8(&s) % 16u + 1;
            if (quanta + q > 300) break;
            quanta += q;
            if (wau_render(c, o, q) != 0) abort();
            frames += q * WAU_QUANTUM;
            if (fabs(wau_time(c) - (double)frames / 8000) > 1e-9) abort();
            for (int ch = 0; ch < 2; ++ch) for (size_t i = 0; i < q * WAU_QUANTUM; ++i) {
                uint32_t v = 0x7FC00000u;                       /* the sign of a NaN is the machine's */
                if (!isnan(out[ch][i])) memcpy(&v, &out[ch][i], 4);
                h = (h ^ v) * 1099511628211ull;
            }
            while (wau_ended(c) != 0) {}
            break;
        }
        }
    }
    size_t held = 0;
    for (size_t i = 0; i < c->nv; ++i) if (c->v[i].used) held += c->v[i].charge;
    if (held > c->samples || c->samples > WAU_MAX_SAMPLES) abort();
    wau_free(c);
    return h;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (run(data, size) != run(data, size)) abort();
    return 0;
}
