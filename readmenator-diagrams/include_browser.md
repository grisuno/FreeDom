# include: browser

include: browser groups 11 files (c, h) around FREEDOM_ABOUT_PAGE_H, ab_page, ab_query_len, ab_canonical, FREEDOM_SETTINGS_PAGE_H. pos: define SNAP_MAX 512

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (12.1)

fuzz groups 2 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## include (12.2)

include groups 3 files (h) around FREEDOM_ABOUT_PAGE_H, ab_page, ab_query_len, ab_canonical, FREEDOM_SETTINGS_PAGE_H. ab_query_len: Classifies url (case-insensitive name).

## src (12.3)

src groups 3 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (12.4)

tests groups 3 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_settings_page.c
- include/about_page.h
- include/browser.h
- include/settings_page.h
- src/about_page.c
- src/browser.c
- src/settings_page.c
- tests/test_about_page.c
- tests/test_browser.c
- tests/test_settings_page.c
