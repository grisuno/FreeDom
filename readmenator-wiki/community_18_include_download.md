# include: download

*Community 18 | 8 files | cohesion 0.70*

## Definition

This community groups 8 file(s) rooted at `include` with dominant language c (cohesion 0.70). Central symbols: `DL_ERR_OVERFLOW`, `DL_ESC_MAX`, `DL_FALLBACK_NAME`, `DL_IMAGE_MAX_BYTES`, `DL_MAX_BYTES`, `DL_NAME_MAX`, `FREEDOM_DOWNLOAD_H`, `FREEDOM_PDF_EXPORT_H`. Core file: `tests/test_pdf_export.c` (30 symbols).

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_download.c` | c | utility | 1 | no |
| `fuzz/fuzz_pdf_export.c` | c | utility | 1 | no |
| `include/download.h` | h | utility | 15 | no |
| `include/pdf_export.h` | h | utility | 10 | no |
| `src/download.c` | c | utility | 23 | no |
| `src/pdf_export.c` | c | utility | 4 | no |
| `tests/test_download.c` | c | testing | 24 | no |
| `tests/test_pdf_export.c` | c | testing | 30 | no |

## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_download.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_pdf_export.c:30`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_DOWNLOAD_H` (macro, `include/download.h:2`) `#define FREEDOM_DOWNLOAD_H`
- `DL_NAME_MAX` (macro, `include/download.h:29`) `#define DL_NAME_MAX`
- `DL_FALLBACK_NAME` (macro, `include/download.h:30`) `#define DL_FALLBACK_NAME`
- `DL_MAX_BYTES` (macro, `include/download.h:31`) `#define DL_MAX_BYTES`
- `dl_status` (enum, `include/download.h:33`)
- `dl_should_download` (function, `include/download.h:43`) `int dl_should_download(const char *content_type, const char *content_disposition` - 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be re
- `dl_is_text` (function, `include/download.h:47`) `int dl_is_text(const char *content_type);` - 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, *
- `dl_is_text_path` (function, `include/download.h:50`) `int dl_is_text_path(const char *path);` - 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, *
- `dl_text_page` (function, `include/download.h:54`) `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_` - The page that shows such a document: body escaped inside a <pre>, titled title (NULL = none), so * n
- `dl_image_page` (function, `include/download.h:59`) `char *dl_image_page(const char *body, size_t len, const char *content_type, cons` - The page that shows one image: content_type (or, when it is NULL, the extension of path) names an im
- `dl_is_image_page` (function, `include/download.h:64`) `int dl_is_image_page(const char *html, size_t len);` - 1 when html is exactly what dl_image_page makes: a page whose whole content is one image already ins
- `dl_original` (function, `include/download.h:68`) `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, siz` - The bytes a page made by dl_text_page or dl_image_page was made from, for saving, with their type in
- `literal` (function, `include/download.h:72`) `* a static string literal (never freed). */ const char *dl_ext_for_type(const ch`
- `DL_ERR_OVERFLOW` (function, `include/download.h:81`) `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ d`
- `basename` (function, `include/download.h:86`) `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW`
- `FREEDOM_PDF_EXPORT_H` (macro, `include/pdf_export.h:2`) `#define FREEDOM_PDF_EXPORT_H`
- `PE_NAME_MAX` (macro, `include/pdf_export.h:28`) `#define PE_NAME_MAX`
- `PE_EXT` (macro, `include/pdf_export.h:29`) `#define PE_EXT`
- `PE_EXT_PNG` (macro, `include/pdf_export.h:30`) `#define PE_EXT_PNG`
- `PE_FALLBACK_NAME` (macro, `include/pdf_export.h:31`) `#define PE_FALLBACK_NAME`
- `pe_status` (enum, `include/pdf_export.h:33`)
- `fallback` (function, `include/pdf_export.h:46`) `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty.`
- `trusted` (function, `include/pdf_export.h:51`) `* dir is trusted (chosen by the app from XDG/$HOME);`
- `literal` (function, `include/pdf_export.h:52`) `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);`
- `pe_paginate` (function, `include/pdf_export.h:70`) `size_t pe_paginate(const double *tops, const double *heights, size_t n, double p` - Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usab
- `lc` (function, `src/download.c:15`) `static int lc(int c)` - download — pure helpers for "save this resource to disk". See include/download.h and spec/download.m
- `ci_find` (function, `src/download.c:21`) `static const char *ci_find(const char *hay, const char *needle)` - #include "pdf_export.h"   /* pe_safe_basename: the single audited sanitizer #include <ctype.h> #incl
- `media_type` (function, `src/download.c:35`) `static void media_type(const char *content_type, char *buf, size_t bufsz)` - Writes the lowercased media type of content_type (the part before ';', with * surrounding spaces tri

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 7
- Cross-boundary resolved imports (EXTRACTED): 3

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 8 file(s) lack file-level docs (e.g. `fuzz/fuzz_download.c`)? What purpose do they serve?
- What would break if the most connected file in include: download changed?
- Should include: download be split, given cohesion 0.70?

## Sources

- `fuzz/fuzz_download.c`
- `fuzz/fuzz_pdf_export.c`
- `include/download.h`
- `include/pdf_export.h`
- `src/download.c`
- `src/pdf_export.c`
- `tests/test_download.c`
- `tests/test_pdf_export.c`
