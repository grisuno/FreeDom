# src: css_internal

*Community 3 | 96 files | cohesion 0.71*

## Definition

This community groups 96 file(s) rooted at `src` with dominant language c (cohesion 0.71). Central symbols: `AT`, `AUTO_REJECT`, `AUTO_RESET`, `AUTO_RESET_NONE`, `AUTO_VALUE`, `BCL_MAX_SLOTS`, `BORDER_COLLAPSE_H`, `BT_LEN_AUTO`. Core file: `tests/test_css.c` (398 symbols). Documented purpose: any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two halves add up to the border that won (spec/border_collapse.md)..

## Files

### `src` (39 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/border_collapse.c` | c | utility | 5 | yes |
| `src/box_tree.c` | c | utility | 55 | no |
| `src/canvas2d.c` | c | utility | 80 | no |
| `src/clip_shape.c` | c | utility | 19 | yes |
| `src/compositor.c` | c | utility | 10 | no |

### `include` (25 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/border_collapse.h` | h | utility | 5 | yes |
| `include/canvas2d.h` | h | utility | 52 | no |
| `include/clip_shape.h` | h | utility | 9 | no |
| `include/compositor.h` | h | utility | 11 | no |
| `include/css.h` | h | utility | 179 | no |

### `tests` (23 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_border_collapse.c` | c | testing | 9 | yes |
| `tests/test_canvas2d.c` | c | testing | 21 | no |
| `tests/test_clip_shape.c` | c | testing | 9 | yes |
| `tests/test_compositor.c` | c | testing | 24 | no |
| `tests/test_css.c` | c | testing | 398 | no |

### `fuzz` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_border_collapse.c` | c | utility | 2 | yes |
| `fuzz/fuzz_canvas2d.c` | c | utility | 2 | no |
| `fuzz/fuzz_clip_shape.c` | c | utility | 1 | yes |
| `fuzz/fuzz_css.c` | c | utility | 2 | no |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_valign.c` | c | utility | 9 | yes |

*... and 76 more files in this community.*


## Key Symbols

- `NEXT` (macro, `fuzz/fuzz_border_collapse.c:19`) `#define NEXT`
- `SIDE` (macro, `fuzz/fuzz_border_collapse.c:20`) `#define SIDE`
- `num` (function, `fuzz/fuzz_canvas2d.c:13`) `static double num(const uint8_t **p, const uint8_t *end)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas2d.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_clip_shape.c:10`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `fuzz_root_match` (function, `fuzz/fuzz_css.c:81`) `static int fuzz_root_match(void *ctx, const css_sel *sel)` - Root matcher for the attribute-scoped custom-property path: a fixed <html class="theme-dark" data-co
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css.c:95`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_counter.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `there` (function, `fuzz/fuzz_css_nest.c:7`) `* safety and the bound are required there (spec/css_nest.md). */ #include <stdde`
- `attr_src` (struct, `fuzz/fuzz_table_layout.c:15`)
- `attr_get` (function, `fuzz/fuzz_table_layout.c:17`) `static const char *attr_get(void *ctx, const char *name, size_t *len)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_table_layout.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `FREEDOM_CANVAS2D_H` (macro, `include/canvas2d.h:2`) `#define FREEDOM_CANVAS2D_H`
- `C2D_MAX_PIXELS` (macro, `include/canvas2d.h:22`) `#define C2D_MAX_PIXELS`
- `C2D_MAX_SIDE` (macro, `include/canvas2d.h:23`) `#define C2D_MAX_SIDE`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 161
- Cross-boundary resolved imports (EXTRACTED): 67

## Connections

- [EXTRACTED] depends_on community 3 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/flex_layout.h.
- [EXTRACTED] depends_on community 5 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_ext_api.c imports include/css.h.
- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 12 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/css.h.

## Risks

- [taint medium] `include/tab.h` -> `include/css.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/css_color.h` via `input` (3 hops)
- [taint medium] `include/tab.h` -> `include/clip_shape.h` via `input` (3 hops)
- [layer strict] `tests/test_css.c` (testing) -> `include/flex_layout.h` (presentation)
- [layer strict] `tests/test_table_layout.c` (testing) -> `include/table_layout.h` (presentation)

## Open Questions

- Why do 60 file(s) lack file-level docs (e.g. `fuzz/fuzz_canvas2d.c`)? What purpose do they serve?
- What would break if the most connected file in src: css_internal changed?
- Should src: css_internal be split, given cohesion 0.71?

## Sources

- `fuzz/fuzz_border_collapse.c`
- `fuzz/fuzz_canvas2d.c`
- `fuzz/fuzz_clip_shape.c`
- `fuzz/fuzz_css.c`
- `fuzz/fuzz_css_counter.c`
- `fuzz/fuzz_css_nest.c`
- `fuzz/fuzz_table_layout.c`
- `fuzz/fuzz_text_case.c`
- `gui/bui_valign.c`
- `include/border_collapse.h`
- `include/canvas2d.h`
- `include/clip_shape.h`
- `include/compositor.h`
- `include/css.h`
- `include/css_atrule.h`
- `include/css_box.h`
- `include/css_chain.h`
- `include/css_color.h`
- `include/css_computed.h`
- `include/css_counter.h`
- *... and 76 more*
