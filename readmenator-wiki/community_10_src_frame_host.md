# src: frame_host

*Community 10 | 9 files | cohesion 0.69*

## Definition

This community groups 9 file(s) rooted at `src` with dominant language c (cohesion 0.69). Central symbols: `FBK_MAX_DEPTH`, `FBK_MAX_FRAMES`, `FBK_MAX_MSG`, `FBK_ORIGIN_MAX`, `FBK_URL_MAX`, `FREEDOM_FRAME_BROKER_H`, `FREEDOM_POPUP_LINK_H`, `LLVMFuzzerTestOneInput`. Core file: `src/frame_host.c` (43 symbols). Documented purpose: fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_frame_broker.c` | c | utility | 0 | no |
| `fuzz/fuzz_popup_link.c` | c | utility | 2 | yes |
| `include/frame_broker.h` | h | utility | 18 | no |
| `include/popup_link.h` | h | utility | 16 | no |
| `src/frame_broker.c` | c | utility | 10 | no |
| `src/frame_host.c` | c | utility | 43 | no |
| `src/popup_link.c` | c | utility | 8 | no |
| `tests/test_frame_broker.c` | c | testing | 10 | yes |
| `tests/test_popup_link.c` | c | testing | 7 | yes |

## Key Symbols

- `mlink` (struct, `fuzz/fuzz_popup_link.c:10`)
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_popup_link.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_FRAME_BROKER_H` (macro, `include/frame_broker.h:2`) `#define FREEDOM_FRAME_BROKER_H`
- `FBK_MAX_FRAMES` (macro, `include/frame_broker.h:16`) `#define FBK_MAX_FRAMES`
- `FBK_MAX_DEPTH` (macro, `include/frame_broker.h:17`) `#define FBK_MAX_DEPTH`
- `FBK_MAX_MSG` (macro, `include/frame_broker.h:18`) `#define FBK_MAX_MSG`
- `FBK_ORIGIN_MAX` (macro, `include/frame_broker.h:19`) `#define FBK_ORIGIN_MAX`
- `FBK_URL_MAX` (macro, `include/frame_broker.h:20`) `#define FBK_URL_MAX`
- `fbk_rel` (enum, `include/frame_broker.h:22`)
- `fbk_verdict` (enum, `include/frame_broker.h:24`)
- `used` (type_alias, `include/frame_broker.h:30`) `typedef struct fbk_frame { int used;`
- `fbk_frame` (struct, `include/frame_broker.h:31`)
- `f` (type_alias, `include/frame_broker.h:37`) `typedef struct fbk_table { fbk_frame f[FBK_MAX_FRAMES];`
- `fbk_table` (struct, `include/frame_broker.h:38`)
- `fbk_origin_of` (function, `include/frame_broker.h:42`) `int fbk_origin_of(const char *url, char *out, size_t cap);` - Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0
- `fbk_init` (function, `include/frame_broker.h:45`) `int fbk_init(fbk_table *t, const char *top_url);` - Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0
- `fbk_add` (function, `include/frame_broker.h:49`) `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `fbk_remove` (function, `include/frame_broker.h:52`) `void fbk_remove(fbk_table *t, int id);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `fbk_origin` (function, `include/frame_broker.h:55`) `const char *fbk_origin(const fbk_table *t, int id);` - Adds a child of `parent` for url. Writes its id. 0 on success; -1 on a bad parent, depth over * FBK_
- `fbk_target_admits` (function, `include/frame_broker.h:61`) `int fbk_target_admits(const char *target, const char *snd, const char *recv);` - 1 when the page-supplied targetOrigin admits a receiver of origin `recv` from a sender of origin `sn
- `FREEDOM_POPUP_LINK_H` (macro, `include/popup_link.h:2`) `#define FREEDOM_POPUP_LINK_H`
- `PL_MAX_LINKS` (macro, `include/popup_link.h:17`) `#define PL_MAX_LINKS`
- `PL_MAX_TOKEN` (macro, `include/popup_link.h:18`) `#define PL_MAX_TOKEN`
- `PL_REL_MAX` (macro, `include/popup_link.h:19`) `#define PL_REL_MAX`
- `opener` (type_alias, `include/popup_link.h:20`) `typedef struct pl_link_entry { uint32_t opener;` - popup_link -- pure registry of script-opened windows (opener <-> popup) and the routing decision for
- `pl_link_entry` (struct, `include/popup_link.h:21`)
- `e` (type_alias, `include/popup_link.h:26`) `typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS];`
- `pl_table` (struct, `include/popup_link.h:27`)
- `pl_note` (struct, `include/popup_link.h:30`) - #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typ
- `dest` (type_alias, `include/popup_link.h:30`) `typedef struct pl_note { uint32_t dest;` - #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typ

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
