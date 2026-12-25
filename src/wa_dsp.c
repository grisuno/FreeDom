/*
 * wa_dsp -- see include/wa_dsp.h.
 */
#include "wa_dsp.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* sin(pi/2 * r) and cos(pi/2 * r) for |r| <= 1/2, by their series. */
static double sin_q(double r) {
    double x = r * (WAD_PI / 2.0), s = x * x;
    return x * (1.0 + s * (-1.0 / 6 + s * (1.0 / 120 + s * (-1.0 / 5040 + s * (1.0 / 362880
             + s * (-1.0 / 39916800 + s * (1.0 / 6227020800.0)))))));
}
static double cos_q(double r) {
    double x = r * (WAD_PI / 2.0), s = x * x;
    return 1.0 + s * (-0.5 + s * (1.0 / 24 + s * (-1.0 / 720 + s * (1.0 / 40320 + s * (-1.0 / 3628800
               + s * (1.0 / 479001600.0 + s * (-1.0 / 87178291200.0)))))));
}

static double quarter(double q) {            /* sin(pi/2 * q) */
    if (!isfinite(q) || fabs(q) > 1e15) return 0.0;
    double k = floor(q + 0.5), r = q - k;
    switch ((int)(k - 4.0 * floor(k / 4.0))) {
    case 0:  return sin_q(r);
    case 1:  return cos_q(r);
    case 2:  return -sin_q(r);
    default: return -cos_q(r);
    }
}

double wad_sin(double x) { return quarter(x / (WAD_PI / 2.0)); }
double wad_cos(double x) { return quarter(x / (WAD_PI / 2.0) + 1.0); }

static double atan_unit(double t) {          /* |t| <= 1 */
    int flip = 0;
    double base = 0.0;
    if (t < 0) { t = -t; flip = 1; }
    if (t > 0.41421356237309503) { t = (t - 1.0) / (t + 1.0); base = WAD_PI / 4.0; }
    double s = t * t, r = 0.0;
    for (int k = 20; k >= 0; --k) r = (k & 1 ? -1.0 : 1.0) / (2 * k + 1) + s * r;
    r = base + t * r;
    return flip ? -r : r;
}

double wad_atan2(double y, double x) {
    if (x == 0.0 && y == 0.0) return 0.0;
    if (fabs(x) >= fabs(y)) {
        double a = atan_unit(y / x);
        return x > 0 ? a : (y >= 0 ? a + WAD_PI : a - WAD_PI);
    }
    double a = atan_unit(x / y);
    return (y > 0 ? WAD_PI / 2.0 : -WAD_PI / 2.0) - a;
}

static double scale2(double m, int e) {      /* m * 2^e, exact while normal */
    while (e > 1000) { m *= 0x1p1000; e -= 1000; }
    while (e < -1000) { m *= 0x1p-1000; e += 1000; }
    uint64_t b = (uint64_t)(e + 1023) << 52;
    double f;
    memcpy(&f, &b, sizeof f);
    return m * f;
}

double wad_exp2(double x) {
    if (isnan(x)) return 0.0;
    if (x > 1023.0) x = 1023.0;
    if (x < -1070.0) return 0.0;
    double k = floor(x + 0.5), y = (x - k) * 0.69314718055994530942, r = 1.0;
    for (int i = 14; i >= 1; --i) r = 1.0 + r * y / i;
    return scale2(r, (int)k);
}

double wad_log2(double x) {
    if (!(x > 0.0)) return -1074.0;
    if (isinf(x)) return 1024.0;
    int e = 0;
    if (x < 0x1p-1000) { x *= 0x1p500; e = -500; }
    uint64_t b;
    memcpy(&b, &x, sizeof b);
    e += (int)((b >> 52) & 0x7FF) - 1023;
    b = (b & 0xFFFFFFFFFFFFFull) | (1023ull << 52);
    double m;
    memcpy(&m, &b, sizeof m);
    if (m > 1.41421356237309505) { m *= 0.5; ++e; }
    double t = (m - 1.0) / (m + 1.0), s = t * t, r = 0.0;
    for (int k = 12; k >= 0; --k) r = 1.0 / (2 * k + 1) + s * r;
    return e + 2.0 * t * r * 1.44269504088896340736;
}

double wad_pow(double a, double b) { return a > 0.0 ? wad_exp2(b * wad_log2(a)) : 0.0; }
double wad_exp(double x) { return wad_exp2(x * 1.44269504088896340736); }

void wad_twiddle(float *tw, size_t n) {
    for (size_t i = 0; i < n / 2; ++i) {
        tw[2 * i] = (float)quarter(4.0 * (double)i / (double)n + 1.0);
        tw[2 * i + 1] = (float)-quarter(4.0 * (double)i / (double)n);
    }
}

void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse) {
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            float t = re[i]; re[i] = re[j]; re[j] = t;
            t = im[i]; im[i] = im[j]; im[j] = t;
        }
    }
    float sg = inverse ? -1.0f : 1.0f;
    for (size_t len = 2; len <= n; len <<= 1) {
        size_t half = len / 2, step = n / len;
        for (size_t i = 0; i < n; i += len) {
            for (size_t k = 0; k < half; ++k) {
                float wr = tw[2 * k * step], wi = sg * tw[2 * k * step + 1];
                size_t a = i + k, b = a + half;
                float xr = re[b] * wr - im[b] * wi, xi = re[b] * wi + im[b] * wr;
                re[b] = re[a] - xr; im[b] = im[a] - xi;
                re[a] += xr; im[a] += xi;
            }
        }
    }
}

