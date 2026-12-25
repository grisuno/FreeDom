/* web_audio: the pure engine (spec/web_audio.md). */
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "wa_dsp.h"
#include "web_audio.h"

#define WANT_HASH 0x225d57b861b3184full
#define R 44100.0
#define NEAR(a, b, e) do { double a_ = (a), b_ = (b); if (!(fabs(a_ - b_) <= (e))) fail_msg("%s = %.9g, not %.9g", #a, a_, b_); } while (0)

static float L[1 << 17], Rr[1 << 17];
static float *OUT[2] = { L, Rr };
static void render(wau_ctx *c, size_t quanta) { assert_int_equal(wau_render(c, OUT, quanta), 0); }

static void test_elementary_functions(void **s) {
    (void)s;
    for (int i = -4000; i <= 4000; ++i) {
        double x = i * 0.0137;
        NEAR(wad_sin(x), sin(x), 1e-12);
        NEAR(wad_cos(x), cos(x), 1e-12);
        NEAR(wad_exp2(x) / exp2(x), 1.0, 1e-12);
        if (i > 0) NEAR(wad_log2(x), log2(x), 1e-12);
        NEAR(wad_atan2(sin(x), cos(x)), atan2(sin(x), cos(x)), 1e-9);
    }
    NEAR(wad_pow(2.0, 0.5), sqrt(2.0), 1e-14);
    assert_true(isfinite(wad_exp2(1e300)) && wad_exp2(-1e300) == 0.0 && wad_pow(-1, 2) == 0.0);
}

static void test_fft_round_trip(void **s) {
    (void)s;
    enum { N = 256 };
    float re[N], im[N], tw[N];
    wad_twiddle(tw, N);
    for (int i = 0; i < N; ++i) { re[i] = (float)cos(2 * WAD_PI * 5 * i / N); im[i] = 0; }
    wad_fft(re, im, N, tw, 0);
    NEAR(re[5], N / 2, 1e-3);
    NEAR(re[N - 5], N / 2, 1e-3);
    NEAR(re[6], 0, 1e-3);
    wad_fft(re, im, N, tw, 1);
    for (int i = 0; i < N; ++i) NEAR(re[i] / N, cos(2 * WAD_PI * 5 * i / N), 1e-5);
}

static void test_sine_through_gain_starts_on_its_sample(void **s) {
    (void)s;
    wau_ctx *c = wau_new(R, 2);
    int o = wau_node(c, WAU_OSC, 0, 0), g = wau_node(c, WAU_GAIN, 0, 0);
    assert_int_equal(wau_connect(c, o, 0, g, 0), 0);
    assert_int_equal(wau_connect(c, g, 0, 1, 0), 0);
    assert_int_equal(wau_param_set(c, g, 0, 0.5), 0);
    assert_int_equal(wau_start(c, o, 200 / R, 0, -1), 0);
    assert_int_equal(wau_start(c, o, 0, 0, -1), -1);
    assert_int_equal(wau_stop(c, o, 1000 / R), 0);
    render(c, 10);
    for (int i = 0; i < 1280; ++i) {
        double want = i < 200 || i >= 1000 ? 0.0 : 0.5 * sin(2 * WAD_PI * 440 * (i - 200) / R);
        NEAR(L[i], want, 1e-6);
        assert_true(L[i] == Rr[i]);
    }
    assert_int_equal(wau_ended(c), o);
    assert_int_equal(wau_ended(c), 0);
    NEAR(wau_time(c), 1280 / R, 1e-12);
    wau_free(c);
}

static void test_waveforms_are_normalized_and_band_limited(void **s) {
    (void)s;
    for (int type = 1; type <= 3; ++type) {
        wau_ctx *c = wau_new(R, 1);
        int o = wau_node(c, WAU_OSC, 0, 0);
        assert_int_equal(wau_set(c, o, WAU_K_TYPE, type), 0);
        assert_int_equal(wau_set(c, o, WAU_K_TYPE, 4), -1);          /* custom needs a wave */
        wau_param_set(c, o, 0, 100);
        wau_connect(c, o, 0, 1, 0);
        wau_start(c, o, 0, 0, -1);
        render(c, 16);
        double m = 0;
        for (int i = 0; i < 2048; ++i) m = fmax(m, fabs(L[i]));
        assert_true(m > 0.7 && m <= 1.001);
        wau_free(c);
    }
}

