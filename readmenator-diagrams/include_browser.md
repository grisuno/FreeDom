# include: browser

include: browser groups 27 files (c, h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. pos: define SNAP_MAX 512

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
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 2 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## include (7.2)

include groups 9 files (h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. ab_query_len: Classifies url (case-insensitive name).

## src (7.3)

src groups 8 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (7.4)

tests groups 8 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_settings_page.c
- include/about_page.h
- include/browser.h
- include/host_conf.h
- include/hostblock.h
- include/media_decoder.h
- include/os_sandbox.h
- include/renderer.h
- include/settings_page.h
- include/util.h
- src/about_page.c
- src/browser.c
- src/host_conf.c
- src/hostblock.c
- src/media_decoder.c
- src/os_sandbox.c
- src/renderer.c
- src/settings_page.c
- tests/test_about_page.c
- tests/test_browser.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_media_decoder.c
- tests/test_os_sandbox.c
- tests/test_renderer.c
- tests/test_settings_page.c