void wad_biquad(int type, double f, double q, double g, double c[5]) {
    static const double PASS[5] = { 1, 0, 0, 0, 0 }, STOP[5] = { 0, 0, 0, 0, 0 };
    double A = wad_exp2(g / 40.0 * 3.32192809488736234787), G = A * A;
    if (!(f > 0.0)) f = 0.0;
    if (f > 1.0) f = 1.0;
    if (f == 0.0 || f == 1.0) {               /* the limits, where the formulas divide by nothing useful */
        int hi = f == 1.0;
        memcpy(c, PASS, sizeof PASS);
        switch (type) {
        case 0: if (!hi) memcpy(c, STOP, sizeof STOP); break;
        case 1: if (hi) memcpy(c, STOP, sizeof STOP); break;
        case 2: memcpy(c, STOP, sizeof STOP); break;
        case 3: if (hi) c[0] = G; break;
        case 4: if (!hi) c[0] = G; break;
        default: break;
        }
        return;
    }
    double w = WAD_PI * f, cw = wad_cos(w), sw = wad_sin(w);
    double b0, b1, b2, a0, a1, a2;
    if (type == 0 || type == 1) {             /* Q is in dB here */
        double al = sw / (2.0 * wad_exp2(q / 20.0 * 3.32192809488736234787));
        double k = type == 0 ? 1.0 - cw : 1.0 + cw;
        b0 = b2 = k / 2.0; b1 = type == 0 ? k : -k;
        a0 = 1.0 + al; a1 = -2.0 * cw; a2 = 1.0 - al;
    } else if (type == 3 || type == 4) {
        double s = type == 3 ? 1.0 : -1.0, al = sw / 2.0 * sqrt(2.0), r = 2.0 * sqrt(A) * al;
        b0 = A * ((A + 1) - s * (A - 1) * cw + r);
        b1 = s * 2.0 * A * ((A - 1) - s * (A + 1) * cw);
        b2 = A * ((A + 1) - s * (A - 1) * cw - r);
        a0 = (A + 1) + s * (A - 1) * cw + r;
        a1 = -s * 2.0 * ((A - 1) + s * (A + 1) * cw);
        a2 = (A + 1) + s * (A - 1) * cw - r;
    } else {
        if (!(q > 0.0)) {                     /* the limit as Q goes to 0 */
            memcpy(c, PASS, sizeof PASS);
            if (type == 5) c[0] = G;
            else if (type == 6) c[0] = 0.0;
            else if (type == 7) c[0] = -1.0;
            return;
        }
        double al = sw / (2.0 * q);
        b1 = a1 = -2.0 * cw; a0 = 1.0 + al; a2 = 1.0 - al;
        if (type == 2) { b0 = al; b1 = 0.0; b2 = -al; }
        else if (type == 5) { b0 = 1.0 + al * A; b2 = 1.0 - al * A; a0 = 1.0 + al / A; a2 = 1.0 - al / A; }
        else if (type == 6) { b0 = b2 = 1.0; }
        else { b0 = 1.0 - al; b2 = 1.0 + al; }
    }
    c[0] = b0 / a0; c[1] = b1 / a0; c[2] = b2 / a0; c[3] = a1 / a0; c[4] = a2 / a0;
}

size_t wad_resampled(size_t n, double from, double to) { return (size_t)ceil((double)n * to / from); }

int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to) {
    if (from == to) { memcpy(out, in, (m < n ? m : n) * sizeof *out); return 0; }
    enum { PHASES = 256 };
    double cut = to < from ? to / from : 1.0;
    int half = (int)ceil(16.0 / cut), taps = 2 * half;
    if (half > 4096) return -1;
    float *h = (float *)calloc((size_t)(PHASES + 1) * (size_t)taps, sizeof *h);
    if (h == NULL) return -1;
    for (int p = 0; p <= PHASES; ++p) {
        double sum = 0.0;
        for (int k = 0; k < taps; ++k) {
            double x = (double)(k - half + 1) - (double)p / PHASES, w = x / half;
            double s = x == 0.0 ? 1.0 : wad_sin(WAD_PI * x * cut) / (WAD_PI * x * cut);
            double v = fabs(w) >= 1.0 ? 0.0 : s * (0.42 + 0.5 * wad_cos(WAD_PI * w) + 0.08 * wad_cos(2.0 * WAD_PI * w));
            h[p * taps + k] = (float)v;
            sum += v;
        }
        for (int k = 0; k < taps; ++k) h[p * taps + k] = (float)(h[p * taps + k] / sum);
    }
    for (size_t i = 0; i < m; ++i) {
        double t = (double)i * from / to, f = floor(t);
        long at = (long)f - half + 1;
        const float *q = h + (size_t)((t - f) * PHASES + 0.5) * (size_t)taps;
        float s = 0.0f;
        for (int k = 0; k < taps; ++k) if (at + k >= 0 && (size_t)(at + k) < n) s += in[at + k] * q[k];
        out[i] = s;
    }
    free(h);
    return 0;
}