static void test_param_automation(void **s) {
    (void)s;
    wau_ctx *c = wau_new(1000 * 8, 1);
    double r = 8000;
    int k = wau_node(c, WAU_CONST, 0, 0);
    wau_connect(c, k, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    wau_param_event(c, k, 0, WAU_EV_SET, 1, 100 / r, 0, NULL, 0);
    wau_param_event(c, k, 0, WAU_EV_LINEAR, 3, 300 / r, 0, NULL, 0);
    wau_param_event(c, k, 0, WAU_EV_EXP, 12, 500 / r, 0, NULL, 0);
    wau_param_event(c, k, 0, WAU_EV_TARGET, 0, 600 / r, 100 / r, NULL, 0);
    static const float cv[3] = { 0, 1, -1 };
    assert_int_equal(wau_param_event(c, k, 0, WAU_EV_CURVE, 0, 800 / r, 100 / r, cv, 3), 0);
    assert_int_equal(wau_param_event(c, k, 0, WAU_EV_SET, 9, 850 / r, 0, NULL, 0), -1);   /* inside the curve */
    assert_int_equal(wau_param_event(c, k, 0, WAU_EV_EXP, 0, 950 / r, 0, NULL, 0), -1);
    render(c, 8);
    NEAR(L[50], 1, 1e-6);
    NEAR(L[200], 2, 1e-5);
    NEAR(L[400], 6, 1e-5);
    NEAR(L[550], 12, 1e-5);
    NEAR(L[700], 12 * exp(-1), 1e-5);
    NEAR(L[825], 0.5, 1e-4);
    NEAR(L[1000], -1, 1e-6);
    NEAR(wau_param_get(c, k, 0), -1, 1e-6);
    wau_free(c);
}

static void test_cancel_and_hold(void **s) {
    (void)s;
    for (int hold = 0; hold < 2; ++hold) {
        wau_ctx *c = wau_new(8000, 1);
        int k = wau_node(c, WAU_CONST, 0, 0);
        wau_connect(c, k, 0, 1, 0);
        wau_start(c, k, 0, 0, -1);
        wau_param_event(c, k, 0, WAU_EV_SET, 0, 0, 0, NULL, 0);
        wau_param_event(c, k, 0, WAU_EV_LINEAR, 1, 0.1, 0, NULL, 0);
        assert_int_equal(wau_param_cancel(c, k, 0, 0.05, hold), 0);
        render(c, 8);
        NEAR(L[200], hold ? 0.25 : 0, 1e-5);
        NEAR(L[900], hold ? 0.5 : 0, 1e-5);
        wau_free(c);
    }
}

static void test_audio_rate_modulation(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 1);
    int a = wau_node(c, WAU_CONST, 0, 0), m = wau_node(c, WAU_CONST, 0, 0), g = wau_node(c, WAU_GAIN, 0, 0);
    wau_param_set(c, m, 0, 2);
    wau_connect(c, a, 0, g, 0);
    assert_int_equal(wau_connect_param(c, m, 0, g, 0), 0);
    wau_connect(c, g, 0, 1, 0);
    wau_start(c, a, 0, 0, -1);
    wau_start(c, m, 64 / 8000.0, 0, -1);
    render(c, 1);
    NEAR(L[10], 1, 0);
    NEAR(L[100], 3, 0);
    assert_int_equal(wau_disconnect(c, m, -1, g, -1, 0), 1);
    render(c, 1);
    NEAR(L[100], 1, 0);
    wau_free(c);
}

static void test_buffer_loop_offset_duration(void **s) {
    (void)s;
    float d[400];
    const float *p[1] = { d };
    for (int i = 0; i < 400; ++i) d[i] = (float)i;
    wau_ctx *c = wau_new(8000, 1);
    int b = wau_node(c, WAU_BUFFER_SRC, 0, 0);
    assert_int_equal(wau_data(c, b, p, 1, 400, 8000), 0);
    wau_set(c, b, WAU_K_LOOP, 1);
    wau_set(c, b, WAU_K_LOOP_START, 100 / 8000.0);
    wau_set(c, b, WAU_K_LOOP_END, 200 / 8000.0);
    wau_connect(c, b, 0, 1, 0);
    wau_start(c, b, 0, 50 / 8000.0, 500 / 8000.0);
    render(c, 5);
    for (int i = 0; i < 640; ++i) NEAR(L[i], i >= 500 ? 0 : i < 150 ? 50 + i : 100 + (i - 150) % 100, 1e-3);
    int h = wau_node(c, WAU_BUFFER_SRC, 0, 0);
    assert_int_equal(wau_share(c, h, b), 0);
    wau_param_set(c, h, 0, 0.5);
    wau_connect(c, h, 0, 1, 0);
    wau_start(c, h, 0, 0, -1);
    render(c, 2);
    NEAR(L[3], 1.5, 1e-6);
    wau_free(c);
}

