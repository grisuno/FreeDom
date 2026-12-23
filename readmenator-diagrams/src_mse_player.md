# src: mse_player

src: mse_player groups 24 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. fuzz_media_convert -- one converter across frames of hostile geometry and pixel format

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (13.1)

fuzz groups 3 files (c) around QUOTA, LLVMFuzzerTestOneInput, FMZ_CANARY, FMZ_MAX, LLVMFuzzerTestOneInput. fuzz_media_convert -- one converter across frames of hostile geometry and pixel format

## include (13.2)

include groups 7 files (h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

## src (13.3)

src groups 8 files (c) around _GNU_SOURCE, AUS_PLAYERS, AUS_RETRY_MS, aus_init, aus_stop. exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST...

## tests (13.4)

tests groups 6 files (c, h) around CANARY, gray_frame, canary_buf, assert_canary, test_no_write_past_buffer. test_media_convert -- spec/media_convert.md.

**Files**:

- fuzz/fuzz_fmp4.c
- fuzz/fuzz_media_convert.c
- fuzz/fuzz_mse_wire.c
- include/audio_sink.h
- include/fmp4.h
- include/media_convert.h
- include/media_decoder.h
- include/mse_player.h
- include/mse_store.h
- include/mse_wire.h
- src/audio_sink.c
- src/fmp4.c
- src/media_convert.c
- src/media_decoder.c
- src/media_frames_run.c
- src/mse_player.c
- src/mse_store.c
- src/mse_wire.c
- tests/test_media_convert.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_mse.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
