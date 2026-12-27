# gui: bui_shared

gui: bui_shared groups 86 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. Receipts are the server's bytes: no crash, no leak, and without a log's key none may...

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
    src -- "depends on" --> include
    tests -- "calls into" --> gui
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (5.1)

fuzz groups 6 files (c) around LLVMFuzzerMutate, cert, LLVMFuzzerInitialize, LLVMFuzzerCustomMutator, LLVMFuzzerTestOneInput. Receipts are the server's bytes: no crash, no leak, and without a log's key none may...

## gui (5.2)

gui groups 51 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. now_ms: and the tab sandbox live in src/; layout, painting and input handling live in...

## include (5.3)

include groups 9 files (h) around FREEDOM_CERT_LOG_H, CLG_ID_LEN, CLG_MAX_RECEIPTS, clg_log, clg_list. clg_receipt: size_t      key_len; int64_t     since_ms;  /* of the current state: for...

## src (5.4)

src groups 10 files (c) around CLG_SKEW_MS, CLG_SHORT_S, CLG_ENTRY_X509, CLG_ENTRY_PRE, CLG_EXT_LEAF. cert_log -- see include/cert_log.h and spec/cert_log.md.

## tests (5.5)

tests groups 10 files (c, h) around FREEDOM_CT_FIXTURE_H, ct_key_id, ct_put, ct_receipt, ct_embed. Receipts of invented public logs for the tests of cert_log and cert_status.

**Files**:

- fuzz/fuzz_cert_log.c
- fuzz/fuzz_cert_status.c
- fuzz/fuzz_grid_tracks.c
- fuzz/fuzz_hit_stack.c
- fuzz/fuzz_inner_scroll.c
- fuzz/fuzz_text_select.c
- gui/browser_ui.c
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
- gui/bui_sites.c
- gui/bui_stack.c
- gui/bui_sticky.c
- gui/bui_tabs.c
- gui/bui_text.c
- gui/bui_textsel.c
- gui/bui_xform.c
- include/cert_log.h
- include/cert_status.h
- include/dbg_core.h
- include/form.h
- include/freedom_build.h
- include/grid_tracks.h
- include/hit_stack.h
- include/inner_scroll.h
- include/text_select.h
- src/cert_log.c
- src/cert_log_known.c
- src/cert_status.c
- src/dbg_core.c
- src/form.c
- src/grid_tracks.c
- src/hit_stack.c
- src/inner_scroll.c
- src/tab_child_point.c
- src/text_select.c
- tests/ct_fixture.h
- tests/test_cert_log.c
- tests/test_cert_status.c
- tests/test_dbg_core.c
- tests/test_form.c
- tests/test_grid_tracks.c
- tests/test_hit_stack.c
- tests/test_inner_scroll.c
- tests/test_scaled_picture.c
- tests/test_text_select.c
