# include: bui_chrome

include: bui_chrome groups 27 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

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
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (10.1)

fuzz groups 5 files (c) around take, finite_rect, LLVMFuzzerTestOneInput, take_double, check_rect. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

## gui (10.2)

gui groups 5 files (c, h) around FREEDOM_BROWSER_UI_INTERNAL_H, UI_FONT_SIZE, UI_TEXT_MARGIN, UI_HEADING_LEVELS, b. bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to...

## include (10.3)

include groups 6 files (h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a...

## src (10.4)

src groups 6 files (c) around AM_N, am_count, am_item_at, am_row_of, finite_or_zero. chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md

## tests (10.5)

tests groups 5 files (c) around cx, cy, test_model_is_firefox_like, test_layout_right_aligned_and_stacked, test_hit_matches_geometry. Suite for app_menu (spec/app_menu.md).

**Files**:

- fuzz/fuzz_app_menu.c
- fuzz/fuzz_chrome_layout.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_video_controls.c
- gui/browser_ui_internal.h
- gui/bui_chrome.c
- gui/bui_mask_img.c
- gui/bui_menu.c
- gui/bui_theme.c
- include/app_menu.h
- include/chrome_layout.h
- include/hls.h
- include/psl_data.h
- include/request_policy.h
- include/video_controls.h
- src/app_menu.c
- src/chrome_layout.c
- src/hls.c
- src/render_policy.c
- src/request_policy.c
- src/video_controls.c
- tests/test_app_menu.c
- tests/test_chrome_layout.c
- tests/test_hls.c
- tests/test_request_policy.c
- tests/test_video_controls.c
