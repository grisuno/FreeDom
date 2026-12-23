# include: bui_settings

*Community 7 | 37 files | cohesion 0.72*

## Definition

This community groups 37 file(s) rooted at `include` with dominant language c (cohesion 0.72). Central symbols: `AAP_HASH_HEX`, `AAP_ID_MAX`, `AAP_ORIGIN`, `AAP_URL_MAX`, `ADDON_MSG_MAX`, `ADDON_STEP_MS`, `BAR_H`, `BROWSER_CLOSED_MAX`. Core file: `gui/bui_settings.c` (63 symbols). Documented purpose: libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry..

## Files

### `include` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/about_page.h` | h | presentation | 4 | no |
| `include/addon_api.h` | h | presentation | 10 | no |
| `include/browser.h` | h | utility | 28 | no |
| `include/ext_prompt.h` | h | utility | 21 | no |
| `include/inner_scroll.h` | h | utility | 15 | no |

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/about_page.c` | c | presentation | 6 | no |
| `src/addon_api.c` | c | presentation | 5 | yes |
| `src/browser.c` | c | utility | 53 | no |
| `src/ext_prompt.c` | c | utility | 33 | yes |

### `tests` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_browser.c` | c | testing | 30 | no |
| `tests/test_ext_prompt.c` | c | testing | 16 | yes |
| `tests/test_inner_scroll.c` | c | testing | 6 | yes |

### `fuzz` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_ext_prompt.c` | c | utility | 5 | yes |
| `fuzz/fuzz_inner_scroll.c` | c | utility | 2 | yes |
| `fuzz/fuzz_settings_page.c` | c | presentation | 3 | yes |

### `gui` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_addons.c` | c | utility | 48 | no |
| `gui/bui_field.c` | c | utility | 47 | no |
| `gui/bui_settings.c` | c | infrastructure | 63 | no |

*... and 17 more files in this community.*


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
- `px` (function, `fuzz/fuzz_ext_prompt.c:11`) `static double px(void *ctx, const char *s, size_t n, xpr_font f)`
- `take` (function, `fuzz/fuzz_ext_prompt.c:16`) `static char *take(const uint8_t **d, size_t *n)`
- `plain` (function, `fuzz/fuzz_ext_prompt.c:30`) `static void plain(const char *s)` - static char *take(const uint8_t **d, size_t *n) { size_t l = 0; while (l < *n && (*d)[l] != 0) ++l;
- `readable` (function, `fuzz/fuzz_ext_prompt.c:35`) `static void readable(const char *s)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_prompt.c:42`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take` (function, `fuzz/fuzz_inner_scroll.c:10`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_inner_scroll.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `measure` (function, `fuzz/fuzz_settings_page.c:17`) `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `check_wrap` (function, `fuzz/fuzz_settings_page.c:22`) `static void check_wrap(const char *q, double w)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_settings_page.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MODEL_MAX` (macro, `fuzz/fuzz_textfield.c:10`) `#define MODEL_MAX`
- `check` (function, `fuzz/fuzz_textfield.c:14`) `static void check(const tf_field *f)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_textfield.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check` (function, `fuzz/fuzz_web_store.c:12`) `static void check(const char *id, int ok)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_web_store.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_addons.c:6`) `#define _GNU_SOURCE`
- `PKG_MAX` (macro, `gui/bui_addons.c:20`) `#define PKG_MAX`
- `ADDON_STEP_MS` (macro, `gui/bui_addons.c:21`) `#define ADDON_STEP_MS`
- `ADDON_MSG_MAX` (macro, `gui/bui_addons.c:22`) `#define ADDON_MSG_MAX`
- `addons_ui` (struct, `gui/bui_addons.c:24`)
- `ext_cmp` (function, `gui/bui_addons.c:44`) `static int ext_cmp(const void *a, const void *b)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 39
- Cross-boundary resolved imports (EXTRACTED): 15

## Connections

- [EXTRACTED] depends_on community 7 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 7 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/zip_read.h.
- [EXTRACTED] depends_on community 1 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/inner_scroll.h.

## Risks

- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_ext_prompt.c` (testing) -> `include/addon_api.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)
- [dataflow DEAD_STORE] `gui/bui_field.c:479` `field_key` `goal`: `goal` assigned at line 479 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_field.c:566` `field_wheel` `max`: `max` assigned at line 566 but never read afterwards.

## Open Questions

- Why do 23 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in include: bui_settings changed?
- Should include: bui_settings be split, given cohesion 0.72?

## Sources

- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_ext_prompt.c`
- `fuzz/fuzz_inner_scroll.c`
- `fuzz/fuzz_settings_page.c`
- `fuzz/fuzz_textfield.c`
- `fuzz/fuzz_web_store.c`
- `gui/bui_addons.c`
- `gui/bui_field.c`
- `gui/bui_settings.c`
- `include/about_page.h`
- `include/addon_api.h`
- `include/browser.h`
- `include/ext_prompt.h`
- `include/inner_scroll.h`
- `include/load_status.h`
- `include/settings_page.h`
- `include/textfield.h`
- `include/utf8_step.h`
- `include/web_store.h`
- `src/about_page.c`
- *... and 17 more*
