# src: page_view_internal

*Community 4 | 75 files | cohesion 0.52*

## Definition

This community groups 75 file(s) rooted at `src` with dominant language c (cohesion 0.52). Central symbols: `BLOCK`, `BLOCKED`, `BOX`, `BREAK`, `BT_ALIGN_CENTER`, `BT_ALIGN_END`, `BT_ALIGN_START`, `BT_ALIGN_STRETCH`. Core file: `tests/test_page_view.c` (297 symbols). Documented purpose: Hostile box trees (any parent graph, cycles included) through the positioned paint.

## Files

### `src` (28 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/box_style.c` | c | utility | 51 | no |
| `src/css_motion.c` | c | utility | 37 | yes |
| `src/data_refs.c` | c | data_access | 18 | yes |
| `src/dom_debug.c` | c | utility | 24 | no |
| `src/flat_tree.c` | c | utility | 12 | no |

### `include` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/box_style.h` | h | utility | 32 | no |
| `include/box_tree.h` | h | utility | 41 | no |
| `include/css_motion.h` | h | utility | 42 | no |
| `include/data_refs.h` | h | data_access | 15 | no |
| `include/dom_debug.h` | h | utility | 4 | no |

### `tests` (19 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_box_style.c` | c | testing | 50 | no |
| `tests/test_box_tree.c` | c | testing | 87 | no |
| `tests/test_css_motion.c` | c | testing | 11 | no |
| `tests/test_data_refs.c` | c | testing | 7 | yes |
| `tests/test_dom_debug.c` | c | testing | 11 | no |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_tree.c` | c | utility | 3 | yes |
| `fuzz/fuzz_data_refs.c` | c | data_access | 1 | yes |
| `fuzz/fuzz_dom_debug.c` | c | utility | 1 | no |
| `fuzz/fuzz_grid_minmax.c` | c | utility | 3 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 52 | no |

*... and 55 more files in this community.*


## Key Symbols

- `FB_MAX` (macro, `fuzz/fuzz_box_tree.c:8`) `#define FB_MAX`
- `order` (function, `fuzz/fuzz_box_tree.c:11`) `* order (spec/compositor.md "Anidado"): the output is a permutation of the posit`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_tree.c:16`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` - Hostile box trees (any parent graph, cycles included) through the positioned paint order (spec/compo
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_data_refs.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `pass` (function, `fuzz/fuzz_dom_debug.c:8`) `* the measure pass (cap 0) must agree with the would-write return value.  *  * B`
- `NMAX` (macro, `fuzz/fuzz_grid_minmax.c:12`) `#define NMAX`
- `rd_i32` (function, `fuzz/fuzz_grid_minmax.c:14`) `static int rd_i32(const uint8_t **p, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_minmax.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `_GNU_SOURCE` (macro, `gui/browser_ui.c:10`) `#define _GNU_SOURCE`
- `now_ms` (function, `gui/browser_ui.c:19`) `uint64_t now_ms(void)` - seat/registry wiring and the public API (include/ui.h). Navigation state, fetching and the tab sandb
- `apply_theme` (function, `gui/browser_ui.c:25`) `void apply_theme(browser_window *w)`
- `apply_zoom` (function, `gui/browser_ui.c:39`) `void apply_zoom(browser_window *w)` - Applies a new zoom level: rebuild the theme and repaint. The page is laid out fresh from w->theme on
- `buffer_release` (function, `gui/browser_ui.c:50`) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `fb_buffer_release` (function, `gui/browser_ui.c:61`) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` - Freebug's window keeps its single buffer: its user data is the freebug window, not a * browser_windo
- `destroy_buffer` (function, `gui/browser_ui.c:64`) `static void destroy_buffer(browser_window *w)`
- `make_slot` (function, `gui/browser_ui.c:74`) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
- `ensure_buffer` (function, `gui/browser_ui.c:99`) `int ensure_buffer(browser_window *w)` - Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface) * at it
- `CURSOR_STEP_MS` (macro, `gui/browser_ui.c:118`) `#define CURSOR_STEP_MS`
- `LOAD_FADE_STEP_MS` (macro, `gui/browser_ui.c:119`) `#define LOAD_FADE_STEP_MS`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 108
- Cross-boundary resolved imports (EXTRACTED): 101

## Connections

- [EXTRACTED] depends_on community 2 <-> 4 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 4 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom_debug.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 7 <-> 4 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_page_view.c imports include/page_view.h.
- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 10 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/box_style.h.

## Risks

- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/css_motion.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/data_refs.h` via `input` (2 hops)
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
- [layer strict] `tests/test_page_view.c` (testing) -> `include/page_view.h` (presentation)

## Open Questions

- Why do 62 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom_debug.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view_internal changed?
- Should src: page_view_internal be split, given cohesion 0.52?

## Sources

- `fuzz/fuzz_box_tree.c`
- `fuzz/fuzz_data_refs.c`
- `fuzz/fuzz_dom_debug.c`
- `fuzz/fuzz_grid_minmax.c`
- `fuzz/fuzz_motion.c`
- `fuzz/fuzz_select_menu.c`
- `fuzz/fuzz_tls_impersonate.c`
- `gui/browser_ui.c`
- `include/box_style.h`
- `include/box_tree.h`
- `include/css_motion.h`
- `include/data_refs.h`
- `include/dom_debug.h`
- `include/flat_tree.h`
- `include/flex_layout.h`
- `include/hostblock.h`
- `include/js_policy.h`
- `include/motion.h`
- `include/net_realm.h`
- `include/page_view.h`
- *... and 55 more*
