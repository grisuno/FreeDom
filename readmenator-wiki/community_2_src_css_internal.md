# src: css_internal

*Community 2 | 81 files | cohesion 0.69*

## Definition

This community groups 81 file(s) rooted at `src` with dominant language c (cohesion 0.69). Central symbols: `AUTO_REJECT`, `AUTO_RESET`, `AUTO_RESET_NONE`, `AUTO_VALUE`, `BCL_MAX_SLOTS`, `BORDER_COLLAPSE_H`, `BT_LEN_AUTO`, `BT_SC_DEPTH`. Core file: `tests/test_css.c` (391 symbols). Documented purpose: any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two halves add up to the border that won (spec/border_collapse.md)..

## Files

### `src` (34 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/border_collapse.c` | c | utility | 5 | yes |
| `src/box_tree.c` | c | utility | 45 | no |
| `src/compositor.c` | c | utility | 10 | no |
| `src/css.c` | c | utility | 109 | no |
| `src/css_atrule.c` | c | utility | 12 | no |

### `include` (22 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/border_collapse.h` | h | utility | 5 | yes |
| `include/compositor.h` | h | utility | 11 | no |
| `include/css.h` | h | utility | 174 | no |
| `include/css_atrule.h` | h | utility | 11 | no |
| `include/css_box.h` | h | utility | 32 | no |

### `tests` (19 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_border_collapse.c` | c | testing | 9 | yes |
| `tests/test_compositor.c` | c | testing | 24 | no |
| `tests/test_css.c` | c | testing | 391 | no |
| `tests/test_css_atrule.c` | c | testing | 10 | yes |
| `tests/test_css_box.c` | c | testing | 15 | no |

