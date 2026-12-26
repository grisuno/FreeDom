# include: ext_api

*Community 4 | 89 files | cohesion 0.72*

## Definition

This community groups 89 file(s) rooted at `include` with dominant language c (cohesion 0.72). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `ADD`, `ALL`, `BIO_MAX_FILE`, `BKP_ROW_H`. Core file: `src/ext_api.c` (115 symbols). Documented purpose: bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md). Oracles:.

## Files

### `include` (25 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/about_page.h` | h | presentation | 4 | no |
| `include/bookmark_io.h` | h | utility | 8 | no |
| `include/bookmark_page.h` | h | presentation | 12 | no |
| `include/bookmarks.h` | h | utility | 24 | no |
| `include/browser.h` | h | utility | 28 | no |

### `src` (25 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/about_page.c` | c | presentation | 6 | no |
| `src/bookmark_io.c` | c | utility | 36 | no |
| `src/bookmark_page.c` | c | presentation | 37 | no |
| `src/bookmarks.c` | c | utility | 48 | no |
| `src/browser.c` | c | utility | 53 | no |

### `tests` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_about_page.c` | c | testing | 5 | yes |
| `tests/test_bookmark_io.c` | c | testing | 12 | yes |
| `tests/test_bookmark_page.c` | c | testing | 12 | yes |
| `tests/test_bookmarks.c` | c | testing | 16 | yes |

### `fuzz` (17 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_bookmark_io.c` | c | utility | 8 | yes |
| `fuzz/fuzz_browser.c` | c | utility | 9 | no |
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_dnr_regex.c` | c | utility | 0 | no |

### `gui` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_load.c` | c | utility | 85 | no |
| `gui/bui_panel.c` | c | utility | 40 | no |

*... and 69 more files in this community.*


## Key Symbols

- `same` (function, `fuzz/fuzz_bookmark_io.c:13`) `static void same(const bm_tree *a, const bm_tree *b)`
- `check` (function, `fuzz/fuzz_bookmark_io.c:21`) `static void check(const bm_tree *t)`
- `walked` (function, `fuzz/fuzz_bookmark_io.c:44`) `static size_t walked(const bm_tree *t, bm_id f)` - if (bio_import(html, strlen(html), &v, &st) != BIO_OK \|\| st.skipped != 0) abort(); same(t, v); } bm_
- `edit` (function, `fuzz/fuzz_bookmark_io.c:50`) `static void edit(bm_tree *t, const uint8_t *d, size_t len)`
- `width` (function, `fuzz/fuzz_bookmark_io.c:66`) `static double width(void *ctx, const char *s, size_t n, stp_font f)`
- `show` (function, `fuzz/fuzz_bookmark_io.c:68`) `static void show(const bm_tree *t, const uint8_t *d, size_t len)`
- `bkp_star_build` (function, `fuzz/fuzz_bookmark_io.c:79`) `bkp_star_build(&st, (stp_rect)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_bookmark_io.c:83`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_POSIX_C_SOURCE` (macro, `fuzz/fuzz_browser.c:8`) `#define _POSIX_C_SOURCE`
- `SNAP_MAX` (macro, `fuzz/fuzz_browser.c:17`) `#define SNAP_MAX`
- `pos` (type_alias, `fuzz/fuzz_browser.c:18`) `typedef struct snap { size_t n, pos;` - define SNAP_MAX 512
- `snap` (struct, `fuzz/fuzz_browser.c:19`)
- `snap_free` (function, `fuzz/fuzz_browser.c:25`) `static void snap_free(snap *s)`
- `snap_take` (function, `fuzz/fuzz_browser.c:30`) `static void snap_take(snap *s, const browser_state *bs)`
- `snap_check` (function, `fuzz/fuzz_browser.c:41`) `static void snap_check(const snap *s, const browser_state *bs)`
- `invariants` (function, `fuzz/fuzz_browser.c:48`) `static void invariants(const browser_state *bs)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_browser.c:53`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `lo` (function, `fuzz/fuzz_dnr.c:18`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:21`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" #include "header_ops.h"
- `ref_match` (function, `fuzz/fuzz_dnr.c:39`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:63`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_doc_title.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FUZZ_TABS` (macro, `fuzz/fuzz_ext_action.c:13`) `#define FUZZ_TABS`
- `h` (type_alias, `fuzz/fuzz_ext_action.c:14`) `typedef struct snap { uint64_t h[FUZZ_TABS + 1];` - define FUZZ_TABS 4u
- `snap` (struct, `fuzz/fuzz_ext_action.c:15`)
- `mix` (function, `fuzz/fuzz_ext_action.c:17`) `static uint64_t mix(uint64_t h, const void *p, size_t n)`
- `hash_of` (function, `fuzz/fuzz_ext_action.c:23`) `static uint64_t hash_of(const xc_view *v)`
- `text_ok` (function, `fuzz/fuzz_ext_action.c:35`) `static void text_ok(const char *s, size_t max)`
- `look` (function, `fuzz/fuzz_ext_action.c:41`) `static snap look(const xc_action *a)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_action.c:62`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 124
- Cross-boundary resolved imports (EXTRACTED): 49

## Connections

- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.
- [EXTRACTED] depends_on community 11 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/zip_read.h.
- [EXTRACTED] depends_on community 5 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_field.c imports include/utf8_step.h.

## Risks

- [layer strict] `src/ext_action.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation)
- [layer strict] `tests/test_bookmark_page.c` (testing) -> `include/bookmark_page.h` (presentation)
- [layer strict] `tests/test_ext_action.c` (testing) -> `include/ext_action.h` (presentation)
- [layer strict] `tests/test_ext_api.c` (testing) -> `include/ext_api.h` (presentation)
- [layer strict] `tests/test_ext_host.c` (testing) -> `include/ext_api.h` (presentation)
- [layer strict] `tests/test_settings_page.c` (testing) -> `include/settings_page.h` (presentation)
- [dataflow UNCHECKED_ALLOC] `gui/bui_load.c:1167` `gui_sub_deliver` `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.
- [dataflow UNCHECKED_ALLOC] `gui/bui_load.c:1273` `gui_sub_perform` `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.

## Open Questions

- Why do 63 file(s) lack file-level docs (e.g. `fuzz/fuzz_browser.c`)? What purpose do they serve?
- What would break if the most connected file in include: ext_api changed?
- Should include: ext_api be split, given cohesion 0.72?

## Sources

- `fuzz/fuzz_bookmark_io.c`
- `fuzz/fuzz_browser.c`
- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_dnr_regex.c`
- `fuzz/fuzz_doc_title.c`
- `fuzz/fuzz_ext_action.c`
- `fuzz/fuzz_ext_api.c`
- `fuzz/fuzz_ext_inject.c`
- `fuzz/fuzz_ext_install.c`
- `fuzz/fuzz_ext_menu.c`
- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_req_meta.c`
- `fuzz/fuzz_settings_page.c`
- `fuzz/fuzz_textfield.c`
- `fuzz/fuzz_web_request.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `gui/bui_load.c`
- `gui/bui_panel.c`
- `include/about_page.h`
- *... and 69 more*
