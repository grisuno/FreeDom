# include: tab

*Community 1 | 99 files | cohesion 0.55*

## Definition

This community groups 99 file(s) rooted at `include` with dominant language c (cohesion 0.55). Central symbols: `AA_QUEUE_MAX`, `ABSENT`, `BB_BOX_MAX`, `BB_MAX_PIXELS`, `DT_MAX_CP`, `DT_REF_DIGITS`, `DT_REPLACEMENT`, `DT_SCAN_MAX`. Core file: `include/tab.h` (80 symbols). Documented purpose: libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma.

## Files

### `include` (30 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/block_flow.h` | h | utility | 4 | yes |
| `include/box_blur.h` | h | utility | 5 | yes |
| `include/box_hit.h` | h | utility | 3 | no |
| `include/doc_title.h` | h | utility | 3 | yes |
| `include/exact_key.h` | h | utility | 9 | yes |

### `tests` (29 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_block_flow.c` | c | testing | 8 | no |
| `tests/test_box_blur.c` | c | testing | 15 | no |
| `tests/test_box_hit.c` | c | testing | 6 | no |
| `tests/test_doc_title.c` | c | testing | 7 | yes |
| `tests/test_exact_key.c` | c | testing | 6 | no |

### `src` (24 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/block_flow.c` | c | utility | 4 | yes |
| `src/box_blur.c` | c | utility | 9 | no |
| `src/box_hit.c` | c | utility | 5 | no |
| `src/doc_title.c` | c | utility | 12 | yes |
| `src/exact_key.c` | c | utility | 6 | no |

### `fuzz` (15 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_blur.c` | c | utility | 2 | yes |
| `fuzz/fuzz_box_hit.c` | c | utility | 3 | no |
| `fuzz/fuzz_doc_title.c` | c | utility | 1 | yes |
| `fuzz/fuzz_exact_key.c` | c | utility | 1 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_window.h` | h | utility | 76 | no |

*... and 79 more files in this community.*


## Key Symbols

- `ref_line` (function, `fuzz/fuzz_box_blur.c:12`) `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_blur.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXR` (macro, `fuzz/fuzz_box_hit.c:13`) `#define MAXR`
- `valid_in` (function, `fuzz/fuzz_box_hit.c:15`) `static int valid_in(const bh_rect *b, double px, double py)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_hit.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_doc_title.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_msg_port.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `POOL` (macro, `fuzz/fuzz_nav_token.c:11`) `#define POOL`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_nav_token.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_scroll_req.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take` (function, `fuzz/fuzz_smooth_scroll.c:11`) `static double take(const uint8_t **d, size_t *n)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 113
- Cross-boundary resolved imports (EXTRACTED): 92

## Connections

- [EXTRACTED] depends_on community 6 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.
- [EXTRACTED] depends_on community 1 <-> 0 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/anchor.h.
- [EXTRACTED] depends_on community 1 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/browser.h.
- [EXTRACTED] depends_on community 1 <-> 16 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/table_layout.h.
- [EXTRACTED] depends_on community 1 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/box_style.h.
- [EXTRACTED] depends_on community 1 <-> 14 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/svg_paint.h.
- [EXTRACTED] depends_on community 1 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/css_color.h.
- [EXTRACTED] depends_on community 1 <-> 12 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/data_url.h.
- [EXTRACTED] depends_on community 1 <-> 15 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/download.h.
- [EXTRACTED] depends_on community 1 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/freebug.h.

## Risks

- [taint medium] `fuzz/fuzz_input_queue.c` -> `fuzz/fuzz_input_queue.c` via `input` (0 hops)
- [taint medium] `fuzz/fuzz_input_queue.c` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/tab.h` via `input` (0 hops)
- [taint medium] `include/tab.h` -> `include/input_queue.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/mse_wire.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/scroll_req.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/css.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/mse_store.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css_color.h` via `input` (3 hops)
- [taint medium] `include/tab.h` -> `include/css_mq.h` via `input` (3 hops)

## Open Questions

- Why do 68 file(s) lack file-level docs (e.g. `fuzz/fuzz_box_hit.c`)? What purpose do they serve?
- Is the dangerous import `input` in `fuzz/fuzz_input_queue.c` still required, or can it be isolated?
- What would break if the most connected file in include: tab changed?
- Should include: tab be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_box_blur.c`
- `fuzz/fuzz_box_hit.c`
- `fuzz/fuzz_doc_title.c`
- `fuzz/fuzz_exact_key.c`
- `fuzz/fuzz_ext_msg.c`
- `fuzz/fuzz_find_text.c`
- `fuzz/fuzz_group_index.c`
- `fuzz/fuzz_img_memo.c`
- `fuzz/fuzz_input_queue.c`
- `fuzz/fuzz_mask_cache.c`
- `fuzz/fuzz_msg_port.c`
- `fuzz/fuzz_nav_token.c`
- `fuzz/fuzz_scroll_req.c`
- `fuzz/fuzz_smooth_scroll.c`
- `fuzz/fuzz_tls_impersonate.c`
- `gui/bui_window.h`
- `include/block_flow.h`
- `include/box_blur.h`
- `include/box_hit.h`
- `include/doc_title.h`
- *... and 79 more*