### `fuzz` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_border_collapse.c` | c | utility | 2 | yes |
| `fuzz/fuzz_css.c` | c | utility | 2 | no |
| `fuzz/fuzz_css_counter.c` | c | utility | 1 | yes |
| `fuzz/fuzz_css_nest.c` | c | utility | 1 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_valign.c` | c | utility | 9 | yes |

*... and 61 more files in this community.*


## Key Symbols

- `NEXT` (macro, `fuzz/fuzz_border_collapse.c:19`) `#define NEXT`
- `SIDE` (macro, `fuzz/fuzz_border_collapse.c:20`) `#define SIDE`
- `fuzz_root_match` (function, `fuzz/fuzz_css.c:80`) `static int fuzz_root_match(void *ctx, const css_sel *sel)` - Root matcher for the attribute-scoped custom-property path: a fixed <html class="theme-dark" data-co
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css.c:94`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_counter.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `there` (function, `fuzz/fuzz_css_nest.c:7`) `* safety and the bound are required there (spec/css_nest.md). */ #include <stdde`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_case.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `valign_note_frag` (function, `gui/bui_valign.c:11`) `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, d` - A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts * wh
- `valign_extend_line` (function, `gui/bui_valign.c:28`) `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` - : fe->ascent + fe->descent + 2.0 * half_gap; double half = (lead - fe->ascent - fe->descent) / 2.0;
- `valign_place_line` (function, `gui/bui_valign.c:44`) `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baselin` - The line box is final: the fragments that hang from its edges get their shift, and the ones * inside
- `valign_half_ex` (function, `gui/bui_valign.c:61`) `double valign_half_ex(const rc_state *s)` - Half the x-height `middle` centres on. A line whose text is all shifted has no ascent of its own: *
- `valign_raise_atom` (function, `gui/bui_valign.c:67`) `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` - An atom with text stands with its first baseline on the line's unless vertical-align says * otherwis
- `valign_ibox_raise` (function, `gui/bui_valign.c:80`) `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` - otherwise. up/down are its border box around that baseline, and come back moved. void valign_raise_a
- `valign_ibox_offset` (function, `gui/bui_valign.c:92`) `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double` - position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * p
- `valign_offset_line` (function, `gui/bui_valign.c:104`) `void valign_offset_line(rc_layout *L, const rc_state *s)` - position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * p
- `valign_in_atom` (function, `gui/bui_valign.c:125`) `int valign_in_atom(const rc_state *s)` - An atom directly inside another one (an icon in a button) is a line of THAT box: it sets the * outer
- `BORDER_COLLAPSE_H` (macro, `include/border_collapse.h:7`) `#define BORDER_COLLAPSE_H`
- `BCL_MAX_SLOTS` (macro, `include/border_collapse.h:19`) `#define BCL_MAX_SLOTS`
- `bcl_side` (struct, `include/border_collapse.h:21`)
- `bcl_cell` (struct, `include/border_collapse.h:27`)
- `bcl_resolve` (function, `include/border_collapse.h:38`) `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int` - Rewrites the sides of cells[0, n): the shared borders halved, the outer ones whole. rows holds the b
- `FREEDOM_COMPOSITOR_H` (macro, `include/compositor.h:2`) `#define FREEDOM_COMPOSITOR_H`
- `cx_layer` (enum, `include/compositor.h:27`) - allocation: given a box's already-resolved style scalars it decides (a) whether the box establishes
- `cx_style` (struct, `include/compositor.h:46`) - A box's resolved style, in the SAME value-spaces as css.h: position uses css_position (CSS_POS_STATI
- `position` (type_alias, `include/compositor.h:46`) `typedef struct cx_style { int position;` - A box's resolved style, in the SAME value-spaces as css.h: position uses css_position (CSS_POS_STATI
- `cx_forms_stacking_context` (function, `include/compositor.h:60`) `int cx_forms_stacking_context(const cx_style *s);` - Does this box establish a stacking context? (The root context is the caller's.) * NULL-safe: returns
- `cx_item` (struct, `include/compositor.h:69`) - One box to order for painting: its layer, z-index (z_auto treated as 0 within the ZERO_Z layer), doc
- `layer` (type_alias, `include/compositor.h:69`) `typedef struct cx_item { cx_layer layer;` - One box to order for painting: its layer, z-index (z_auto treated as 0 within the ZERO_Z layer), doc
- `cx_item_compare` (function, `include/compositor.h:80`) `int cx_item_compare(const cx_item *a, const cx_item *b);` - Total paint order: layer ascending, then z-index ascending (auto == 0), then document order ascendin
- `cx_sort` (function, `include/compositor.h:84`) `void cx_sort(cx_item *items, size_t n);` - Stable in-place sort of `items` into paint order (uses cx_item_compare). Stable: * equal keys keep t

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 142
- Cross-boundary resolved imports (EXTRACTED): 64

## Connections

- [EXTRACTED] depends_on community 2 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 4 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.
- [EXTRACTED] depends_on community 6 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 1 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_table_layout.c imports include/pres_hints.h.
- [EXTRACTED] depends_on community 9 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/css.h.

## Risks

- [taint medium] `include/tab.h` -> `include/css.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css_mq.h` via `input` (3 hops)
- [taint medium] `include/tab.h` -> `include/css_color.h` via `input` (3 hops)
- [taint medium] `include/tab.h` -> `include/css_counter.h` via `input` (3 hops)
- [layer strict] `tests/test_css.c` (testing) -> `include/flex_layout.h` (presentation)

## Open Questions

- Why do 53 file(s) lack file-level docs (e.g. `fuzz/fuzz_css.c`)? What purpose do they serve?
- What would break if the most connected file in src: css_internal changed?
- Should src: css_internal be split, given cohesion 0.69?

## Sources

- `fuzz/fuzz_border_collapse.c`
- `fuzz/fuzz_css.c`
- `fuzz/fuzz_css_counter.c`
- `fuzz/fuzz_css_nest.c`
- `fuzz/fuzz_text_case.c`
- `gui/bui_valign.c`
- `include/border_collapse.h`
- `include/compositor.h`
- `include/css.h`
- `include/css_atrule.h`
- `include/css_box.h`
- `include/css_chain.h`
- `include/css_color.h`
- `include/css_counter.h`
- `include/css_decl.h`
- `include/css_gradient.h`
- `include/css_index.h`
- `include/css_length.h`
- `include/css_mask.h`
- `include/css_mq.h`
- *... and 61 more*
