# src: bui_chrome

*Community 9 | 30 files | cohesion 0.59*

## Definition

This community groups 30 file(s) rooted at `src` with dominant language c (cohesion 0.59). Central symbols: `AM_GAP_Y`, `AM_MAX_ROWS`, `AM_N`, `AM_PAD`, `AM_PANEL_W`, `AM_ROW_H`, `AM_ROW_MIN_H`, `AM_SEP_H`. Core file: `gui/bui_chrome.c` (80 symbols). Documented purpose: libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,.

## Files

### `src` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/app_menu.c` | c | utility | 10 | no |
| `src/chrome_layout.c` | c | presentation | 24 | yes |
| `src/import_map.c` | c | utility | 22 | no |
| `src/link_nav.c` | c | utility | 10 | no |

### `fuzz` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_app_menu.c` | c | utility | 3 | yes |
| `fuzz/fuzz_chrome_layout.c` | c | presentation | 3 | yes |
| `fuzz/fuzz_import_map.c` | c | utility | 2 | no |
| `fuzz/fuzz_link_preview.c` | c | utility | 1 | yes |

### `include` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/app_menu.h` | h | utility | 25 | no |
| `include/chrome_layout.h` | h | presentation | 47 | no |
| `include/import_map.h` | h | utility | 10 | no |
| `include/link_nav.h` | h | utility | 11 | no |

### `tests` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_app_menu.c` | c | testing | 8 | yes |
| `tests/test_chrome_layout.c` | c | testing | 21 | yes |
| `tests/test_import_map.c` | c | testing | 8 | no |
| `tests/test_link_nav.c` | c | testing | 22 | no |

### `gui` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui_internal.h` | h | presentation | 28 | no |
| `gui/bui_chrome.c` | c | utility | 80 | no |
| `gui/bui_mask_img.c` | c | utility | 1 | yes |
| `gui/bui_menu.c` | c | utility | 12 | no |

*... and 10 more files in this community.*


## Key Symbols

- `take` (function, `fuzz/fuzz_app_menu.c:13`) `static double take(const uint8_t **p, size_t *n)`
- `finite_rect` (function, `fuzz/fuzz_app_menu.c:19`) `static void finite_rect(am_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_app_menu.c:23`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take_double` (function, `fuzz/fuzz_chrome_layout.c:15`) `static double take_double(const uint8_t **p, size_t *n)`
- `check_rect` (function, `fuzz/fuzz_chrome_layout.c:25`) `static void check_rect(chl_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_chrome_layout.c:30`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `fres` (function, `fuzz/fuzz_import_map.c:17`) `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_import_map.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_link_preview.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_prefetch.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check_split` (function, `fuzz/fuzz_url.c:31`) `static void check_split(const char *url)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url.c:59`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, `gui/browser_ui_internal.h:2`) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
- `UI_FONT_SIZE` (macro, `gui/browser_ui_internal.h:30`) `#define UI_FONT_SIZE`
- `UI_TEXT_MARGIN` (macro, `gui/browser_ui_internal.h:31`) `#define UI_TEXT_MARGIN`
- `UI_HEADING_LEVELS` (macro, `gui/browser_ui_internal.h:32`) `#define UI_HEADING_LEVELS`
- `b` (type_alias, `gui/browser_ui_internal.h:40`) `typedef struct ui_rgb { double r, g, b;` - -- presentation theme ---  Every font size, spacing and colour the renderer uses, gathered in one pl
- `ui_rgb` (struct, `gui/browser_ui_internal.h:41`)
- `body_font` (type_alias, `gui/browser_ui_internal.h:42`) `typedef struct ui_theme { double body_font;`
- `ui_theme` (struct, `gui/browser_ui_internal.h:43`)
- `ui_theme_mode` (enum, `gui/browser_ui_internal.h:108`) - ui_rgb url_select_bg; ui_rgb accent;          /* focus ring of the URL pill, active-tab marker ui_rg
- `set_rgb` (function, `gui/browser_ui_internal.h:121`) `void set_rgb(cairo_t *cr, ui_rgb c);` - /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THE
- `BUI_CHROME_FONT` (macro, `gui/browser_ui_internal.h:128`) `#define BUI_CHROME_FONT`
- `BUI_CHROME_FONT_SIZE` (macro, `gui/browser_ui_internal.h:129`) `#define BUI_CHROME_FONT_SIZE`
- `BUI_URL_FONT_SIZE` (macro, `gui/browser_ui_internal.h:130`) `#define BUI_URL_FONT_SIZE`
- `bui_chrome_view` (struct, `gui/browser_ui_internal.h:133`) - ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette ui_rgb   rgb_from_pac
- `bui_find_view` (struct, `gui/browser_ui_internal.h:160`) - chl_identity       identity; int                star;         /* bookmark star: 0 hidden, 1 empty, 2
- `bui_paint_findbar` (function, `gui/browser_ui_internal.h:173`) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function, `gui/browser_ui_internal.h:175`) `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function, `gui/browser_ui_internal.h:177`) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` - const char        *text;        /* query size_t             len, cursor; int                focused;

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 30
- Cross-boundary resolved imports (EXTRACTED): 21

## Connections

- [EXTRACTED] depends_on community 9 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.
- [EXTRACTED] depends_on community 9 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 9 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/video_controls.h.
- [EXTRACTED] depends_on community 9 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/box_style.h.
- [EXTRACTED] depends_on community 9 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/css.h.

## Risks

- [layer strict] `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation)

## Open Questions

- Why do 19 file(s) lack file-level docs (e.g. `fuzz/fuzz_import_map.c`)? What purpose do they serve?
- What would break if the most connected file in src: bui_chrome changed?
- Should src: bui_chrome be split, given cohesion 0.59?

## Sources

- `fuzz/fuzz_app_menu.c`
- `fuzz/fuzz_chrome_layout.c`
- `fuzz/fuzz_import_map.c`
- `fuzz/fuzz_link_preview.c`
- `fuzz/fuzz_prefetch.c`
- `fuzz/fuzz_url.c`
- `gui/browser_ui_internal.h`
- `gui/bui_chrome.c`
- `gui/bui_mask_img.c`
- `gui/bui_menu.c`
- `gui/bui_theme.c`
- `include/app_menu.h`
- `include/chrome_layout.h`
- `include/import_map.h`
- `include/link_nav.h`
- `include/link_preview.h`
- `include/prefetch.h`
- `src/app_menu.c`
- `src/chrome_layout.c`
- `src/import_map.c`
- *... and 10 more*
