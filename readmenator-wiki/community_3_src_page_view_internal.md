# src: page_view_internal

*Community 3 | 61 files | cohesion 0.50*

## Definition

This community groups 61 file(s) rooted at `src` with dominant language c (cohesion 0.50). Central symbols: `BLOCK`, `BLOCKED`, `BOX`, `BT_ALIGN_CENTER`, `BT_ALIGN_END`, `BT_ALIGN_START`, `BT_ALIGN_STRETCH`, `BT_MAUTO_LEFT`. Core file: `tests/test_page_view.c` (271 symbols). Documented purpose: Hostile box trees (any parent graph, cycles included) through the positioned paint.

## Files

### `src` (23 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/box_style.c` | c | utility | 51 | no |
| `src/dom_debug.c` | c | utility | 24 | no |
| `src/flex_layout.c` | c | presentation | 42 | no |
| `src/freedom.c` | c | utility | 51 | no |
| `src/grid_tracks.c` | c | utility | 14 | no |

### `include` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/box_style.h` | h | utility | 32 | no |
| `include/box_tree.h` | h | utility | 37 | no |
| `include/dom_debug.h` | h | utility | 4 | no |
| `include/flex_layout.h` | h | presentation | 49 | no |
| `include/freedom_config.h` | h | infrastructure | 60 | no |

### `tests` (15 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_box_style.c` | c | testing | 50 | no |
| `tests/test_box_tree.c` | c | testing | 80 | no |
| `tests/test_dom_debug.c` | c | testing | 11 | no |
| `tests/test_flex_layout.c` | c | testing | 77 | no |
| `tests/test_host_conf.c` | c | testing | 10 | no |

### `fuzz` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_box_tree.c` | c | utility | 3 | yes |
| `fuzz/fuzz_dom_debug.c` | c | utility | 1 | no |
| `fuzz/fuzz_grid_minmax.c` | c | utility | 3 | yes |
| `fuzz/fuzz_page_view.c` | c | presentation | 0 | no |
| `fuzz/fuzz_wasm.c` | c | utility | 1 | yes |

*... and 41 more files in this community.*


## Key Symbols

