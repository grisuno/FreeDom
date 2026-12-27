# include: tab

include: tab groups 125 files (c, h) around FREEDOM_BUI_WINDOW_H, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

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
    src -- "depends on" --> include
    tests -- "calls into" --> fuzz
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (2.1)

fuzz groups 20 files (c) around LLVMFuzzerTestOneInput, ref_line, LLVMFuzzerTestOneInput, MAXR, valid_in. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

## gui (2.2)

gui groups 1 files (h) around FREEDOM_BUI_WINDOW_H, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. field_box: Live editable state for one form text control, aliasing a block of the...

## include (2.3)

include groups 36 files (h) around FREEDOM_TAB_H, tab_status, tab, replace, tab_hist_op. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

## src (2.4)

src groups 30 files (c) around _GNU_SOURCE, AUS_PLAYERS, AUS_RETRY_MS, aus_init, aus_stop. exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST...

## tests (2.5)

tests groups 38 files (c, h) around dbl_eq, test_two_positive_collapse_to_max, test_two_negative_take_the_most_negative, test_non_finite_is_absent, test_collapse_n_matches_binary. test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never...

**Files**:

- fuzz/fuzz_blur_cache.c
- fuzz/fuzz_box_blur.c
- fuzz/fuzz_box_hit.c
- fuzz/fuzz_download.c
- fuzz/fuzz_exact_key.c
- fuzz/fuzz_ext_msg.c
- fuzz/fuzz_find_text.c
- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_group_index.c
- fuzz/fuzz_img_memo.c
- fuzz/fuzz_input_queue.c
- fuzz/fuzz_line_break.c
- fuzz/fuzz_mask_cache.c
- fuzz/fuzz_media_frames.c
- fuzz/fuzz_msg_port.c
- fuzz/fuzz_nav_token.c
- fuzz/fuzz_pdf_export.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_scroll_req.c
- fuzz/fuzz_smooth_scroll.c
- gui/bui_window.h
- include/audio_sink.h
- include/block_flow.h
- include/blur_cache.h
- include/box_blur.h
- include/box_hit.h
- include/download.h
- include/exact_key.h
- include/ext_host.h
- include/ext_msg.h
- include/find_text.h
- include/frame_broker.h
- include/frame_clock.h
- include/frame_host.h
- include/group_index.h
- include/host_conf.h
- include/image_loader.h
- include/img_memo.h
- include/input_queue.h
- include/js_ext.h
- include/line_break.h
- include/mask_cache.h
- include/media_decoder.h
- include/media_frames.h
- include/media_pcm.h
- include/mse_player.h
- include/msg_port.h
- include/nav_token.h
- include/page_load.h
- include/pdf_export.h
- include/popup_link.h
- include/scroll_req.h
- include/shm_slots.h
- include/smooth_scroll.h
- include/tab.h
- include/webext_store.h
- include/wl_guard.h
- src/audio_sink.c
- src/block_flow.c
- src/blur_cache.c
- src/box_blur.c
- src/box_hit.c
- src/download.c
- src/exact_key.c
- src/ext_host.c
- src/ext_msg.c
- src/find_text.c
- src/frame_broker.c
- src/frame_clock.c
- src/group_index.c
- src/host_conf.c
- src/img_memo.c
- src/input_queue.c
- src/js_ext.c
- src/line_break.c
- src/mask_cache.c
- src/media_frames.c
- src/media_frames_run.c
- src/media_pcm.c
- src/mse_player.c
- src/msg_port.c
- src/nav_token.c
- src/pdf_export.c
- src/popup_link.c
- src/scroll_req.c
- src/smooth_scroll.c
- src/wl_guard.c
- tests/test_block_flow.c
- tests/test_blur_cache.c
- tests/test_box_blur.c
- tests/test_box_hit.c
- tests/test_download.c
- tests/test_exact_key.c
- tests/test_ext_host.c
- tests/test_ext_msg.c
- tests/test_find_text.c
- tests/test_frame_broker.c
- tests/test_frame_clock.c
- tests/test_frame_host.c
- tests/test_group_index.c
- tests/test_host_conf.c
- tests/test_img_memo.c
- tests/test_input_queue.c
- tests/test_js_blob.c
- tests/test_js_members.c
- tests/test_js_navigation.c
- tests/test_js_wasm.c
- tests/test_js_web.c
- tests/test_line_break.c
- tests/test_mask_cache.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_msg_port.c
- tests/test_nav_token.c
- tests/test_page_load.c
- tests/test_pdf_export.c
- tests/test_popup_link.c
- tests/test_scroll_req.c
- tests/test_shm_slots.c
- tests/test_smooth_scroll.c
- tests/test_tab.c
- tests/test_webext.c
- tests/test_wl_guard.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
