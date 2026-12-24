# include: bui_window

*Community 1 | 112 files | cohesion 0.55*

## Definition

This community groups 112 file(s) rooted at `include` with dominant language c (cohesion 0.55). Central symbols: `AA_QUEUE_MAX`, `ABSENT`, `BB_BOX_MAX`, `BB_MAX_PIXELS`, `BLOCK`, `CHECK`, `CVT_MAX_FAMILY`, `CVT_MAX_PATH`. Core file: `gui/bui_window.h` (87 symbols). Documented purpose: fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md)..

## Files

### `include` (32 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/block_flow.h` | h | utility | 4 | yes |
| `include/blur_cache.h` | h | infrastructure | 7 | yes |
| `include/box_blur.h` | h | utility | 5 | yes |
| `include/box_hit.h` | h | utility | 4 | no |
| `include/canvas_text.h` | h | utility | 13 | no |

### `tests` (32 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_block_flow.c` | c | testing | 8 | no |
| `tests/test_blur_cache.c` | c | testing | 5 | yes |
| `tests/test_box_blur.c` | c | testing | 15 | no |
| `tests/test_box_hit.c` | c | testing | 6 | no |
| `tests/test_canvas_text.c` | c | testing | 7 | yes |

### `src` (27 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/block_flow.c` | c | utility | 4 | yes |
| `src/blur_cache.c` | c | infrastructure | 12 | yes |
| `src/box_blur.c` | c | utility | 9 | no |
| `src/box_hit.c` | c | utility | 6 | no |
| `src/canvas_text.c` | c | utility | 32 | yes |

### `fuzz` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_blur_cache.c` | c | infrastructure | 1 | yes |
| `fuzz/fuzz_box_blur.c` | c | utility | 2 | yes |
| `fuzz/fuzz_box_hit.c` | c | utility | 3 | no |
| `fuzz/fuzz_canvas_text.c` | c | utility | 3 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_window.h` | h | utility | 87 | no |

*... and 92 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_blur_cache.c:8`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `ref_line` (function, `fuzz/fuzz_box_blur.c:12`) `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_blur.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXR` (macro, `fuzz/fuzz_box_hit.c:13`) `#define MAXR`
- `valid_in` (function, `fuzz/fuzz_box_hit.c:15`) `static int valid_in(const bh_rect *b, double px, double py)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_hit.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `CHECK` (macro, `fuzz/fuzz_canvas_text.c:14`) `#define CHECK(c)`
- `slow_check` (function, `fuzz/fuzz_canvas_text.c:16`) `static int slow_check(const float *p, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas_text.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_doc_title.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_download.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `mch` (struct, `fuzz/fuzz_msg_port.c:9`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 129
- Cross-boundary resolved imports (EXTRACTED): 106

## Connections

- [EXTRACTED] depends_on community 1 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_table_layout.c imports include/pres_hints.h.
- [EXTRACTED] depends_on community 3 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.

## Risks

- [taint medium] `fuzz/fuzz_input_queue.c` -> `fuzz/fuzz_input_queue.c` via `input` (0 hops)
- [taint medium] `fuzz/fuzz_input_queue.c` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/tab.h` via `input` (0 hops)
- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/scroll_req.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css_motion.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/data_refs.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css.h` via `input` (2 hops)

## Open Questions

- Why do 66 file(s) lack file-level docs (e.g. `fuzz/fuzz_box_hit.c`)? What purpose do they serve?
- Is the dangerous import `input` in `fuzz/fuzz_input_queue.c` still required, or can it be isolated?
- What would break if the most connected file in include: bui_window changed?
- Should include: bui_window be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_blur_cache.c`
- `fuzz/fuzz_box_blur.c`
- `fuzz/fuzz_box_hit.c`
- `fuzz/fuzz_canvas_text.c`
- `fuzz/fuzz_doc_title.c`
- `fuzz/fuzz_download.c`
- `fuzz/fuzz_exact_key.c`
- `fuzz/fuzz_ext_msg.c`
- `fuzz/fuzz_find_text.c`
- `fuzz/fuzz_group_index.c`
- `fuzz/fuzz_img_memo.c`
- `fuzz/fuzz_input_queue.c`
- `fuzz/fuzz_line_break.c`
- `fuzz/fuzz_mask_cache.c`
- `fuzz/fuzz_msg_port.c`
- `fuzz/fuzz_nav_token.c`
- `fuzz/fuzz_pdf_export.c`
- `fuzz/fuzz_scroll_req.c`
- `fuzz/fuzz_smooth_scroll.c`
- `fuzz/fuzz_table_layout.c`
- *... and 92 more*
