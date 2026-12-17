# include: mse_player

include: mse_player groups 28 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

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
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (9.1)

fuzz groups 5 files (c) around fz_out, fz_emit, fz_resolve, LLVMFuzzerTestOneInput, QUOTA. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

## include (9.2)

include groups 8 files (h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

## src (9.3)

src groups 8 files (c) around _GNU_SOURCE, AUS_PLAYERS, AUS_RETRY_MS, aus_init, aus_stop. exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST...

## tests (9.4)

tests groups 7 files (c, h) around scan, test_plain_url, test_url_forms, test_lobsters_media, assert_string_equal. test_css_import -- @import prelude reader (spec/css_import.md).

**Files**:

- fuzz/fuzz_css_import.c
- fuzz/fuzz_fmp4.c
- fuzz/fuzz_html_parse.c
- fuzz/fuzz_media_frames.c
- fuzz/fuzz_mse_wire.c
- include/audio_sink.h
- include/css_import.h
- include/fmp4.h
- include/media_decoder.h
- include/media_frames.h
- include/mse_player.h
- include/mse_store.h
- include/mse_wire.h
- src/audio_sink.c
- src/css_import.c
- src/fmp4.c
- src/media_frames.c
- src/media_frames_run.c
- src/mse_player.c
- src/mse_store.c
- src/mse_wire.c
- tests/test_css_import.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_mse.c
- tests/test_tab.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
