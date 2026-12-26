# include: bui_window

*Community 1 | 118 files | cohesion 0.55*

## Definition

This community groups 118 file(s) rooted at `tests` with dominant language c (cohesion 0.55). Central symbols: `AA_QUEUE_MAX`, `ABSENT`, `AUDIO_LEAD_US`, `AUS_PIPE_HLS`, `AUS_PIPE_LIVE`, `AUS_PLAYERS`, `AUS_RETRY_MS`, `BB_BOX_MAX`. Core file: `tests/test_tab.c` (279 symbols). Documented purpose: fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md)..

## Files

### `tests` (37 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_block_flow.c` | c | testing | 8 | no |
| `tests/test_blur_cache.c` | c | testing | 5 | yes |
| `tests/test_box_blur.c` | c | testing | 15 | no |
| `tests/test_box_hit.c` | c | testing | 8 | no |
| `tests/test_exact_key.c` | c | testing | 6 | no |

### `include` (34 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/audio_sink.h` | h | utility | 8 | no |
| `include/block_flow.h` | h | utility | 4 | yes |
| `include/blur_cache.h` | h | infrastructure | 7 | yes |
| `include/box_blur.h` | h | utility | 5 | yes |
| `include/box_hit.h` | h | utility | 4 | no |

### `src` (28 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/audio_sink.c` | c | utility | 8 | no |
| `src/block_flow.c` | c | utility | 4 | yes |
| `src/blur_cache.c` | c | infrastructure | 12 | yes |
| `src/box_blur.c` | c | utility | 9 | no |
| `src/box_hit.c` | c | utility | 8 | no |

### `fuzz` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_blur_cache.c` | c | infrastructure | 1 | yes |
| `fuzz/fuzz_box_blur.c` | c | utility | 2 | yes |
| `fuzz/fuzz_box_hit.c` | c | utility | 3 | no |
| `fuzz/fuzz_exact_key.c` | c | utility | 1 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_window.h` | h | utility | 97 | no |

*... and 98 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_blur_cache.c:8`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `ref_line` (function, `fuzz/fuzz_box_blur.c:12`) `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_blur.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXR` (macro, `fuzz/fuzz_box_hit.c:13`) `#define MAXR`
- `valid_in` (function, `fuzz/fuzz_box_hit.c:15`) `static int valid_in(const bh_rect *b, double px, double py)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_hit.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_exact_key.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `shadow` (struct, `fuzz/fuzz_ext_msg.c:14`)
- `find` (function, `fuzz/fuzz_ext_msg.c:18`) `static shadow *find(uint64_t id)`
- `live` (function, `fuzz/fuzz_ext_msg.c:23`) `static size_t live(void)`
- `pshadow` (struct, `fuzz/fuzz_ext_msg.c:26`) - #include "ext_msg.h" typedef struct { uint64_t id, local; uint32_t from, to; uint16_t ext; int open;
- `pwin` (function, `fuzz/fuzz_ext_msg.c:30`) `static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local)`
- `pbg` (function, `fuzz/fuzz_ext_msg.c:35`) `static pshadow *pbg(uint16_t ext, uint64_t id)`
- `plive` (function, `fuzz/fuzz_ext_msg.c:40`) `static size_t plive(void)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_msg.c:42`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `MAXP` (macro, `fuzz/fuzz_find_text.c:9`) `#define MAXP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_find_text.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_group_index.c:9`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `fr` (function, `fuzz/fuzz_img_memo.c:12`) `static void fr(void *v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_img_memo.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_input_queue.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `KEYS` (macro, `fuzz/fuzz_mask_cache.c:13`) `#define KEYS`
- `key_for` (function, `fuzz/fuzz_mask_cache.c:15`) `static mkc_key key_for(unsigned id, int w, int h)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_mask_cache.c:21`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `src` (struct, `fuzz/fuzz_media_frames.c:13`)
- `rd` (function, `fuzz/fuzz_media_frames.c:14`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:21`)
- `wr` (function, `fuzz/fuzz_media_frames.c:22`) `static int wr(void *c, void *buf, size_t n)`
- `sound` (function, `fuzz/fuzz_media_frames.c:35`) `static void sound(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:49`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 150
- Cross-boundary resolved imports (EXTRACTED): 121

## Connections

- [EXTRACTED] depends_on community 5 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.

## Risks

- [taint medium] `fuzz/fuzz_input_queue.c` -> `fuzz/fuzz_input_queue.c` via `input` (0 hops)
- [taint medium] `fuzz/fuzz_input_queue.c` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/tab.h` via `input` (0 hops)
- [taint medium] `include/tab.h` -> `include/web_storage.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/scroll_req.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css_motion.h` via `input` (2 hops)

## Open Questions

- Why do 74 file(s) lack file-level docs (e.g. `fuzz/fuzz_box_hit.c`)? What purpose do they serve?
- Is the dangerous import `input` in `fuzz/fuzz_input_queue.c` still required, or can it be isolated?
- What would break if the most connected file in include: bui_window changed?
- Should include: bui_window be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_blur_cache.c`
- `fuzz/fuzz_box_blur.c`
- `fuzz/fuzz_box_hit.c`
- `fuzz/fuzz_exact_key.c`
- `fuzz/fuzz_ext_msg.c`
- `fuzz/fuzz_find_text.c`
- `fuzz/fuzz_frame_broker.c`
- `fuzz/fuzz_group_index.c`
- `fuzz/fuzz_img_memo.c`
- `fuzz/fuzz_input_queue.c`
- `fuzz/fuzz_line_break.c`
- `fuzz/fuzz_mask_cache.c`
- `fuzz/fuzz_media_frames.c`
- `fuzz/fuzz_msg_port.c`
- `fuzz/fuzz_nav_token.c`
- `fuzz/fuzz_popup_link.c`
- `fuzz/fuzz_scroll_req.c`
- `fuzz/fuzz_smooth_scroll.c`
- `gui/bui_window.h`
- `include/audio_sink.h`
- *... and 98 more*
