# include: browser_ui

*Community 0 | 72 files | cohesion 0.53*

## Definition

This community groups 72 file(s) rooted at `include` with dominant language c (cohesion 0.53). Central symbols: `AA_QUEUE_MAX`, `ABSENT`, `ALIVE`, `BALANCE_MAX_LINES`, `BB_BOX_MAX`, `BB_MAX_PIXELS`, `BUI_CONIC_SLICES`, `DT_MAX_CP`. Core file: `gui/browser_ui.c` (780 symbols). Documented purpose: libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma.

## Files

### `include` (21 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/block_flow.h` | h | utility | 4 | yes |
| `include/box_blur.h` | h | utility | 5 | yes |
| `include/doc_title.h` | h | utility | 3 | yes |
| `include/exact_key.h` | h | utility | 9 | yes |
| `include/find_text.h` | h | utility | 18 | no |

### `tests` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_block_flow.c` | c | testing | 8 | no |
| `tests/test_box_blur.c` | c | testing | 15 | no |
| `tests/test_doc_title.c` | c | testing | 7 | yes |
| `tests/test_exact_key.c` | c | testing | 6 | no |
| `tests/test_find_text.c` | c | testing | 12 | yes |

### `src` (19 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/block_flow.c` | c | utility | 4 | yes |
| `src/box_blur.c` | c | utility | 9 | no |
| `src/doc_title.c` | c | utility | 12 | yes |
| `src/exact_key.c` | c | utility | 6 | no |
| `src/find_text.c` | c | utility | 12 | yes |

### `fuzz` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_blur.c` | c | utility | 2 | yes |
| `fuzz/fuzz_doc_title.c` | c | utility | 1 | yes |
| `fuzz/fuzz_exact_key.c` | c | utility | 1 | yes |
| `fuzz/fuzz_find_text.c` | c | utility | 2 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 780 | no |

*... and 52 more files in this community.*


## Key Symbols

- `ref_line` (function, `fuzz/fuzz_box_blur.c:12`) `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_blur.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_doc_title.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_exact_key.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXP` (macro, `fuzz/fuzz_find_text.c:9`) `#define MAXP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_find_text.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_group_index.c:9`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `KEYS` (macro, `fuzz/fuzz_mask_cache.c:13`) `#define KEYS`
- `key_for` (function, `fuzz/fuzz_mask_cache.c:15`) `static mkc_key key_for(unsigned id, int w, int h)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_mask_cache.c:21`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `POOL` (macro, `fuzz/fuzz_nav_token.c:11`) `#define POOL`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_nav_token.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_scroll_req.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take` (function, `fuzz/fuzz_smooth_scroll.c:11`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_smooth_scroll.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/browser_ui.c:12`) `#define _GNU_SOURCE`
- `UI_TOOLBAR_H` (macro, `gui/browser_ui.c:113`) `#define UI_TOOLBAR_H`
- `UI_MARGIN` (macro, `gui/browser_ui.c:114`) `#define UI_MARGIN`
- `UI_BTN_LEFT` (macro, `gui/browser_ui.c:115`) `#define UI_BTN_LEFT`
- `UI_BTN_MIDDLE` (macro, `gui/browser_ui.c:116`) `#define UI_BTN_MIDDLE`
- `UI_LIST_INDENT` (macro, `gui/browser_ui.c:120`) `#define UI_LIST_INDENT`
- `UI_SCROLLBAR_W` (macro, `gui/browser_ui.c:125`) `#define UI_SCROLLBAR_W`
- `UI_SCROLLBAR_MIN` (macro, `gui/browser_ui.c:126`) `#define UI_SCROLLBAR_MIN`
- `UI_SCROLLBAR_PAD` (macro, `gui/browser_ui.c:127`) `#define UI_SCROLLBAR_PAD`
- `UI_RESIZE_MARGIN` (macro, `gui/browser_ui.c:131`) `#define UI_RESIZE_MARGIN`
- `UI_CURSOR_SIZE` (macro, `gui/browser_ui.c:134`) `#define UI_CURSOR_SIZE`
- `UI_TOAST_PAD` (macro, `gui/browser_ui.c:135`) `#define UI_TOAST_PAD`
- `OMNI_MAX_SUGG` (macro, `gui/browser_ui.c:136`) `#define OMNI_MAX_SUGG`
- `UI_OMNI_ROW_H` (macro, `gui/browser_ui.c:137`) `#define UI_OMNI_ROW_H`
- `UI_TWO_PI` (macro, `gui/browser_ui.c:138`) `#define UI_TWO_PI`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 74
- Cross-boundary resolved imports (EXTRACTED): 66

