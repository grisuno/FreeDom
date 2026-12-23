# src: page_view_internal

*Community 3 | 77 files | cohesion 0.52*

## Definition

This community groups 77 file(s) rooted at `src` with dominant language c (cohesion 0.52). Central symbols: `BLOCK`, `BLOCKED`, `BOX`, `BT_ALIGN_CENTER`, `BT_ALIGN_END`, `BT_ALIGN_START`, `BT_ALIGN_STRETCH`, `BT_MAUTO_LEFT`. Core file: `tests/test_page_view.c` (297 symbols). Documented purpose: Hostile box trees (any parent graph, cycles included) through the positioned paint.

## Files

### `src` (29 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/box_style.c` | c | utility | 51 | no |
| `src/data_refs.c` | c | data_access | 18 | yes |
| `src/dom_debug.c` | c | utility | 24 | no |
| `src/flex_layout.c` | c | presentation | 42 | no |
| `src/freedom.c` | c | utility | 53 | no |

### `include` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/box_style.h` | h | utility | 32 | no |
| `include/box_tree.h` | h | utility | 40 | no |
| `include/data_refs.h` | h | data_access | 15 | no |
| `include/dom_debug.h` | h | utility | 4 | no |
| `include/flex_layout.h` | h | presentation | 49 | no |

### `tests` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_box_style.c` | c | testing | 50 | no |
| `tests/test_box_tree.c` | c | testing | 86 | no |
| `tests/test_data_refs.c` | c | testing | 7 | yes |
| `tests/test_dom_debug.c` | c | testing | 11 | no |

### `fuzz` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_tree.c` | c | utility | 3 | yes |
| `fuzz/fuzz_data_refs.c` | c | data_access | 1 | yes |
| `fuzz/fuzz_dom_debug.c` | c | utility | 1 | no |
| `fuzz/fuzz_grid_minmax.c` | c | utility | 3 | yes |

### `gui` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 52 | no |
| `gui/bui_webreq.c` | c | utility | 14 | no |

*... and 57 more files in this community.*


## Key Symbols

- `FB_MAX` (macro, `fuzz/fuzz_box_tree.c:8`) `#define FB_MAX`
- `order` (function, `fuzz/fuzz_box_tree.c:11`) `* order (spec/compositor.md "Anidado"): the output is a permutation of the posit`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_tree.c:16`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` - Hostile box trees (any parent graph, cycles included) through the positioned paint order (spec/compo
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_data_refs.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `pass` (function, `fuzz/fuzz_dom_debug.c:8`) `* the measure pass (cap 0) must agree with the would-write return value.  *  * B`
- `NMAX` (macro, `fuzz/fuzz_grid_minmax.c:12`) `#define NMAX`
- `rd_i32` (function, `fuzz/fuzz_grid_minmax.c:14`) `static int rd_i32(const uint8_t **p, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_minmax.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_select_menu.c:10`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wasm.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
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
- `any_tab_loading` (function, `gui/browser_ui.c:121`) `static int any_tab_loading(const browser_window *w)`
- `set_cursor` (function, `gui/browser_ui.c:130`) `static void set_cursor(browser_window *w, int cur_kind)` - Applies the appropriate Wayland cursor for the given CSS cursor value. * A no-op when no themed curs
- `element` (function, `gui/browser_ui.c:163`) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the han`
- `cursor_step` (function, `gui/browser_ui.c:177`) `static int cursor_step(browser_window *w)` - The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * f
- `update_hover` (function, `gui/browser_ui.c:187`) `void update_hover(browser_window *w)` - The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * f
- `update_hover_inner` (function, `gui/browser_ui.c:193`) `static void update_hover_inner(browser_window *w)`
- `ptr_enter` (function, `gui/browser_ui.c:242`) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,`
- `ptr_leave` (function, `gui/browser_ui.c:261`) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surfa`
- `ptr_motion` (function, `gui/browser_ui.c:279`) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x,`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 117
- Cross-boundary resolved imports (EXTRACTED): 106

## Connections

- [EXTRACTED] depends_on community 2 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 3 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom_debug.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 3 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 10 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 1 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/box_style.h.

## Risks

- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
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
- [layer strict] `tests/test_page_view.c` (testing) -> `include/svg_render.h` (presentation)

## Open Questions

- Why do 62 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom_debug.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view_internal changed?
- Should src: page_view_internal be split, given cohesion 0.52?

## Sources

- `fuzz/fuzz_box_tree.c`
- `fuzz/fuzz_data_refs.c`
- `fuzz/fuzz_dom_debug.c`
- `fuzz/fuzz_grid_minmax.c`
- `fuzz/fuzz_page_view.c`
- `fuzz/fuzz_select_menu.c`
- `fuzz/fuzz_tls_impersonate.c`
- `fuzz/fuzz_wasm.c`
- `gui/browser_ui.c`
- `gui/bui_webreq.c`
- `include/box_style.h`
- `include/box_tree.h`
- `include/data_refs.h`
- `include/dom_debug.h`
- `include/flex_layout.h`
- `include/freedom_config.h`
- `include/hostblock.h`
- `include/js_policy.h`
- `include/net_realm.h`
- `include/page_view.h`
- *... and 57 more*
