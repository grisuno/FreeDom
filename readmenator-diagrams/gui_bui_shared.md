# gui: bui_shared

gui: bui_shared groups 75 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> gui
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (6.1)

fuzz groups 4 files (c) around NMAX, rd, u16, track_code, min_code. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

## gui (6.2)

gui groups 50 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. icon: #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include...

## include (6.3)

include groups 7 files (h) around FREEDOM_DBG_CORE_H, DBG_MAX_BREAKS, DBG_FILE_MAX, DBG_LINE_MAX, DBG_TEXT_MAX. dbg_breaks_has: typedef struct dbg_break { char    *file;                  /* owned...

## src (6.4)

src groups 7 files (c) around _GNU_SOURCE, dbg_breaks_free, name_ok, find, dbg_breaks_has. put_char: (application/x-www-form-urlencoded) and resolved through the canonical url...

## tests (6.5)

tests groups 7 files (c) around S, test_list_and_text, at, go, test_a_line_stops_once. grid_tracks: columns sized by what they hold (spec/grid_tracks.md).

**Files**:

- fuzz/fuzz_grid_tracks.c
- fuzz/fuzz_hit_stack.c
- fuzz/fuzz_inner_scroll.c
- fuzz/fuzz_text_select.c
- gui/bui_action.c
- gui/bui_bfc.c
- gui/bui_bookmarks.c
- gui/bui_border.c
- gui/bui_boxes.c
- gui/bui_caption.c
- gui/bui_clamp.c
- gui/bui_container.c
- gui/bui_control.c
- gui/bui_debug.c
- gui/bui_defer.c
- gui/bui_docflow.c
- gui/bui_events.c
- gui/bui_export.c
- gui/bui_fade.c
- gui/bui_field.c
- gui/bui_files.c
- gui/bui_flow.c
- gui/bui_frame.c
- gui/bui_freebug.c
- gui/bui_fullscreen.c
- gui/bui_grow.c
- gui/bui_hit.c
- gui/bui_inspect.c
- gui/bui_iscroll.c
- gui/bui_items.c
- gui/bui_keys.c
- gui/bui_layout.h
- gui/bui_measure.c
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
- gui/bui_scaled.c
- gui/bui_select.c
- gui/bui_settings.c
- gui/bui_shared.h
- gui/bui_stack.c
- gui/bui_sticky.c
- gui/bui_tabs.c
- gui/bui_text.c
- gui/bui_textsel.c
- gui/bui_xform.c
- include/dbg_core.h
- include/form.h
- include/freedom_build.h
- include/grid_tracks.h
- include/hit_stack.h
- include/inner_scroll.h
- include/text_select.h
- src/dbg_core.c
- src/form.c
- src/grid_tracks.c
- src/hit_stack.c
- src/inner_scroll.c
- src/tab_child_point.c
- src/text_select.c
- tests/test_dbg_core.c
- tests/test_form.c
- tests/test_grid_tracks.c
- tests/test_hit_stack.c
- tests/test_inner_scroll.c
- tests/test_scaled_picture.c
- tests/test_text_select.c
