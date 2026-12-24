# src: page_view

*Community 8 | 32 files | cohesion 0.56*

## Definition

This community groups 32 file(s) rooted at `src` with dominant language c (cohesion 0.56). Central symbols: `ASCII`, `CI_COND_MAX`, `CI_LM_ALL`, `CI_LM_SKIP`, `CI_LM_WRAP`, `CI_MAX_DEPTH`, `CI_MAX_PER_PAGE`, `CI_MAX_PER_SHEET`. Core file: `src/page_view.c` (122 symbols). Documented purpose: fuzz_css_import -- hostile stylesheet text through the @import prelude reader.

## Files

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/css_import.c` | c | utility | 19 | yes |
| `src/emoji_pres.inc` | inc | utility | 0 | yes |
| `src/import_map.c` | c | utility | 22 | no |
| `src/page_load.c` | c | presentation | 16 | no |
| `src/page_view.c` | c | presentation | 122 | no |

### `fuzz` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_css_import.c` | c | utility | 4 | yes |
| `fuzz/fuzz_html_parse.c` | c | utility | 0 | no |
| `fuzz/fuzz_import_map.c` | c | utility | 2 | no |
| `fuzz/fuzz_prefetch.c` | c | utility | 1 | yes |
| `fuzz/fuzz_style_set.c` | c | utility | 3 | yes |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/css_import.h` | h | utility | 17 | no |
| `include/import_map.h` | h | utility | 10 | no |
| `include/prefetch.h` | h | utility | 28 | no |
| `include/style_set.h` | h | utility | 2 | yes |
| `include/text_shape.h` | h | utility | 30 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_css_import.c` | c | testing | 23 | yes |
| `tests/test_import_map.c` | c | testing | 8 | no |
| `tests/test_prefetch.c` | c | testing | 19 | yes |
| `tests/test_style_set.c` | c | testing | 6 | no |
| `tests/test_text_shape.c` | c | testing | 36 | no |

*... and 12 more files in this community.*


## Key Symbols

- `fz_out` (struct, `fuzz/fuzz_css_import.c:13`)
- `fz_emit` (function, `fuzz/fuzz_css_import.c:15`) `static int fz_emit(void *ctx, const char *s, size_t n)`
- `fz_resolve` (function, `fuzz/fuzz_css_import.c:25`) `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, s` - ctx != NULL: fail. Otherwise a hostile resolver: joins with braces and comment * openers, the worst
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_import.c:50`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `fres` (function, `fuzz/fuzz_import_map.c:17`) `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_import_map.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_prefetch.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `lower_ascii` (function, `fuzz/fuzz_style_set.c:12`) `static int lower_ascii(int c)`
- `oracle_layer` (function, `fuzz/fuzz_style_set.c:14`) `static int oracle_layer(const char *s, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_style_set.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_CAP` (macro, `fuzz/fuzz_text_shape.c:23`) `#define FZ_CAP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_shape.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `glyph` (function, `fuzz/fuzz_text_shape.c:54`) `* one lacks a glyph (spec/text_shape.md 8);`
- `ASCII` (function, `fuzz/fuzz_text_shape.c:56`) `* printable ASCII (one run, the requested face) the two must agree. */ double m`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_GLYPHS` (macro, `fuzz/fuzz_webfont_register.c:24`) `#define FZ_GLYPHS`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont_register.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_CSS_IMPORT_H` (macro, `include/css_import.h:2`) `#define FREEDOM_CSS_IMPORT_H`
- `CI_URL_MAX` (macro, `include/css_import.h:19`) `#define CI_URL_MAX`
- `CI_COND_MAX` (macro, `include/css_import.h:20`) `#define CI_COND_MAX`
- `CI_MAX_DEPTH` (macro, `include/css_import.h:21`) `#define CI_MAX_DEPTH`
- `CI_MAX_PER_PAGE` (macro, `include/css_import.h:22`) `#define CI_MAX_PER_PAGE`
- `CI_MAX_PER_SHEET` (macro, `include/css_import.h:23`) `#define CI_MAX_PER_SHEET`
- `url` (type_alias, `include/css_import.h:24`) `typedef struct ci_import { char url[CI_URL_MAX];` - css_import -- pure reader of a stylesheet's @import prelude (spec/css_import.md).  No I/O, no alloca
- `ci_import` (struct, `include/css_import.h:25`)
- `ci_scan` (function, `include/css_import.h:36`) `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` - Reads the leading @import rules of css[0,len) into out (at most cap). Skips whitespace, comments, @c
- `ci_wrap` (function, `include/css_import.h:41`) `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t cc` - Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {" (only the parts pres
- `CI_LM_ALL` (macro, `include/css_import.h:44`) `#define CI_LM_ALL`
- `CI_LM_WRAP` (macro, `include/css_import.h:45`) `#define CI_LM_WRAP`
- `CI_LM_SKIP` (macro, `include/css_import.h:46`) `#define CI_LM_SKIP`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 37
- Cross-boundary resolved imports (EXTRACTED): 29

## Connections

- [EXTRACTED] depends_on community 8 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_html_parse.c imports include/html_parse.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 23 file(s) lack file-level docs (e.g. `fuzz/fuzz_html_parse.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view changed?
- Should src: page_view be split, given cohesion 0.56?

## Sources

- `fuzz/fuzz_css_import.c`
- `fuzz/fuzz_html_parse.c`
- `fuzz/fuzz_import_map.c`
- `fuzz/fuzz_prefetch.c`
- `fuzz/fuzz_style_set.c`
- `fuzz/fuzz_text_shape.c`
- `fuzz/fuzz_webfont.c`
- `fuzz/fuzz_webfont_register.c`
- `include/css_import.h`
- `include/import_map.h`
- `include/prefetch.h`
- `include/style_set.h`
- `include/text_shape.h`
- `include/webfont.h`
- `include/webfont_load.h`
- `src/css_import.c`
- `src/emoji_pres.inc`
- `src/import_map.c`
- `src/page_load.c`
- `src/page_view.c`
- *... and 12 more*
