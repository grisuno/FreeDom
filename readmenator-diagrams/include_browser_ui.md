# include: browser_ui

include: browser_ui groups 84 files (c, h) around FREEDOM_TAB_H, tab_status, tab, replace, tab_hist_op. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> gui
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> gui
    src -- "depends on" --> include
    tests -- "calls into" --> gui
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (1.1)

fuzz groups 14 files (c) around ref_line, LLVMFuzzerTestOneInput, MAXR, valid_in, LLVMFuzzerTestOneInput. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

## gui (1.2)

gui groups 1 files (c) around _GNU_SOURCE, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. ui_input_state: Live editable state for one form text control, aliasing a block of the...

## include (1.3)

include groups 25 files (h) around FREEDOM_TAB_H, tab_status, tab, replace, tab_hist_op. block_flow (bf_) -- vertical margin collapsing for block-level boxes.

## src (1.4)

src groups 21 files (c) around finite_or_zero, bf_collapse_n, bf_collapse, bf_margins_adjoin, bb_box_sizes. block_flow (bf_) -- vertical margin collapsing.

## tests (1.5)

tests groups 23 files (c) around dbl_eq, test_two_positive_collapse_to_max, test_two_negative_take_the_most_negative, test_non_finite_is_absent, test_collapse_n_matches_binary. test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never...

**Files**:

- fuzz/fuzz_box_blur.c
- fuzz/fuzz_box_hit.c
- fuzz/fuzz_doc_title.c
- fuzz/fuzz_exact_key.c
- fuzz/fuzz_find_text.c
- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_group_index.c
- fuzz/fuzz_img_memo.c
- fuzz/fuzz_input_queue.c
- fuzz/fuzz_mask_cache.c
- fuzz/fuzz_nav_token.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_scroll_req.c
- fuzz/fuzz_smooth_scroll.c
- gui/browser_ui.c
- include/block_flow.h
- include/box_blur.h
- include/box_hit.h
- include/doc_title.h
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
- include/nav_token.h
- include/page_load.h
- include/popup_link.h
- include/scroll_req.h
- include/shm_slots.h
- include/smooth_scroll.h
- include/tab.h
- include/textfield.h
- include/wl_guard.h
- src/block_flow.c
- src/box_blur.c
- src/box_hit.c
- src/doc_title.c
- src/exact_key.c
- src/find_text.c
- src/form.c
- src/frame_broker.c
- src/frame_clock.c
- src/frame_host.c
- src/group_index.c
- src/img_memo.c
- src/input_queue.c
- src/interp.c
- src/mask_cache.c
- src/nav_token.c
- src/popup_link.c
- src/scroll_req.c
- src/smooth_scroll.c
- src/textfield.c
- src/wl_guard.c
- tests/test_block_flow.c
- tests/test_box_blur.c
- tests/test_box_hit.c
- tests/test_doc_title.c
- tests/test_exact_key.c
- tests/test_find_text.c
- tests/test_form.c
- tests/test_frame_broker.c
- tests/test_frame_clock.c
- tests/test_group_index.c
- tests/test_img_memo.c
- tests/test_input_queue.c
- tests/test_interp.c
- tests/test_js_wasm.c
- tests/test_mask_cache.c
- tests/test_nav_token.c
- tests/test_page_load.c
- tests/test_popup_link.c
- tests/test_scroll_req.c
- tests/test_shm_slots.c
- tests/test_smooth_scroll.c
- tests/test_textfield.c
- tests/test_wl_guard.c
