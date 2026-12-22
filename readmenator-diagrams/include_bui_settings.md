# include: bui_settings

include: bui_settings groups 22 files (c, h) around FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node, isc_entry. pos: define SNAP_MAX 512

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
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (13.1)

fuzz groups 4 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## gui (13.2)

gui groups 2 files (c) around _GNU_SOURCE, FLD_CARET_W, FLD_SLOP, FLD_GUESS, FLD_MASK. fit: } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st !=...

## include (13.3)

include groups 6 files (h) around FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node, isc_entry. ab_query_len: Classifies url (case-insensitive name).

## src (13.4)

src groups 5 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (13.5)

tests groups 5 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_browser.c
- fuzz/fuzz_inner_scroll.c
- fuzz/fuzz_settings_page.c
- fuzz/fuzz_textfield.c
- gui/bui_field.c
- gui/bui_settings.c
- include/about_page.h
- include/browser.h
- include/inner_scroll.h
- include/settings_page.h
- include/textfield.h
- include/utf8_step.h
- src/about_page.c
- src/browser.c
- src/inner_scroll.c
- src/settings_page.c
- src/textfield.c
- tests/test_about_page.c
- tests/test_browser.c
- tests/test_inner_scroll.c
- tests/test_settings_page.c
- tests/test_textfield.c
