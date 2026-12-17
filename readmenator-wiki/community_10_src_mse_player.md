# src: mse_player

*Community 10 | 24 files | cohesion 0.64*

## Definition

This community groups 24 file(s) rooted at `src` with dominant language c (cohesion 0.64). Central symbols: `AUDIO_LEAD_US`, `AUS_PIPE_HLS`, `AUS_PIPE_LIVE`, `AUS_PLAYERS`, `AUS_RETRY_MS`, `CANARY`, `F4_MAX_BOXES`, `F4_MAX_DEPTH`. Core file: `src/mse_player.c` (51 symbols). Documented purpose: fuzz_media_convert -- one converter across frames of hostile geometry and pixel format.

## Files

### `src` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/audio_sink.c` | c | utility | 8 | no |
| `src/fmp4.c` | c | utility | 33 | no |
| `src/media_convert.c` | c | utility | 10 | yes |
| `src/media_decoder.c` | c | utility | 26 | no |
| `src/media_frames_run.c` | c | utility | 6 | no |
| `src/mse_player.c` | c | utility | 51 | no |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/audio_sink.h` | h | utility | 8 | no |
| `include/fmp4.h` | h | utility | 14 | no |
| `include/media_convert.h` | h | utility | 8 | no |
| `include/media_decoder.h` | h | utility | 12 | no |
| `include/mse_player.h` | h | utility | 13 | no |
| `include/mse_store.h` | h | data_access | 20 | no |

### `tests` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_media_convert.c` | c | testing | 12 | yes |
| `tests/test_media_decoder.c` | c | testing | 6 | no |
| `tests/test_media_frames.c` | c | testing | 14 | yes |
| `tests/test_mse.c` | c | testing | 19 | yes |
| `tests/tiny_mp4.h` | h | testing | 0 | yes |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_fmp4.c` | c | utility | 2 | no |
| `fuzz/fuzz_media_convert.c` | c | utility | 3 | yes |
| `fuzz/fuzz_mse_wire.c` | c | utility | 4 | no |

*... and 4 more files in this community.*


## Key Symbols

- `QUOTA` (macro, `fuzz/fuzz_fmp4.c:16`) `#define QUOTA`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_fmp4.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FMZ_CANARY` (macro, `fuzz/fuzz_media_convert.c:10`) `#define FMZ_CANARY`
- `FMZ_MAX` (macro, `fuzz/fuzz_media_convert.c:11`) `#define FMZ_MAX`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_convert.c:16`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `io` (struct, `fuzz/fuzz_mse_wire.c:14`)
- `rd` (function, `fuzz/fuzz_mse_wire.c:16`) `static int rd(void *c, void *b, size_t n)`
- `wr` (function, `fuzz/fuzz_mse_wire.c:23`) `static int wr(void *c, void *b, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_mse_wire.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_AUDIO_SINK_H` (macro, `include/audio_sink.h:2`) `#define FREEDOM_AUDIO_SINK_H`
- `AUS_PIPE_HLS` (macro, `include/audio_sink.h:19`) `#define AUS_PIPE_HLS`
- `AUS_PIPE_LIVE` (macro, `include/audio_sink.h:20`) `#define AUS_PIPE_LIVE`
- `pid` (type_alias, `include/audio_sink.h:21`) `typedef struct aus_sink { pid_t pid;` - audio_sink -- S16LE PCM into the system's player (spec/media_decoder.md, Audio): pw-play, then papla
- `aus_sink` (struct, `include/audio_sink.h:22`)
- `aus_init` (function, `include/audio_sink.h:31`) `void aus_init(aus_sink *s, int pipe_bytes);`
- `aus_play` (function, `include/audio_sink.h:33`) `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uin` - #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs catch-up bursts #define AUS_
- `aus_stop` (function, `include/audio_sink.h:35`) `void aus_stop(aus_sink *s);` - typedef struct aus_sink { pid_t    pid;          /* player child, 0 = none int      fd;           /*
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

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 25
- Cross-boundary resolved imports (EXTRACTED): 14

## Connections

- [EXTRACTED] depends_on community 0 <-> 10 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/media_decoder.h.

## Risks

- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)

## Open Questions

- Why do 17 file(s) lack file-level docs (e.g. `fuzz/fuzz_fmp4.c`)? What purpose do they serve?
- What would break if the most connected file in src: mse_player changed?
- Should src: mse_player be split, given cohesion 0.64?

## Sources

- `fuzz/fuzz_fmp4.c`
- `fuzz/fuzz_media_convert.c`
- `fuzz/fuzz_mse_wire.c`
- `include/audio_sink.h`
- `include/fmp4.h`
- `include/media_convert.h`
- `include/media_decoder.h`
- `include/mse_player.h`
- `include/mse_store.h`
- `include/mse_wire.h`
- `src/audio_sink.c`
- `src/fmp4.c`
- `src/media_convert.c`
- `src/media_decoder.c`
- `src/media_frames_run.c`
- `src/mse_player.c`
- `src/mse_store.c`
- `src/mse_wire.c`
- `tests/test_media_convert.c`
- `tests/test_media_decoder.c`
- *... and 4 more*
