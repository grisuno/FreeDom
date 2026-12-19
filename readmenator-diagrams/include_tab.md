# include: tab

include: tab groups 104 files (c, h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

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

## fuzz (2.1)

fuzz groups 19 files (c) around ref_line, LLVMFuzzerTestOneInput, MAXR, valid_in, LLVMFuzzerTestOneInput. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

## gui (2.2)

gui groups 1 files (h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. ui_input_state: Live editable state for one form text control, aliasing a block of the...

## include (2.3)

include groups 30 files (h) around FREEDOM_TAB_H, tab_status, tab, replace, tab_hist_op. block_flow (bf_) -- vertical margin collapsing for block-level boxes.

## src (2.4)

src groups 25 files (c) around finite_or_zero, bf_collapse_n, bf_collapse, bf_margins_adjoin, bb_box_sizes. block_flow (bf_) -- vertical margin collapsing.

## tests (2.5)

tests groups 29 files (c) around dbl_eq, test_two_positive_collapse_to_max, test_two_negative_take_the_most_negative, test_non_finite_is_absent, test_collapse_n_matches_binary. test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never...

**Files**:

- fuzz/fuzz_box_blur.c
- fuzz/fuzz_box_hit.c
- fuzz/fuzz_doc_title.c
- fuzz/fuzz_download.c
- fuzz/fuzz_exact_key.c
- fuzz/fuzz_find_text.c
- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_group_index.c
- fuzz/fuzz_img_memo.c
- fuzz/fuzz_input_queue.c
- fuzz/fuzz_mask_cache.c
- fuzz/fuzz_msg_port.c
- fuzz/fuzz_nav_token.c
- fuzz/fuzz_pdf_export.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_scroll_req.c
- fuzz/fuzz_smooth_scroll.c
- fuzz/fuzz_table_layout.c
- fuzz/fuzz_tls_impersonate.c
- gui/bui_window.h
- include/block_flow.h
- include/box_blur.h
- include/box_hit.h
- include/doc_title.h
- include/download.h
- include/exact_key.h
- include/find_text.h
- include/form.h
- include/frame_broker.h
- include/frame_clock.h
- include/frame_host.h
- include/group_index.h
- include/image_loader.h
- include/img_memo.h
- include/input_queue.h
- include/interp.h
- include/mask_cache.h
- include/msg_port.h
- include/nav_token.h
- include/net_realm.h
- include/page_load.h
- include/pdf_export.h
- include/popup_link.h
- include/scroll_req.h
- include/shm_slots.h
- include/smooth_scroll.h
- include/tab.h
- include/table_layout.h
- include/tls_impersonate.h
- include/wl_guard.h
- src/block_flow.c
- src/box_blur.c
- src/box_hit.c
- src/doc_title.c
- src/download.c
- src/exact_key.c
- src/find_text.c
- src/form.c
- src/frame_broker.c
- src/frame_clock.c
- src/group_index.c
- src/img_memo.c
- src/input_queue.c
- src/interp.c
- src/mask_cache.c
- src/msg_port.c
- src/nav_token.c
- src/net_realm.c
- src/pdf_export.c
- src/popup_link.c
- src/scroll_req.c
- src/smooth_scroll.c
- src/table_layout.c
- src/tls_impersonate.c
- src/wl_guard.c
- tests/test_block_flow.c
- tests/test_box_blur.c
- tests/test_box_hit.c
- tests/test_doc_title.c
- tests/test_download.c
- tests/test_exact_key.c
- tests/test_find_text.c
- tests/test_form.c
- tests/test_frame_broker.c
- tests/test_frame_clock.c
- tests/test_frame_host.c
- tests/test_group_index.c
- tests/test_img_memo.c
- tests/test_input_queue.c
- tests/test_interp.c
- tests/test_js_wasm.c
- tests/test_mask_cache.c
- tests/test_msg_port.c
- tests/test_nav_token.c
- tests/test_net_realm.c
- tests/test_page_load.c
- tests/test_pdf_export.c
- tests/test_popup_link.c
- tests/test_scroll_req.c
- tests/test_shm_slots.c
- tests/test_smooth_scroll.c
- tests/test_table_layout.c
- tests/test_tls_impersonate.c
- tests/test_wl_guard.c
