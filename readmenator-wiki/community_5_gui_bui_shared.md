# gui: bui_shared

*Community 5 | 75 files | cohesion 0.72*

## Definition

This community groups 75 file(s) rooted at `gui` with dominant language c (cohesion 0.72). Central symbols: `ADDONS_MAX`, `BALANCE_MAX_LINES`, `BEVEL_BLACK`, `BOX`, `BOX_HIT_MAX`, `BUI_CONIC_LUT`, `CAP`, `CLIP_BY_PATH`. Core file: `gui/bui_shared.h` (826 symbols). Documented purpose: libFuzzer harness for gtk_columns (spec/grid_tracks.md). Oracles: every width is finite and not negative, a px minimum holds, the sum is the widths plus the gap.

## Files

### `gui` (50 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_action.c` | c | presentation | 17 | no |
| `gui/bui_bfc.c` | c | utility | 20 | no |
| `gui/bui_bookmarks.c` | c | utility | 54 | no |
| `gui/bui_border.c` | c | utility | 10 | yes |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/dbg_core.h` | h | utility | 23 | no |
| `include/form.h` | h | utility | 15 | no |
| `include/freedom_build.h` | h | utility | 2 | yes |
| `include/grid_tracks.h` | h | utility | 6 | yes |

### `src` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/dbg_core.c` | c | utility | 12 | no |
| `src/form.c` | c | utility | 16 | no |
| `src/grid_tracks.c` | c | utility | 14 | no |
| `src/hit_stack.c` | c | utility | 12 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_dbg_core.c` | c | testing | 7 | no |
| `tests/test_form.c` | c | testing | 21 | no |
| `tests/test_grid_tracks.c` | c | testing | 8 | yes |
| `tests/test_hit_stack.c` | c | testing | 11 | yes |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_grid_tracks.c` | c | utility | 6 | yes |
| `fuzz/fuzz_hit_stack.c` | c | utility | 2 | no |
| `fuzz/fuzz_inner_scroll.c` | c | utility | 2 | yes |
| `fuzz/fuzz_text_select.c` | c | utility | 6 | yes |

*... and 55 more files in this community.*


## Key Symbols

