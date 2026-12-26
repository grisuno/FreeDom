# src: wa_nodes

src: wa_nodes groups 10 files (c, h) around FREEDOM_WEB_AUDIO_INTERNAL_H, Q, ch, wa_buf, silent. wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "depends on" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
```

## fuzz (16.1)

fuzz groups 1 files (c) around in, u8, number, at, run.

## include (16.2)

include groups 2 files (h) around FREEDOM_WA_DSP_H, WAD_PI, wad_sin, wad_cos, wad_atan2. wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary...

## src (16.3)

src groups 6 files (c, h) around FREEDOM_WEB_AUDIO_INTERNAL_H, Q, ch, wa_buf, silent. cost: for (int i = 0; i < 2; ++i) { free(v->s[i].h); free(v->s[i].x)...

## tests (16.4)

tests groups 1 files (c) around WANT_HASH, R, NEAR, render, test_elementary_functions. web_audio: the pure engine (spec/web_audio.md).

**Files**:

- fuzz/fuzz_web_audio.c
- include/wa_dsp.h
- include/web_audio.h
- src/wa_conv.c
- src/wa_dsp.c
- src/wa_nodes.c
- src/wa_param.c
- src/web_audio.c
- src/web_audio_internal.h
- tests/test_web_audio.c
