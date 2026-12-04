# src: media_decoder

*Community 9 | 14 files | cohesion 0.58*

## Definition

This community groups 14 file(s) rooted at `tests` with dominant language c (cohesion 0.58). Central symbols: `FREEDOM_MEDIA_DECODER_H`, `FREEDOM_MEDIA_FRAMES_H`, `FREEDOM_MSG_PORT_H`, `LLVMFuzzerTestOneInput`, `MD_MAX_CATCHUP_READS`, `MD_MAX_SEGMENT_BYTES`, `MD_PACE_MAX_LAG_MS`, `MD_PACE_MAX_STEP_MS`. Core file: `tests/test_frame_host.c` (41 symbols). Documented purpose: fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_media_frames.c` | c | utility | 5 | no |
| `fuzz/fuzz_msg_port.c` | c | utility | 2 | yes |
| `include/media_decoder.h` | h | utility | 12 | no |
| `include/media_frames.h` | h | utility | 20 | no |
| `include/msg_port.h` | h | utility | 16 | no |
| `src/media_decoder.c` | c | utility | 21 | no |
| `src/media_frames.c` | c | utility | 8 | no |
| `src/media_frames_run.c` | c | utility | 6 | no |
| `src/msg_port.c` | c | utility | 8 | no |
| `tests/test_frame_host.c` | c | testing | 41 | no |
| `tests/test_media_decoder.c` | c | testing | 6 | no |
| `tests/test_media_frames.c` | c | testing | 9 | yes |
| `tests/test_msg_port.c` | c | testing | 6 | yes |
| `tests/tiny_mp4.h` | h | testing | 0 | yes |

## Key Symbols

- `src` (struct, `fuzz/fuzz_media_frames.c:12`)
- `rd` (function, `fuzz/fuzz_media_frames.c:13`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:20`)
- `wr` (function, `fuzz/fuzz_media_frames.c:21`) `static int wr(void *c, void *buf, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:34`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `mch` (struct, `fuzz/fuzz_msg_port.c:9`)
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_msg_port.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_MEDIA_DECODER_H` (macro, `include/media_decoder.h:2`) `#define FREEDOM_MEDIA_DECODER_H`
- `md_cmd` (enum, `include/media_decoder.h:29`) - Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream info, errors)
- `md_resp` (enum, `include/media_decoder.h:38`) - Response tags (decoder → parent). Protocol v2: all PTS travel in MICROSECONDS (int64), computed with
- `MD_MAX_SEGMENT_BYTES` (macro, `include/media_decoder.h:46`) `#define MD_MAX_SEGMENT_BYTES`
- `MD_PACE_MAX_LAG_MS` (macro, `include/media_decoder.h:58`) `#define MD_PACE_MAX_LAG_MS`
- `MD_PACE_MAX_STEP_MS` (macro, `include/media_decoder.h:62`) `#define MD_PACE_MAX_STEP_MS`
- `MD_MAX_CATCHUP_READS` (macro, `include/media_decoder.h:65`) `#define MD_MAX_CATCHUP_READS`
- `epoch_ms` (type_alias, `include/media_decoder.h:66`) `typedef struct md_pacer { uint64_t epoch_ms;` - A forward PTS jump larger than this is treated as a discontinuity and * re-anchors (a hostile PTS mu
- `md_pacer` (struct, `include/media_decoder.h:67`)
- `md_pace_due_ms` (function, `include/media_decoder.h:79`) `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,` - Returns the wall-clock instant (ms) at which the frame carrying pts_us is due for display. First fra
- `media_decoder_run` (function, `include/media_decoder.h:99`) `void media_decoder_run(int out_fd, int cmd_fd);` - Entry point for the decoder child process. Called from main() when argv matches "--media-decoder <ou
- `media_decoder_spawn` (function, `include/media_decoder.h:104`) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` - Spawns a media decoder child via fork+exec. On success stores child pid in *pid, the read-end of the
- `FREEDOM_MEDIA_FRAMES_H` (macro, `include/media_frames.h:2`) `#define FREEDOM_MEDIA_FRAMES_H`
- `MF_MAX_INPUT` (macro, `include/media_frames.h:17`) `#define MF_MAX_INPUT`
- `MF_MAX_FRAMES` (macro, `include/media_frames.h:18`) `#define MF_MAX_FRAMES`
- `MF_STEP_US` (macro, `include/media_frames.h:19`) `#define MF_STEP_US`
- `MF_MAX_SIDE` (macro, `include/media_frames.h:20`) `#define MF_MAX_SIDE`
- `MF_MAX_TOTAL_BYTES` (macro, `include/media_frames.h:21`) `#define MF_MAX_TOTAL_BYTES`
- `MF_DEADLINE_MS` (macro, `include/media_frames.h:22`) `#define MF_DEADLINE_MS`
- `MF_MAX_PTS_US` (macro, `include/media_frames.h:23`) `#define MF_MAX_PTS_US`
- `mf_frame` (struct, `include/media_frames.h:26`) - media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frame
- `pts_us` (type_alias, `include/media_frames.h:26`) `typedef struct mf_frame { int64_t pts_us;` - media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frame
- `f` (type_alias, `include/media_frames.h:31`) `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 15
- Cross-boundary resolved imports (EXTRACTED): 11

## Connections

- [EXTRACTED] depends_on community 0 <-> 9 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/media_decoder.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 10 file(s) lack file-level docs (e.g. `fuzz/fuzz_media_frames.c`)? What purpose do they serve?
- What would break if the most connected file in src: media_decoder changed?
- Should src: media_decoder be split, given cohesion 0.58?

## Sources

- `fuzz/fuzz_media_frames.c`
- `fuzz/fuzz_msg_port.c`
- `include/media_decoder.h`
- `include/media_frames.h`
- `include/msg_port.h`
- `src/media_decoder.c`
- `src/media_frames.c`
- `src/media_frames_run.c`
- `src/msg_port.c`
- `tests/test_frame_host.c`
- `tests/test_media_decoder.c`
- `tests/test_media_frames.c`
- `tests/test_msg_port.c`
- `tests/tiny_mp4.h`
