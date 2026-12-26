# gui: bui_chrome

gui: bui_chrome groups 21 files (c, h) around FREEDOM_APP_MENU_H, AM_PANEL_W, AM_ROW_H, AM_ROW_MIN_H, AM_ZOOM_H. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "depends on" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (13.1)

fuzz groups 4 files (c) around take, finite_rect, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, check_split. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

## gui (13.2)

gui groups 5 files (c, h) around FREEDOM_BROWSER_UI_INTERNAL_H, UI_FONT_SIZE, UI_TEXT_MARGIN, UI_HEADING_LEVELS, b. bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to...

## include (13.3)

include groups 4 files (h) around FREEDOM_APP_MENU_H, AM_PANEL_W, AM_ROW_H, AM_ROW_MIN_H, AM_ZOOM_H. am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a...

## src (13.4)

src groups 4 files (c) around AM_N, am_count, am_item_at, am_row_of, finite_or_zero. clean_href: Removes tab/newline/CR anywhere and trims leading/trailing spaces, in...

## tests (13.5)

tests groups 4 files (c) around cx, cy, test_model_is_firefox_like, test_layout_right_aligned_and_stacked, test_hit_matches_geometry. Suite for app_menu (spec/app_menu.md).

**Files**:

- fuzz/fuzz_app_menu.c
- fuzz/fuzz_link_preview.c
- fuzz/fuzz_url.c
- fuzz/fuzz_video_controls.c
- gui/browser_ui_internal.h
- gui/bui_chrome.c
- gui/bui_mask_img.c
- gui/bui_menu.c
- gui/bui_theme.c
- include/app_menu.h
- include/link_nav.h
- include/link_preview.h
- include/video_controls.h
- src/app_menu.c
- src/link_nav.c
- src/link_preview.c
- src/video_controls.c
- tests/test_app_menu.c
- tests/test_link_nav.c
- tests/test_link_preview.c
- tests/test_video_controls.c
