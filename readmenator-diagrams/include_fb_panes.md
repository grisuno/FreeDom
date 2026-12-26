# include: fb_panes

include: fb_panes groups 8 files (c, h) around FREEDOM_FB_PANES_H, fbp_tab, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label. The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (18.1)

fuzz groups 2 files (c) around CHECK, LLVMFuzzerTestOneInput, css_lines, LLVMFuzzerTestOneInput. The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is...

## include (18.2)

include groups 2 files (h) around FREEDOM_FB_PANES_H, fbp_tab, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label. fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path...

## src (18.3)

src groups 2 files (c) around dup_n, fbc_history_init, fbc_history_free, fbc_history_push, fbc_history_prev. read_int: size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t...

## tests (18.4)

tests groups 2 files (c) around test_history_walks_and_restores_the_draft, test_history_is_bounded_and_push_returns_to_live, test_complete_split, test_names_expr_quotes_the_base, test_pick_common_prefix_and_list. test_css_lines_and_edits: assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0, out, sizeof...

**Files**:

- fuzz/fuzz_dbg_core.c
- fuzz/fuzz_fb_cmdline.c
- include/fb_cmdline.h
- include/fb_panes.h
- src/fb_cmdline.c
- src/fb_panes.c
- tests/test_fb_cmdline.c
- tests/test_fb_panes.c
