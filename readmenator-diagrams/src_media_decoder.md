# src: media_decoder

src: media_decoder groups 14 files (c, h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse.

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    src -- "calls into" --> fuzz
    src -- "depends on" --> include
    tests -- "calls into" --> include
```

## fuzz (10.1)

fuzz groups 2 files (c) around src, rd, sink, wr, LLVMFuzzerTestOneInput. fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse.

## include (10.2)

include groups 3 files (h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames...

## src (10.3)

src groups 4 files (c) around open, _POSIX_C_SOURCE, mem_src, mem_read, mem_seek. mem_pb_free: Frees what mem_open attached to a context (the copy and the AVIO); the...

## tests (10.4)

tests groups 5 files (c, h) around _POSIX_C_SOURCE, on_top_msg, stub_fetch, btn_fetch, uid_src. on_top_msg: static const char FRAME_PAGE[] = "<html><body><script>"...

**Files**:

- fuzz/fuzz_media_frames.c
- fuzz/fuzz_msg_port.c
- include/media_decoder.h
- include/media_frames.h
- include/msg_port.h
- src/media_decoder.c
- src/media_frames.c
- src/media_frames_run.c
- src/msg_port.c
- tests/test_frame_host.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_msg_port.c
- tests/tiny_mp4.h