static void test_delay_and_cycles(void **s) {
    (void)s;
    float one = 1;
    const float *p[1] = { &one };
    wau_ctx *c = wau_new(8000, 1);
    int b = wau_node(c, WAU_BUFFER_SRC, 0, 0), d = wau_node(c, WAU_DELAY, 0, 0.1), g = wau_node(c, WAU_GAIN, 0, 0);
    wau_data(c, b, p, 1, 1, 8000);
    wau_param_set(c, d, 0, 200 / 8000.0);
    wau_param_set(c, g, 0, 0.5);
    wau_connect(c, b, 0, d, 0);
    wau_connect(c, d, 0, g, 0);
    wau_connect(c, g, 0, d, 0);
    wau_connect(c, d, 0, 1, 0);
    wau_start(c, b, 0, 0, -1);
    render(c, 6);
    for (int i = 0; i < 768; ++i) NEAR(L[i], i == 200 ? 1 : i == 400 ? 0.5 : i == 600 ? 0.25 : 0, 1e-6);
    /* a cycle with no delay is silence, not recursion */
    int x = wau_node(c, WAU_GAIN, 0, 0), y = wau_node(c, WAU_GAIN, 0, 0);
    wau_connect(c, x, 0, y, 0);
    wau_connect(c, y, 0, x, 0);
    render(c, 1);
    wau_free(c);
}

static void test_biquad_response_matches_its_sound(void **s) {
    (void)s;
    for (int type = 0; type < 8; ++type) {
        wau_ctx *c = wau_new(8000, 1);
        int o = wau_node(c, WAU_OSC, 0, 0), f = wau_node(c, WAU_BIQUAD, 0, 0);
        wau_set(c, f, WAU_K_TYPE, type);
        wau_param_set(c, f, 0, 900);
        wau_param_set(c, f, 3, 6);
        wau_param_set(c, o, 0, 1000);
        wau_connect(c, o, 0, f, 0);
        wau_connect(c, f, 0, 1, 0);
        wau_start(c, o, 0, 0, -1);
        render(c, 100);
        float hz = 1000, mag, ph;
        assert_int_equal(wau_response(c, f, &hz, &mag, &ph, 1), 0);
        double sum = 0;
        for (int i = 8000; i < 12000; ++i) sum += (double)L[i] * L[i];
        NEAR(sqrt(sum / 4000 * 2), mag, 1e-4);
        wau_free(c);
    }
}

static void test_iir_is_the_same_filter(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 2);
    int k = wau_node(c, WAU_CONST, 0, 0), f = wau_node(c, WAU_IIR, 0, 0);
    double ff[1] = { 0.2 }, fb[2] = { 2, -1.8 }, bad[1] = { 0 };
    assert_int_equal(wau_iir(c, f, ff, 1, bad, 1), -1);
    assert_int_equal(wau_iir(c, f, ff, 1, fb, 2), 0);
    wau_connect(c, k, 0, f, 0);
    wau_connect(c, f, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    render(c, 2);
    double y = 0;
    for (int i = 0; i < 256; ++i) { y = 0.1 + 0.9 * y; NEAR(L[i], y, 1e-6); }
    wau_free(c);
}

static void test_convolver_equals_direct_sum(void **s) {
    (void)s;
    enum { N = 5000, X = 300 };
    static float h[2][N], x[2][X];
    const float *hp[2] = { h[0], h[1] }, *xp[2] = { x[0], x[1] };
    unsigned z = 7;
    for (int i = 0; i < N; ++i) for (int k = 0; k < 2; ++k) { z = z * 1103515245u + 12345u; h[k][i] = (float)((z >> 16) % 2000) / 1000 - 1; }
    for (int i = 0; i < X; ++i) for (int k = 0; k < 2; ++k) { z = z * 1103515245u + 12345u; x[k][i] = (float)((z >> 16) % 2000) / 1000 - 1; }
    wau_ctx *c = wau_new(R, 2);
    int b = wau_node(c, WAU_BUFFER_SRC, 0, 0), v = wau_node(c, WAU_CONVOLVER, 0, 0);
    wau_set(c, v, WAU_K_NORMALIZE, 0);
    assert_int_equal(wau_data(c, v, hp, 3, N, R), -1);
    assert_int_equal(wau_data(c, v, hp, 2, N, R), 0);
    wau_data(c, b, xp, 2, X, R);
    wau_connect(c, b, 0, v, 0);
    wau_connect(c, v, 0, 1, 0);
    wau_start(c, b, 0, 0, -1);
    render(c, 44);
    for (int i = 0; i < 44 * 128; i += 7) {
        for (int k = 0; k < 2; ++k) {
            double y = 0;
            for (int j = 0; j < X; ++j) if (i - j >= 0 && i - j < N) y += (double)x[k][j] * h[k][i - j];
            NEAR(OUT[k][i], y, 2e-3);
        }
    }
    wau_free(c);
}

