# include: bui_chrome

*Community 7 | 34 files | cohesion 0.62*

## Definition

This community groups 34 file(s) rooted at `include` with dominant language c (cohesion 0.62). Central symbols: `AM_GAP_Y`, `AM_MAX_ROWS`, `AM_N`, `AM_PAD`, `AM_PANEL_W`, `AM_ROW_H`, `AM_ROW_MIN_H`, `AM_SEP_H`. Core file: `gui/bui_chrome.c` (71 symbols). Documented purpose: libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,.

## Files

### `include` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/app_menu.h` | h | utility | 25 | no |
| `include/chrome_layout.h` | h | presentation | 44 | no |
| `include/hls.h` | h | utility | 11 | no |
| `include/link_nav.h` | h | utility | 11 | no |

### `src` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/app_menu.c` | c | utility | 10 | no |
| `src/chrome_layout.c` | c | presentation | 22 | yes |
| `src/hls.c` | c | utility | 20 | no |
| `src/link_nav.c` | c | utility | 10 | no |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_app_menu.c` | c | utility | 3 | yes |
| `fuzz/fuzz_chrome_layout.c` | c | presentation | 3 | yes |
| `fuzz/fuzz_hls.c` | c | utility | 1 | yes |
| `fuzz/fuzz_link_preview.c` | c | utility | 1 | yes |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_app_menu.c` | c | testing | 8 | yes |
| `tests/test_chrome_layout.c` | c | testing | 20 | yes |
| `tests/test_hls.c` | c | testing | 25 | no |
| `tests/test_link_nav.c` | c | testing | 22 | no |

### `gui` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui_internal.h` | h | presentation | 28 | no |
| `gui/bui_chrome.c` | c | utility | 71 | no |
| `gui/bui_menu.c` | c | utility | 12 | no |
| `gui/bui_theme.c` | c | utility | 6 | no |

*... and 14 more files in this community.*


## Key Symbols

- `take` (function, `fuzz/fuzz_app_menu.c:13`) `static double take(const uint8_t **p, size_t *n)`
- `finite_rect` (function, `fuzz/fuzz_app_menu.c:19`) `static void finite_rect(am_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_app_menu.c:23`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take_double` (function, `fuzz/fuzz_chrome_layout.c:15`) `static double take_double(const uint8_t **p, size_t *n)`
- `check_rect` (function, `fuzz/fuzz_chrome_layout.c:25`) `static void check_rect(chl_rect r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_chrome_layout.c:30`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hls.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_link_preview.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `check_split` (function, `fuzz/fuzz_url.c:31`) `static void check_split(const char *url)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url.c:59`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `take` (function, `fuzz/fuzz_video_controls.c:8`) `static double take(const uint8_t **p, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_video_controls.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, `gui/browser_ui_internal.h:2`) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
- `UI_FONT_SIZE` (macro, `gui/browser_ui_internal.h:30`) `#define UI_FONT_SIZE`
- `UI_TEXT_MARGIN` (macro, `gui/browser_ui_internal.h:31`) `#define UI_TEXT_MARGIN`
- `UI_HEADING_LEVELS` (macro, `gui/browser_ui_internal.h:32`) `#define UI_HEADING_LEVELS`
- `b` (type_alias, `gui/browser_ui_internal.h:40`) `typedef struct ui_rgb { double r, g, b;` - -- presentation theme ---  Every font size, spacing and colour the renderer uses, gathered in one pl
- `ui_rgb` (struct, `gui/browser_ui_internal.h:41`)
- `body_font` (type_alias, `gui/browser_ui_internal.h:42`) `typedef struct ui_theme { double body_font;`
- `ui_theme` (struct, `gui/browser_ui_internal.h:43`)
- `ui_theme_mode` (enum, `gui/browser_ui_internal.h:107`) - ui_rgb url_caret; ui_rgb url_select_bg; ui_rgb accent;          /* focus ring of the URL pill, activ
- `set_rgb` (function, `gui/browser_ui_internal.h:120`) `void set_rgb(cairo_t *cr, ui_rgb c);` - /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THE
- `BUI_CHROME_FONT` (macro, `gui/browser_ui_internal.h:127`) `#define BUI_CHROME_FONT`
- `BUI_CHROME_FONT_SIZE` (macro, `gui/browser_ui_internal.h:128`) `#define BUI_CHROME_FONT_SIZE`
- `BUI_URL_FONT_SIZE` (macro, `gui/browser_ui_internal.h:129`) `#define BUI_URL_FONT_SIZE`
- `bui_chrome_view` (struct, `gui/browser_ui_internal.h:132`) - ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette ui_rgb   rgb_from_pac
- `bui_find_view` (struct, `gui/browser_ui_internal.h:151`) - const char *const *titles;       /* tab_count titles (never NULL entries) const int         *tab_loa
- `bui_paint_findbar` (function, `gui/browser_ui_internal.h:164`) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function, `gui/browser_ui_internal.h:166`) `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function, `gui/browser_ui_internal.h:168`) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` - const char        *text;        /* query size_t             len, cursor; int                focused;

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 35
- Cross-boundary resolved imports (EXTRACTED): 21

## Connections

- [EXTRACTED] depends_on community 7 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.
- [EXTRACTED] depends_on community 7 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 4 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_mask_img.c imports gui/browser_ui_internal.h.
- [EXTRACTED] depends_on community 7 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/bui_theme.c imports include/css_color.h.
- [EXTRACTED] depends_on community 0 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/app_menu.h.

## Risks

- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation)

## Open Questions

- Why do 25 file(s) lack file-level docs (e.g. `fuzz/fuzz_request_headers.c`)? What purpose do they serve?
- What would break if the most connected file in include: bui_chrome changed?
- Should include: bui_chrome be split, given cohesion 0.62?

## Sources

- `fuzz/fuzz_app_menu.c`
- `fuzz/fuzz_chrome_layout.c`
- `fuzz/fuzz_hls.c`
- `fuzz/fuzz_link_preview.c`
- `fuzz/fuzz_request_headers.c`
- `fuzz/fuzz_url.c`
- `fuzz/fuzz_video_controls.c`
- `gui/browser_ui_internal.h`
- `gui/bui_chrome.c`
- `gui/bui_menu.c`
- `gui/bui_theme.c`
- `include/app_menu.h`
- `include/chrome_layout.h`
- `include/hls.h`
- `include/link_nav.h`
- `include/link_preview.h`
- `include/psl_data.h`
- `include/request_policy.h`
- `include/video_controls.h`
- `src/app_menu.c`
- *... and 14 more*
