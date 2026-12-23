# gui

gui groups 48 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    gui -- "calls into" --> include
    src -- "depends on" --> include
    tests -- "calls into" --> include
```

## fuzz (7.1)

fuzz groups 2 files (c) around NMAX, rd, u16, track_code, min_code. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

## gui (7.2)

gui groups 40 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. icon: #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include...

## include (7.3)

include groups 2 files (h) around FREEDOM_TEXT_SELECT_H, TXS_NONE, TXS_REBASE_MAX, txs_block, off. Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8).

## src (7.4)

src groups 2 files (c) around GTK_INF, GTK_EPS, size_kind, hi, gtk_track. track_reads: } else if (t == CSS_TRACK_MAX_CONTENT) { r.lo = r.hi = SK_MAX; } else if...

## tests (7.5)

tests groups 2 files (c) around NEAR, test_min_content_max_beside_fr, test_auto_tracks_share_what_is_left, test_calc_track, test_fr_never_below_its_content. grid_tracks: columns sized by what they hold (spec/grid_tracks.md).

**Files**:

- fuzz/fuzz_grid_tracks.c
- fuzz/fuzz_text_select.c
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
- gui/bui_mse.c
- gui/bui_nav.c
- gui/bui_oof.c
- gui/bui_paint.c
- gui/bui_pane.c
- gui/bui_popup.c
- gui/bui_replaced.c
- gui/bui_select.c
- gui/bui_shared.h
- gui/bui_stack.c
- gui/bui_sticky.c
- gui/bui_tabs.c
- gui/bui_text.c
- gui/bui_textsel.c
- gui/bui_xform.c
- include/grid_tracks.h
- include/text_select.h
- src/grid_tracks.c
- src/text_select.c
- tests/test_grid_tracks.c
- tests/test_text_select.c
