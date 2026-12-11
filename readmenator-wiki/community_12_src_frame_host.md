# src: frame_host

*Community 12 | 9 files | cohesion 0.69*

## Definition

This community groups 9 file(s) rooted at `src` with dominant language c (cohesion 0.69). Central symbols: `FBK_MAX_DEPTH`, `FBK_MAX_FRAMES`, `FBK_MAX_MSG`, `FBK_MAX_SERIAL`, `FBK_NAME_MAX`, `FBK_ORIGIN_MAX`, `FBK_URL_MAX`, `FH_SERIAL_BASE`. Core file: `src/frame_host.c` (48 symbols). Documented purpose: fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_frame_broker.c` | c | utility | 0 | no |
| `fuzz/fuzz_popup_link.c` | c | utility | 2 | yes |
| `include/frame_broker.h` | h | utility | 22 | no |
| `include/popup_link.h` | h | utility | 16 | no |
| `src/frame_broker.c` | c | utility | 12 | no |
| `src/frame_host.c` | c | utility | 48 | no |
| `src/popup_link.c` | c | utility | 8 | no |
| `tests/test_frame_broker.c` | c | testing | 11 | yes |
| `tests/test_popup_link.c` | c | testing | 8 | yes |

## Key Symbols

- `mlink` (struct, `fuzz/fuzz_popup_link.c:10`)
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_popup_link.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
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
- `FREEDOM_POPUP_LINK_H` (macro, `include/popup_link.h:2`) `#define FREEDOM_POPUP_LINK_H`
- `PL_MAX_LINKS` (macro, `include/popup_link.h:17`) `#define PL_MAX_LINKS`
- `PL_MAX_TOKEN` (macro, `include/popup_link.h:18`) `#define PL_MAX_TOKEN`
- `PL_REL_MAX` (macro, `include/popup_link.h:19`) `#define PL_REL_MAX`
- `opener` (type_alias, `include/popup_link.h:20`) `typedef struct pl_link_entry { uint32_t opener;` - popup_link -- pure registry of script-opened windows (opener <-> popup) and the routing decision for
- `pl_link_entry` (struct, `include/popup_link.h:21`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 9
- Cross-boundary resolved imports (EXTRACTED): 4

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 6 file(s) lack file-level docs (e.g. `fuzz/fuzz_frame_broker.c`)? What purpose do they serve?
- What would break if the most connected file in src: frame_host changed?
- Should src: frame_host be split, given cohesion 0.69?

## Sources

- `fuzz/fuzz_frame_broker.c`
- `fuzz/fuzz_popup_link.c`
- `include/frame_broker.h`
- `include/popup_link.h`
- `src/frame_broker.c`
- `src/frame_host.c`
- `src/popup_link.c`
- `tests/test_frame_broker.c`
- `tests/test_popup_link.c`
