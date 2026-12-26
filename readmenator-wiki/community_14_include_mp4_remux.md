# include: mp4_remux

*Community 14 | 14 files | cohesion 0.76*

## Definition

This community groups 14 file(s) rooted at `include` with dominant language c (cohesion 0.76). Central symbols: `CLIP_MP4_H`, `DELTA_FLAGS`, `F4_MAX_BOXES`, `F4_MAX_DEPTH`, `F4_MAX_DIM`, `F4_MAX_SEGMENT`, `F4_MAX_TIME_US`, `F4_MAX_TRACKS`. Core file: `src/mp4_remux.c` (35 symbols). Documented purpose: 3 s, 64x48 at 10 fps, H.264 with B frames (key every 10) + AAC mono 22050 Hz: ffmpeg testsrc + sine, -bf 2 -g 10..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_fmp4.c` | c | utility | 2 | no |
| `fuzz/fuzz_mp4_remux.c` | c | utility | 0 | no |
| `fuzz/fuzz_mse_wire.c` | c | utility | 4 | no |
| `include/fmp4.h` | h | utility | 14 | no |
| `include/mp4_remux.h` | h | utility | 7 | no |
| `include/mse_store.h` | h | data_access | 21 | no |
| `include/mse_wire.h` | h | utility | 24 | no |
| `src/fmp4.c` | c | utility | 33 | no |
| `src/mp4_remux.c` | c | utility | 35 | no |
| `src/mse_store.c` | c | data_access | 12 | no |
| `src/mse_wire.c` | c | utility | 10 | no |
| `tests/clip_mp4.h` | h | testing | 1 | yes |
| `tests/test_mp4_remux.c` | c | testing | 7 | yes |
| `tests/test_mse.c` | c | testing | 20 | yes |

## Key Symbols

- `QUOTA` (macro, `fuzz/fuzz_fmp4.c:16`) `#define QUOTA`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_fmp4.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `io` (struct, `fuzz/fuzz_mse_wire.c:14`)
- `rd` (function, `fuzz/fuzz_mse_wire.c:16`) `static int rd(void *c, void *b, size_t n)`
- `wr` (function, `fuzz/fuzz_mse_wire.c:23`) `static int wr(void *c, void *b, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_mse_wire.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_FMP4_H` (macro, `include/fmp4.h:2`) `#define FREEDOM_FMP4_H`
- `F4_MAX_TRACKS` (macro, `include/fmp4.h:16`) `#define F4_MAX_TRACKS`
- `F4_MAX_DEPTH` (macro, `include/fmp4.h:17`) `#define F4_MAX_DEPTH`
- `F4_MAX_BOXES` (macro, `include/fmp4.h:18`) `#define F4_MAX_BOXES`
- `F4_MAX_DIM` (macro, `include/fmp4.h:19`) `#define F4_MAX_DIM`
- `F4_MAX_TIME_US` (macro, `include/fmp4.h:20`) `#define F4_MAX_TIME_US`
- `F4_MAX_SEGMENT` (macro, `include/fmp4.h:22`) `#define F4_MAX_SEGMENT`
- `default_dur` (type_alias, `include/fmp4.h:23`) `typedef struct f4_track { uint32_t id, timescale, default_dur;` - fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization and media segment
- `f4_track` (struct, `include/fmp4.h:24`)
- `t` (type_alias, `include/fmp4.h:29`) `typedef struct f4_init { f4_track t[F4_MAX_TRACKS];`
- `f4_init` (struct, `include/fmp4.h:30`)
- `f4_kind` (enum, `include/fmp4.h:37`)
- `len` (type_alias, `include/fmp4.h:44`) `typedef struct f4_seg { size_t len;`
- `f4_seg` (struct, `include/fmp4.h:45`)
- `FREEDOM_MP4_REMUX_H` (macro, `include/mp4_remux.h:2`) `#define FREEDOM_MP4_REMUX_H`
- `MRX_MAX_SAMPLES` (macro, `include/mp4_remux.h:16`) `#define MRX_MAX_SAMPLES`
- `MRX_MAX_DEPTH` (macro, `include/mp4_remux.h:17`) `#define MRX_MAX_DEPTH`
- `MRX_MAX_BOXES` (macro, `include/mp4_remux.h:18`) `#define MRX_MAX_BOXES`
- `MRX_FRAG_MS` (macro, `include/mp4_remux.h:19`) `#define MRX_FRAG_MS`
- `mrx_kind` (enum, `include/mp4_remux.h:21`)
- `mrx_status` (enum, `include/mp4_remux.h:23`)
- `FREEDOM_MSE_STORE_H` (macro, `include/mse_store.h:2`) `#define FREEDOM_MSE_STORE_H`
- `MST_MAX_SEGS` (macro, `include/mse_store.h:17`) `#define MST_MAX_SEGS`
- `MST_MAX_INITS` (macro, `include/mse_store.h:18`) `#define MST_MAX_INITS`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 16
- Cross-boundary resolved imports (EXTRACTED): 5

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)

## Open Questions

- Why do 11 file(s) lack file-level docs (e.g. `fuzz/fuzz_fmp4.c`)? What purpose do they serve?
- What would break if the most connected file in include: mp4_remux changed?
- Should include: mp4_remux be split, given cohesion 0.76?

## Sources

- `fuzz/fuzz_fmp4.c`
- `fuzz/fuzz_mp4_remux.c`
- `fuzz/fuzz_mse_wire.c`
- `include/fmp4.h`
- `include/mp4_remux.h`
- `include/mse_store.h`
- `include/mse_wire.h`
- `src/fmp4.c`
- `src/mp4_remux.c`
- `src/mse_store.c`
- `src/mse_wire.c`
- `tests/clip_mp4.h`
- `tests/test_mp4_remux.c`
- `tests/test_mse.c`
