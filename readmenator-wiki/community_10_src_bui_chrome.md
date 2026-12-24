# src: bui_chrome

*Community 10 | 28 files | cohesion 0.64*

## Definition

This community groups 28 file(s) rooted at `src` with dominant language c (cohesion 0.64). Central symbols: `AAP_HASH_HEX`, `AAP_ID_MAX`, `AAP_ORIGIN`, `AAP_URL_MAX`, `ADDON_MSG_MAX`, `ADDON_STEP_MS`, `AM_GAP_Y`, `AM_MAX_ROWS`. Core file: `gui/bui_chrome.c` (82 symbols). Documented purpose: libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,.

## Files

### `src` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/addon_api.c` | c | presentation | 5 | yes |
| `src/app_menu.c` | c | utility | 10 | no |
| `src/chrome_layout.c` | c | presentation | 25 | yes |
| `src/ext_prompt.c` | c | utility | 33 | yes |

### `gui` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui_internal.h` | h | presentation | 29 | no |
| `gui/bui_addons.c` | c | utility | 49 | no |
| `gui/bui_chrome.c` | c | utility | 82 | no |
| `gui/bui_mask_img.c` | c | utility | 1 | yes |

### `include` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/addon_api.h` | h | presentation | 10 | no |
| `include/app_menu.h` | h | utility | 25 | no |
| `include/chrome_layout.h` | h | presentation | 50 | no |
| `include/ext_prompt.h` | h | utility | 21 | no |

### `tests` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_app_menu.c` | c | testing | 8 | yes |
| `tests/test_chrome_layout.c` | c | testing | 22 | yes |
| `tests/test_ext_prompt.c` | c | testing | 16 | yes |
| `tests/test_load_status.c` | c | testing | 6 | yes |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_app_menu.c` | c | utility | 3 | yes |
| `fuzz/fuzz_chrome_layout.c` | c | presentation | 3 | yes |
| `fuzz/fuzz_ext_prompt.c` | c | utility | 5 | yes |
| `fuzz/fuzz_web_store.c` | c | data_access | 2 | no |

*... and 8 more files in this community.*


## Key Symbols

- `take` (function, `fuzz/fuzz_app_menu.c:13`) `static double take(const uint8_t **p, size_t *n)`
- `finite_rect` (function, `fuzz/fuzz_app_menu.c:19`) `static void finite_rect(am_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_app_menu.c:23`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take_double` (function, `fuzz/fuzz_chrome_layout.c:15`) `static double take_double(const uint8_t **p, size_t *n)`
- `check_rect` (function, `fuzz/fuzz_chrome_layout.c:25`) `static void check_rect(chl_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_chrome_layout.c:30`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `px` (function, `fuzz/fuzz_ext_prompt.c:11`) `static double px(void *ctx, const char *s, size_t n, xpr_font f)`
- `take` (function, `fuzz/fuzz_ext_prompt.c:16`) `static char *take(const uint8_t **d, size_t *n)`
- `plain` (function, `fuzz/fuzz_ext_prompt.c:30`) `static void plain(const char *s)` - static char *take(const uint8_t **d, size_t *n) { size_t l = 0; while (l < *n && (*d)[l] != 0) ++l;
- `readable` (function, `fuzz/fuzz_ext_prompt.c:35`) `static void readable(const char *s)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_ext_prompt.c:42`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check` (function, `fuzz/fuzz_web_store.c:12`) `static void check(const char *id, int ok)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_web_store.c:18`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `bui_find_view` (struct, `gui/browser_ui_internal.h:161`) - int                offer;        /* store chip: 0 hidden, 1 add, 2 remove (spec/web_store.md) int
- `bui_paint_findbar` (function, `gui/browser_ui_internal.h:174`) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function, `gui/browser_ui_internal.h:176`) `void bui_chrome_font(cairo_t *cr, double size);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 29
- Cross-boundary resolved imports (EXTRACTED): 16

## Connections

- [EXTRACTED] depends_on community 10 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 10 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/video_controls.h.
- [EXTRACTED] depends_on community 10 <-> 13 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/link_preview.h.
- [EXTRACTED] depends_on community 10 <-> 3 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 10 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/zip_read.h.
- [EXTRACTED] depends_on community 10 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/box_style.h.
- [EXTRACTED] depends_on community 10 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports include/css.h.

## Risks

- [layer strict] `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation)
- [layer strict] `tests/test_ext_prompt.c` (testing) -> `include/addon_api.h` (presentation)

## Open Questions

- Why do 16 file(s) lack file-level docs (e.g. `fuzz/fuzz_web_store.c`)? What purpose do they serve?
- What would break if the most connected file in src: bui_chrome changed?
- Should src: bui_chrome be split, given cohesion 0.64?

## Sources

- `fuzz/fuzz_app_menu.c`
- `fuzz/fuzz_chrome_layout.c`
- `fuzz/fuzz_ext_prompt.c`
- `fuzz/fuzz_web_store.c`
- `gui/browser_ui_internal.h`
- `gui/bui_addons.c`
- `gui/bui_chrome.c`
- `gui/bui_mask_img.c`
- `gui/bui_menu.c`
- `gui/bui_theme.c`
- `include/addon_api.h`
- `include/app_menu.h`
- `include/chrome_layout.h`
- `include/ext_prompt.h`
- `include/load_status.h`
- `include/web_store.h`
- `src/addon_api.c`
- `src/app_menu.c`
- `src/chrome_layout.c`
- `src/ext_prompt.c`
- *... and 8 more*
