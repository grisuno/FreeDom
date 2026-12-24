# gui

*Community 3 | 81 files | cohesion 0.77*

## Definition

This community groups 81 file(s) rooted at `gui` with dominant language c (cohesion 0.77). Central symbols: `ADDONS_MAX`, `ALIVE`, `BALANCE_MAX_LINES`, `BEVEL_BLACK`, `BOX_HIT_MAX`, `BROWSER_CLOSED_MAX`, `BROWSER_STATUS_DURATION_MS`, `BROWSER_STATUS_MAX`. Core file: `gui/bui_shared.h` (708 symbols). Documented purpose: libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows..

## Files

### `gui` (45 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_action.c` | c | presentation | 17 | no |
| `gui/bui_bfc.c` | c | utility | 20 | no |
| `gui/bui_border.c` | c | utility | 10 | yes |
| `gui/bui_boxes.c` | c | utility | 33 | no |

### `include` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/about_page.h` | h | presentation | 4 | no |
| `include/browser.h` | h | utility | 28 | no |
| `include/file_picker.h` | h | utility | 17 | no |
| `include/form.h` | h | utility | 15 | no |

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/about_page.c` | c | presentation | 6 | no |
| `src/browser.c` | c | utility | 53 | no |
| `src/file_grant.c` | c | utility | 13 | yes |
| `src/file_picker.c` | c | utility | 32 | no |

### `tests` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_browser.c` | c | testing | 30 | no |
| `tests/test_file_picker.c` | c | testing | 10 | yes |
| `tests/test_form.c` | c | testing | 21 | no |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_file_picker.c` | c | utility | 2 | yes |
| `fuzz/fuzz_grid_tracks.c` | c | utility | 6 | yes |
| `fuzz/fuzz_inner_scroll.c` | c | utility | 2 | yes |

*... and 61 more files in this community.*


## Key Symbols

- `_POSIX_C_SOURCE` (macro, `fuzz/fuzz_browser.c:8`) `#define _POSIX_C_SOURCE`
- `SNAP_MAX` (macro, `fuzz/fuzz_browser.c:17`) `#define SNAP_MAX`
- `pos` (type_alias, `fuzz/fuzz_browser.c:18`) `typedef struct snap { size_t n, pos;` - define SNAP_MAX 512
- `snap` (struct, `fuzz/fuzz_browser.c:19`)
- `snap_free` (function, `fuzz/fuzz_browser.c:25`) `static void snap_free(snap *s)`
- `snap_take` (function, `fuzz/fuzz_browser.c:30`) `static void snap_take(snap *s, const browser_state *bs)`
- `snap_check` (function, `fuzz/fuzz_browser.c:41`) `static void snap_check(const snap *s, const browser_state *bs)`
- `invariants` (function, `fuzz/fuzz_browser.c:48`) `static void invariants(const browser_state *bs)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_browser.c:53`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `sign` (function, `fuzz/fuzz_file_picker.c:9`) `static int sign(int v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_file_picker.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `NMAX` (macro, `fuzz/fuzz_grid_tracks.c:10`) `#define NMAX`
- `rd` (struct, `fuzz/fuzz_grid_tracks.c:12`)
- `u16` (function, `fuzz/fuzz_grid_tracks.c:14`) `static unsigned u16(rd *r)`
- `track_code` (function, `fuzz/fuzz_grid_tracks.c:22`) `static int track_code(rd *r)`
- `min_code` (function, `fuzz/fuzz_grid_tracks.c:35`) `static int min_code(rd *r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_tracks.c:47`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take` (function, `fuzz/fuzz_inner_scroll.c:10`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_inner_scroll.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `measure` (function, `fuzz/fuzz_settings_page.c:17`) `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `check_wrap` (function, `fuzz/fuzz_settings_page.c:22`) `static void check_wrap(const char *q, double w)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_settings_page.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXB` (macro, `fuzz/fuzz_text_select.c:8`) `#define MAXB`
- `CAP` (macro, `fuzz/fuzz_text_select.c:9`) `#define CAP`
- `blank` (function, `fuzz/fuzz_text_select.c:11`) `static int blank(char c)`
- `slow` (function, `fuzz/fuzz_text_select.c:14`) `static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o)` - libFuzzer harness for text_select (spec/text_select.md). Input: 8 bytes of ends, then runs split * a
- `is_start` (function, `fuzz/fuzz_text_select.c:33`) `static int is_start(const txs_block *b, size_t off)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_select.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `MODEL_MAX` (macro, `fuzz/fuzz_textfield.c:10`) `#define MODEL_MAX`
- `check` (function, `fuzz/fuzz_textfield.c:14`) `static void check(const tf_field *f)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 85
- Cross-boundary resolved imports (EXTRACTED): 25

## Connections

- [EXTRACTED] depends_on community 3 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 10 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 9 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 3 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.
- [EXTRACTED] depends_on community 5 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_load.c imports gui/bui_shared.h.

## Risks

- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)
- [dataflow DEAD_STORE] `gui/bui_action.c:42` `from_rgba` `row`: `row` assigned at line 42 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:120` `paint_box_borders` `bw`: `bw` assigned at line 120 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:138` `paint_box_borders` `on`: `on` assigned at line 138 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:187` `cairo_set_dash` `on`: `on` assigned at line 187 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:112` `two` `h`: `h` assigned at line 112 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:99` `two` `capped`: `capped` assigned at line 99 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1160` `descriptor` `sb`: `sb` assigned at line 1160 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1161` `descriptor` `sr`: `sr` assigned at line 1161 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1162` `descriptor` `so`: `so` assigned at line 1162 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1402` `own` `ih`: `ih` assigned at line 1402 but never read afterwards.
- [dataflow UNINIT_USE] `gui/bui_container.c:1488` `items` `fixed`: `fixed` may be read before initialization (declared line 1485).
- [dataflow DEAD_STORE] `gui/bui_container.c:1724` `container_inner_h` `lines`: `lines` assigned at line 1724 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1727` `container_inner_h` `pack`: `pack` assigned at line 1727 but never read afterwards.

## Open Questions

- Why do 58 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in gui changed?
- Should gui be split, given cohesion 0.77?

## Sources

- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_file_picker.c`
- `fuzz/fuzz_grid_tracks.c`
- `fuzz/fuzz_inner_scroll.c`
- `fuzz/fuzz_settings_page.c`
- `fuzz/fuzz_text_select.c`
- `fuzz/fuzz_textfield.c`
- `gui/bui_action.c`
- `gui/bui_bfc.c`
- `gui/bui_border.c`
- `gui/bui_boxes.c`
- `gui/bui_caption.c`
- `gui/bui_clamp.c`
- `gui/bui_container.c`
- `gui/bui_control.c`
- `gui/bui_defer.c`
- `gui/bui_docflow.c`
- `gui/bui_events.c`
- `gui/bui_export.c`
- `gui/bui_fade.c`
- *... and 61 more*