static void test_stereo_pan_merge_split(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 2);
    int k = wau_node(c, WAU_CONST, 0, 0), p = wau_node(c, WAU_PAN, 0, 0);
    int sp = wau_node(c, WAU_SPLITTER, 2, 0), mg = wau_node(c, WAU_MERGER, 2, 0);
    wau_param_set(c, p, 0, 1);
    wau_connect(c, k, 0, p, 0);
    wau_connect(c, p, 0, sp, 0);
    assert_int_equal(wau_connect(c, sp, 2, mg, 0), -1);
    wau_connect(c, sp, 1, mg, 0);                    /* swapped */
    wau_connect(c, sp, 0, mg, 1);
    wau_connect(c, mg, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    render(c, 1);
    NEAR(L[5], 1, 1e-6);
    NEAR(Rr[5], 0, 1e-6);
    wau_free(c);
}

static void test_panner_distance_and_side(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 2);
    int k = wau_node(c, WAU_CONST, 0, 0), p = wau_node(c, WAU_PANNER, 0, 0);
    wau_param_set(c, p, 0, 4);                       /* 4 to the right */
    wau_connect(c, k, 0, p, 0);
    wau_connect(c, p, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    render(c, 1);
    NEAR(L[5], 0, 1e-6);
    NEAR(Rr[5], 0.25, 1e-6);
    wau_param_set(c, p, 0, -4);
    render(c, 2);
    NEAR(L[200], 0.25, 1e-6);
    wau_free(c);
}

static void test_analyser_finds_the_tone(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 1);
    int o = wau_node(c, WAU_OSC, 0, 0), a = wau_node(c, WAU_ANALYSER, 0, 0);
    assert_int_equal(wau_set(c, a, WAU_K_FFT, 1000), -1);
    assert_int_equal(wau_set(c, a, WAU_K_FFT, 256), 0);
    wau_set(c, a, WAU_K_SMOOTH, 0);
    wau_param_set(c, o, 0, 1000);
    wau_connect(c, o, 0, a, 0);                      /* unconnected to the output: still runs */
    wau_start(c, o, 0, 0, -1);
    render(c, 4);
    float f[128], b[128], t[256];
    assert_int_equal(wau_analyse(c, a, 0, f, 128), 0);
    assert_int_equal(wau_analyse(c, a, 1, b, 128), 0);
    assert_int_equal(wau_analyse(c, a, 3, t, 256), 0);
    int top = 0;
    for (int i = 0; i < 128; ++i) if (f[i] > f[top]) top = i;
    assert_int_equal(top, 32);
    NEAR(f[32], 20 * log10(0.21), 0.05);
    assert_true(b[32] == 255 && t[0] >= 0 && t[0] <= 255);
    wau_free(c);
}

static void test_compressor_holds_the_loud(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 1);
    int k = wau_node(c, WAU_CONST, 0, 0), m = wau_node(c, WAU_COMPRESSOR, 0, 0);
    wau_connect(c, k, 0, m, 0);
    wau_connect(c, m, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    render(c, 60);
    NEAR(wau_reduction(c, m), -8.8, 0.05);           /* 24 dB into a 30 dB knee at 12:1 */
    assert_true(L[60 * 128 - 1] > 0.2f && L[60 * 128 - 1] < 1.0f);
    assert_true(L[10] == 0.0f);                      /* the look-ahead */
    wau_free(c);
}

