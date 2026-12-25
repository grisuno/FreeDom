#ifndef FREEDOM_WA_DSP_H
#define FREEDOM_WA_DSP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter
 * design with one answer on every machine. Pure.
 */

#include <stddef.h>

#define WAD_PI 3.14159265358979323846

double wad_sin(double x);
double wad_cos(double x);
double wad_atan2(double y, double x);
double wad_exp2(double x);              /* clamped: never inf for a finite x */
double wad_log2(double x);              /* x <= 0 gives -1074 */
double wad_pow(double a, double b);     /* a <= 0 gives 0 */
double wad_exp(double x);

/* In-place complex FFT of n = 2^k <= 32768; inverse is unscaled. tw: n/2 pairs from wad_twiddle. */
void wad_twiddle(float *tw, size_t n);
void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse);

/* The biquad of Web Audio (type as WAU_K_TYPE): b0 b1 b2 a1 a2, a0 = 1. f in 0..1 of Nyquist. */
void wad_biquad(int type, double f, double q, double gain_db, double c[5]);

/* n samples at `from` Hz as m = wad_resampled(n, from, to) at `to` Hz, by a windowed sinc. 0 or -1 (OOM). */
size_t wad_resampled(size_t n, double from, double to);
int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to);

#endif /* FREEDOM_WA_DSP_H */
