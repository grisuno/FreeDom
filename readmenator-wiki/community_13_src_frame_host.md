# src: frame_host

*Community 13 | 22 files | cohesion 0.56*

## Definition

This community groups 22 file(s) rooted at `src` with dominant language c (cohesion 0.56). Central symbols: `FBK_MAX_DEPTH`, `FBK_MAX_FRAMES`, `FBK_MAX_MSG`, `FBK_MAX_SERIAL`, `FBK_NAME_MAX`, `FBK_ORIGIN_MAX`, `FBK_URL_MAX`, `FH_MAX_NAVS`. Core file: `src/frame_host.c` (63 symbols). Documented purpose: Fuzzer for link_preview (spec/link_preview.md): input = base NUL href. The status text.

## Files

### `src` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/frame_broker.c` | c | utility | 12 | no |
| `src/frame_host.c` | c | utility | 63 | no |
| `src/link_nav.c` | c | utility | 10 | no |
| `src/link_preview.c` | c | utility | 7 | yes |
| `src/popup_link.c` | c | utility | 8 | no |
| `src/video_pick.c` | c | utility | 3 | yes |

### `include` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/frame_broker.h` | h | utility | 22 | no |
| `include/link_nav.h` | h | utility | 11 | no |
| `include/link_preview.h` | h | utility | 6 | no |
| `include/popup_link.h` | h | utility | 16 | no |
| `include/video_pick.h` | h | utility | 5 | yes |

### `tests` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_frame_broker.c` | c | testing | 11 | yes |
| `tests/test_link_nav.c` | c | testing | 22 | no |
| `tests/test_link_preview.c` | c | testing | 13 | yes |
| `tests/test_popup_link.c` | c | testing | 8 | yes |
| `tests/test_video_pick.c` | c | testing | 10 | no |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_frame_broker.c` | c | utility | 0 | no |
| `fuzz/fuzz_link_preview.c` | c | utility | 1 | yes |
| `fuzz/fuzz_popup_link.c` | c | utility | 2 | yes |
| `fuzz/fuzz_url.c` | c | utility | 2 | no |

*... and 2 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_link_preview.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `mlink` (struct, `fuzz/fuzz_popup_link.c:10`)
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_popup_link.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `check_split` (function, `fuzz/fuzz_url.c:31`) `static void check_split(const char *url)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url.c:59`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_FRAME_BROKER_H` (macro, `include/frame_broker.h:2`) `#define FREEDOM_FRAME_BROKER_H`
- `FBK_MAX_FRAMES` (macro, `include/frame_broker.h:16`) `#define FBK_MAX_FRAMES`
- `FBK_MAX_DEPTH` (macro, `include/frame_broker.h:17`) `#define FBK_MAX_DEPTH`
- `FBK_MAX_MSG` (macro, `include/frame_broker.h:18`) `#define FBK_MAX_MSG`
- `FBK_ORIGIN_MAX` (macro, `include/frame_broker.h:19`) `#define FBK_ORIGIN_MAX`
- `FBK_URL_MAX` (macro, `include/frame_broker.h:20`) `#define FBK_URL_MAX`
- `FBK_NAME_MAX` (macro, `include/frame_broker.h:21`) `#define FBK_NAME_MAX`
- `FBK_MAX_SERIAL` (macro, `include/frame_broker.h:22`) `#define FBK_MAX_SERIAL`
- `fbk_rel` (enum, `include/frame_broker.h:24`)
- `fbk_verdict` (enum, `include/frame_broker.h:26`)
- `used` (type_alias, `include/frame_broker.h:32`) `typedef struct fbk_frame { int used;`
- `fbk_frame` (struct, `include/frame_broker.h:33`)
- `f` (type_alias, `include/frame_broker.h:40`) `typedef struct fbk_table { fbk_frame f[FBK_MAX_FRAMES];`
- `fbk_table` (struct, `include/frame_broker.h:41`)
- `fbk_origin_of` (function, `include/frame_broker.h:45`) `int fbk_origin_of(const char *url, char *out, size_t cap);` - Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0
- `fbk_init` (function, `include/frame_broker.h:48`) `int fbk_init(fbk_table *t, const char *top_url);` - Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0
- `fbk_add` (function, `include/frame_broker.h:52`) `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `fbk_set_url` (function, `include/frame_broker.h:55`) `int fbk_set_url(fbk_table *t, int id, const char *url);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `fbk_remove` (function, `include/frame_broker.h:58`) `void fbk_remove(fbk_table *t, int id);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `it` (function, `include/frame_broker.h:61`) `* addresses any other live frame of the tree by it (parent.frames[name]). */ int`
- `fbk_origin` (function, `include/frame_broker.h:65`) `const char *fbk_origin(const fbk_table *t, int id);` - Serial of a live frame (> 0), 0 for the top document, a dead frame or a bad id. FBK_REL_SERIAL * add
- `to` (function, `include/frame_broker.h:69`) `* to (default port, path and query do not matter). An opaque receiver ("null") m`
- `FREEDOM_LINK_NAV_H` (macro, `include/link_nav.h:2`) `#define FREEDOM_LINK_NAV_H`
- `LN_MAX_TARGET` (macro, `include/link_nav.h:33`) `#define LN_MAX_TARGET`
- `dropped` (function, `include/link_nav.h:36`) `* A longer fragment is dropped (stored as "");`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 23
- Cross-boundary resolved imports (EXTRACTED): 18

## Connections

- [EXTRACTED] depends_on community 13 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.
- [EXTRACTED] depends_on community 10 <-> 13 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/link_preview.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 13 file(s) lack file-level docs (e.g. `fuzz/fuzz_frame_broker.c`)? What purpose do they serve?
- What would break if the most connected file in src: frame_host changed?
- Should src: frame_host be split, given cohesion 0.56?

## Sources

- `fuzz/fuzz_frame_broker.c`
- `fuzz/fuzz_link_preview.c`
- `fuzz/fuzz_popup_link.c`
- `fuzz/fuzz_url.c`
- `include/frame_broker.h`
- `include/link_nav.h`
- `include/link_preview.h`
- `include/popup_link.h`
- `include/video_pick.h`
- `include/video_scan.h`
- `src/frame_broker.c`
- `src/frame_host.c`
- `src/link_nav.c`
- `src/link_preview.c`
- `src/popup_link.c`
- `src/video_pick.c`
- `src/video_scan.c`
- `tests/test_frame_broker.c`
- `tests/test_link_nav.c`
- `tests/test_link_preview.c`
- *... and 2 more*
