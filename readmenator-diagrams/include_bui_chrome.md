# include: bui_chrome

include: bui_chrome groups 30 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page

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

## fuzz (5.1)

fuzz groups 6 files (c) around take_double, check_rect, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page

## gui (5.2)

gui groups 4 files (c, h) around FREEDOM_BROWSER_UI_INTERNAL_H, UI_FONT_SIZE, UI_TEXT_MARGIN, UI_HEADING_LEVELS, b. bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to...

## include (5.3)

include groups 7 files (h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. chl_tab_rect: Computes the layout. tab_count >= 1 and 0 <= active < tab_count, else...

## src (5.4)

src groups 7 files (c) around CHL_TAB_CLOSE_INSET, CHL_URL_GAP, CHL_ID_INSET, CHL_WIDTH_MAX, rect. chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md

## tests (5.5)

tests groups 6 files (c) around overlaps, cx, cy, test_rejects_bad_input, test_csd_single_tab. Suite for chrome_layout (spec/chrome_layout.md).

**Files**:

- fuzz/fuzz_chrome_layout.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_link_preview.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_url.c
- fuzz/fuzz_video_controls.c
- gui/browser_ui_internal.h
- gui/bui_chrome.c
- gui/bui_mask_img.c
- gui/bui_theme.c
- include/chrome_layout.h
- include/hls.h
- include/link_nav.h
- include/link_preview.h
- include/psl_data.h
- include/request_policy.h
- include/video_controls.h
- src/chrome_layout.c
- src/hls.c
- src/link_nav.c
- src/link_preview.c
- src/render_policy.c
- src/request_policy.c
- src/video_controls.c
- tests/test_chrome_layout.c
- tests/test_hls.c
- tests/test_link_nav.c
- tests/test_link_preview.c
- tests/test_request_policy.c
- tests/test_video_controls.c
