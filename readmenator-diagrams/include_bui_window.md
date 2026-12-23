# include: bui_window

include: bui_window groups 117 files (c, h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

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
    include -- "calls into" --> fuzz
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (2.1)

fuzz groups 19 files (c) around LLVMFuzzerTestOneInput, ref_line, LLVMFuzzerTestOneInput, MAXR, valid_in. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

## gui (2.2)

gui groups 1 files (h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. field_box: Live editable state for one form text control, aliasing a block of the...

## include (2.3)

include groups 35 files (h) around FREEDOM_TAB_H, tab_status, tab, replace, tab_hist_op. block_flow (bf_) -- vertical margin collapsing for block-level boxes.

## src (2.4)

src groups 30 files (c) around finite_or_zero, bf_collapse_n, bf_collapse, bf_margins_adjoin, bbc_entry. block_flow (bf_) -- vertical margin collapsing.

## tests (2.5)

tests groups 32 files (c) around dbl_eq, test_two_positive_collapse_to_max, test_two_negative_take_the_most_negative, test_non_finite_is_absent, test_collapse_n_matches_binary. test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never...

**Files**:

- fuzz/fuzz_blur_cache.c
- fuzz/fuzz_box_blur.c
- fuzz/fuzz_box_hit.c
- fuzz/fuzz_doc_title.c
- fuzz/fuzz_exact_key.c
- fuzz/fuzz_ext_msg.c
- fuzz/fuzz_find_text.c
- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_group_index.c
- fuzz/fuzz_img_memo.c
- fuzz/fuzz_input_queue.c
- fuzz/fuzz_line_break.c
- fuzz/fuzz_mask_cache.c
- fuzz/fuzz_msg_port.c
- fuzz/fuzz_nav_token.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_scroll_req.c
- fuzz/fuzz_smooth_scroll.c
- fuzz/fuzz_table_layout.c
- gui/bui_window.h
- include/block_flow.h
- include/blur_cache.h
- include/box_blur.h
- include/box_hit.h
- include/doc_title.h
- include/exact_key.h
- include/ext_host.h
- include/ext_msg.h
- include/find_text.h
- include/form.h
- include/frame_broker.h
- include/frame_clock.h
- include/frame_host.h
- include/group_index.h
- include/host_conf.h
- include/image_loader.h
- include/img_memo.h
- include/input_queue.h
- include/interp.h
- include/js_ext.h
- include/line_break.h
- include/mask_cache.h
- include/msg_port.h
- include/nav_token.h
- include/page_load.h
- include/popup_link.h
- include/scroll_req.h
- include/shm_slots.h
- include/smooth_scroll.h
- include/tab.h
- include/table_layout.h
- include/video_pick.h
- include/video_scan.h
- include/webext_store.h
- include/wl_guard.h
- src/block_flow.c
- src/blur_cache.c
- src/box_blur.c
- src/box_hit.c
- src/doc_title.c
- src/exact_key.c
- src/ext_host.c
- src/ext_msg.c
- src/find_text.c
- src/form.c
- src/frame_broker.c
- src/frame_clock.c
- src/frame_host.c
- src/group_index.c
- src/host_conf.c
- src/img_memo.c
- src/input_queue.c
- src/interp.c
- src/js_ext.c
- src/line_break.c
- src/mask_cache.c
- src/msg_port.c
- src/nav_token.c
- src/popup_link.c
- src/scroll_req.c
- src/smooth_scroll.c
- src/table_layout.c
- src/video_pick.c
- src/video_scan.c
- src/wl_guard.c
- tests/test_block_flow.c
- tests/test_blur_cache.c
- tests/test_box_blur.c
- tests/test_box_hit.c
- tests/test_doc_title.c
- tests/test_exact_key.c
- tests/test_ext_host.c
- tests/test_ext_msg.c
- tests/test_find_text.c
- tests/test_form.c
- tests/test_frame_broker.c
- tests/test_frame_clock.c
- tests/test_frame_host.c
- tests/test_group_index.c
- tests/test_host_conf.c
- tests/test_img_memo.c
- tests/test_input_queue.c
- tests/test_interp.c
- tests/test_js_wasm.c
- tests/test_line_break.c
- tests/test_mask_cache.c
- tests/test_msg_port.c
- tests/test_nav_token.c
- tests/test_page_load.c
- tests/test_popup_link.c
- tests/test_scroll_req.c
- tests/test_shm_slots.c
- tests/test_smooth_scroll.c
- tests/test_table_layout.c
- tests/test_video_pick.c
- tests/test_webext.c
- tests/test_wl_guard.c
