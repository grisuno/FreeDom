# include: secure_fetch

include: secure_fetch groups 35 files (c, h) around FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER. pos: define SNAP_MAX 512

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

## fuzz (7.1)

fuzz groups 4 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## include (7.2)

include groups 10 files (h) around FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER. ab_query_len: Classifies url (case-insensitive name).

## src (7.3)

src groups 10 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (7.4)

tests groups 11 files (c) around always_cancel, CHECK, main, test_names_and_aliases, test_rejects_loose_names. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_settings_page.c
- include/about_page.h
- include/anti_fp.h
- include/browser.h
- include/cached_fetch.h
- include/hostedit.h
- include/identity.h
- include/net_guard.h
- include/secure_fetch.h
- include/settings_page.h
- include/ws_hub.h
- src/about_page.c
- src/anti_fp.c
- src/browser.c
- src/cached_fetch.c
- src/hostedit.c
- src/identity.c
- src/net_guard.c
- src/secure_fetch.c
- src/settings_page.c
- src/ws_hub.c
- tests/itest_secure_fetch.c
- tests/test_about_page.c
- tests/test_anti_fp.c
- tests/test_browser.c
- tests/test_cached_fetch.c
- tests/test_hostedit.c
- tests/test_identity.c
- tests/test_net_guard.c
- tests/test_secure_fetch.c
- tests/test_settings_page.c
- tests/test_ws_hub.c
