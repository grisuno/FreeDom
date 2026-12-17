# include: ext_api

*Community 6 | 34 files | cohesion 0.70*

## Definition

This community groups 34 file(s) rooted at `include` with dominant language c (cohesion 0.70). Central symbols: `DNR_HOST_MAX`, `DNR_MAX_DOMAIN_ENTRIES`, `DNR_MAX_EXTS`, `DNR_MAX_EXT_PATH`, `DNR_MAX_FILTER`, `DNR_MAX_REGEX_RULES`, `DNR_MAX_RULES`, `DNR_RULES_FILE`. Core file: `src/ext_api.c` (73 symbols). Documented purpose: Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect..

## Files

### `include` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/dnr.h` | h | utility | 17 | no |
| `include/dnr_regex.h` | h | utility | 10 | no |
| `include/ext_api.h` | h | presentation | 28 | no |
| `include/ext_host.h` | h | utility | 12 | no |
| `include/ext_msg.h` | h | utility | 32 | no |

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/dnr.c` | c | utility | 58 | yes |
| `src/dnr_regex.c` | c | utility | 50 | no |
| `src/ext_api.c` | c | presentation | 73 | no |
| `src/ext_host.c` | c | utility | 14 | no |
| `src/ext_msg.c` | c | utility | 21 | no |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_dnr_regex.c` | c | utility | 0 | no |
| `fuzz/fuzz_ext_api.c` | c | presentation | 3 | no |
| `fuzz/fuzz_ext_msg.c` | c | utility | 8 | no |
| `fuzz/fuzz_json_lite.c` | c | utility | 1 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_dnr.c` | c | testing | 10 | no |
| `tests/test_dnr_regex.c` | c | testing | 6 | no |
| `tests/test_ext_api.c` | c | testing | 12 | no |
| `tests/test_ext_msg.c` | c | testing | 7 | no |
| `tests/test_json_lite.c` | c | testing | 8 | no |

*... and 14 more files in this community.*


## Key Symbols

- `lo` (function, `fuzz/fuzz_dnr.c:17`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:20`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" sta
- `ref_match` (function, `fuzz/fuzz_dnr.c:38`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:62`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `kv` (struct, `fuzz/fuzz_ext_api.c:24`)
- `run` (function, `fuzz/fuzz_ext_api.c:28`) `static char *run(xa_state *s, const char *c)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_api.c:45`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `shadow` (struct, `fuzz/fuzz_ext_msg.c:14`)
- `find` (function, `fuzz/fuzz_ext_msg.c:18`) `static shadow *find(uint64_t id)`
- `live` (function, `fuzz/fuzz_ext_msg.c:23`) `static size_t live(void)`
- `pshadow` (struct, `fuzz/fuzz_ext_msg.c:26`) - #include "ext_msg.h" typedef struct { uint64_t id, local; uint32_t from, to; uint16_t ext; int open;
- `pwin` (function, `fuzz/fuzz_ext_msg.c:30`) `static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local)`
- `pbg` (function, `fuzz/fuzz_ext_msg.c:35`) `static pshadow *pbg(uint16_t ext, uint64_t id)`
- `plive` (function, `fuzz/fuzz_ext_msg.c:40`) `static size_t plive(void)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_msg.c:42`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_json_lite.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `ref_glob` (function, `fuzz/fuzz_webext.c:17`) `static int ref_glob(const char *p, const char *s)` - 0 manifest (every kept path is safe, lists are bounded), 1 match pattern + URL (the fragment never c
- `cstr` (function, `fuzz/fuzz_webext.c:31`) `static char *cstr(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webext.c:40`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_DNR_H` (macro, `include/dnr.h:2`) `#define FREEDOM_DNR_H`
- `DNR_MAX_RULES` (macro, `include/dnr.h:16`) `#define DNR_MAX_RULES`
- `DNR_MAX_FILTER` (macro, `include/dnr.h:17`) `#define DNR_MAX_FILTER`
- `DNR_MAX_DOMAIN_ENTRIES` (macro, `include/dnr.h:18`) `#define DNR_MAX_DOMAIN_ENTRIES`
- `DNR_MAX_EXT_PATH` (macro, `include/dnr.h:19`) `#define DNR_MAX_EXT_PATH`
- `dnr_engine` (type_alias, `include/dnr.h:28`) `typedef struct dnr_engine dnr_engine;`
- `dnr_request` (struct, `include/dnr.h:31`)
- `verdict` (type_alias, `include/dnr.h:37`) `typedef struct dnr_result { dnr_verdict verdict;`
- `dnr_result` (struct, `include/dnr.h:38`)
- `dnr_new` (function, `include/dnr.h:45`) `dnr_engine *dnr_new(void);`
- `exceeded` (function, `include/dnr.h:50`) `* file is not a JSON array or a bound would be exceeded (nothing of it is kept t`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 45
- Cross-boundary resolved imports (EXTRACTED): 19

## Connections

- [EXTRACTED] depends_on community 6 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.
- [EXTRACTED] depends_on community 0 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/webext_store.h.

## Risks

- [layer strict] `tests/test_ext_api.c` (testing) -> `include/ext_api.h` (presentation)

## Open Questions

- Why do 32 file(s) lack file-level docs (e.g. `fuzz/fuzz_dnr.c`)? What purpose do they serve?
- What would break if the most connected file in include: ext_api changed?
- Should include: ext_api be split, given cohesion 0.70?

## Sources

- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_dnr_regex.c`
- `fuzz/fuzz_ext_api.c`
- `fuzz/fuzz_ext_msg.c`
- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `include/dnr.h`
- `include/dnr_regex.h`
- `include/ext_api.h`
- `include/ext_host.h`
- `include/ext_msg.h`
- `include/js_ext.h`
- `include/json_lite.h`
- `include/webext.h`
- `include/webext_store.h`
- `include/zip_read.h`
- `src/dnr.c`
- `src/dnr_regex.c`
- `src/ext_api.c`
- *... and 14 more*
