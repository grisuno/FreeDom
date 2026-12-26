# include: mp4_remux

include: mp4_remux groups 14 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO.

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

fuzz groups 3 files (c) around QUOTA, LLVMFuzzerTestOneInput, io, rd, wr.

## include (15.2)

include groups 4 files (h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. default_dur: fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into...

## src (15.3)

src groups 4 files (c) around US_PER_S, TRUN_DATA_OFFSET, TRUN_FIRST_FLAGS, TRUN_DURATION, TRUN_SIZE. span: } if (is(&b, "tkhd")) tkhd(t, &b, w, h); else if (is(&b, "mdhd")) mdhd(t, &b)...

## tests (15.4)

tests groups 3 files (c, h) around CLIP_MP4_H, box_offset, walk, test_tracks, test_starts_at_zero. 3 s, 64x48 at 10 fps, H.264 with B frames (key every 10) + AAC mono 22050 Hz: ffmpeg...

**Files**:

- fuzz/fuzz_fmp4.c
- fuzz/fuzz_mp4_remux.c
- fuzz/fuzz_mse_wire.c
- include/fmp4.h
- include/mp4_remux.h
- include/mse_store.h
- include/mse_wire.h
- src/fmp4.c
- src/mp4_remux.c
- src/mse_store.c
- src/mse_wire.c
- tests/clip_mp4.h
- tests/test_mp4_remux.c
- tests/test_mse.c
