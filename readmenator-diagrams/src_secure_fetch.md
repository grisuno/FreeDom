# src: secure_fetch

src: secure_fetch groups 45 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. pos: define SNAP_MAX 512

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

## fuzz (5.1)

fuzz groups 5 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## include (5.2)

include groups 13 files (h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. ab_query_len: Classifies url (case-insensitive name).

## src (5.3)

src groups 14 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (5.4)

tests groups 13 files (c) around always_cancel, CHECK, main, test_names_and_aliases, test_rejects_loose_names. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_settings_page.c
- fuzz/fuzz_wire_identity.c
- include/about_page.h
- include/anti_fp.h
- include/browser.h
- include/cached_fetch.h
- include/hostedit.h
- include/identity.h
- include/net_guard.h
- include/secure_fetch.h
- include/settings_page.h
- include/wire_identity.h
- include/wire_tls.h
- include/ws_hub.h
- include/xfer_loop.h
- src/about_page.c
- src/anti_fp.c
- src/browser.c
- src/cached_fetch.c
- src/hostedit.c
- src/identity.c
- src/net_guard.c
- src/secure_fetch.c
- src/settings_page.c
- src/wire_h2.c
- src/wire_identity.c
- src/wire_tls.c
- src/ws_hub.c
- src/xfer_loop.c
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
- tests/test_wire_identity.c
- tests/test_ws_hub.c
- tests/test_xfer_loop.c