## Connections

- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/anchor.h.
- [EXTRACTED] depends_on community 0 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/browser.h.
- [EXTRACTED] depends_on community 0 <-> 13 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/table_layout.h.
- [EXTRACTED] depends_on community 0 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/box_style.h.
- [EXTRACTED] depends_on community 0 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/compositor.h.
- [EXTRACTED] depends_on community 0 <-> 9 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/svg_paint.h.
- [EXTRACTED] depends_on community 0 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/data_url.h.
- [EXTRACTED] depends_on community 0 <-> 10 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/download.h.
- [EXTRACTED] depends_on community 0 <-> 12 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/fb_panes.h.
- [EXTRACTED] depends_on community 0 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/identity.h.

## Risks

- [layer strict] `gui/browser_ui.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `gui/browser_ui.c` (presentation) -> `include/web_storage.h` (data_access)
- [dataflow UNCHECKED_ALLOC] `gui/browser_ui.c:1818` `gui_sub_perform` `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.
- [dataflow DEAD_STORE] `gui/browser_ui.c:2057` `first` `dg`: `dg` assigned at line 2057 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:5125` `flow_text` `space_w`: `space_w` assigned at line 5125 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:5127` `flow_text` `i`: `i` assigned at line 5127 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6228` `table` `parent`: `parent` assigned at line 6228 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6229` `table` `seen`: `seen` assigned at line 6229 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6231` `table` `j`: `j` assigned at line 6231 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6404` `measure_item_w_at` `atom_line_max`: `atom_line_max` assigned at line 6404 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6435` `measure_item_w_at` `rw`: `rw` assigned at line 6435 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6655` `nested_cont_basis` `total`: `total` assigned at line 6655 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:6656` `nested_cont_basis` `n_items`: `n_items` assigned at line 6656 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:7937` `descriptor` `sb`: `sb` assigned at line 7937 but never read afterwards.
- [dataflow DEAD_STORE] `gui/browser_ui.c:7938` `descriptor` `sr`: `sr` assigned at line 7938 but never read afterwards.

## Open Questions

- Why do 44 file(s) lack file-level docs (e.g. `fuzz/fuzz_frame_broker.c`)? What purpose do they serve?
- What would break if the most connected file in include: browser_ui changed?
- Should include: browser_ui be split, given cohesion 0.53?

## Sources

- `fuzz/fuzz_box_blur.c`
- `fuzz/fuzz_doc_title.c`
- `fuzz/fuzz_exact_key.c`
- `fuzz/fuzz_find_text.c`
- `fuzz/fuzz_frame_broker.c`
- `fuzz/fuzz_group_index.c`
- `fuzz/fuzz_mask_cache.c`
- `fuzz/fuzz_nav_token.c`
- `fuzz/fuzz_scroll_req.c`
- `fuzz/fuzz_smooth_scroll.c`
- `fuzz/fuzz_tls_impersonate.c`
- `gui/browser_ui.c`
- `include/block_flow.h`
- `include/box_blur.h`
- `include/doc_title.h`
- `include/exact_key.h`
- `include/find_text.h`
- `include/form.h`
- `include/frame_broker.h`
- `include/frame_clock.h`
- *... and 52 more*
