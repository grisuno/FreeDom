# src: ext_api

*Community 11 | 20 files | cohesion 0.69*

## Definition

This community groups 20 file(s) rooted at `src` with dominant language c (cohesion 0.69). Central symbols: `DNR_HOST_MAX`, `DNR_MAX_DOMAIN_ENTRIES`, `DNR_MAX_EXTS`, `DNR_MAX_EXT_PATH`, `DNR_MAX_FILTER`, `DNR_MAX_RULES`, `DNR_RULES_FILE`, `FREEDOM_DNR_H`. Core file: `src/ext_api.c` (67 symbols). Documented purpose: Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_ext_api.c` | c | presentation | 3 | no |
| `fuzz/fuzz_json_lite.c` | c | utility | 1 | no |
| `fuzz/fuzz_webext.c` | c | utility | 3 | no |
| `fuzz/fuzz_zip_read.c` | c | utility | 0 | no |
| `include/dnr.h` | h | utility | 17 | no |
| `include/ext_api.h` | h | presentation | 25 | no |
| `include/json_lite.h` | h | utility | 22 | no |
| `include/webext.h` | h | utility | 37 | no |
| `include/zip_read.h` | h | utility | 12 | no |
| `src/dnr.c` | c | utility | 57 | yes |
| `src/ext_api.c` | c | presentation | 67 | no |
| `src/json_lite.c` | c | utility | 34 | no |
| `src/webext.c` | c | utility | 50 | yes |
| `src/webext_store.c` | c | data_access | 51 | no |
| `src/zip_read.c` | c | utility | 21 | no |
| `tests/test_dnr.c` | c | testing | 9 | no |
| `tests/test_ext_api.c` | c | testing | 11 | no |
| `tests/test_json_lite.c` | c | testing | 8 | no |
| `tests/test_zip_read.c` | c | testing | 13 | no |

## Key Symbols

- `lo` (function, `fuzz/fuzz_dnr.c:17`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:20`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" sta
- `ref_match` (function, `fuzz/fuzz_dnr.c:38`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:62`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `kv` (struct, `fuzz/fuzz_ext_api.c:24`)
- `run` (function, `fuzz/fuzz_ext_api.c:28`) `static char *run(xa_state *s, const char *c)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_api.c:45`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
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
- `dnr_finish` (function, `include/dnr.h:54`) `int dnr_finish(dnr_engine *e);` - Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order). Rule
- `dnr_rule_count` (function, `include/dnr.h:56`) `size_t dnr_rule_count(const dnr_engine *e);`
- `dnr_redirect_paths` (function, `include/dnr.h:64`) `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t` - The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the eng
- `dnr_url_filter_match` (function, `include/dnr.h:70`) `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url` - The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the eng
- `dnr_type_from_name` (function, `include/dnr.h:73`) `int dnr_type_from_name(const char *name);` - The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the eng
- `dnr_free` (function, `include/dnr.h:75`) `void dnr_free(dnr_engine *e);`
- `FREEDOM_EXT_API_H` (macro, `include/ext_api.h:8`) `#define FREEDOM_EXT_API_H`
- `XA_MAX_EXTS` (macro, `include/ext_api.h:13`) `#define XA_MAX_EXTS`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 25
- Cross-boundary resolved imports (EXTRACTED): 11

## Connections

- [EXTRACTED] depends_on community 11 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.

## Risks

- [layer strict] `tests/test_ext_api.c` (testing) -> `include/ext_api.h` (presentation)

## Open Questions

- Why do 18 file(s) lack file-level docs (e.g. `fuzz/fuzz_dnr.c`)? What purpose do they serve?
- What would break if the most connected file in src: ext_api changed?
- Should src: ext_api be split, given cohesion 0.69?

## Sources

- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_ext_api.c`
- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `include/dnr.h`
- `include/ext_api.h`
- `include/json_lite.h`
- `include/webext.h`
- `include/zip_read.h`
- `src/dnr.c`
- `src/ext_api.c`
- `src/json_lite.c`
- `src/webext.c`
- `src/webext_store.c`
- `src/zip_read.c`
- `tests/test_dnr.c`
- `tests/test_ext_api.c`
- `tests/test_json_lite.c`
- `tests/test_zip_read.c`
