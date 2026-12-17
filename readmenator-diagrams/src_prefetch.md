# src: prefetch

src: prefetch groups 17 files (c, h) around FREEDOM_LINK_NAV_H, LN_MAX_TARGET, dropped, LN_MAX_FRAGMENT, ln_action. Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.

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

## fuzz (14.1)

fuzz groups 4 files (c) around fres, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, check_split. Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.

## include (14.2)

include groups 4 files (h) around FREEDOM_LINK_NAV_H, LN_MAX_TARGET, dropped, LN_MAX_FRAGMENT, ln_action. im_resolve: Resolves specifier as imported from base (the importing module's URL).

## src (14.3)

src groups 5 files (c) around IM_MAX_DEPTH, IM_URL_MAX, scope, im_entry, im_map. str: A JSON string into an owned UTF-8 buffer (escapes decoded; a lone surrogate or a...

## tests (14.4)

tests groups 4 files (c) around tres, DOC, expect_res, test_exact_and_prefix_imports, test_scopes_win_by_longest_prefix. tres: Test URL resolver: absolute https passes, "/x" is origin-relative, "./x" and...

**Files**:

- fuzz/fuzz_import_map.c
- fuzz/fuzz_link_preview.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_url.c
- include/import_map.h
- include/link_nav.h
- include/link_preview.h
- include/prefetch.h
- src/import_map.c
- src/link_nav.c
- src/link_preview.c
- src/page_load.c
- src/prefetch.c
- tests/test_import_map.c
- tests/test_link_nav.c
- tests/test_link_preview.c
- tests/test_prefetch.c
