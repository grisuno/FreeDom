# include: bui_settings

*Community 12 | 22 files | cohesion 0.71*

## Definition

This community groups 22 file(s) rooted at `include` with dominant language c (cohesion 0.71). Central symbols: `BROWSER_CLOSED_MAX`, `BROWSER_STATUS_DURATION_MS`, `BROWSER_STATUS_MAX`, `BROWSER_URL_MAX`, `CTL_GAP`, `CTL_H`, `CTL_PAD`, `FLD_CARET_W`. Core file: `gui/bui_settings.c` (69 symbols). Documented purpose: libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked after every step; the table against a plain list that never forge.

## Files

### `include` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/about_page.h` | h | presentation | 4 | no |
| `include/browser.h` | h | utility | 28 | no |
| `include/inner_scroll.h` | h | utility | 15 | no |
| `include/settings_page.h` | h | presentation | 35 | no |
| `include/textfield.h` | h | utility | 27 | no |

### `src` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/about_page.c` | c | presentation | 6 | no |
| `src/browser.c` | c | utility | 53 | no |
| `src/inner_scroll.c` | c | utility | 9 | yes |
| `src/settings_page.c` | c | presentation | 55 | no |
| `src/textfield.c` | c | utility | 42 | yes |

### `tests` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_browser.c` | c | testing | 30 | no |
| `tests/test_inner_scroll.c` | c | testing | 6 | yes |
| `tests/test_settings_page.c` | c | testing | 17 | yes |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_inner_scroll.c` | c | utility | 2 | yes |
| `fuzz/fuzz_settings_page.c` | c | presentation | 3 | yes |
| `fuzz/fuzz_textfield.c` | c | utility | 3 | yes |

### `gui` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_field.c` | c | utility | 47 | no |
| `gui/bui_settings.c` | c | infrastructure | 69 | no |

*... and 2 more files in this community.*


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
- `take` (function, `fuzz/fuzz_inner_scroll.c:10`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_inner_scroll.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `measure` (function, `fuzz/fuzz_settings_page.c:17`) `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `check_wrap` (function, `fuzz/fuzz_settings_page.c:22`) `static void check_wrap(const char *q, double w)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_settings_page.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MODEL_MAX` (macro, `fuzz/fuzz_textfield.c:10`) `#define MODEL_MAX`
- `check` (function, `fuzz/fuzz_textfield.c:14`) `static void check(const tf_field *f)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_textfield.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_field.c:6`) `#define _GNU_SOURCE`
- `FLD_CARET_W` (macro, `gui/bui_field.c:16`) `#define FLD_CARET_W`
- `FLD_SLOP` (macro, `gui/bui_field.c:17`) `#define FLD_SLOP`
- `FLD_GUESS` (macro, `gui/bui_field.c:18`) `#define FLD_GUESS`
- `FLD_MASK` (macro, `gui/bui_field.c:19`) `#define FLD_MASK`
- `FLD_MASK_LEN` (macro, `gui/bui_field.c:20`) `#define FLD_MASK_LEN`
- `FLD_SEL_ALPHA` (macro, `gui/bui_field.c:21`) `#define FLD_SEL_ALPHA`
- `field_state_free` (function, `gui/bui_field.c:23`) `void field_state_free(ui_input_state *st)`
- `field_states_free` (function, `gui/bui_field.c:30`) `void field_states_free(ui_input_state *st, size_t n)`
- `field_focused` (function, `gui/bui_field.c:35`) `ui_input_state *field_focused(const browser_window *w)`
- `fit` (function, `gui/bui_field.c:42`) `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)` - } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i < n; ++i
- `next_row` (function, `gui/bui_field.c:65`) `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, doubl` - while (hi - lo > 1) {                       /* t[0, lo) fits, t[0, hi) does not size_t mid = lo + (h
- `break_rows` (function, `gui/bui_field.c:79`) `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, s` - static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw) { const char

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 22
- Cross-boundary resolved imports (EXTRACTED): 9

## Connections

- [EXTRACTED] depends_on community 12 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_field.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 1 <-> 12 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/inner_scroll.h.

## Risks

- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)
- [dataflow DEAD_STORE] `gui/bui_field.c:478` `field_key` `goal`: `goal` assigned at line 478 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_field.c:565` `field_wheel` `max`: `max` assigned at line 565 but never read afterwards.

## Open Questions

- Why do 14 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in include: bui_settings changed?
- Should include: bui_settings be split, given cohesion 0.71?

## Sources

- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_inner_scroll.c`
- `fuzz/fuzz_settings_page.c`
- `fuzz/fuzz_textfield.c`
- `gui/bui_field.c`
- `gui/bui_settings.c`
- `include/about_page.h`
- `include/browser.h`
- `include/inner_scroll.h`
- `include/settings_page.h`
- `include/textfield.h`
- `include/utf8_step.h`
- `src/about_page.c`
- `src/browser.c`
- `src/inner_scroll.c`
- `src/settings_page.c`
- `src/textfield.c`
- `tests/test_about_page.c`
- `tests/test_browser.c`
- `tests/test_inner_scroll.c`
- *... and 2 more*
