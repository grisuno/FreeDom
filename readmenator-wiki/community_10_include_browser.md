# include: browser

*Community 10 | 18 files | cohesion 0.55*

## Definition

This community groups 18 file(s) rooted at `include` with dominant language c (cohesion 0.55). Central symbols: `BROWSER_CLOSED_MAX`, `BROWSER_STATUS_DURATION_MS`, `BROWSER_STATUS_MAX`, `BROWSER_URL_MAX`, `FREEDOM_ABOUT_PAGE_H`, `FREEDOM_BROWSER_H`, `FREEDOM_OS_SANDBOX_H`, `FREEDOM_RENDERER_H`. Core file: `src/browser.c` (51 symbols). Documented purpose: libFuzzer harness for settings_page + about_page (spec/settings_page.md,.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_settings_page.c` | c | presentation | 1 | yes |
| `include/about_page.h` | h | presentation | 4 | no |
| `include/browser.h` | h | utility | 28 | no |
| `include/os_sandbox.h` | h | utility | 12 | no |
| `include/renderer.h` | h | presentation | 7 | no |
| `include/settings_page.h` | h | presentation | 15 | no |
| `include/util.h` | h | utility | 6 | yes |
| `src/about_page.c` | c | presentation | 6 | no |
| `src/browser.c` | c | utility | 51 | no |
| `src/os_sandbox.c` | c | utility | 31 | no |
| `src/renderer.c` | c | presentation | 6 | no |
| `src/settings_page.c` | c | presentation | 32 | no |
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_browser.c` | c | testing | 28 | no |
| `tests/test_os_sandbox.c` | c | testing | 19 | no |
| `tests/test_renderer.c` | c | testing | 8 | no |
| `tests/test_settings_page.c` | c | testing | 12 | yes |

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
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_settings_page.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_ABOUT_PAGE_H` (macro, `include/about_page.h:2`) `#define FREEDOM_ABOUT_PAGE_H`
- `ab_page` (enum, `include/about_page.h:14`)
- `ab_query_len` (function, `include/about_page.h:28`) `unsigned long ab_query_len(const char *query);` - Classifies url (case-insensitive name). The name may be followed only by the end, "?query" or "#frag
- `ab_canonical` (function, `include/about_page.h:31`) `const char *ab_canonical(ab_page p);` - Classifies url (case-insensitive name). The name may be followed only by the end, "?query" or "#frag
- `FREEDOM_BROWSER_H` (macro, `include/browser.h:2`) `#define FREEDOM_BROWSER_H`
- `BROWSER_URL_MAX` (macro, `include/browser.h:21`) `#define BROWSER_URL_MAX`
- `BROWSER_STATUS_MAX` (macro, `include/browser.h:24`) `#define BROWSER_STATUS_MAX`
- `BROWSER_STATUS_DURATION_MS` (macro, `include/browser.h:25`) `#define BROWSER_STATUS_DURATION_MS`
- `browser_state` (struct, `include/browser.h:27`)
- `browser_status` (enum, `include/browser.h:65`)
- `state` (function, `include/browser.h:76`) `* state (frees old history and page buffers). */ browser_status browser_init(bro`
- `browser_free` (function, `include/browser.h:80`) `void browser_free(browser_state *bs);` - Zero-initialise or reset a state. Safe to call on an already-initialised * state (frees old history
- `browser_set_page` (function, `include/browser.h:85`) `* browser_set_page() with the result. */ browser_status browser_navigate(browser`
- `one` (function, `include/browser.h:104`) `* A navigate while pending first aborts the pending one (the new one replaces it`
- `browser_commit_pending` (function, `include/browser.h:107`) `void browser_commit_pending(browser_state *bs);` - Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the
- `browser_abort_pending` (function, `include/browser.h:108`) `int browser_abort_pending(browser_state *bs);`
- `browser_has_pending` (function, `include/browser.h:109`) `int browser_has_pending(const browser_state *bs);`
- `browser_entry_doc` (function, `include/browser.h:112`) `int browser_entry_doc(const browser_state *bs, size_t pos);` - Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the
- `browser_doc_index` (function, `include/browser.h:116`) `int browser_doc_index(const browser_state *bs);` - Index of the current entry within its document's contiguous run of entries (0 for * the entry the do
- `browser_set_entry_scroll` (function, `include/browser.h:122`) `void browser_set_entry_scroll(browser_state *bs, double scroll);` - Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 17
- Cross-boundary resolved imports (EXTRACTED): 14

## Connections

- [EXTRACTED] depends_on community 0 <-> 10 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/browser.h.

## Risks

- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_renderer.c` (testing) -> `include/renderer.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)

## Open Questions

- Why do 14 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in include: browser changed?
- Should include: browser be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_settings_page.c`
- `include/about_page.h`
- `include/browser.h`
- `include/os_sandbox.h`
- `include/renderer.h`
- `include/settings_page.h`
- `include/util.h`
- `src/about_page.c`
- `src/browser.c`
- `src/os_sandbox.c`
- `src/renderer.c`
- `src/settings_page.c`
- `tests/test_about_page.c`
- `tests/test_browser.c`
- `tests/test_os_sandbox.c`
- `tests/test_renderer.c`
- `tests/test_settings_page.c`
