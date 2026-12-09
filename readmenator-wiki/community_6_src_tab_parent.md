# src: tab_parent

*Community 6 | 35 files | cohesion 0.60*

## Definition

This community groups 35 file(s) rooted at `src` with dominant language c (cohesion 0.60). Central symbols: `A`, `ANY`, `CREATE`, `DELETE`, `FB_MAX_FILE_BYTES`, `FREEDOM_GL_WIRE_H`, `FREEDOM_GPU_PROC_H`, `FREEDOM_HOSTBLOCK_H`. Core file: `src/tab_parent.c` (73 symbols). Documented purpose: fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). Oracle: a stream glw_check.

## Files

### `src` (13 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/gl_wire.c` | c | utility | 22 | no |
| `src/gpu_exec.c` | c | utility | 28 | no |
| `src/gpu_proc.c` | c | utility | 14 | no |
| `src/host_conf.c` | c | utility | 9 | no |
| `src/hostblock.c` | c | utility | 19 | no |
| `src/media_decoder.c` | c | utility | 22 | no |

### `tests` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_gl_wire.c` | c | testing | 8 | yes |
| `tests/test_gpu_proc.c` | c | testing | 11 | yes |
| `tests/test_host_conf.c` | c | testing | 8 | no |
| `tests/test_hostblock.c` | c | testing | 24 | no |
| `tests/test_media_decoder.c` | c | testing | 6 | no |
| `tests/test_media_frames.c` | c | testing | 14 | yes |

### `include` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/gl_wire.h` | h | utility | 34 | no |
| `include/gpu_proc.h` | h | utility | 12 | no |
| `include/host_conf.h` | h | utility | 9 | no |
| `include/hostblock.h` | h | utility | 10 | no |
| `include/media_decoder.h` | h | utility | 12 | no |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_gl_wire.c` | c | utility | 2 | yes |
| `fuzz/fuzz_gpu_exec.c` | c | utility | 5 | yes |
| `fuzz/fuzz_media_frames.c` | c | utility | 5 | no |

*... and 15 more files in this community.*


## Key Symbols

- `byte` (function, `fuzz/fuzz_gl_wire.c:3`) `* input byte for byte (nothing the decoder accepted is lost or invented);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_gl_wire.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `add` (function, `fuzz/fuzz_gpu_exec.c:17`) `static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t`
- `write_seed` (function, `fuzz/fuzz_gpu_exec.c:22`) `static void write_seed(const char *dir)`
- `A` (macro, `fuzz/fuzz_gpu_exec.c:36`) `#define A(...)`
- `LLVMFuzzerInitialize` (function, `fuzz/fuzz_gpu_exec.c:66`) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_gpu_exec.c:75`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `src` (struct, `fuzz/fuzz_media_frames.c:12`)
- `rd` (function, `fuzz/fuzz_media_frames.c:13`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:20`)
- `wr` (function, `fuzz/fuzz_media_frames.c:21`) `static int wr(void *c, void *buf, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:34`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_GL_WIRE_H` (macro, `include/gl_wire.h:2`) `#define FREEDOM_GL_WIRE_H`
- `GLW_MAX_STREAM` (macro, `include/gl_wire.h:19`) `#define GLW_MAX_STREAM`
- `GLW_MAX_ARGS` (macro, `include/gl_wire.h:20`) `#define GLW_MAX_ARGS`
- `GLW_MAX_OBJECTS` (macro, `include/gl_wire.h:21`) `#define GLW_MAX_OBJECTS`
- `GLW_MAX_DIM` (macro, `include/gl_wire.h:22`) `#define GLW_MAX_DIM`
- `GLW_MAX_SHADER` (macro, `include/gl_wire.h:23`) `#define GLW_MAX_SHADER`
- `GLW_MAX_NAME` (macro, `include/gl_wire.h:24`) `#define GLW_MAX_NAME`
- `GLW_MAX_BUFFER` (macro, `include/gl_wire.h:25`) `#define GLW_MAX_BUFFER`
- `GLW_MAX_ATTRIBS` (macro, `include/gl_wire.h:26`) `#define GLW_MAX_ATTRIBS`
- `GLW_MAX_UNITS` (macro, `include/gl_wire.h:27`) `#define GLW_MAX_UNITS`
- `GLW_MAX_UNIFORM` (macro, `include/gl_wire.h:28`) `#define GLW_MAX_UNIFORM`
- `GLW_MAX_DRAW` (macro, `include/gl_wire.h:29`) `#define GLW_MAX_DRAW`
- `GLW_MAX_REPLY` (macro, `include/gl_wire.h:30`) `#define GLW_MAX_REPLY`
- `glw_status` (enum, `include/gl_wire.h:32`)
- `glw_op` (enum, `include/gl_wire.h:44`)
- `glw_ukind` (enum, `include/gl_wire.h:125`) - GLW_GET_SHADER_INFO_LOG,      /* shader -> blob GLW_GET_PROGRAM_PARAM,        /* program, pname GLW_
- `op` (type_alias, `include/gl_wire.h:132`) `typedef struct glw_cmd { uint16_t op;`
- `glw_cmd` (struct, `include/gl_wire.h:133`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 40
- Cross-boundary resolved imports (EXTRACTED): 27

## Connections

- [EXTRACTED] depends_on community 0 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/hostblock.h.

## Risks

- [layer strict] `tests/test_renderer.c` (testing) -> `include/renderer.h` (presentation)

## Open Questions

- Why do 27 file(s) lack file-level docs (e.g. `fuzz/fuzz_media_frames.c`)? What purpose do they serve?
- What would break if the most connected file in src: tab_parent changed?
- Should src: tab_parent be split, given cohesion 0.60?

## Sources

- `fuzz/fuzz_gl_wire.c`
- `fuzz/fuzz_gpu_exec.c`
- `fuzz/fuzz_media_frames.c`
- `include/gl_wire.h`
- `include/gpu_proc.h`
- `include/host_conf.h`
- `include/hostblock.h`
- `include/media_decoder.h`
- `include/media_frames.h`
- `include/os_sandbox.h`
- `include/renderer.h`
- `include/util.h`
- `src/gl_wire.c`
- `src/gpu_exec.c`
- `src/gpu_proc.c`
- `src/host_conf.c`
- `src/hostblock.c`
- `src/media_decoder.c`
- `src/media_frames.c`
- `src/media_frames_run.c`
- *... and 15 more*
