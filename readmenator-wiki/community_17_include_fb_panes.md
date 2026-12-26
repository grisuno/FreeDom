# include: fb_panes

*Community 17 | 8 files | cohesion 0.50*

## Definition

This community groups 8 file(s) rooted at `include` with dominant language c (cohesion 0.50). Central symbols: `CHECK`, `FBC_BASE_MAX`, `FBC_ENTRY_MAX`, `FBC_HIST_MAX`, `FBC_LIST_NAMES`, `FBP_COORD_MAX`, `FBP_CSS_MARK_COLS`, `FBP_EDIT_EXPR_MAX`. Core file: `include/fb_panes.h` (25 symbols). Documented purpose: The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read writes back the same, a refused text changes nothing, and the panel's.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_dbg_core.c` | c | utility | 2 | yes |
| `fuzz/fuzz_fb_cmdline.c` | c | utility | 2 | yes |
| `include/fb_cmdline.h` | h | utility | 18 | no |
| `include/fb_panes.h` | h | utility | 25 | no |
| `src/fb_cmdline.c` | c | utility | 13 | no |
| `src/fb_panes.c` | c | utility | 21 | no |
| `tests/test_fb_cmdline.c` | c | testing | 7 | no |
| `tests/test_fb_panes.c` | c | testing | 15 | no |

## Key Symbols

- `CHECK` (macro, `fuzz/fuzz_dbg_core.c:10`) `#define CHECK(c)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dbg_core.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `css_lines` (function, `fuzz/fuzz_fb_cmdline.c:8`) `static void css_lines(const char *t, size_t tn)` - #include <stdint.h> #include <stdlib.h> #include <string.h> #include "fb_cmdline.h" #include "fb_pan
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_fb_cmdline.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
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
- `fbp_tab_wrap` (function, `include/fb_panes.h:40`) `int fbp_tab_wrap(int tab, int dir);` - FBP_STORAGE,   /* cookies, localStorage and sessionStorage of the page FBP_COUNT } fbp_tab; #define
- `fbp_tab_span` (function, `include/fb_panes.h:43`) `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w` - #define FBP_SELECTOR_MAX 256   /* bytes of the user's argument (selector / index / filter) #define F

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 8
- Cross-boundary resolved imports (EXTRACTED): 8

## Connections

- [EXTRACTED] depends_on community 17 <-> 5 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dbg_core.c imports include/dbg_core.h.

## Risks

- [dataflow UNCHECKED_ALLOC] `fuzz/fuzz_fb_cmdline.c:26` `LLVMFuzzerTestOneInput` `cut`: Result of allocator stored in `cut` is never checked against NULL.
- [dataflow UNCHECKED_ALLOC] `fuzz/fuzz_fb_cmdline.c:26` `LLVMFuzzerTestOneInput` `t`: Result of allocator stored in `t` is never checked against NULL.

## Open Questions

- Why do 6 file(s) lack file-level docs (e.g. `include/fb_cmdline.h`)? What purpose do they serve?
- What would break if the most connected file in include: fb_panes changed?
- Should include: fb_panes be split, given cohesion 0.50?

## Sources

- `fuzz/fuzz_dbg_core.c`
- `fuzz/fuzz_fb_cmdline.c`
- `include/fb_cmdline.h`
- `include/fb_panes.h`
- `src/fb_cmdline.c`
- `src/fb_panes.c`
- `tests/test_fb_cmdline.c`
- `tests/test_fb_panes.c`
