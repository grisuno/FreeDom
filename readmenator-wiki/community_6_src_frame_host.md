# src: frame_host

*Community 6 | 29 files | cohesion 0.51*

## Definition

This community groups 29 file(s) rooted at `src` with dominant language c (cohesion 0.51). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `FBC_BASE_MAX`, `FBC_ENTRY_MAX`, `FBC_HIST_MAX`, `FBC_LIST_NAMES`. Core file: `src/frame_host.c` (54 symbols). Documented purpose: fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md)..

## Files

### `src` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/fb_cmdline.c` | c | utility | 13 | no |
| `src/fb_panes.c` | c | utility | 10 | no |
| `src/frame_broker.c` | c | utility | 12 | no |
| `src/frame_host.c` | c | utility | 54 | no |
| `src/freebug.c` | c | utility | 9 | no |

### `include` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/fb_cmdline.h` | h | utility | 18 | no |
| `include/fb_panes.h` | h | utility | 12 | no |
| `include/frame_broker.h` | h | utility | 22 | no |
| `include/freebug.h` | h | utility | 18 | no |
| `include/popup_link.h` | h | utility | 16 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_fb_cmdline.c` | c | testing | 7 | no |
| `tests/test_fb_panes.c` | c | testing | 11 | no |
| `tests/test_frame_broker.c` | c | testing | 11 | yes |
| `tests/test_freebug.c` | c | testing | 13 | no |
| `tests/test_popup_link.c` | c | testing | 8 | yes |

### `fuzz` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_fb_cmdline.c` | c | utility | 1 | no |
| `fuzz/fuzz_frame_broker.c` | c | utility | 0 | no |
| `fuzz/fuzz_freebug.c` | c | utility | 1 | no |
| `fuzz/fuzz_popup_link.c` | c | utility | 2 | yes |
| `fuzz/fuzz_req_meta.c` | c | utility | 2 | yes |

*... and 9 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_fb_cmdline.c:5`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` - include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_freebug.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `mlink` (struct, `fuzz/fuzz_popup_link.c:10`)
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_popup_link.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `check_value` (function, `fuzz/fuzz_req_meta.c:10`) `static void check_value(const char *v)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_req_meta.c:19`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_FB_CMDLINE_H` (macro, `include/fb_cmdline.h:2`) `#define FREEDOM_FB_CMDLINE_H`
- `FBC_HIST_MAX` (macro, `include/fb_cmdline.h:15`) `#define FBC_HIST_MAX`
- `FBC_ENTRY_MAX` (macro, `include/fb_cmdline.h:16`) `#define FBC_ENTRY_MAX`
- `FBC_BASE_MAX` (macro, `include/fb_cmdline.h:17`) `#define FBC_BASE_MAX`
- `FBC_LIST_NAMES` (macro, `include/fb_cmdline.h:18`) `#define FBC_LIST_NAMES`
- `fbc_history` (struct, `include/fb_cmdline.h:20`)
- `fbc_history_init` (function, `include/fb_cmdline.h:27`) `void fbc_history_init(fbc_history *h);`
- `fbc_history_free` (function, `include/fb_cmdline.h:28`) `void fbc_history_free(fbc_history *h);`
- `fbc_history_push` (function, `include/fb_cmdline.h:31`) `int fbc_history_push(fbc_history *h, const char *text, size_t len);` - #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* ca
- `fbc_history_prev` (function, `include/fb_cmdline.h:35`) `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` - Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The p
- `fbc_history_next` (function, `include/fb_cmdline.h:38`) `const char *fbc_history_next(fbc_history *h);` - Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The p
- `fbc_complete_split` (function, `include/fb_cmdline.h:42`) `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size` - Splits the trailing property path of text[0,n): base ("a.b" of "a.b.c", "" = global) into base[cap],
- `fbc_names_expr` (function, `include/fb_cmdline.h:46`) `size_t fbc_names_expr(const char *base, char *out, size_t cap);` - JS expression returning the newline-joined property names reachable from the path `base` * (no gette
- `fbc_complete_pick` (function, `include/fb_cmdline.h:51`) `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, cha` - From the newline-separated `names`, those starting with prefix[0,plen): `ins` gets the longest commo
- `fbc_filter` (enum, `include/fb_cmdline.h:54`)
- `fbc_filter_passes` (function, `include/fb_cmdline.h:62`) `int fbc_filter_passes(int filter, int level);`
- `fbc_filter_next` (function, `include/fb_cmdline.h:63`) `int fbc_filter_next(int filter);` - extension beyond the prefix, `list` the candidates space-separated; *count how many matched. Returns
- `fbc_filter_label` (function, `include/fb_cmdline.h:64`) `const char *fbc_filter_label(int filter);` - the length of the insertion. size_t fbc_complete_pick(const char *names, const char *prefix, size_t
- `FREEDOM_FB_PANES_H` (macro, `include/fb_panes.h:2`) `#define FREEDOM_FB_PANES_H`
- `fbp_tab` (enum, `include/fb_panes.h:17`)
- `FBP_SELECTOR_MAX` (macro, `include/fb_panes.h:30`) `#define FBP_SELECTOR_MAX`
- `FBP_EXPR_MAX` (macro, `include/fb_panes.h:31`) `#define FBP_EXPR_MAX`
- `fbp_tab_label` (function, `include/fb_panes.h:34`) `const char *fbp_tab_label(int tab);` - FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weig
- `fbp_tab_from_name` (function, `include/fb_panes.h:37`) `int fbp_tab_from_name(const char *name);` - FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 30
- Cross-boundary resolved imports (EXTRACTED): 29

## Connections

- [EXTRACTED] depends_on community 1 <-> 6 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/freebug.h.

## Risks

- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [dataflow UNCHECKED_ALLOC] `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` `cut`: Result of allocator stored in `cut` is never checked against NULL.
- [dataflow UNCHECKED_ALLOC] `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` `t`: Result of allocator stored in `t` is never checked against NULL.

## Open Questions

- Why do 19 file(s) lack file-level docs (e.g. `fuzz/fuzz_fb_cmdline.c`)? What purpose do they serve?
- What would break if the most connected file in src: frame_host changed?
- Should src: frame_host be split, given cohesion 0.51?

## Sources

- `fuzz/fuzz_fb_cmdline.c`
- `fuzz/fuzz_frame_broker.c`
- `fuzz/fuzz_freebug.c`
- `fuzz/fuzz_popup_link.c`
- `fuzz/fuzz_req_meta.c`
- `include/fb_cmdline.h`
- `include/fb_panes.h`
- `include/frame_broker.h`
- `include/freebug.h`
- `include/popup_link.h`
- `include/req_meta.h`
- `include/video_pick.h`
- `include/video_scan.h`
- `src/fb_cmdline.c`
- `src/fb_panes.c`
- `src/frame_broker.c`
- `src/frame_host.c`
- `src/freebug.c`
- `src/popup_link.c`
- `src/req_meta.c`
- *... and 9 more*
