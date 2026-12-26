# include: media_probe

*Community 19 | 6 files | cohesion 0.83*

## Definition

This community groups 6 file(s) rooted at `include` with dominant language c (cohesion 0.83). Central symbols: `FREEDOM_MEDIA_PROBE_AUDIO_H`, `FREEDOM_MEDIA_PROBE_H`, `LLVMFuzzerTestOneInput`, `MPR_MAX_BOXES`, `MPR_MAX_DEPTH`, `MPR_MAX_DIM`, `MPR_MAX_DURATION_S`, `OGG_PAGE`. Core file: `src/media_probe.c` (15 symbols).

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_media_probe.c` | c | utility | 1 | no |
| `include/media_probe.h` | h | utility | 9 | no |
| `include/media_probe_audio.h` | h | utility | 2 | no |
| `src/media_probe.c` | c | utility | 15 | no |
| `src/media_probe_audio.c` | c | utility | 14 | no |
| `tests/test_media_probe.c` | c | testing | 11 | no |

## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_probe.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_MEDIA_PROBE_H` (macro, `include/media_probe.h:2`) `#define FREEDOM_MEDIA_PROBE_H`
- `MPR_MAX_DEPTH` (macro, `include/media_probe.h:16`) `#define MPR_MAX_DEPTH`
- `MPR_MAX_BOXES` (macro, `include/media_probe.h:17`) `#define MPR_MAX_BOXES`
- `MPR_MAX_DIM` (macro, `include/media_probe.h:18`) `#define MPR_MAX_DIM`
- `MPR_MAX_DURATION_S` (macro, `include/media_probe.h:19`) `#define MPR_MAX_DURATION_S`
- `mpr_container` (enum, `include/media_probe.h:21`)
- `container` (type_alias, `include/media_probe.h:22`) `typedef struct mpr_info { mpr_container container;`
- `mpr_info` (struct, `include/media_probe.h:23`)
- `mpr_status` (enum, `include/media_probe.h:30`)
- `FREEDOM_MEDIA_PROBE_AUDIO_H` (macro, `include/media_probe_audio.h:2`) `#define FREEDOM_MEDIA_PROBE_AUDIO_H`
- `mpra_probe` (function, `include/media_probe_audio.h:19`) `int mpra_probe(const uint8_t *d, size_t n, double *seconds);` - 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller * bou
- `be32` (function, `src/media_probe.c:10`) `static uint32_t be32(const uint8_t *p)`
- `be64` (function, `src/media_probe.c:13`) `static uint64_t be64(const uint8_t *p)`
- `boxes` (type_alias, `src/media_probe.c:14`) `typedef struct walk { int boxes;`
- `walk` (struct, `src/media_probe.c:15`)
- `set_duration` (function, `src/media_probe.c:17`) `static void set_duration(mpr_info *o, double d)`
- `set_dims` (function, `src/media_probe.c:20`) `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
- `mp4_walk` (function, `src/media_probe.c:29`) `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *` - typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_
- `is_mp4` (function, `src/media_probe.c:78`) `static int is_mp4(const uint8_t *d, size_t n)`
- `vint` (function, `src/media_probe.c:88`) `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int` - off += (size_t)size; } } static int is_mp4(const uint8_t *d, size_t n) { if (n < 8) return 0; const
- `ebml_uint` (function, `src/media_probe.c:102`) `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
- `ebml_float` (function, `src/media_probe.c:108`) `static double ebml_float(const uint8_t *p, size_t n)`
- `scale` (type_alias, `src/media_probe.c:113`) `typedef struct mkv { uint64_t scale;`
- `mkv` (struct, `src/media_probe.c:114`)
- `mkv_walk` (function, `src/media_probe.c:116`) `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,`
- `mpr_probe` (function, `src/media_probe.c:162`) `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`
- `le32` (function, `src/media_probe_audio.c:8`) `static uint32_t le32(const uint8_t *p)`
- `be32` (function, `src/media_probe_audio.c:9`) `static uint32_t be32(const uint8_t *p)`
- `le64` (function, `src/media_probe_audio.c:10`) `static uint64_t le64(const uint8_t *p)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 5
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 6 file(s) lack file-level docs (e.g. `fuzz/fuzz_media_probe.c`)? What purpose do they serve?
- What would break if the most connected file in include: media_probe changed?
- Should include: media_probe be split, given cohesion 0.83?

## Sources

- `fuzz/fuzz_media_probe.c`
- `include/media_probe.h`
- `include/media_probe_audio.h`
- `src/media_probe.c`
- `src/media_probe_audio.c`
- `tests/test_media_probe.c`
