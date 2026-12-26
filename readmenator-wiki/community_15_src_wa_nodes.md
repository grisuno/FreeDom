# src: wa_nodes

*Community 15 | 10 files | cohesion 0.83*

## Definition

This community groups 10 file(s) rooted at `src` with dominant language c (cohesion 0.83). Central symbols: `ANALYSER_BINS`, `BIG`, `FREEDOM_WA_DSP_H`, `FREEDOM_WEB_AUDIO_H`, `FREEDOM_WEB_AUDIO_INTERNAL_H`, `H`, `IIR_MAX`, `LLVMFuzzerTestOneInput`. Core file: `src/wa_nodes.c` (45 symbols). Documented purpose: Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_web_audio.c` | c | utility | 6 | no |
| `include/wa_dsp.h` | h | utility | 14 | no |
| `include/web_audio.h` | h | utility | 40 | no |
| `src/wa_conv.c` | c | utility | 13 | no |
| `src/wa_dsp.c` | c | utility | 17 | no |
| `src/wa_nodes.c` | c | utility | 45 | no |
| `src/wa_param.c` | c | utility | 17 | no |
| `src/web_audio.c` | c | utility | 38 | no |
| `src/web_audio_internal.h` | h | utility | 38 | yes |
| `tests/test_web_audio.c` | c | testing | 25 | yes |

## Key Symbols

- `in` (struct, `fuzz/fuzz_web_audio.c:16`)
- `u8` (function, `fuzz/fuzz_web_audio.c:17`) `static unsigned u8(in *s)`
- `number` (function, `fuzz/fuzz_web_audio.c:18`) `static double number(in *s)`
- `at` (function, `fuzz/fuzz_web_audio.c:24`) `static double at(in *s)`
- `run` (function, `fuzz/fuzz_web_audio.c:26`) `static uint64_t run(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_web_audio.c:81`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_WA_DSP_H` (macro, `include/wa_dsp.h:2`) `#define FREEDOM_WA_DSP_H`
- `WAD_PI` (macro, `include/wa_dsp.h:15`) `#define WAD_PI`
- `wad_sin` (function, `include/wa_dsp.h:17`) `double wad_sin(double x);`
- `wad_cos` (function, `include/wa_dsp.h:18`) `double wad_cos(double x);`
- `wad_atan2` (function, `include/wa_dsp.h:19`) `double wad_atan2(double y, double x);`
- `wad_exp2` (function, `include/wa_dsp.h:20`) `double wad_exp2(double x);`
- `wad_log2` (function, `include/wa_dsp.h:21`) `double wad_log2(double x);` - wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter desi
- `wad_pow` (function, `include/wa_dsp.h:22`) `double wad_pow(double a, double b);` - wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter desi
- `wad_exp` (function, `include/wa_dsp.h:23`) `double wad_exp(double x);` - wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter desi
- `wad_twiddle` (function, `include/wa_dsp.h:26`) `void wad_twiddle(float *tw, size_t n);` - #include <stddef.h> #define WAD_PI 3.14159265358979323846 double wad_sin(double x); double wad_cos(d
- `wad_fft` (function, `include/wa_dsp.h:27`) `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse);`
- `wad_biquad` (function, `include/wa_dsp.h:30`) `void wad_biquad(int type, double f, double q, double gain_db, double c[5]);` - double wad_sin(double x); double wad_cos(double x); double wad_atan2(double y, double x); double wad
- `wad_resampled` (function, `include/wa_dsp.h:33`) `size_t wad_resampled(size_t n, double from, double to);` - double wad_atan2(double y, double x); double wad_exp2(double x);              /* clamped: never inf
- `wad_resample` (function, `include/wa_dsp.h:34`) `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, d`
- `FREEDOM_WEB_AUDIO_H` (macro, `include/web_audio.h:2`) `#define FREEDOM_WEB_AUDIO_H`
- `WAU_QUANTUM` (macro, `include/web_audio.h:17`) `#define WAU_QUANTUM`
- `WAU_MAX_NODES` (macro, `include/web_audio.h:18`) `#define WAU_MAX_NODES`
- `WAU_MAX_CH` (macro, `include/web_audio.h:19`) `#define WAU_MAX_CH`
- `WAU_MAX_EVENTS` (macro, `include/web_audio.h:20`) `#define WAU_MAX_EVENTS`
- `WAU_MAX_CONNS` (macro, `include/web_audio.h:21`) `#define WAU_MAX_CONNS`
- `WAU_MAX_SAMPLES` (macro, `include/web_audio.h:22`) `#define WAU_MAX_SAMPLES`
- `WAU_MAX_DELAY_S` (macro, `include/web_audio.h:23`) `#define WAU_MAX_DELAY_S`
- `WAU_MIN_RATE` (macro, `include/web_audio.h:24`) `#define WAU_MIN_RATE`
- `WAU_MAX_RATE` (macro, `include/web_audio.h:25`) `#define WAU_MAX_RATE`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 10
- Cross-boundary resolved imports (EXTRACTED): 2

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 8 file(s) lack file-level docs (e.g. `fuzz/fuzz_web_audio.c`)? What purpose do they serve?
- What would break if the most connected file in src: wa_nodes changed?
- Should src: wa_nodes be split, given cohesion 0.83?

## Sources

- `fuzz/fuzz_web_audio.c`
- `include/wa_dsp.h`
- `include/web_audio.h`
- `src/wa_conv.c`
- `src/wa_dsp.c`
- `src/wa_nodes.c`
- `src/wa_param.c`
- `src/web_audio.c`
- `src/web_audio_internal.h`
- `tests/test_web_audio.c`
