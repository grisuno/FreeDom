# include: secure_fetch

*Community 6 | 35 files | cohesion 0.67*

## Definition

This community groups 35 file(s) rooted at `tests` with dominant language c (cohesion 0.67). Central symbols: `BROWSER_CLOSED_MAX`, `BROWSER_STATUS_DURATION_MS`, `BROWSER_STATUS_MAX`, `BROWSER_URL_MAX`, `CHECK`, `EXCLUDED`, `FP_ACCEPT_HEADER_NAV`, `FP_ACCEPT_LANGUAGE`. Core file: `src/secure_fetch.c` (82 symbols). Documented purpose: libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md):.

## Files

### `tests` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/itest_secure_fetch.c` | c | testing | 3 | no |
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_anti_fp.c` | c | testing | 15 | no |
| `tests/test_browser.c` | c | testing | 28 | no |
| `tests/test_cached_fetch.c` | c | testing | 14 | no |
| `tests/test_hostedit.c` | c | testing | 12 | no |

### `include` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/about_page.h` | h | presentation | 4 | no |
| `include/anti_fp.h` | h | utility | 35 | no |
| `include/browser.h` | h | utility | 28 | no |
| `include/cached_fetch.h` | h | infrastructure | 4 | no |
| `include/hostedit.h` | h | utility | 7 | no |

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/about_page.c` | c | presentation | 6 | no |
| `src/anti_fp.c` | c | utility | 23 | no |
| `src/browser.c` | c | utility | 51 | no |
| `src/cached_fetch.c` | c | infrastructure | 14 | no |
| `src/hostedit.c` | c | utility | 14 | no |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_identity.c` | c | utility | 1 | yes |
| `fuzz/fuzz_net_guard.c` | c | utility | 2 | yes |
| `fuzz/fuzz_settings_page.c` | c | presentation | 1 | yes |

*... and 15 more files in this community.*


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
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_identity.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `private` (function, `fuzz/fuzz_net_guard.c:3`) `* for text the binary classifier would call private (the two cannot disagree);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_net_guard.c:15`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_settings_page.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_ABOUT_PAGE_H` (macro, `include/about_page.h:2`) `#define FREEDOM_ABOUT_PAGE_H`
- `ab_page` (enum, `include/about_page.h:14`)
- `ab_query_len` (function, `include/about_page.h:28`) `unsigned long ab_query_len(const char *query);` - Classifies url (case-insensitive name). The name may be followed only by the end, "?query" or "#frag
- `ab_canonical` (function, `include/about_page.h:31`) `const char *ab_canonical(ab_page p);` - Classifies url (case-insensitive name). The name may be followed only by the end, "?query" or "#frag
- `FREEDOM_ANTI_FP_H` (macro, `include/anti_fp.h:2`) `#define FREEDOM_ANTI_FP_H`
- `FP_TIMER_RESOLUTION_MS` (macro, `include/anti_fp.h:22`) `#define FP_TIMER_RESOLUTION_MS`
- `FP_USER_AGENT` (macro, `include/anti_fp.h:31`) `#define FP_USER_AGENT`
- `FP_ACCEPT_LANGUAGE` (macro, `include/anti_fp.h:33`) `#define FP_ACCEPT_LANGUAGE`
- `FP_ACCEPT_LANGUAGE_HEADER` (macro, `include/anti_fp.h:34`) `#define FP_ACCEPT_LANGUAGE_HEADER`
- `FP_ACCEPT_HEADER_NAV` (macro, `include/anti_fp.h:40`) `#define FP_ACCEPT_HEADER_NAV`
- `FP_SEC_FETCH_DEST_NAV` (macro, `include/anti_fp.h:45`) `#define FP_SEC_FETCH_DEST_NAV`
- `FP_SEC_FETCH_MODE_NAV` (macro, `include/anti_fp.h:46`) `#define FP_SEC_FETCH_MODE_NAV`
- `FP_SEC_FETCH_SITE_NONE` (macro, `include/anti_fp.h:47`) `#define FP_SEC_FETCH_SITE_NONE`
- `FP_SEC_FETCH_USER_ON` (macro, `include/anti_fp.h:48`) `#define FP_SEC_FETCH_USER_ON`
- `fp_timer_resolution_ms` (function, `include/anti_fp.h:52`) `uint64_t fp_timer_resolution_ms(void);`
- `fp_coarsen_time_ms` (function, `include/anti_fp.h:53`) `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);`
- `fp_user_agent` (function, `include/anti_fp.h:57`) `const char *fp_user_agent(void);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 36
- Cross-boundary resolved imports (EXTRACTED): 18

## Connections

- [EXTRACTED] depends_on community 0 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/browser.h.
- [EXTRACTED] depends_on community 6 <-> 7 (strength 0.9): Extracted import edge crosses communities: include/cached_fetch.h imports include/http_cache.h.

## Risks

- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)

## Open Questions

- Why do 28 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in include: secure_fetch changed?
- Should include: secure_fetch be split, given cohesion 0.67?

## Sources

- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_identity.c`
- `fuzz/fuzz_net_guard.c`
- `fuzz/fuzz_settings_page.c`
- `include/about_page.h`
- `include/anti_fp.h`
- `include/browser.h`
- `include/cached_fetch.h`
- `include/hostedit.h`
- `include/identity.h`
- `include/net_guard.h`
- `include/secure_fetch.h`
- `include/settings_page.h`
- `include/ws_hub.h`
- `src/about_page.c`
- `src/anti_fp.c`
- `src/browser.c`
- `src/cached_fetch.c`
- `src/hostedit.c`
- `src/identity.c`
- *... and 15 more*
