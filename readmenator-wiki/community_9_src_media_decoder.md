# src: media_decoder

*Community 9 | 15 files | cohesion 0.48*

## Definition

This community groups 15 file(s) rooted at `tests` with dominant language c (cohesion 0.48). Central symbols: `CI_COND_MAX`, `CI_LM_ALL`, `CI_LM_SKIP`, `CI_LM_WRAP`, `CI_MAX_DEPTH`, `CI_MAX_PER_PAGE`, `CI_MAX_PER_SHEET`, `CI_URL_MAX`. Core file: `tests/test_tab.c` (219 symbols). Documented purpose: fuzz_css_import -- hostile stylesheet text through the @import prelude reader.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_css_import.c` | c | utility | 4 | yes |
| `fuzz/fuzz_html_parse.c` | c | utility | 0 | no |
| `fuzz/fuzz_media_frames.c` | c | utility | 5 | no |
| `include/css_import.h` | h | utility | 17 | no |
| `include/media_decoder.h` | h | utility | 12 | no |
| `include/media_frames.h` | h | utility | 20 | no |
| `src/css_import.c` | c | utility | 19 | yes |
| `src/media_decoder.c` | c | utility | 21 | no |
| `src/media_frames.c` | c | utility | 8 | no |
| `src/media_frames_run.c` | c | utility | 6 | no |
| `tests/test_css_import.c` | c | testing | 23 | yes |
| `tests/test_media_decoder.c` | c | testing | 6 | no |
| `tests/test_media_frames.c` | c | testing | 9 | yes |
| `tests/test_tab.c` | c | testing | 219 | no |
| `tests/tiny_mp4.h` | h | testing | 0 | yes |

## Key Symbols

- `fz_out` (struct, `fuzz/fuzz_css_import.c:13`)
- `fz_emit` (function, `fuzz/fuzz_css_import.c:15`) `static int fz_emit(void *ctx, const char *s, size_t n)`
- `fz_resolve` (function, `fuzz/fuzz_css_import.c:25`) `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, s` - ctx != NULL: fail. Otherwise a hostile resolver: joins with braces and comment * openers, the worst
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_import.c:50`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `src` (struct, `fuzz/fuzz_media_frames.c:12`)
- `rd` (function, `fuzz/fuzz_media_frames.c:13`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:20`)
- `wr` (function, `fuzz/fuzz_media_frames.c:21`) `static int wr(void *c, void *buf, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:34`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `ci_link_media` (function, `include/css_import.h:53`) `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` - Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the whitespace-trimmed list
- `ci_balanced` (function, `include/css_import.h:57`) `int ci_balanced(const char *css, size_t len);` - 1 iff every comment and string in css[0,len) terminates and the braces outside * them never go negat
- `zero` (function, `include/css_import.h:60`) `* outside comments and strings that would take the depth below zero (a stray clo`
- `url` (function, `include/css_import.h:75`) `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase`
- `FREEDOM_MEDIA_DECODER_H` (macro, `include/media_decoder.h:2`) `#define FREEDOM_MEDIA_DECODER_H`
- `md_cmd` (enum, `include/media_decoder.h:29`) - Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream info, errors)
- `md_resp` (enum, `include/media_decoder.h:38`) - Response tags (decoder → parent). Protocol v2: all PTS travel in MICROSECONDS (int64), computed with
- `MD_MAX_SEGMENT_BYTES` (macro, `include/media_decoder.h:46`) `#define MD_MAX_SEGMENT_BYTES`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 16
- Cross-boundary resolved imports (EXTRACTED): 17

## Connections

- [EXTRACTED] depends_on community 9 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_html_parse.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 0 <-> 9 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/media_decoder.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 10 file(s) lack file-level docs (e.g. `fuzz/fuzz_html_parse.c`)? What purpose do they serve?
- What would break if the most connected file in src: media_decoder changed?
- Should src: media_decoder be split, given cohesion 0.48?

## Sources

- `fuzz/fuzz_css_import.c`
- `fuzz/fuzz_html_parse.c`
- `fuzz/fuzz_media_frames.c`
- `include/css_import.h`
- `include/media_decoder.h`
- `include/media_frames.h`
- `src/css_import.c`
- `src/media_decoder.c`
- `src/media_frames.c`
- `src/media_frames_run.c`
- `tests/test_css_import.c`
- `tests/test_media_decoder.c`
- `tests/test_media_frames.c`
- `tests/test_tab.c`
- `tests/tiny_mp4.h`