- `NMAX` (macro, `fuzz/fuzz_grid_tracks.c:10`) `#define NMAX`
- `rd` (struct, `fuzz/fuzz_grid_tracks.c:12`)
- `u16` (function, `fuzz/fuzz_grid_tracks.c:14`) `static unsigned u16(rd *r)`
- `track_code` (function, `fuzz/fuzz_grid_tracks.c:22`) `static int track_code(rd *r)`
- `min_code` (function, `fuzz/fuzz_grid_tracks.c:35`) `static int min_code(rd *r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_tracks.c:47`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXE` (macro, `fuzz/fuzz_hit_stack.c:12`) `#define MAXE`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hit_stack.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `take` (function, `fuzz/fuzz_inner_scroll.c:10`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_inner_scroll.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXB` (macro, `fuzz/fuzz_text_select.c:8`) `#define MAXB`
- `CAP` (macro, `fuzz/fuzz_text_select.c:9`) `#define CAP`
- `blank` (function, `fuzz/fuzz_text_select.c:11`) `static int blank(char c)`
- `slow` (function, `fuzz/fuzz_text_select.c:14`) `static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o)` - libFuzzer harness for text_select (spec/text_select.md). Input: 8 bytes of ends, then runs split * a
- `is_start` (function, `fuzz/fuzz_text_select.c:33`) `static int is_start(const txs_block *b, size_t off)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_select.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_action.c:5`) `#define _GNU_SOURCE`
- `ICON_ENTRIES` (macro, `gui/bui_action.c:12`) `#define ICON_ENTRIES`
- `ICON_BYTES` (macro, `gui/bui_action.c:13`) `#define ICON_BYTES`
- `ICON_FILE_MAX` (macro, `gui/bui_action.c:14`) `#define ICON_FILE_MAX`
- `ICON_KEY_MAX` (macro, `gui/bui_action.c:15`) `#define ICON_KEY_MAX`
- `icon` (struct, `gui/bui_action.c:18`) - #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include <stdlib.h> #include <string.
- `icon_free` (function, `gui/bui_action.c:20`) `static void icon_free(void *p)`
- `keep` (function, `gui/bui_action.c:27`) `static void keep(browser_window *w, const char *key, cairo_surface_t *s)` - #define ICON_BYTES     ((size_t)8u << 20) #define ICON_FILE_MAX  ((size_t)1u << 20) #define ICON_KEY
- `from_rgba` (function, `gui/bui_action.c:36`) `static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih)` - if (ic->s != NULL) cairo_surface_destroy(ic->s); free(ic); } /* Takes s. static void keep(browser_wi
- `no_fetch` (function, `gui/bui_action.c:53`) `static int no_fetch(void *ctx, const char *method, const char *url, const char *` - unsigned char *d = cairo_image_surface_get_data(s); int st = cairo_image_surface_get_stride(s); for
- `no_ctx` (function, `gui/bui_action.c:59`) `static void no_ctx(void *ctx)`
- `data_url_of` (function, `gui/bui_action.c:61`) `static char *data_url_of(const uint8_t *b, size_t n)`
- `icon_of` (function, `gui/bui_action.c:82`) `static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v)` - memcpy(p, head, h); p += h; for (size_t i = 0; i < n; i += 3) { uint32_t v = (uint32_t)b[i] << 16 \|
- `ext_icon_land` (function, `gui/bui_action.c:109`) `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 78
- Cross-boundary resolved imports (EXTRACTED): 31

## Connections

- [EXTRACTED] depends_on community 17 <-> 5 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dbg_core.c imports include/dbg_core.h.
- [EXTRACTED] depends_on community 5 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 2 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 11 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 7 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 9 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_fetch.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 5 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_field.c imports include/utf8_step.h.
- [EXTRACTED] depends_on community 5 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.
- [EXTRACTED] depends_on community 5 <-> 12 (strength 0.9): Extracted import edge crosses communities: gui/bui_measure.c imports gui/browser_ui_internal.h.
- [EXTRACTED] depends_on community 8 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_pagemenu.c imports gui/bui_shared.h.

## Risks

- [dataflow DEAD_STORE] `gui/bui_action.c:42` `from_rgba` `row`: `row` assigned at line 42 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:120` `paint_box_borders` `bw`: `bw` assigned at line 120 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:138` `paint_box_borders` `on`: `on` assigned at line 138 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:187` `cairo_set_dash` `on`: `on` assigned at line 187 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:119` `two` `h`: `h` assigned at line 119 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:106` `two` `capped`: `capped` assigned at line 106 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1183` `descriptor` `sb`: `sb` assigned at line 1183 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1184` `descriptor` `sr`: `sr` assigned at line 1184 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1185` `descriptor` `so`: `so` assigned at line 1185 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1433` `own` `ih`: `ih` assigned at line 1433 but never read afterwards.
- [dataflow UNINIT_USE] `gui/bui_container.c:1527` `items` `fixed`: `fixed` may be read before initialization (declared line 1524).
- [dataflow DEAD_STORE] `gui/bui_container.c:1770` `container_inner_h` `lines`: `lines` assigned at line 1770 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1773` `container_inner_h` `pack`: `pack` assigned at line 1773 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:238` `paint_button_face` `tw`: `tw` assigned at line 238 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:543` `set_rgb` `h`: `h` assigned at line 543 but never read afterwards.

## Open Questions

- Why do 55 file(s) lack file-level docs (e.g. `fuzz/fuzz_hit_stack.c`)? What purpose do they serve?
- What would break if the most connected file in gui: bui_shared changed?
- Should gui: bui_shared be split, given cohesion 0.72?

## Sources

- `fuzz/fuzz_grid_tracks.c`
- `fuzz/fuzz_hit_stack.c`
- `fuzz/fuzz_inner_scroll.c`
- `fuzz/fuzz_text_select.c`
- `gui/bui_action.c`
- `gui/bui_bfc.c`
- `gui/bui_bookmarks.c`
- `gui/bui_border.c`
- `gui/bui_boxes.c`
- `gui/bui_caption.c`
- `gui/bui_clamp.c`
- `gui/bui_container.c`
- `gui/bui_control.c`
- `gui/bui_debug.c`
- `gui/bui_defer.c`
- `gui/bui_docflow.c`
- `gui/bui_events.c`
- `gui/bui_export.c`
- `gui/bui_fade.c`
- `gui/bui_field.c`
- *... and 55 more*
