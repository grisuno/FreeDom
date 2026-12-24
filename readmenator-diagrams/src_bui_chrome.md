# src: bui_chrome

src: bui_chrome groups 28 files (c, h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> gui
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (11.1)

fuzz groups 4 files (c) around take, finite_rect, LLVMFuzzerTestOneInput, take_double, check_rect. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

## gui (11.2)

gui groups 6 files (c, h) around FREEDOM_BROWSER_UI_INTERNAL_H, UI_FONT_SIZE, UI_TEXT_MARGIN, UI_HEADING_LEVELS, b. bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to...

## include (11.3)

include groups 6 files (h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. aap_origin_ok: #define AAP_URL_MAX   2048u #define AAP_HASH_HEX  64u typedef enum...

## src (11.4)

src groups 7 files (c) around MAX_FIELDS, aap_origin_ok, copy_field, hash_field, aap_parse. addon_api -- see include/addon_api.h and spec/ext_prompt.md.

## tests (11.5)

tests groups 5 files (c) around cx, cy, test_model_is_firefox_like, test_layout_right_aligned_and_stacked, test_hit_matches_geometry. Suite for app_menu (spec/app_menu.md).

**Files**:

- fuzz/fuzz_app_menu.c
- fuzz/fuzz_chrome_layout.c
- fuzz/fuzz_ext_prompt.c
- fuzz/fuzz_web_store.c
- gui/browser_ui_internal.h
- gui/bui_addons.c
- gui/bui_chrome.c
- gui/bui_mask_img.c
- gui/bui_menu.c
- gui/bui_theme.c
- include/addon_api.h
- include/app_menu.h
- include/chrome_layout.h
- include/ext_prompt.h
- include/load_status.h
- include/web_store.h
- src/addon_api.c
- src/app_menu.c
- src/chrome_layout.c
- src/ext_prompt.c
- src/js_addons.c
- src/load_status.c
- src/web_store.c
- tests/test_app_menu.c
- tests/test_chrome_layout.c
- tests/test_ext_prompt.c
- tests/test_load_status.c
- tests/test_web_store.c