static void test_shaper_and_script(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 1);
    int k = wau_node(c, WAU_CONST, 0, 0), w = wau_node(c, WAU_SHAPER, 0, 0), p = wau_node(c, WAU_SCRIPT, 256, 0);
    float cv[3] = { -1, 0, 0.5f };
    const float *q[1] = { cv };
    wau_data(c, w, q, 1, 3, 8000);
    wau_param_set(c, k, 0, 0.5);
    wau_connect(c, k, 0, w, 0);
    wau_connect(c, w, 0, p, 0);
    wau_connect(c, p, 0, 1, 0);
    wau_start(c, k, 0, 0, -1);
    render(c, 1);
    assert_false(wau_script_due(c, p));
    render(c, 1);
    assert_true(wau_script_due(c, p));
    float in[512];
    assert_int_equal(wau_script_swap(c, p, in, NULL), 0);
    NEAR(in[100], 0.25, 1e-6);
    for (int i = 0; i < 512; ++i) in[i] *= 2;
    assert_int_equal(wau_script_swap(c, p, NULL, in), 0);
    assert_int_equal(wau_script_swap(c, p, NULL, in), -1);
    render(c, 1);
    NEAR(L[0], 0.5, 1e-6);
    wau_free(c);
}

static void test_orphans_are_freed_and_bounds_hold(void **s) {
    (void)s;
    wau_ctx *c = wau_new(8000, 1);
    float d[8] = { 1 };
    const float *p[1] = { d };
    /* fire and forget, far beyond the cap */
    for (int i = 0; i < 3 * WAU_MAX_NODES; ++i) {
        int b = wau_node(c, WAU_BUFFER_SRC, 0, 0), g = wau_node(c, WAU_GAIN, 0, 0);
        assert_true(b > 0 && g > 0);
        assert_int_equal(wau_data(c, b, p, 1, 8, 8000), 0);
        wau_connect(c, b, 0, g, 0);
        wau_connect(c, g, 0, 1, 0);
        wau_start(c, b, 0, 0, -1);
        wau_set(c, b, WAU_K_ORPHAN, 1);
        wau_set(c, g, WAU_K_ORPHAN, 1);
        render(c, 1);
        while (wau_ended(c) != 0) {}
    }
    int n = 0;
    while (wau_node(c, WAU_GAIN, 0, 0) > 0) ++n;
    assert_true(n < WAU_MAX_NODES);
    assert_int_equal(wau_connect(c, 99999, 0, 1, 0), -1);
    assert_int_equal(wau_connect(c, 1, 0, 1, 0), -1);
    assert_int_equal(wau_param_set(c, 2, 0, NAN), -1);
    wau_free(c);
    assert_null(wau_new(0, 2));
    assert_null(wau_new(R, 33));
}

static uint64_t hash_of(void) {
    wau_ctx *c = wau_new(R, 1);
    int o = wau_node(c, WAU_OSC, 0, 0), m = wau_node(c, WAU_COMPRESSOR, 0, 0);
    wau_set(c, o, WAU_K_TYPE, 3);
    wau_param_set(c, o, 0, 10000);
    wau_param_set(c, m, 0, -50);
    wau_connect(c, o, 0, m, 0);
    wau_connect(c, m, 0, 1, 0);
    wau_start(c, o, 0, 0, -1);
    render(c, 40);
    wau_free(c);
    uint64_t h = 14695981039346656037ull;
    for (size_t i = 0; i < 40 * 128 * sizeof(float); ++i) h = (h ^ ((const unsigned char *)L)[i]) * 1099511628211ull;
    return h;
}

/* The graph every audio fingerprinter renders: one answer, whatever the build or the machine. */
static void test_fingerprint_is_a_constant(void **s) {
    (void)s;
    uint64_t h = hash_of();
    assert_true(h == hash_of());
    if (h != WANT_HASH) fail_msg("0x%llx", (unsigned long long)h);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_elementary_functions), cmocka_unit_test(test_fft_round_trip),
        cmocka_unit_test(test_sine_through_gain_starts_on_its_sample),
        cmocka_unit_test(test_waveforms_are_normalized_and_band_limited),
        cmocka_unit_test(test_param_automation), cmocka_unit_test(test_cancel_and_hold),
        cmocka_unit_test(test_audio_rate_modulation), cmocka_unit_test(test_buffer_loop_offset_duration),
        cmocka_unit_test(test_delay_and_cycles), cmocka_unit_test(test_biquad_response_matches_its_sound),
        cmocka_unit_test(test_iir_is_the_same_filter), cmocka_unit_test(test_convolver_equals_direct_sum),
        cmocka_unit_test(test_stereo_pan_merge_split), cmocka_unit_test(test_panner_distance_and_side),
        cmocka_unit_test(test_analyser_finds_the_tone), cmocka_unit_test(test_compressor_holds_the_loud),
        cmocka_unit_test(test_shaper_and_script), cmocka_unit_test(test_orphans_are_freed_and_bounds_hold),
        cmocka_unit_test(test_fingerprint_is_a_constant),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
