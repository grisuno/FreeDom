# src: tab_parent

*Community 10 | 28 files | cohesion 0.67*

## Definition

This community groups 28 file(s) rooted at `src` with dominant language c (cohesion 0.67). Central symbols: `A`, `ANY`, `CANARY`, `CREATE`, `DELETE`, `EXT_USER_KEY`, `FG_MAX_FILES`, `FG_MAX_PIECE`. Core file: `src/tab_parent.c` (89 symbols). Documented purpose: fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). Oracle: a stream glw_check.

## Files

### `src` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/gl_wire.c` | c | utility | 24 | no |
| `src/gpu_exec.c` | c | utility | 47 | no |
| `src/gpu_proc.c` | c | utility | 14 | no |
| `src/js_webgl.c` | c | utility | 11 | no |
| `src/js_webgl_consts.h` | h | utility | 1 | yes |
| `src/media_convert.c` | c | utility | 11 | yes |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/file_grant.h` | h | utility | 11 | no |
| `include/gl_wire.h` | h | utility | 42 | no |
| `include/gpu_proc.h` | h | utility | 12 | no |
| `include/js_webgl.h` | h | utility | 1 | no |
| `include/media_convert.h` | h | utility | 8 | no |
| `include/os_sandbox.h` | h | utility | 17 | no |

### `tests` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_file_grant.c` | c | testing | 9 | yes |
| `tests/test_gl_wire.c` | c | testing | 11 | yes |
| `tests/test_gpu_proc.c` | c | testing | 13 | yes |
| `tests/test_media_convert.c` | c | testing | 12 | yes |
| `tests/test_os_sandbox.c` | c | testing | 26 | no |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_gl_wire.c` | c | utility | 2 | yes |
| `fuzz/fuzz_gpu_exec.c` | c | utility | 5 | yes |
| `fuzz/fuzz_media_convert.c` | c | utility | 3 | yes |

*... and 8 more files in this community.*


## Key Symbols

- `byte` (function, `fuzz/fuzz_gl_wire.c:3`) `* input byte for byte (nothing the decoder accepted is lost or invented);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_gl_wire.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `add` (function, `fuzz/fuzz_gpu_exec.c:17`) `static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t`
- `write_seed` (function, `fuzz/fuzz_gpu_exec.c:22`) `static void write_seed(const char *dir, int feedback)`
- `A` (macro, `fuzz/fuzz_gpu_exec.c:36`) `#define A(...)`
- `LLVMFuzzerInitialize` (function, `fuzz/fuzz_gpu_exec.c:86`) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_gpu_exec.c:95`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FMZ_CANARY` (macro, `fuzz/fuzz_media_convert.c:10`) `#define FMZ_CANARY`
- `FMZ_MAX` (macro, `fuzz/fuzz_media_convert.c:11`) `#define FMZ_MAX`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_convert.c:16`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_FILE_GRANT_H` (macro, `include/file_grant.h:2`) `#define FREEDOM_FILE_GRANT_H`
- `FG_SCHEME` (macro, `include/file_grant.h:16`) `#define FG_SCHEME`
- `FG_TOKEN_HEX` (macro, `include/file_grant.h:17`) `#define FG_TOKEN_HEX`
- `FG_MAX_FILES` (macro, `include/file_grant.h:18`) `#define FG_MAX_FILES`
- `FG_MAX_PIECE` (macro, `include/file_grant.h:19`) `#define FG_MAX_PIECE`
- `fg_set` (type_alias, `include/file_grant.h:20`) `typedef struct fg_set fg_set;` - file_grant (fg_) -- the files the user handed to ONE page (spec/js_blob.md). Trusted side: the page'
- `fg_new` (function, `include/file_grant.h:23`) `fg_set *fg_new(void);`
- `fg_free` (function, `include/file_grant.h:24`) `void fg_free(fg_set *s);`
- `fg_clear` (function, `include/file_grant.h:26`) `void fg_clear(fg_set *s);` - #include <stddef.h> #define FG_SCHEME     "freedom-file:" #define FG_TOKEN_HEX  32u
- `out` (function, `include/file_grant.h:29`) `* at out (NUL-terminated). Returns its length, 0 when it was not granted. */ siz`
- `fg_read` (function, `include/file_grant.h:34`) `int fg_read(fg_set *s, const char *url, char **out, size_t *len);` - "freedom-file:TOKEN/OFFSET/LENGTH" -> exactly LENGTH bytes in *out (owned). 0, or -1: not a request,
- `FREEDOM_GL_WIRE_H` (macro, `include/gl_wire.h:2`) `#define FREEDOM_GL_WIRE_H`
- `GLW_MAX_STREAM` (macro, `include/gl_wire.h:19`) `#define GLW_MAX_STREAM`
- `GLW_MAX_ARGS` (macro, `include/gl_wire.h:20`) `#define GLW_MAX_ARGS`
- `GLW_MAX_OBJECTS` (macro, `include/gl_wire.h:21`) `#define GLW_MAX_OBJECTS`
- `GLW_MAX_DIM` (macro, `include/gl_wire.h:22`) `#define GLW_MAX_DIM`
- `GLW_MAX_SHADER` (macro, `include/gl_wire.h:23`) `#define GLW_MAX_SHADER`
- `GLW_MAX_NAME` (macro, `include/gl_wire.h:24`) `#define GLW_MAX_NAME`
- `GLW_MAX_BUFFER` (macro, `include/gl_wire.h:25`) `#define GLW_MAX_BUFFER`
- `GLW_MAX_ATTRIBS` (macro, `include/gl_wire.h:26`) `#define GLW_MAX_ATTRIBS`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 32
- Cross-boundary resolved imports (EXTRACTED): 16

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- [layer strict] `tests/test_renderer.c` (testing) -> `include/renderer.h` (presentation)

## Open Questions

- Why do 19 file(s) lack file-level docs (e.g. `include/file_grant.h`)? What purpose do they serve?
- What would break if the most connected file in src: tab_parent changed?
- Should src: tab_parent be split, given cohesion 0.67?

## Sources

- `fuzz/fuzz_gl_wire.c`
- `fuzz/fuzz_gpu_exec.c`
- `fuzz/fuzz_media_convert.c`
- `include/file_grant.h`
- `include/gl_wire.h`
- `include/gpu_proc.h`
- `include/js_webgl.h`
- `include/media_convert.h`
- `include/os_sandbox.h`
- `include/renderer.h`
- `src/gl_wire.c`
- `src/gpu_exec.c`
- `src/gpu_proc.c`
- `src/js_webgl.c`
- `src/js_webgl_consts.h`
- `src/media_convert.c`
- `src/media_decoder.c`
- `src/os_sandbox.c`
- `src/renderer.c`
- `src/tab.c`
- *... and 8 more*
