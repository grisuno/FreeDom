# src: dnr

*Community 5 | 38 files | cohesion 0.66*

## Definition

This community groups 38 file(s) rooted at `src` with dominant language c (cohesion 0.66). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `DNR_HOST_MAX`, `DNR_MAX_DOMAIN_ENTRIES`, `DNR_MAX_EXTS`, `DNR_MAX_EXT_PATH`. Core file: `src/dnr.c` (57 symbols). Documented purpose: libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile.

## Files

### `src` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/dnr.c` | c | utility | 57 | yes |
| `src/frame_host.c` | c | utility | 54 | no |
| `src/hls.c` | c | utility | 20 | no |
| `src/json_lite.c` | c | utility | 33 | no |
| `src/render_policy.c` | c | presentation | 5 | no |

### `include` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/dnr.h` | h | utility | 17 | no |
| `include/hls.h` | h | utility | 11 | no |
| `include/json_lite.h` | h | utility | 21 | no |
| `include/psl_data.h` | h | data_access | 7 | no |
| `include/req_meta.h` | h | utility | 18 | yes |

### `tests` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_dnr.c` | c | testing | 9 | no |
| `tests/test_hls.c` | c | testing | 25 | no |
| `tests/test_json_lite.c` | c | testing | 8 | no |
| `tests/test_req_meta.c` | c | testing | 8 | yes |
| `tests/test_request_policy.c` | c | testing | 17 | no |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_hls.c` | c | utility | 1 | yes |
| `fuzz/fuzz_json_lite.c` | c | utility | 1 | no |
| `fuzz/fuzz_req_meta.c` | c | utility | 2 | yes |
| `fuzz/fuzz_request_headers.c` | c | utility | 0 | no |

*... and 18 more files in this community.*


## Key Symbols

- `lo` (function, `fuzz/fuzz_dnr.c:17`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:20`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" sta
- `ref_match` (function, `fuzz/fuzz_dnr.c:38`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:62`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hls.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_json_lite.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check_value` (function, `fuzz/fuzz_req_meta.c:10`) `static void check_value(const char *v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_req_meta.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `FREEDOM_HLS_H` (macro, `include/hls.h:2`) `#define FREEDOM_HLS_H`
- `hls_status` (enum, `include/hls.h:21`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 46
- Cross-boundary resolved imports (EXTRACTED): 24

## Connections

- [EXTRACTED] depends_on community 0 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/webext_store.h.

## Risks

- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)

## Open Questions

- Why do 28 file(s) lack file-level docs (e.g. `fuzz/fuzz_dnr.c`)? What purpose do they serve?
- What would break if the most connected file in src: dnr changed?
- Should src: dnr be split, given cohesion 0.66?

## Sources

- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_hls.c`
- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_req_meta.c`
- `fuzz/fuzz_request_headers.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `include/dnr.h`
- `include/hls.h`
- `include/json_lite.h`
- `include/psl_data.h`
- `include/req_meta.h`
- `include/request_policy.h`
- `include/video_pick.h`
- `include/video_scan.h`
- `include/webext.h`
- `include/webext_store.h`
- `include/zip_read.h`
- `src/dnr.c`
- `src/frame_host.c`
- *... and 18 more*
