# src: text_shape

*Community 8 | 31 files | cohesion 0.49*

## Definition

This community groups 31 file(s) rooted at `src` with dominant language c (cohesion 0.49). Central symbols: `ASCII`, `DOC`, `DU_MAX_ENCODED_LEN`, `FREEDOM_DATA_URL_H`, `FREEDOM_IMPORT_MAP_H`, `FREEDOM_PAGE_MENU_H`, `FREEDOM_PREFETCH_H`, `FREEDOM_TEXT_SHAPE_H`. Core file: `src/text_shape.c` (105 symbols). Documented purpose: libFuzzer harness for the prefetch lookahead scanner (Hito 29). The scanned.

## Files

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/data_url.c` | c | data_access | 11 | no |
| `src/emoji_pres.inc` | inc | utility | 0 | yes |
| `src/image_loader.c` | c | utility | 12 | no |
| `src/import_map.c` | c | utility | 22 | no |
| `src/page_load.c` | c | presentation | 20 | no |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/data_url.h` | h | data_access | 7 | no |
| `include/import_map.h` | h | utility | 10 | no |
| `include/page_menu.h` | h | presentation | 21 | no |
| `include/prefetch.h` | h | utility | 28 | no |
| `include/text_shape.h` | h | utility | 31 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_data_url.c` | c | testing | 26 | no |
| `tests/test_import_map.c` | c | testing | 8 | no |
| `tests/test_page_menu.c` | c | testing | 5 | yes |
| `tests/test_prefetch.c` | c | testing | 20 | yes |
| `tests/test_text_shape.c` | c | testing | 36 | no |

### `fuzz` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_data_url.c` | c | data_access | 1 | no |
| `fuzz/fuzz_import_map.c` | c | utility | 2 | no |
| `fuzz/fuzz_prefetch.c` | c | utility | 1 | yes |
| `fuzz/fuzz_text_shape.c` | c | utility | 4 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_pagemenu.c` | c | presentation | 31 | no |

*... and 11 more files in this community.*


## Key Symbols

- `worker` (function, `fuzz/fuzz_data_url.c:6`) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, nev`
- `fres` (function, `fuzz/fuzz_import_map.c:17`) `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_import_map.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_prefetch.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_CAP` (macro, `fuzz/fuzz_text_shape.c:23`) `#define FZ_CAP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_shape.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `glyph` (function, `fuzz/fuzz_text_shape.c:54`) `* one lacks a glyph (spec/text_shape.md 8);`
- `ASCII` (function, `fuzz/fuzz_text_shape.c:56`) `* printable ASCII (one run, the requested face) the two must agree. */ double m`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_GLYPHS` (macro, `fuzz/fuzz_webfont_register.c:24`) `#define FZ_GLYPHS`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont_register.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_pagemenu.c:5`) `#define _GNU_SOURCE`
- `PMU_FONT` (macro, `gui/bui_pagemenu.c:14`) `#define PMU_FONT`
- `PMU_PAD` (macro, `gui/bui_pagemenu.c:15`) `#define PMU_PAD`
- `PMU_CHECK_W` (macro, `gui/bui_pagemenu.c:16`) `#define PMU_CHECK_W`
- `PMU_INDENT` (macro, `gui/bui_pagemenu.c:17`) `#define PMU_INDENT`
- `PMU_MIN_W` (macro, `gui/bui_pagemenu.c:18`) `#define PMU_MIN_W`
- `PMU_MAX_W` (macro, `gui/bui_pagemenu.c:19`) `#define PMU_MAX_W`
- `PMU_EXT_ROWS` (macro, `gui/bui_pagemenu.c:20`) `#define PMU_EXT_ROWS`
- `page_menu` (struct, `gui/bui_pagemenu.c:22`)
- `pagemenu_close` (function, `gui/bui_pagemenu.c:36`) `void pagemenu_close(browser_window *w)`
- `click_of` (function, `gui/bui_pagemenu.c:48`) `static xu_ctx click_of(const struct page_menu *m)`
- `fill` (function, `gui/bui_pagemenu.c:53`) `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` - if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page); if (m->pixe
- `place` (function, `gui/bui_pagemenu.c:83`) `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
- `link_address` (function, `gui/bui_pagemenu.c:89`) `static char *link_address(const browser_window *w, const char *href)` - const pm_row *p = &m->rows[i]; double kw = p->keys[0] != '\0' ? measure_slice(cr, p->keys, strlen(p-
- `image_address` (function, `gui/bui_pagemenu.c:98`) `static char *image_address(const browser_window *w, const char *src)`
- `fetchable` (function, `gui/bui_pagemenu.c:105`) `static int fetchable(const char *url)`
- `field_focus` (function, `gui/bui_pagemenu.c:107`) `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
- `tell_page` (function, `gui/bui_pagemenu.c:118`) `static void tell_page(browser_window *w, dom_node_id node, const char *type, dou` - static int fetchable(const char *url) { return url != NULL && strncmp(url, "https://", 8) == 0; } vo
- `page_hears` (function, `gui/bui_pagemenu.c:130`) `static int page_hears(const browser_window *w)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 37
- Cross-boundary resolved imports (EXTRACTED): 38

## Connections

- [EXTRACTED] depends_on community 8 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_pagemenu.c imports gui/bui_shared.h.

## Risks

- [layer strict] `gui/bui_pagemenu.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/ext_action.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_page_menu.c` (testing) -> `include/page_menu.h` (presentation)

## Open Questions

- Why do 25 file(s) lack file-level docs (e.g. `fuzz/fuzz_data_url.c`)? What purpose do they serve?
- What would break if the most connected file in src: text_shape changed?
- Should src: text_shape be split, given cohesion 0.49?

## Sources

- `fuzz/fuzz_data_url.c`
- `fuzz/fuzz_import_map.c`
- `fuzz/fuzz_prefetch.c`
- `fuzz/fuzz_text_shape.c`
- `fuzz/fuzz_webfont.c`
- `fuzz/fuzz_webfont_register.c`
- `gui/bui_pagemenu.c`
- `include/data_url.h`
- `include/import_map.h`
- `include/page_menu.h`
- `include/prefetch.h`
- `include/text_shape.h`
- `include/webfont.h`
- `include/webfont_load.h`
- `src/data_url.c`
- `src/emoji_pres.inc`
- `src/image_loader.c`
- `src/import_map.c`
- `src/page_load.c`
- `src/page_menu.c`
- *... and 11 more*
