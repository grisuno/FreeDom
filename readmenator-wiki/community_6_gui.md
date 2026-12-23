# gui

*Community 6 | 48 files | cohesion 0.78*

## Definition

This community groups 48 file(s) rooted at `gui` with dominant language c (cohesion 0.78). Central symbols: `ADDONS_MAX`, `ALIVE`, `BALANCE_MAX_LINES`, `BEVEL_BLACK`, `BOX_HIT_MAX`, `BUI_CONIC_SLICES`, `CAP`, `FBW_COPY_BTN_H`. Core file: `gui/bui_shared.h` (675 symbols). Documented purpose: libFuzzer harness for gtk_columns (spec/grid_tracks.md). Oracles: every width is finite and not negative, a px minimum holds, the sum is the widths plus the gap.

## Files

### `gui` (40 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_action.c` | c | presentation | 17 | no |
| `gui/bui_bfc.c` | c | utility | 19 | no |
| `gui/bui_border.c` | c | utility | 10 | yes |
| `gui/bui_boxes.c` | c | utility | 33 | no |
| `gui/bui_caption.c` | c | utility | 2 | yes |
| `gui/bui_clamp.c` | c | utility | 3 | yes |
| `gui/bui_container.c` | c | infrastructure | 27 | no |
| `gui/bui_control.c` | c | utility | 18 | yes |
| `gui/bui_defer.c` | c | utility | 15 | no |
| `gui/bui_docflow.c` | c | utility | 13 | no |
| `gui/bui_events.c` | c | infrastructure | 47 | no |
| `gui/bui_export.c` | c | utility | 35 | no |

### `fuzz` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_grid_tracks.c` | c | utility | 6 | yes |
| `fuzz/fuzz_text_select.c` | c | utility | 6 | yes |

### `include` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/grid_tracks.h` | h | utility | 6 | yes |
| `include/text_select.h` | h | utility | 18 | no |

### `src` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/grid_tracks.c` | c | utility | 14 | no |
| `src/text_select.c` | c | utility | 19 | yes |

### `tests` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_grid_tracks.c` | c | testing | 7 | yes |
| `tests/test_text_select.c` | c | testing | 21 | yes |

*... and 28 more files in this community.*


## Key Symbols

- `NMAX` (macro, `fuzz/fuzz_grid_tracks.c:10`) `#define NMAX`
- `rd` (struct, `fuzz/fuzz_grid_tracks.c:12`)
- `u16` (function, `fuzz/fuzz_grid_tracks.c:14`) `static unsigned u16(rd *r)`
- `track_code` (function, `fuzz/fuzz_grid_tracks.c:22`) `static int track_code(rd *r)`
- `min_code` (function, `fuzz/fuzz_grid_tracks.c:35`) `static int min_code(rd *r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_tracks.c:47`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `ext_icons_free` (function, `gui/bui_action.c:115`) `void ext_icons_free(browser_window *w)`
- `ext_action_fill` (function, `gui/bui_action.c:122`) `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)`
- `ext_action_tip` (function, `gui/bui_action.c:135`) `int ext_action_tip(browser_window *w, lp_preview *p)`
- `_GNU_SOURCE` (macro, `gui/bui_bfc.c:7`) `#define _GNU_SOURCE`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 49
- Cross-boundary resolved imports (EXTRACTED): 14

## Connections

- [EXTRACTED] depends_on community 6 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 3 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 7 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 9 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 6 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.
- [EXTRACTED] depends_on community 4 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_load.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 11 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_pagemenu.c imports gui/bui_shared.h.

## Risks

- [dataflow DEAD_STORE] `gui/bui_action.c:42` `from_rgba` `row`: `row` assigned at line 42 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:120` `paint_box_borders` `bw`: `bw` assigned at line 120 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:138` `paint_box_borders` `on`: `on` assigned at line 138 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:187` `cairo_set_dash` `on`: `on` assigned at line 187 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:112` `two` `h`: `h` assigned at line 112 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:99` `two` `capped`: `capped` assigned at line 99 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1117` `descriptor` `sb`: `sb` assigned at line 1117 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1118` `descriptor` `sr`: `sr` assigned at line 1118 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1119` `descriptor` `so`: `so` assigned at line 1119 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1359` `own` `ih`: `ih` assigned at line 1359 but never read afterwards.
- [dataflow UNINIT_USE] `gui/bui_container.c:1445` `items` `fixed`: `fixed` may be read before initialization (declared line 1442).
- [dataflow DEAD_STORE] `gui/bui_container.c:1678` `container_inner_h` `lines`: `lines` assigned at line 1678 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1681` `container_inner_h` `pack`: `pack` assigned at line 1681 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:235` `paint_button_face` `tw`: `tw` assigned at line 235 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:533` `set_rgb` `h`: `h` assigned at line 533 but never read afterwards.

## Open Questions

- Why do 36 file(s) lack file-level docs (e.g. `gui/bui_action.c`)? What purpose do they serve?
- What would break if the most connected file in gui changed?
- Should gui be split, given cohesion 0.78?

## Sources

- `fuzz/fuzz_grid_tracks.c`
- `fuzz/fuzz_text_select.c`
- `gui/bui_action.c`
- `gui/bui_bfc.c`
- `gui/bui_border.c`
- `gui/bui_boxes.c`
- `gui/bui_caption.c`
- `gui/bui_clamp.c`
- `gui/bui_container.c`
- `gui/bui_control.c`
- `gui/bui_defer.c`
- `gui/bui_docflow.c`
- `gui/bui_events.c`
- `gui/bui_export.c`
- `gui/bui_fade.c`
- `gui/bui_fetch.c`
- `gui/bui_flow.c`
- `gui/bui_frame.c`
- `gui/bui_freebug.c`
- `gui/bui_grow.c`
- *... and 28 more*
