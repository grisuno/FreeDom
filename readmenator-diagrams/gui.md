# gui

gui groups 81 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. pos: define SNAP_MAX 512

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
    include -- "calls into" --> tests
    src -- "calls into" --> gui
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (4.1)

fuzz groups 7 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## gui (4.2)

gui groups 45 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. icon: #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include...

## include (4.3)

include groups 10 files (h) around FREEDOM_FILE_PICKER_H, FPK_ROW_H, FPK_LABEL_MAX, fpk_entry, fpk_part. ab_query_len: Classifies url (case-insensitive name).

## src (4.4)

src groups 10 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (4.5)

tests groups 9 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_file_picker.c
- fuzz/fuzz_grid_tracks.c
- fuzz/fuzz_inner_scroll.c
- fuzz/fuzz_settings_page.c
- fuzz/fuzz_text_select.c
- fuzz/fuzz_textfield.c
- gui/bui_action.c
- gui/bui_bfc.c
- gui/bui_border.c
- gui/bui_boxes.c
- gui/bui_caption.c
- gui/bui_clamp.c
- gui/bui_container.c
- gui/bui_control.c
- gui/bui_defer.c
- gui/bui_docflow.c
- gui/bui_events.c
- gui/bui_export.c
- gui/bui_fade.c
- gui/bui_fetch.c
- gui/bui_field.c
- gui/bui_files.c
- gui/bui_flow.c
- gui/bui_frame.c
- gui/bui_freebug.c
- gui/bui_grow.c
- gui/bui_hit.c
- gui/bui_iscroll.c
- gui/bui_items.c
- gui/bui_keys.c
- gui/bui_layout.h
- gui/bui_media.c
- gui/bui_minsize.c
- gui/bui_motion.c
- gui/bui_mse.c
- gui/bui_nav.c
- gui/bui_oof.c
- gui/bui_paint.c
- gui/bui_pane.c
- gui/bui_picker.c
- gui/bui_popup.c
- gui/bui_replaced.c
- gui/bui_select.c
- gui/bui_settings.c
- gui/bui_shared.h
- gui/bui_stack.c
- gui/bui_sticky.c
- gui/bui_tabs.c
- gui/bui_text.c
- gui/bui_textsel.c
- gui/bui_xform.c
- include/about_page.h
- include/browser.h
- include/file_picker.h
- include/form.h
- include/grid_tracks.h
- include/inner_scroll.h
- include/settings_page.h
- include/text_select.h
- include/textfield.h
- include/utf8_step.h
- src/about_page.c
- src/browser.c
- src/file_grant.c
- src/file_picker.c
- src/form.c
- src/grid_tracks.c
- src/inner_scroll.c
- src/settings_page.c
- src/text_select.c
- src/textfield.c
- tests/test_about_page.c
- tests/test_browser.c
- tests/test_file_picker.c
- tests/test_form.c
- tests/test_grid_tracks.c
- tests/test_inner_scroll.c
- tests/test_settings_page.c
- tests/test_text_select.c
- tests/test_textfield.c
