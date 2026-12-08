# src: css_internal

*Community 2 | 57 files | cohesion 0.68*

## Definition

This community groups 57 file(s) rooted at `src` with dominant language c (cohesion 0.68). Central symbols: `AUTO_REJECT`, `AUTO_RESET`, `AUTO_RESET_NONE`, `AUTO_VALUE`, `C2D_COORD_LIMIT`, `C2D_MAX_CLIPS`, `C2D_MAX_CLIP_DATA`, `C2D_MAX_DASH`. Core file: `src/css_internal.h` (195 symbols). Documented purpose: libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets..

## Files

### `src` (24 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/canvas2d.c` | c | utility | 80 | no |
| `src/css.c` | c | utility | 109 | no |
| `src/css_atrule.c` | c | utility | 11 | no |
| `src/css_box.c` | c | utility | 53 | no |
| `src/css_cascade.c` | c | utility | 17 | no |
| `src/css_chain.c` | c | utility | 32 | no |

### `include` (17 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/canvas2d.h` | h | utility | 52 | no |
| `include/css_atrule.h` | h | utility | 10 | no |
| `include/css_box.h` | h | utility | 28 | no |
| `include/css_chain.h` | h | utility | 14 | no |
| `include/css_color.h` | h | utility | 7 | no |
| `include/css_decl.h` | h | utility | 15 | yes |

### `tests` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_canvas2d.c` | c | testing | 21 | no |
| `tests/test_css_atrule.c` | c | testing | 10 | yes |
| `tests/test_css_box.c` | c | testing | 15 | no |
| `tests/test_css_color.c` | c | testing | 37 | no |
| `tests/test_css_gradient.c` | c | testing | 14 | no |
| `tests/test_css_index.c` | c | testing | 14 | yes |

### `fuzz` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_canvas2d.c` | c | utility | 2 | no |
| `fuzz/fuzz_css_nest.c` | c | utility | 1 | yes |

*... and 37 more files in this community.*


## Key Symbols

- `num` (function, `fuzz/fuzz_canvas2d.c:13`) `static double num(const uint8_t **p, const uint8_t *end)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas2d.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `there` (function, `fuzz/fuzz_css_nest.c:7`) `* safety and the bound are required there (spec/css_nest.md). */ #include <stdde`
- `FREEDOM_CANVAS2D_H` (macro, `include/canvas2d.h:2`) `#define FREEDOM_CANVAS2D_H`
- `C2D_MAX_PIXELS` (macro, `include/canvas2d.h:22`) `#define C2D_MAX_PIXELS`
- `C2D_MAX_SIDE` (macro, `include/canvas2d.h:23`) `#define C2D_MAX_SIDE`
- `C2D_MAX_STATE` (macro, `include/canvas2d.h:24`) `#define C2D_MAX_STATE`
- `C2D_MAX_DASH` (macro, `include/canvas2d.h:25`) `#define C2D_MAX_DASH`
- `C2D_MAX_STOPS` (macro, `include/canvas2d.h:26`) `#define C2D_MAX_STOPS`
- `C2D_MAX_SCALE` (macro, `include/canvas2d.h:28`) `#define C2D_MAX_SCALE`
- `C2D_MAX_DASH_SEGMENTS` (macro, `include/canvas2d.h:30`) `#define C2D_MAX_DASH_SEGMENTS`
- `C2D_MAX_CLIPS` (macro, `include/canvas2d.h:33`) `#define C2D_MAX_CLIPS`
- `C2D_MAX_CLIP_DATA` (macro, `include/canvas2d.h:34`) `#define C2D_MAX_CLIP_DATA`
- `c2d_canvas` (type_alias, `include/canvas2d.h:35`) `typedef struct c2d_canvas c2d_canvas;` - clip() calls one state may fold in, and their total path size (cairo path data entries); past * eith
- `c2d_status` (enum, `include/canvas2d.h:38`)
- `c2d_cap` (enum, `include/canvas2d.h:46`)
- `c2d_join` (enum, `include/canvas2d.h:47`)
- `c2d_free` (function, `include/canvas2d.h:51`) `void c2d_free(c2d_canvas *c);`
- `c2d_width` (function, `include/canvas2d.h:55`) `uint32_t c2d_width(const c2d_canvas *c);`
- `c2d_height` (function, `include/canvas2d.h:56`) `uint32_t c2d_height(const c2d_canvas *c);`
- `c2d_save` (function, `include/canvas2d.h:59`) `void c2d_save(c2d_canvas *c);` - Setting width/height: cleared to transparent and the context state reset (also for the * same size).
- `c2d_restore` (function, `include/canvas2d.h:60`) `void c2d_restore(c2d_canvas *c);`
- `c2d_set_transform` (function, `include/canvas2d.h:61`) `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, d`
- `c2d_transform` (function, `include/canvas2d.h:62`) `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, doubl`
- `c2d_get_transform` (function, `include/canvas2d.h:63`) `void c2d_get_transform(const c2d_canvas *c, double m[6]);`
- `c2d_set_global_alpha` (function, `include/canvas2d.h:64`) `void c2d_set_global_alpha(c2d_canvas *c, double a);`
- `c2d_global_alpha` (function, `include/canvas2d.h:65`) `double c2d_global_alpha(const c2d_canvas *c);`
- `c2d_composite` (function, `include/canvas2d.h:69`) `const char *c2d_composite(const c2d_canvas *c);`
- `c2d_set_line_width` (function, `include/canvas2d.h:70`) `void c2d_set_line_width(c2d_canvas *c, double w);`
- `c2d_set_line_cap` (function, `include/canvas2d.h:71`) `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 92
- Cross-boundary resolved imports (EXTRACTED): 44

## Connections

- [EXTRACTED] depends_on community 4 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_css.c imports include/css_mq.h.
- [EXTRACTED] depends_on community 5 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_theme.c imports include/css_color.h.
- [EXTRACTED] depends_on community 0 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/css_color.h.

## Risks

- [taint medium] `include/tab.h` -> `include/css_mq.h` via `input` (3 hops)
- [taint medium] `include/tab.h` -> `include/css_color.h` via `input` (3 hops)

## Open Questions

- Why do 44 file(s) lack file-level docs (e.g. `fuzz/fuzz_canvas2d.c`)? What purpose do they serve?
- What would break if the most connected file in src: css_internal changed?
- Should src: css_internal be split, given cohesion 0.68?

## Sources

- `fuzz/fuzz_canvas2d.c`
- `fuzz/fuzz_css_nest.c`
- `include/canvas2d.h`
- `include/css_atrule.h`
- `include/css_box.h`
- `include/css_chain.h`
- `include/css_color.h`
- `include/css_decl.h`
- `include/css_gradient.h`
- `include/css_index.h`
- `include/css_length.h`
- `include/css_mask.h`
- `include/css_mq.h`
- `include/css_nest.h`
- `include/css_select.h`
- `include/css_text.h`
- `include/css_values.h`
- `include/css_vars.h`
- `include/interp.h`
- `src/canvas2d.c`
- *... and 37 more*