- `FB_MAX` (macro, `fuzz/fuzz_box_tree.c:8`) `#define FB_MAX`
- `order` (function, `fuzz/fuzz_box_tree.c:11`) `* order (spec/compositor.md "Anidado"): the output is a permutation of the posit`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_box_tree.c:16`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` - Hostile box trees (any parent graph, cycles included) through the positioned paint order (spec/compo
- `pass` (function, `fuzz/fuzz_dom_debug.c:8`) `* the measure pass (cap 0) must agree with the would-write return value.  *  * B`
- `NMAX` (macro, `fuzz/fuzz_grid_minmax.c:12`) `#define NMAX`
- `rd_i32` (function, `fuzz/fuzz_grid_minmax.c:14`) `static int rd_i32(const uint8_t **p, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_minmax.c:22`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wasm.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_BOX_STYLE_H` (macro, `include/box_style.h:2`) `#define FREEDOM_BOX_STYLE_H`
- `BX_TAG_NAME_MAX` (macro, `include/box_style.h:33`) `#define BX_TAG_NAME_MAX`
- `bx_display` (enum, `include/box_style.h:35`)
- `bx_edges` (struct, `include/box_style.h:46`) - anything longer fails closed instead of truncating into a wrong match. #define BX_TAG_NAME_MAX 32u t
- `left` (type_alias, `include/box_style.h:46`) `typedef struct bx_edges { double top, right, bottom, left;` - anything longer fails closed instead of truncating into a wrong match. #define BX_TAG_NAME_MAX 32u t
- `display` (type_alias, `include/box_style.h:49`) `typedef struct bx_box { bx_display display;`
- `bx_box` (struct, `include/box_style.h:50`)
- `bx_status` (enum, `include/box_style.h:56`)
- `bx_hplace` (struct, `include/box_style.h:63`) - typedef struct bx_box { bx_display display; bx_edges   margin; bx_edges   padding; } bx_box; typedef
- `x_off` (type_alias, `include/box_style.h:63`) `typedef struct bx_hplace { double x_off;` - typedef struct bx_box { bx_display display; bx_edges   margin; bx_edges   padding; } bx_box; typedef
- `bx_ua_tag` (enum, `include/box_style.h:84`) - Compact, stable identity of a block's SOURCE element, just wide enough to recover its user-agent box
- `box` (function, `include/box_style.h:115`) `* in_list nonzero when the block sits inside a list item: it then takes * the <l`
- `bx_table_role` (enum, `include/box_style.h:127`) - The role an element plays in a table (CSS 2.1 17.2). BX_TROLE_COLUMN generates no * box of its own;
- `BX_TROLE_NONE` (function, `include/box_style.h:144`) `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_t`
- `bx_display_name` (function, `include/box_style.h:156`) `const char *bx_display_name(bx_display d);` - Stable, short English name of a display type for structured/agent output. Never * NULL; an unknown e
- `bx_width_cap` (function, `include/box_style.h:183`) `double bx_width_cap(int w_px, int w_pct, double avail_w);` - Effective width cap combining the px cap (w_px, 0 = none) with a symbolic per-mille cap (w_pct, 0 =
- `bx_width_cap2` (function, `include/box_style.h:188`) `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)` - The used width cap of an element: the tighter of its `width` (w_px, w_pct) and its `max-width` (mw_p
- `bx_replaced_box` (function, `include/box_style.h:207`) `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double` - CSS Sizing 4 section 4: when one axis is definite and an aspect-ratio is present, the ratio supplies
- `bx_border_box_h` (function, `include/box_style.h:221`) `double bx_border_box_h(double declared_h, int border_box, double pad_t, double p` - Border-box height for a DECLARED height under box-sizing (CSS 2.1 10.6.3, CSS Box Sizing 3 section 4
- `block` (function, `include/box_style.h:227`) `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Withou`
- `bx_line_height_px` (function, `include/box_style.h:240`) `double bx_line_height_px(int line_scale, double font_px);` - The used line-height in px of text at font_px for a css line_scale value (spec/box_style.md 4c): 0 =
- `bx_definite_content_h` (function, `include/box_style.h:242`) `double bx_definite_content_h(double h, double min_h, double max_h, int border_bo`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 100
- Cross-boundary resolved imports (EXTRACTED): 100

## Connections

- [EXTRACTED] depends_on community 2 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 3 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom_debug.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 8 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/dom_debug.h.
- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 1 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/box_style.h.

## Risks

- [taint medium] `include/tab.h` -> `include/page_view.h` via `input` (1 hops)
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
- [layer strict] `tests/test_page_view.c` (testing) -> `src/page_view_internal.h` (presentation)
- [layer strict] `tests/test_render_doc.c` (testing) -> `include/flex_layout.h` (presentation)
- [layer strict] `tests/test_render_doc.c` (testing) -> `include/page_view.h` (presentation)

## Open Questions

- Why do 52 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom_debug.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view_internal changed?
- Should src: page_view_internal be split, given cohesion 0.50?

## Sources

- `fuzz/fuzz_box_tree.c`
- `fuzz/fuzz_dom_debug.c`
- `fuzz/fuzz_grid_minmax.c`
- `fuzz/fuzz_page_view.c`
- `fuzz/fuzz_wasm.c`
- `include/box_style.h`
- `include/box_tree.h`
- `include/dom_debug.h`
- `include/flex_layout.h`
- `include/freedom_config.h`
- `include/grid_tracks.h`
- `include/host_conf.h`
- `include/hostblock.h`
- `include/js_policy.h`
- `include/page_view.h`
- `include/perf_trace.h`
- `include/render_doc.h`
- `include/render_policy.h`
- `include/sheet_cache.h`
- `include/util.h`
- *... and 41 more*
