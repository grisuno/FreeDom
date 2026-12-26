# src: bui_addons

src: bui_addons groups 27 files (c, h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page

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
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (12.1)

fuzz groups 4 files (c) around take_double, check_rect, LLVMFuzzerTestOneInput, px, take. libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page

## gui (12.2)

gui groups 1 files (c) around _GNU_SOURCE, PKG_MAX, ADDON_STEP_MS, ADDON_MSG_MAX, addons_ui. entry_stem: char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update...

## include (12.3)

include groups 7 files (h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. aap_origin_ok: #define AAP_URL_MAX   2048u #define AAP_HASH_HEX  64u typedef enum...

## src (12.4)

src groups 8 files (c) around MAX_FIELDS, aap_origin_ok, copy_field, hash_field, aap_parse. addon_api -- see include/addon_api.h and spec/ext_prompt.md.

## tests (12.5)

tests groups 7 files (c) around overlaps, cx, cy, test_rejects_bad_input, test_csd_single_tab. Suite for chrome_layout (spec/chrome_layout.md).

**Files**:

- fuzz/fuzz_chrome_layout.c
- fuzz/fuzz_ext_prompt.c
- fuzz/fuzz_file_picker.c
- fuzz/fuzz_web_store.c
- gui/bui_addons.c
- include/addon_api.h
- include/chrome_layout.h
- include/ext_pin.h
- include/ext_prompt.h
- include/file_picker.h
- include/load_status.h
- include/web_store.h
- src/addon_api.c
- src/chrome_layout.c
- src/ext_pin.c
- src/ext_prompt.c
- src/file_grant.c
- src/file_picker.c
- src/load_status.c
- src/web_store.c
- tests/test_chrome_layout.c
- tests/test_ext_pin.c
- tests/test_ext_prompt.c
- tests/test_file_picker.c
- tests/test_fullscreen.c
- tests/test_load_status.c
- tests/test_web_store.c
