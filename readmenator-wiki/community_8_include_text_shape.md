# include: text_shape

*Community 8 | 16 files | cohesion 0.55*

## Definition

This community groups 16 file(s) rooted at `include` with dominant language c (cohesion 0.55). Central symbols: `ASCII`, `DU_MAX_ENCODED_LEN`, `FREEDOM_DATA_URL_H`, `FREEDOM_TEXT_SHAPE_H`, `FREEDOM_WEBFONT_H`, `FREEDOM_WEBFONT_LOAD_H`, `FZ_CAP`, `FZ_GLYPHS`. Core file: `src/text_shape.c` (75 symbols). Documented purpose: libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). The.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_data_url.c` | c | data_access | 1 | no |
| `fuzz/fuzz_text_shape.c` | c | utility | 4 | no |
| `fuzz/fuzz_webfont.c` | c | utility | 1 | yes |
| `fuzz/fuzz_webfont_register.c` | c | utility | 2 | no |
| `include/data_url.h` | h | data_access | 7 | no |
| `include/text_shape.h` | h | utility | 25 | no |
| `include/webfont.h` | h | utility | 17 | no |
| `include/webfont_load.h` | h | utility | 7 | no |
| `src/data_url.c` | c | data_access | 11 | no |
| `src/text_shape.c` | c | utility | 75 | no |
| `src/webfont.c` | c | utility | 15 | no |
| `src/webfont_load.c` | c | utility | 11 | no |
| `tests/test_data_url.c` | c | testing | 26 | no |
| `tests/test_text_shape.c` | c | testing | 28 | no |
| `tests/test_webfont.c` | c | testing | 13 | no |
| `tests/test_webfont_load.c` | c | testing | 16 | no |

## Key Symbols

- `worker` (function, `fuzz/fuzz_data_url.c:6`) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, nev`
- `FZ_CAP` (macro, `fuzz/fuzz_text_shape.c:23`) `#define FZ_CAP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_shape.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `glyph` (function, `fuzz/fuzz_text_shape.c:54`) `* one lacks a glyph (spec/text_shape.md 8);`
- `ASCII` (function, `fuzz/fuzz_text_shape.c:56`) `* printable ASCII (one run, the requested face) the two must agree. */ double m`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_GLYPHS` (macro, `fuzz/fuzz_webfont_register.c:24`) `#define FZ_GLYPHS`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont_register.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_DATA_URL_H` (macro, `include/data_url.h:2`) `#define FREEDOM_DATA_URL_H`
- `allocation` (function, `include/data_url.h:21`) `* * du_base64_payload does no allocation (it only slices the caller's url string`
- `du_status` (enum, `include/data_url.h:27`)
- `DU_MAX_ENCODED_LEN` (macro, `include/data_url.h:43`) `#define DU_MAX_ENCODED_LEN`
- `du_is_data_url` (function, `include/data_url.h:46`) `int du_is_data_url(const char *url);` - 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding
- `worker` (function, `include/data_url.h:59`) `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);`
- `closed` (function, `include/data_url.h:65`) `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/ou`
- `content` (function, `include/text_shape.h:11`) `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh)`
- `FREEDOM_TEXT_SHAPE_H` (macro, `include/text_shape.h:19`) `#define FREEDOM_TEXT_SHAPE_H`
- `tsh_font` (struct, `include/text_shape.h:33`) - Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags. The engine matches the g
- `family` (type_alias, `include/text_shape.h:33`) `typedef struct tsh_font { int family;` - Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags. The engine matches the g
- `TSH_LOCAL_LISTS` (macro, `include/text_shape.h:46`) `#define TSH_LOCAL_LISTS`
- `TSH_LOCAL_FAMILIES` (macro, `include/text_shape.h:47`) `#define TSH_LOCAL_FAMILIES`
- `TSH_FAMILY_MAX` (macro, `include/text_shape.h:48`) `#define TSH_FAMILY_MAX`
- `tsh_family_is_generic` (function, `include/text_shape.h:52`) `int tsh_family_is_generic(const char *name);` - 1 for a CSS generic family keyword (serif, sans-serif, monospace, cursive, * fantasy, system-ui, ui-
- `wins` (function, `include/text_shape.h:58`) `* the first name the resolver accepts wins (returns 1, family in out). Pure: the`
- `tsh_pick_family` (function, `include/text_shape.h:68`) `const char *tsh_pick_family(const char *req, const char *const *subs, const int` - The acceptance rule for one requested name given fontconfig's substituted family list subs[0..n) and
- `tsh_local_handle` (function, `include/text_shape.h:75`) `int tsh_local_handle(const char *list);` - Handle (>0) for an author family list that resolves to a local family, cached per list; 0 when nothi
- `TSH_MAX_GLYPHS` (macro, `include/text_shape.h:77`) `#define TSH_MAX_GLYPHS`
- `TSH_MAX_TEXT` (macro, `include/text_shape.h:78`) `#define TSH_MAX_TEXT`
- `tsh_status` (enum, `include/text_shape.h:80`)
- `tsh_ready` (function, `include/text_shape.h:89`) `int tsh_ready(void);` - 1 once a fallback (sans) font resolves; lazily initialises on first call. * 0 means no font backend:

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 21
- Cross-boundary resolved imports (EXTRACTED): 17

## Connections

- [EXTRACTED] depends_on community 0 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/data_url.h.

## Risks

- [layer strict] `gui/browser_ui.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)

## Open Questions

- Why do 15 file(s) lack file-level docs (e.g. `fuzz/fuzz_data_url.c`)? What purpose do they serve?
- What would break if the most connected file in include: text_shape changed?
- Should include: text_shape be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_data_url.c`
- `fuzz/fuzz_text_shape.c`
- `fuzz/fuzz_webfont.c`
- `fuzz/fuzz_webfont_register.c`
- `include/data_url.h`
- `include/text_shape.h`
- `include/webfont.h`
- `include/webfont_load.h`
- `src/data_url.c`
- `src/text_shape.c`
- `src/webfont.c`
- `src/webfont_load.c`
- `tests/test_data_url.c`
- `tests/test_text_shape.c`
- `tests/test_webfont.c`
- `tests/test_webfont_load.c`
