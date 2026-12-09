# src: tab_parent

src: tab_parent groups 35 files (c, h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> fuzz
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 3 files (c) around byte, LLVMFuzzerTestOneInput, add, write_seed, A. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

## include (7.2)

include groups 9 files (h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. glw_reply: or GLW_ERR_SIZE on allocation failure.

## src (7.3)

src groups 13 files (c) around blob_kind, op_def, any_of, ANY, in_set. blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id...

## tests (7.4)

tests groups 10 files (c, h) around sbuf, put, hdr, test_roundtrip_triangle, test_rejects_hostile_records. test_gl_wire -- CMocka suite for the WebGL command stream codec (spec/webgl.md).

**Files**:

- fuzz/fuzz_gl_wire.c
- fuzz/fuzz_gpu_exec.c
- fuzz/fuzz_media_frames.c
- include/gl_wire.h
- include/gpu_proc.h
- include/host_conf.h
- include/hostblock.h
- include/media_decoder.h
- include/media_frames.h
- include/os_sandbox.h
- include/renderer.h
- include/util.h
- src/gl_wire.c
- src/gpu_exec.c
- src/gpu_proc.c
- src/host_conf.c
- src/hostblock.c
- src/media_decoder.c
- src/media_frames.c
- src/media_frames_run.c
- src/os_sandbox.c
- src/renderer.c
- src/tab.c
- src/tab_child.c
- src/tab_parent.c
- tests/test_gl_wire.c
- tests/test_gpu_proc.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_os_sandbox.c
- tests/test_renderer.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
