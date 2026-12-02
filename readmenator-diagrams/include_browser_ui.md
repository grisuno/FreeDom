# include: browser_ui

include: browser_ui groups 77 files (c, h) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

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
    include -- "calls into" --> gui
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

include groups 21 files (h) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. block_flow (bf_) -- vertical margin collapsing for block-level boxes.

## src (1.4)

src groups 20 files (c) around finite_or_zero, bf_collapse_n, bf_collapse, bf_margins_adjoin, bb_box_sizes. block_flow (bf_) -- vertical margin collapsing.

## tests (1.5)

tests groups 21 files (c) around dbl_eq, test_two_positive_collapse_to_max, test_two_negative_take_the_most_negative, test_non_finite_is_absent, test_collapse_n_matches_binary. test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never...

**Files**:

- fuzz/fuzz_box_blur.c
- fuzz/fuzz_box_hit.c
- fuzz/fuzz_data_url.c
- fuzz/fuzz_doc_title.c
- fuzz/fuzz_exact_key.c
- fuzz/fuzz_find_text.c
- fuzz/fuzz_group_index.c
- fuzz/fuzz_img_memo.c
- fuzz/fuzz_mask_cache.c
- fuzz/fuzz_nav_token.c
- fuzz/fuzz_smooth_scroll.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- gui/browser_ui.c
- include/block_flow.h
- include/box_blur.h
- include/box_hit.h
- include/data_url.h
- include/doc_title.h
- include/exact_key.h
- include/find_text.h
- include/form.h
- include/frame_clock.h
- include/group_index.h
- include/img_memo.h
- include/interp.h
- include/mask_cache.h
- include/nav_token.h
- include/shm_slots.h
- include/smooth_scroll.h
- include/text_shape.h
- include/textfield.h
- include/webfont.h
- include/webfont_load.h
- include/wl_guard.h
- src/block_flow.c
- src/box_blur.c
- src/box_hit.c
- src/data_url.c
- src/doc_title.c
- src/exact_key.c
- src/find_text.c
- src/form.c
- src/frame_clock.c
- src/group_index.c
- src/img_memo.c
- src/interp.c
- src/mask_cache.c
- src/nav_token.c
- src/smooth_scroll.c
- src/text_shape.c
- src/textfield.c
- src/webfont.c
- src/webfont_load.c
- src/wl_guard.c
- tests/test_block_flow.c
- tests/test_box_blur.c
- tests/test_box_hit.c
- tests/test_data_url.c
- tests/test_doc_title.c
- tests/test_exact_key.c
- tests/test_find_text.c
- tests/test_form.c
- tests/test_frame_clock.c
- tests/test_group_index.c
- tests/test_img_memo.c
- tests/test_interp.c
- tests/test_mask_cache.c
- tests/test_nav_token.c
- tests/test_shm_slots.c
- tests/test_smooth_scroll.c
- tests/test_text_shape.c
- tests/test_textfield.c
- tests/test_webfont.c
- tests/test_webfont_load.c
- tests/test_wl_guard.c
