# include: mse_player

*Community 8 | 28 files | cohesion 0.57*

## Definition

This community groups 28 file(s) rooted at `include` with dominant language c (cohesion 0.57). Central symbols: `AUDIO_LEAD_US`, `AUS_PIPE_HLS`, `AUS_PIPE_LIVE`, `AUS_PLAYERS`, `AUS_RETRY_MS`, `CI_COND_MAX`, `CI_LM_ALL`, `CI_LM_SKIP`. Core file: `tests/test_tab.c` (233 symbols). Documented purpose: fuzz_css_import -- hostile stylesheet text through the @import prelude reader.

## Files

### `include` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/audio_sink.h` | h | utility | 8 | no |
| `include/css_import.h` | h | utility | 17 | no |
| `include/fmp4.h` | h | utility | 14 | no |
| `include/media_decoder.h` | h | utility | 12 | no |
| `include/media_frames.h` | h | utility | 20 | no |

### `src` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/audio_sink.c` | c | utility | 8 | no |
| `src/css_import.c` | c | utility | 19 | yes |
| `src/fmp4.c` | c | utility | 33 | no |
| `src/media_frames.c` | c | utility | 8 | no |
| `src/media_frames_run.c` | c | utility | 6 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_css_import.c` | c | testing | 23 | yes |
| `tests/test_media_decoder.c` | c | testing | 6 | no |
| `tests/test_media_frames.c` | c | testing | 14 | yes |
| `tests/test_mse.c` | c | testing | 19 | yes |
| `tests/test_tab.c` | c | testing | 233 | no |

### `fuzz` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_css_import.c` | c | utility | 4 | yes |
| `fuzz/fuzz_fmp4.c` | c | utility | 2 | no |
| `fuzz/fuzz_html_parse.c` | c | utility | 0 | no |
| `fuzz/fuzz_media_frames.c` | c | utility | 5 | no |
| `fuzz/fuzz_mse_wire.c` | c | utility | 4 | no |

*... and 8 more files in this community.*


## Key Symbols

- `fz_out` (struct, `fuzz/fuzz_css_import.c:13`)
- `fz_emit` (function, `fuzz/fuzz_css_import.c:15`) `static int fz_emit(void *ctx, const char *s, size_t n)`
- `fz_resolve` (function, `fuzz/fuzz_css_import.c:25`) `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, s` - ctx != NULL: fail. Otherwise a hostile resolver: joins with braces and comment * openers, the worst
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_import.c:50`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `QUOTA` (macro, `fuzz/fuzz_fmp4.c:16`) `#define QUOTA`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_fmp4.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `src` (struct, `fuzz/fuzz_media_frames.c:12`)
- `rd` (function, `fuzz/fuzz_media_frames.c:13`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:20`)
- `wr` (function, `fuzz/fuzz_media_frames.c:21`) `static int wr(void *c, void *buf, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:34`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `FREEDOM_CSS_IMPORT_H` (macro, `include/css_import.h:2`) `#define FREEDOM_CSS_IMPORT_H`
- `CI_URL_MAX` (macro, `include/css_import.h:19`) `#define CI_URL_MAX`
- `CI_COND_MAX` (macro, `include/css_import.h:20`) `#define CI_COND_MAX`
- `CI_MAX_DEPTH` (macro, `include/css_import.h:21`) `#define CI_MAX_DEPTH`
- `CI_MAX_PER_PAGE` (macro, `include/css_import.h:22`) `#define CI_MAX_PER_PAGE`
- `CI_MAX_PER_SHEET` (macro, `include/css_import.h:23`) `#define CI_MAX_PER_SHEET`
- `url` (type_alias, `include/css_import.h:24`) `typedef struct ci_import { char url[CI_URL_MAX];` - css_import -- pure reader of a stylesheet's @import prelude (spec/css_import.md).  No I/O, no alloca

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 31
- Cross-boundary resolved imports (EXTRACTED): 23

## Connections

- [EXTRACTED] depends_on community 8 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_html_parse.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 0 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/media_decoder.h.

## Risks

- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)

## Open Questions

- Why do 21 file(s) lack file-level docs (e.g. `fuzz/fuzz_fmp4.c`)? What purpose do they serve?
- What would break if the most connected file in include: mse_player changed?
- Should include: mse_player be split, given cohesion 0.57?

## Sources

- `fuzz/fuzz_css_import.c`
- `fuzz/fuzz_fmp4.c`
- `fuzz/fuzz_html_parse.c`
- `fuzz/fuzz_media_frames.c`
- `fuzz/fuzz_mse_wire.c`
- `include/audio_sink.h`
- `include/css_import.h`
- `include/fmp4.h`
- `include/media_decoder.h`
- `include/media_frames.h`
- `include/mse_player.h`
- `include/mse_store.h`
- `include/mse_wire.h`
- `src/audio_sink.c`
- `src/css_import.c`
- `src/fmp4.c`
- `src/media_frames.c`
- `src/media_frames_run.c`
- `src/mse_player.c`
- `src/mse_store.c`
- *... and 8 more*
