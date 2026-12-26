# src: bui_addons

*Community 11 | 27 files | cohesion 0.71*

## Definition

This community groups 27 file(s) rooted at `src` with dominant language c (cohesion 0.71). Central symbols: `A64`, `AAP_HASH_HEX`, `AAP_ID_MAX`, `AAP_ORIGIN`, `AAP_URL_MAX`, `ADDON_MSG_MAX`, `ADDON_STEP_MS`, `B64`. Core file: `gui/bui_addons.c` (56 symbols). Documented purpose: libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page.

## Files

### `src` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/addon_api.c` | c | presentation | 5 | yes |
| `src/chrome_layout.c` | c | presentation | 26 | yes |
| `src/ext_pin.c` | c | utility | 17 | yes |
| `src/ext_prompt.c` | c | utility | 32 | yes |
| `src/file_grant.c` | c | utility | 13 | yes |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/addon_api.h` | h | presentation | 10 | no |
| `include/chrome_layout.h` | h | presentation | 51 | no |
| `include/ext_pin.h` | h | utility | 20 | no |
| `include/ext_prompt.h` | h | utility | 21 | no |
| `include/file_picker.h` | h | utility | 17 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_chrome_layout.c` | c | testing | 22 | yes |
| `tests/test_ext_pin.c` | c | testing | 7 | yes |
| `tests/test_ext_prompt.c` | c | testing | 17 | yes |
| `tests/test_file_picker.c` | c | testing | 10 | yes |
| `tests/test_fullscreen.c` | c | testing | 15 | yes |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_chrome_layout.c` | c | presentation | 3 | yes |
| `fuzz/fuzz_ext_prompt.c` | c | utility | 6 | yes |
| `fuzz/fuzz_file_picker.c` | c | utility | 2 | yes |
| `fuzz/fuzz_web_store.c` | c | data_access | 2 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_addons.c` | c | utility | 56 | no |

*... and 7 more files in this community.*


## Key Symbols

- `take_double` (function, `fuzz/fuzz_chrome_layout.c:15`) `static double take_double(const uint8_t **p, size_t *n)`
- `check_rect` (function, `fuzz/fuzz_chrome_layout.c:25`) `static void check_rect(chl_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_chrome_layout.c:30`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `px` (function, `fuzz/fuzz_ext_prompt.c:12`) `static double px(void *ctx, const char *s, size_t n, xpr_font f)`
- `take` (function, `fuzz/fuzz_ext_prompt.c:17`) `static char *take(const uint8_t **d, size_t *n)`
- `plain` (function, `fuzz/fuzz_ext_prompt.c:31`) `static void plain(const char *s)` - static char *take(const uint8_t **d, size_t *n) { size_t l = 0; while (l < *n && (*d)[l] != 0) ++l;
- `readable` (function, `fuzz/fuzz_ext_prompt.c:36`) `static void readable(const char *s)`
- `pins` (function, `fuzz/fuzz_ext_prompt.c:44`) `static void pins(const char *s, size_t n)` - /* A protocol field: looked up or fetched, never painted as it came. static void plain(const char *s
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_prompt.c:61`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `sign` (function, `fuzz/fuzz_file_picker.c:9`) `static int sign(int v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_file_picker.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `check` (function, `fuzz/fuzz_web_store.c:12`) `static void check(const char *id, int ok)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_web_store.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_addons.c:6`) `#define _GNU_SOURCE`
- `PKG_MAX` (macro, `gui/bui_addons.c:22`) `#define PKG_MAX`
- `ADDON_STEP_MS` (macro, `gui/bui_addons.c:23`) `#define ADDON_STEP_MS`
- `ADDON_MSG_MAX` (macro, `gui/bui_addons.c:24`) `#define ADDON_MSG_MAX`
- `addons_ui` (struct, `gui/bui_addons.c:26`)
- `ext_cmp` (function, `gui/bui_addons.c:48`) `static int ext_cmp(const void *a, const void *b)`
- `entry_stem` (function, `gui/bui_addons.c:53`) `static void entry_stem(const ext_entry *e, char *out, size_t cap)` - char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update, or "" char      store[CWS_
- `addons_list` (function, `gui/bui_addons.c:60`) `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)`
- `entry_path` (function, `gui/bui_addons.c:91`) `static int entry_path(const ext_entry *e, char *out, size_t cap)`
- `package_refused` (function, `gui/bui_addons.c:98`) `static const char *package_refused(const uint8_t *b, size_t n, const char *want,` - The one check every package passes: readable, and a CRX3 signed by the key its id names -- its id is
- `entry_info` (function, `gui/bui_addons.c:115`) `static int entry_info(const ext_entry *e, xi_info *in)` - if (st != XI_OK) return xi_status_text(st); switch (cws_crx_verify(b, n, id)) { case CWS_ERR_SIGNATU
- `find_id` (function, `gui/bui_addons.c:129`) `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *i` - static int entry_info(const ext_entry *e, xi_info *in) { char path[PATH_MAX + 300]; size_t n = 0; st
- `PINS_ID` (macro, `gui/bui_addons.c:147`) `#define PINS_ID`
- `hash_hex` (function, `gui/bui_addons.c:149`) `static int hash_hex(const uint8_t *b, size_t n, char hex[AAP_HASH_HEX + 1])`
- `pins` (function, `gui/bui_addons.c:158`) `static xpn_list *pins(browser_window *w)`
- `pins_save` (function, `gui/bui_addons.c:170`) `static void pins_save(browser_window *w)`
- `rec_of` (function, `gui/bui_addons.c:179`) `static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 29
- Cross-boundary resolved imports (EXTRACTED): 12

## Connections

- [EXTRACTED] depends_on community 12 <-> 11 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/chrome_layout.h.
- [EXTRACTED] depends_on community 11 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 11 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/ext_persist.h.
- [EXTRACTED] depends_on community 11 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/zip_read.h.

## Risks

- [layer strict] `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation)
- [layer strict] `tests/test_ext_prompt.c` (testing) -> `include/addon_api.h` (presentation)
- [layer strict] `tests/test_fullscreen.c` (testing) -> `include/chrome_layout.h` (presentation)

## Open Questions

- Why do 12 file(s) lack file-level docs (e.g. `fuzz/fuzz_web_store.c`)? What purpose do they serve?
- What would break if the most connected file in src: bui_addons changed?
- Should src: bui_addons be split, given cohesion 0.71?

## Sources

- `fuzz/fuzz_chrome_layout.c`
- `fuzz/fuzz_ext_prompt.c`
- `fuzz/fuzz_file_picker.c`
- `fuzz/fuzz_web_store.c`
- `gui/bui_addons.c`
- `include/addon_api.h`
- `include/chrome_layout.h`
- `include/ext_pin.h`
- `include/ext_prompt.h`
- `include/file_picker.h`
- `include/load_status.h`
- `include/web_store.h`
- `src/addon_api.c`
- `src/chrome_layout.c`
- `src/ext_pin.c`
- `src/ext_prompt.c`
- `src/file_grant.c`
- `src/file_picker.c`
- `src/load_status.c`
- `src/web_store.c`
- *... and 7 more*
