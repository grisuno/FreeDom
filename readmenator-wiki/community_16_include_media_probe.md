# include: media_probe

*Community 16 | 4 files | cohesion 0.75*

## Definition

This community groups 4 file(s) rooted at `include` with dominant language c (cohesion 0.75). Central symbols: `FREEDOM_MEDIA_PROBE_H`, `LLVMFuzzerTestOneInput`, `MPR_MAX_BOXES`, `MPR_MAX_DEPTH`, `MPR_MAX_DIM`, `MPR_MAX_DURATION_S`, `be32`, `be64`. Core file: `src/media_probe.c` (15 symbols).

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_media_probe.c` | c | utility | 1 | no |
| `include/media_probe.h` | h | utility | 9 | no |
| `src/media_probe.c` | c | utility | 15 | no |
| `tests/test_media_probe.c` | c | testing | 9 | no |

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
- `be32` (function, `src/media_probe.c:9`) `static uint32_t be32(const uint8_t *p)`
- `be64` (function, `src/media_probe.c:12`) `static uint64_t be64(const uint8_t *p)`
- `boxes` (type_alias, `src/media_probe.c:13`) `typedef struct walk { int boxes;`
- `walk` (struct, `src/media_probe.c:14`)
- `set_duration` (function, `src/media_probe.c:16`) `static void set_duration(mpr_info *o, double d)`
- `set_dims` (function, `src/media_probe.c:19`) `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
- `mp4_walk` (function, `src/media_probe.c:28`) `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *` - typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_
- `is_mp4` (function, `src/media_probe.c:77`) `static int is_mp4(const uint8_t *d, size_t n)`
- `vint` (function, `src/media_probe.c:87`) `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int` - off += (size_t)size; } } static int is_mp4(const uint8_t *d, size_t n) { if (n < 8) return 0; const
- `ebml_uint` (function, `src/media_probe.c:101`) `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
- `ebml_float` (function, `src/media_probe.c:107`) `static double ebml_float(const uint8_t *p, size_t n)`
- `scale` (type_alias, `src/media_probe.c:112`) `typedef struct mkv { uint64_t scale;`
- `mkv` (struct, `src/media_probe.c:113`)
- `mkv_walk` (function, `src/media_probe.c:115`) `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,`
- `mpr_probe` (function, `src/media_probe.c:161`) `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`
- `put32` (function, `tests/test_media_probe.c:14`) `static size_t put32(uint8_t *p, uint32_t v)`
- `box` (function, `tests/test_media_probe.c:15`) `static size_t box(uint8_t *p, const char *type, const uint8_t *payload, size_t n`
- `make_mp4` (function, `tests/test_media_probe.c:23`) `static size_t make_mp4(uint8_t *out, int v1, uint32_t w, uint32_t h, const char` - #include <cmocka.h> #include "media_probe.h" static size_t put32(uint8_t *p, uint32_t v) { p[0] = v
- `test_mp4_v0_and_v1` (function, `tests/test_media_probe.c:53`) `static void test_mp4_v0_and_v1(void **state)`
- `test_mp4_hostile_sizes` (function, `tests/test_media_probe.c:76`) `static void test_mp4_hostile_sizes(void **state)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 4 file(s) lack file-level docs (e.g. `fuzz/fuzz_media_probe.c`)? What purpose do they serve?
- What would break if the most connected file in include: media_probe changed?
- Should include: media_probe be split, given cohesion 0.75?

## Sources

- `fuzz/fuzz_media_probe.c`
- `include/media_probe.h`
- `src/media_probe.c`
- `tests/test_media_probe.c`
