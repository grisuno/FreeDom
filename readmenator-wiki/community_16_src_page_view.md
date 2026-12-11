# src: page_view

*Community 16 | 5 files | cohesion 0.80*

## Definition

This community groups 5 file(s) rooted at `src` with dominant language c (cohesion 0.80). Central symbols: `FREEDOM_STYLE_SET_H`, `LLVMFuzzerTestOneInput`, `_POSIX_C_SOURCE`, `annotate_replaced_run`, `append_hidden_controls`, `append_style_text`, `bg_from_inline`, `cell_has_nested_table`. Core file: `src/page_view.c` (108 symbols). Documented purpose: libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md). The input is split on 0x00 into up to 64 texts; the mask must equal a naive quadratic oracle an.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_style_set.c` | c | utility | 3 | yes |
| `include/style_set.h` | h | utility | 2 | yes |
| `src/page_view.c` | c | presentation | 108 | no |
| `src/style_set.c` | c | utility | 4 | no |
| `tests/test_style_set.c` | c | testing | 6 | no |

## Key Symbols

- `lower_ascii` (function, `fuzz/fuzz_style_set.c:12`) `static int lower_ascii(int c)`
- `oracle_layer` (function, `fuzz/fuzz_style_set.c:14`) `static int oracle_layer(const char *s, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_style_set.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_STYLE_SET_H` (macro, `include/style_set.h:2`) `#define FREEDOM_STYLE_SET_H`
- `sts_keep_mask` (function, `include/style_set.h:13`) `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsign` - Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER text is
- `_POSIX_C_SOURCE` (macro, `src/page_view.c:7`) `#define _POSIX_C_SOURCE`
- `round_pct` (function, `src/page_view.c:32`) `int round_pct(double pct)` - Rounds a font-size percent to int, clamped to the same window one declaration gets. Clamping BEFORE
- `cp1252_to_ucs` (function, `src/page_view.c:51`) `static unsigned int cp1252_to_ucs(unsigned char c)` - Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80). 0xA0.. 0xFF map identically
- `utf8_encode` (function, `src/page_view.c:65`) `static size_t utf8_encode(unsigned int cp, char *out)` - Encodes a BMP scalar (<= 0xFFFF, which covers all Windows-1252 targets) as * UTF-8 into out (up to 3
- `utf8_sanitized_dup` (function, `src/page_view.c:78`) `static char *utf8_sanitized_dup(const char *s)`
- `positions` (function, `src/page_view.c:101`) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_`
- `dup_n` (function, `src/page_view.c:112`) `char *dup_n(const char *s, size_t n)`
- `run_init_common` (function, `src/page_view.c:126`) `static void run_init_common(pv_run *r)` - Common field initialization shared by all append helpers. Keeps the three constructors DRY and guara
- `pv_ptrmap_slot` (function, `src/page_view.c:248`) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
- `pv_ptrmap_get` (function, `src/page_view.c:258`) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
- `pv_ptrmap_put` (function, `src/page_view.c:266`) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
- `pv_ptrmap_free` (function, `src/page_view.c:288`) `void pv_ptrmap_free(pv_ptrmap *m)`
- `pv_node_map_init` (function, `src/page_view.c:294`) `static int pv_node_map_init(pv_node_map *m)`
- `pv_node_map_free` (function, `src/page_view.c:304`) `void pv_node_map_free(pv_node_map *m)`
- `pv_node_map_build` (function, `src/page_view.c:356`) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,` - Builds a document-order map of all element nodes under root. Returns 0, or -1 on * allocation failur
- `pv_new` (function, `src/page_view.c:367`) `pv_view *pv_new(void)`
- `pv_append` (function, `src/page_view.c:371`) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,`
- `pv_append_image` (function, `src/page_view.c:406`) `pv_status pv_append_image(pv_view *v, int heading, int block_break,`
- `pv_append_input` (function, `src/page_view.c:436`) `pv_status pv_append_input(pv_view *v, int heading, int block_break,`
- `pv_append_video` (function, `src/page_view.c:476`) `pv_status pv_append_video(pv_view *v, int heading, int block_break,`
- `pv_append_svg` (function, `src/page_view.c:512`) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,`
- `pv_set_emphasis` (function, `src/page_view.c:541`) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
- `pv_set_indent` (function, `src/page_view.c:548`) `void pv_set_indent(pv_view *v, int indent)`
- `pv_set_color` (function, `src/page_view.c:553`) `void pv_set_color(pv_view *v, int fg_rgb)`
- `pv_set_bgcolor` (function, `src/page_view.c:558`) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 4
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 3 file(s) lack file-level docs (e.g. `src/page_view.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view changed?
- Should src: page_view be split, given cohesion 0.80?

## Sources

- `fuzz/fuzz_style_set.c`
- `include/style_set.h`
- `src/page_view.c`
- `src/style_set.c`
- `tests/test_style_set.c`
