# include: media_probe

include: media_probe groups 6 files (c, h) around FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES, MPR_MAX_DIM, MPR_MAX_DURATION_S. mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "depends on" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "depends on" --> include
    tests -- "calls into" --> src
```

## fuzz (20.1)

fuzz groups 1 files (c) around LLVMFuzzerTestOneInput.

## include (20.2)

include groups 2 files (h) around FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES, MPR_MAX_DIM, MPR_MAX_DURATION_S. mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be...

## src (20.3)

src groups 2 files (c) around be32, be64, boxes, walk, set_duration. mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk...

## tests (20.4)

tests groups 1 files (c) around put32, box, make_mp4, test_mp4_v0_and_v1, test_mp4_hostile_sizes. make_mp4: #include <cmocka.h> #include "media_probe.h" static size_t put32(uint8_t *p...

**Files**:

- fuzz/fuzz_media_probe.c
- include/media_probe.h
- include/media_probe_audio.h
- src/media_probe.c
- src/media_probe_audio.c
- tests/test_media_probe.c
