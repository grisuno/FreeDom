# include: bui_settings

include: bui_settings groups 37 files (c, h) around FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node, isc_entry. pos: define SNAP_MAX 512

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> gui
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (8.1)

fuzz groups 6 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## gui (8.2)

gui groups 3 files (c) around _GNU_SOURCE, PKG_MAX, ADDON_STEP_MS, ADDON_MSG_MAX, addons_ui. entry_stem: char      sha256[AAP_HASH_HEX + 1]; char      store[CWS_ID_LEN + 1]; /*...

## include (8.3)

include groups 10 files (h) around FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node, isc_entry. ab_query_len: Classifies url (case-insensitive name).

## src (8.4)

src groups 10 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (8.5)

tests groups 8 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_ext_prompt.c
- fuzz/fuzz_inner_scroll.c
- fuzz/fuzz_settings_page.c
- fuzz/fuzz_textfield.c
- fuzz/fuzz_web_store.c
- gui/bui_addons.c
- gui/bui_field.c
- gui/bui_settings.c
- include/about_page.h
- include/addon_api.h
- include/browser.h
- include/ext_prompt.h
- include/inner_scroll.h
- include/load_status.h
- include/settings_page.h
- include/textfield.h
- include/utf8_step.h
- include/web_store.h
- src/about_page.c
- src/addon_api.c
- src/browser.c
- src/ext_prompt.c
- src/inner_scroll.c
- src/js_addons.c
- src/load_status.c
- src/settings_page.c
- src/textfield.c
- src/web_store.c
- tests/test_about_page.c
- tests/test_browser.c
- tests/test_ext_prompt.c
- tests/test_inner_scroll.c
- tests/test_load_status.c
- tests/test_settings_page.c
- tests/test_textfield.c
- tests/test_web_store.c
