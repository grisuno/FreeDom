# src: page_view_internal

*Community 2 | 100 files | cohesion 0.54*

## Definition

This community groups 100 file(s) rooted at `src` with dominant language c (cohesion 0.54). Central symbols: `BLOCK`, `BLOCKED`, `BOX`, `BREAK`, `BT_ALIGN_CENTER`, `BT_ALIGN_END`, `BT_ALIGN_START`, `BT_ALIGN_STRETCH`. Core file: `tests/test_page_view.c` (306 symbols). Documented purpose: Hostile box trees (any parent graph, cycles included) through the positioned paint.

## Files

### `src` (37 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/box_style.c` | c | utility | 51 | no |
| `src/css_import.c` | c | utility | 19 | yes |
| `src/css_motion.c` | c | utility | 37 | yes |
| `src/data_refs.c` | c | data_access | 18 | yes |
| `src/dom_debug.c` | c | utility | 24 | no |

### `include` (25 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/box_style.h` | h | utility | 32 | no |
| `include/box_tree.h` | h | utility | 46 | no |
| `include/css_import.h` | h | utility | 17 | no |
| `include/css_motion.h` | h | utility | 42 | no |
| `include/data_refs.h` | h | data_access | 15 | no |

### `tests` (23 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_box_style.c` | c | testing | 51 | no |
| `tests/test_box_tree.c` | c | testing | 92 | no |
| `tests/test_css_import.c` | c | testing | 23 | yes |
| `tests/test_css_motion.c` | c | testing | 11 | no |
| `tests/test_data_refs.c` | c | testing | 7 | yes |

### `fuzz` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_tree.c` | c | utility | 3 | yes |
| `fuzz/fuzz_css_import.c` | c | utility | 4 | yes |
| `fuzz/fuzz_data_refs.c` | c | data_access | 1 | yes |
| `fuzz/fuzz_dom_debug.c` | c | utility | 1 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 53 | no |

*... and 80 more files in this community.*


## Key Symbols

- `FB_MAX` (macro, `fuzz/fuzz_box_tree.c:9`) `#define FB_MAX`
- `order` (function, `fuzz/fuzz_box_tree.c:12`) `* order (spec/compositor.md "Anidado"): the output is a permutation of the posit`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_tree.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` - Hostile box trees (any parent graph, cycles included) through the positioned paint order (spec/compo
- `fz_out` (struct, `fuzz/fuzz_css_import.c:13`)
- `fz_emit` (function, `fuzz/fuzz_css_import.c:15`) `static int fz_emit(void *ctx, const char *s, size_t n)`
- `fz_resolve` (function, `fuzz/fuzz_css_import.c:25`) `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, s` - ctx != NULL: fail. Otherwise a hostile resolver: joins with braces and comment * openers, the worst
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_import.c:50`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_data_refs.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `pass` (function, `fuzz/fuzz_dom_debug.c:8`) `* the measure pass (cap 0) must agree with the would-write return value.  *  * B`
- `NMAX` (macro, `fuzz/fuzz_grid_minmax.c:12`) `#define NMAX`
- `rd_i32` (function, `fuzz/fuzz_grid_minmax.c:14`) `static int rd_i32(const uint8_t **p, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_minmax.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `cut` (function, `fuzz/fuzz_grid_names.c:11`) `static const char *cut(const uint8_t **p, size_t *n, char *buf, size_t cap)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_names.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `CHECK` (macro, `fuzz/fuzz_motion.c:17`) `#define CHECK(c)`
- `longhand` (function, `fuzz/fuzz_motion.c:19`) `static void longhand(const char *txt, int list)`
- `shorthand` (function, `fuzz/fuzz_motion.c:37`) `static void shorthand(const char *txt, int tr)`
- `on_ev` (function, `fuzz/fuzz_motion.c:49`) `static void on_ev(void *user, int32_t node, int ev, int anim, uint32_t what, dou`
- `within` (function, `fuzz/fuzz_motion.c:55`) `static int within(const cmo_ease *e)`
- `bound` (function, `fuzz/fuzz_motion.c:59`) `static void bound(const cmo_table *t, const mo_state *s, const cmo_node *n, int`
- `take` (function, `fuzz/fuzz_motion.c:81`) `static size_t take(const uint8_t **p, size_t *n, void *dst, size_t want)`
- `ease_of` (function, `fuzz/fuzz_motion.c:89`) `static cmo_ease ease_of(uint8_t b)`
- `wire` (function, `fuzz/fuzz_motion.c:96`) `static void wire(const uint8_t *p, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_motion.c:156`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_select_menu.c:10`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `lower_ascii` (function, `fuzz/fuzz_style_set.c:12`) `static int lower_ascii(int c)`
- `oracle_layer` (function, `fuzz/fuzz_style_set.c:14`) `static int oracle_layer(const char *s, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_style_set.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `fuzz/fuzz_view_wire.c:6`) `#define _GNU_SOURCE`
- `file_of` (function, `fuzz/fuzz_view_wire.c:18`) `static int file_of(void)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 145
- Cross-boundary resolved imports (EXTRACTED): 122

## Connections

- [EXTRACTED] depends_on community 3 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 0 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom.c imports fuzz/lexbor_quarantine.h.
- [EXTRACTED] depends_on community 2 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 12 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.

## Risks

- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/css_motion.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/data_refs.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/flex_layout.h` via `input` (3 hops)
- [layer strict] `include/page_view.h` (presentation) -> `include/data_refs.h` (data_access)
- [layer strict] `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_box_tree.c` (testing) -> `include/page_view.h` (presentation)
- [layer strict] `tests/test_css.c` (testing) -> `include/flex_layout.h` (presentation)
- [layer strict] `tests/test_dom_debug.c` (testing) -> `include/flex_layout.h` (presentation)
- [layer strict] `tests/test_dom_debug.c` (testing) -> `include/page_view.h` (presentation)
- [layer strict] `tests/test_dom_debug.c` (testing) -> `include/render_doc.h` (presentation)
- [layer strict] `tests/test_dom_debug.c` (testing) -> `include/render_policy.h` (presentation)
- [layer strict] `tests/test_flex_layout.c` (testing) -> `include/flex_layout.h` (presentation)
- [layer strict] `tests/test_js_adopt.c` (testing) -> `include/page_view.h` (presentation)
- [layer strict] `tests/test_page_view.c` (testing) -> `include/flex_layout.h` (presentation)

## Open Questions

- Why do 77 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom_debug.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view_internal changed?
- Should src: page_view_internal be split, given cohesion 0.54?

## Sources

- `fuzz/fuzz_box_tree.c`
- `fuzz/fuzz_css_import.c`
- `fuzz/fuzz_data_refs.c`
- `fuzz/fuzz_dom_debug.c`
- `fuzz/fuzz_grid_minmax.c`
- `fuzz/fuzz_grid_names.c`
- `fuzz/fuzz_html_parse.c`
- `fuzz/fuzz_motion.c`
- `fuzz/fuzz_page_view.c`
- `fuzz/fuzz_select_menu.c`
- `fuzz/fuzz_style_set.c`
- `fuzz/fuzz_tls_impersonate.c`
- `fuzz/fuzz_view_wire.c`
- `fuzz/lexbor_quarantine.h`
- `gui/browser_ui.c`
- `include/box_style.h`
- `include/box_tree.h`
- `include/css_import.h`
- `include/css_motion.h`
- `include/data_refs.h`
- *... and 80 more*
