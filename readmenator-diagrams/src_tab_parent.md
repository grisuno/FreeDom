# src: tab_parent

src: tab_parent groups 33 files (c, h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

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

## fuzz (6.1)

fuzz groups 3 files (c) around byte, LLVMFuzzerTestOneInput, add, write_seed, A. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

## include (6.2)

include groups 7 files (h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. glw_reply: or GLW_ERR_SIZE on allocation failure.

## src (6.3)

src groups 14 files (c, h) around FREEDOM_JS_WEBGL_CONSTS_H, blob_kind, op_def, any_of, ANY. blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id...

## tests (6.4)

tests groups 9 files (c, h) around sbuf, put, hdr, test_roundtrip_triangle, test_rejects_hostile_records. test_gl_wire -- CMocka suite for the WebGL command stream codec (spec/webgl.md).

**Files**:

- fuzz/fuzz_gl_wire.c
- fuzz/fuzz_gpu_exec.c
- fuzz/fuzz_media_convert.c
- include/gl_wire.h
- include/gpu_proc.h
- include/js_webgl.h
- include/media_convert.h
- include/media_decoder.h
- include/os_sandbox.h
- include/renderer.h
- src/gl_wire.c
- src/gpu_exec.c
- src/gpu_proc.c
- src/js_webgl.c
- src/js_webgl_consts.h
- src/media_convert.c
- src/media_decoder.c
- src/media_frames_run.c
- src/os_sandbox.c
- src/renderer.c
- src/tab.c
- src/tab_child.c
- src/tab_child_js.c
- src/tab_parent.c
- tests/test_gl_wire.c
- tests/test_gpu_proc.c
- tests/test_media_convert.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_os_sandbox.c
- tests/test_renderer.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
