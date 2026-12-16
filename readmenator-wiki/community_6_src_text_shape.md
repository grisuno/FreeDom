# src: text_shape

*Community 6 | 34 files | cohesion 0.55*

## Definition

This community groups 34 file(s) rooted at `src` with dominant language c (cohesion 0.55). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `ASCII`, `DOC`, `DU_MAX_ENCODED_LEN`, `FREEDOM_DATA_URL_H`. Core file: `src/text_shape.c` (82 symbols). Documented purpose: libFuzzer harness for the prefetch lookahead scanner (Hito 29). The scanned.

## Files

### `src` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/data_url.c` | c | data_access | 11 | no |
| `src/image_loader.c` | c | utility | 12 | no |
| `src/import_map.c` | c | utility | 22 | no |
| `src/link_sheets.c` | c | utility | 18 | no |
| `src/page_load.c` | c | presentation | 16 | no |

### `include` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/data_url.h` | h | data_access | 7 | no |
| `include/import_map.h` | h | utility | 10 | no |
| `include/link_sheets.h` | h | utility | 15 | no |
| `include/prefetch.h` | h | utility | 28 | no |
| `include/req_meta.h` | h | utility | 18 | yes |

### `tests` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_data_url.c` | c | testing | 26 | no |
| `tests/test_import_map.c` | c | testing | 8 | no |
| `tests/test_link_sheets.c` | c | testing | 4 | yes |
| `tests/test_prefetch.c` | c | testing | 19 | yes |
| `tests/test_req_meta.c` | c | testing | 8 | yes |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_data_url.c` | c | data_access | 1 | no |
| `fuzz/fuzz_import_map.c` | c | utility | 2 | no |
| `fuzz/fuzz_prefetch.c` | c | utility | 1 | yes |
| `fuzz/fuzz_req_meta.c` | c | utility | 2 | yes |
| `fuzz/fuzz_text_shape.c` | c | utility | 4 | no |

*... and 14 more files in this community.*


## Key Symbols

- `worker` (function, `fuzz/fuzz_data_url.c:6`) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, nev`
- `fres` (function, `fuzz/fuzz_import_map.c:17`) `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_import_map.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_prefetch.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check_value` (function, `fuzz/fuzz_req_meta.c:10`) `static void check_value(const char *v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_req_meta.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `FREEDOM_IMPORT_MAP_H` (macro, `include/import_map.h:2`) `#define FREEDOM_IMPORT_MAP_H`
- `algorithm` (function, `include/import_map.h:13`) `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the`
- `IM_MAX_TEXT` (macro, `include/import_map.h:17`) `#define IM_MAX_TEXT`
- `IM_MAX_ENTRIES` (macro, `include/import_map.h:18`) `#define IM_MAX_ENTRIES`
- `IM_MAX_SCOPES` (macro, `include/import_map.h:19`) `#define IM_MAX_SCOPES`
- `im_map` (type_alias, `include/import_map.h:23`) `typedef struct im_map im_map;`
- `map` (function, `include/import_map.h:28`) `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const ch`
- `im_resolve` (function, `include/import_map.h:33`) `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_` - Resolves specifier as imported from base (the importing module's URL). 0 with the * absolute URL in
- `im_count` (function, `include/import_map.h:37`) `size_t im_count(const im_map *m);` - Resolves specifier as imported from base (the importing module's URL). 0 with the * absolute URL in
- `im_free` (function, `include/import_map.h:40`) `void im_free(im_map *m);` - Resolves specifier as imported from base (the importing module's URL). 0 with the * absolute URL in

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 41
- Cross-boundary resolved imports (EXTRACTED): 34

## Connections

- [EXTRACTED] depends_on community 0 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/data_url.h.

## Risks

- [layer strict] `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)

## Open Questions

- Why do 26 file(s) lack file-level docs (e.g. `fuzz/fuzz_data_url.c`)? What purpose do they serve?
- What would break if the most connected file in src: text_shape changed?
- Should src: text_shape be split, given cohesion 0.55?

## Sources

- `fuzz/fuzz_data_url.c`
- `fuzz/fuzz_import_map.c`
- `fuzz/fuzz_prefetch.c`
- `fuzz/fuzz_req_meta.c`
- `fuzz/fuzz_text_shape.c`
- `fuzz/fuzz_webfont.c`
- `fuzz/fuzz_webfont_register.c`
- `include/data_url.h`
- `include/import_map.h`
- `include/link_sheets.h`
- `include/prefetch.h`
- `include/req_meta.h`
- `include/text_shape.h`
- `include/webfont.h`
- `include/webfont_load.h`
- `src/data_url.c`
- `src/image_loader.c`
- `src/import_map.c`
- `src/link_sheets.c`
- `src/page_load.c`
- *... and 14 more*
