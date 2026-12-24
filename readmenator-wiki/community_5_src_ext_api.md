# src: ext_api

*Community 5 | 58 files | cohesion 0.72*

## Definition

This community groups 58 file(s) rooted at `src` with dominant language c (cohesion 0.72). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `ADD`, `ALL`, `CHECK`, `DEFAULT_BG`. Core file: `src/ext_api.c` (115 symbols). Documented purpose: ext_inject: random opens, answers and departures against a shadow count; every finished answer must be one well-formed JSON value (a window cannot splice text i.

## Files

### `src` (17 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/dnr.c` | c | utility | 66 | yes |
| `src/dnr_redirect.c` | c | utility | 26 | yes |
| `src/dnr_regex.c` | c | utility | 61 | no |
| `src/ext_action.c` | c | presentation | 33 | yes |
| `src/ext_api.c` | c | presentation | 115 | no |

### `include` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/dnr.h` | h | utility | 19 | no |
| `include/dnr_redirect.h` | h | utility | 5 | no |
| `include/dnr_regex.h` | h | utility | 14 | no |
| `include/ext_action.h` | h | presentation | 15 | no |
| `include/ext_api.h` | h | presentation | 43 | no |

### `fuzz` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_dnr_regex.c` | c | utility | 0 | no |
| `fuzz/fuzz_ext_action.c` | c | presentation | 8 | no |
| `fuzz/fuzz_ext_api.c` | c | presentation | 3 | no |
| `fuzz/fuzz_ext_inject.c` | c | infrastructure | 2 | yes |

### `tests` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_dnr.c` | c | testing | 21 | no |
| `tests/test_dnr_regex.c` | c | testing | 8 | no |
| `tests/test_ext_action.c` | c | testing | 15 | yes |
| `tests/test_ext_api.c` | c | testing | 22 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_load.c` | c | utility | 80 | no |

*... and 38 more files in this community.*


## Key Symbols

- `lo` (function, `fuzz/fuzz_dnr.c:18`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:21`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" #include "header_ops.h"
- `ref_match` (function, `fuzz/fuzz_dnr.c:39`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:63`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FUZZ_TABS` (macro, `fuzz/fuzz_ext_action.c:13`) `#define FUZZ_TABS`
- `h` (type_alias, `fuzz/fuzz_ext_action.c:14`) `typedef struct snap { uint64_t h[FUZZ_TABS + 1];` - define FUZZ_TABS 4u
- `snap` (struct, `fuzz/fuzz_ext_action.c:15`)
- `mix` (function, `fuzz/fuzz_ext_action.c:17`) `static uint64_t mix(uint64_t h, const void *p, size_t n)`
- `hash_of` (function, `fuzz/fuzz_ext_action.c:23`) `static uint64_t hash_of(const xc_view *v)`
- `text_ok` (function, `fuzz/fuzz_ext_action.c:35`) `static void text_ok(const char *s, size_t max)`
- `look` (function, `fuzz/fuzz_ext_action.c:41`) `static snap look(const xc_action *a)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_action.c:62`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `kv` (struct, `fuzz/fuzz_ext_api.c:25`)
- `run` (function, `fuzz/fuzz_ext_api.c:29`) `static char *run(xa_state *s, const char *c)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_api.c:46`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `check` (function, `fuzz/fuzz_ext_inject.c:11`) `static void check(xj_done *d)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_inject.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `_POSIX_C_SOURCE` (macro, `fuzz/fuzz_ext_install.c:8`) `#define _POSIX_C_SOURCE`
- `stem_char` (function, `fuzz/fuzz_ext_install.c:15`) `static int stem_char(unsigned char c)`
- `all_zero` (function, `fuzz/fuzz_ext_install.c:20`) `static int all_zero(const void *p, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_install.c:27`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FUZZ_MAX_CALLS` (macro, `fuzz/fuzz_ext_menu.c:12`) `#define FUZZ_MAX_CALLS`
- `FUZZ_ROWS` (macro, `fuzz/fuzz_ext_menu.c:13`) `#define FUZZ_ROWS`
- `same` (function, `fuzz/fuzz_ext_menu.c:23`) `static int same(char *a, char *b)`
- `call` (function, `fuzz/fuzz_ext_menu.c:30`) `static void call(xu_menu *m, const char *line, size_t n)`
- `clicks` (function, `fuzz/fuzz_ext_menu.c:45`) `static void clicks(xu_menu *m)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_menu.c:71`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_json_lite.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check_value` (function, `fuzz/fuzz_req_meta.c:10`) `static void check_value(const char *v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_req_meta.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 88
- Cross-boundary resolved imports (EXTRACTED): 35

## Connections

- [EXTRACTED] depends_on community 5 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.
- [EXTRACTED] depends_on community 10 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/zip_read.h.
- [EXTRACTED] depends_on community 5 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_load.c imports gui/bui_shared.h.

## Risks

- [layer strict] `src/ext_action.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_ext_action.c` (testing) -> `include/ext_action.h` (presentation)
- [layer strict] `tests/test_ext_api.c` (testing) -> `include/ext_api.h` (presentation)
- [layer strict] `tests/test_ext_host.c` (testing) -> `include/ext_api.h` (presentation)
- [dataflow UNCHECKED_ALLOC] `gui/bui_load.c:1126` `gui_sub_deliver` `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.
- [dataflow UNCHECKED_ALLOC] `gui/bui_load.c:1232` `gui_sub_perform` `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.

## Open Questions

- Why do 45 file(s) lack file-level docs (e.g. `fuzz/fuzz_dnr.c`)? What purpose do they serve?
- What would break if the most connected file in src: ext_api changed?
- Should src: ext_api be split, given cohesion 0.72?

## Sources

- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_dnr_regex.c`
- `fuzz/fuzz_ext_action.c`
- `fuzz/fuzz_ext_api.c`
- `fuzz/fuzz_ext_inject.c`
- `fuzz/fuzz_ext_install.c`
- `fuzz/fuzz_ext_menu.c`
- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_req_meta.c`
- `fuzz/fuzz_web_request.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `gui/bui_load.c`
- `include/dnr.h`
- `include/dnr_redirect.h`
- `include/dnr_regex.h`
- `include/ext_action.h`
- `include/ext_api.h`
- `include/ext_buf.h`
- `include/ext_inject.h`
- *... and 38 more*
