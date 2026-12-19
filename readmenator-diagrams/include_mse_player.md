# include: mse_player

include: mse_player groups 13 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (15.1)

fuzz groups 2 files (c) around QUOTA, LLVMFuzzerTestOneInput, io, rd, wr.

## include (15.2)

include groups 5 files (h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

## src (15.3)

src groups 5 files (c) around _GNU_SOURCE, AUS_PLAYERS, AUS_RETRY_MS, aus_init, aus_stop. exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST...

## tests (15.4)

tests groups 1 files (c) around d, bw, u32, zeros, open_b. spec/mse.md: the three pure modules of Media Source Extensions -- container cutter...

**Files**:

- fuzz/fuzz_fmp4.c
- fuzz/fuzz_mse_wire.c
- include/audio_sink.h
- include/fmp4.h
- include/mse_player.h
- include/mse_store.h
- include/mse_wire.h
- src/audio_sink.c
- src/fmp4.c
- src/mse_player.c
- src/mse_store.c
- src/mse_wire.c
- tests/test_mse.c
