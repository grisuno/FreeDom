# include: ext_api

include: ext_api groups 89 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md).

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
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (5.1)

fuzz groups 17 files (c) around same, check, walked, edit, width. bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md).

## gui (5.2)

gui groups 2 files (c) around _GNU_SOURCE, build_file_origin, build_host_filter, build_js_filter, build_impersonate_optin. build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local...

## include (5.3)

include groups 25 files (h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. ab_query_len: Classifies url (case-insensitive name).

## src (5.4)

src groups 25 files (c) around ab_name, lower, match_ci, ab_classify, ab_query_len. match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s...

## tests (5.5)

tests groups 20 files (c) around test_names_and_aliases, test_rejects_loose_names, test_query_and_fragment, test_canonical, main. Suite for about_page (spec/about_page.md).

**Files**:

- fuzz/fuzz_bookmark_io.c
- fuzz/fuzz_browser.c
- fuzz/fuzz_dnr.c
- fuzz/fuzz_dnr_regex.c
- fuzz/fuzz_doc_title.c
- fuzz/fuzz_ext_action.c
- fuzz/fuzz_ext_api.c
- fuzz/fuzz_ext_inject.c
- fuzz/fuzz_ext_install.c
- fuzz/fuzz_ext_menu.c
- fuzz/fuzz_json_lite.c
- fuzz/fuzz_req_meta.c
- fuzz/fuzz_settings_page.c
- fuzz/fuzz_textfield.c
- fuzz/fuzz_web_request.c
- fuzz/fuzz_webext.c
- fuzz/fuzz_zip_read.c
- gui/bui_load.c
- gui/bui_panel.c
- include/about_page.h
- include/bookmark_io.h
- include/bookmark_page.h
- include/bookmarks.h
- include/browser.h
- include/dnr.h
- include/dnr_redirect.h
- include/dnr_regex.h
- include/doc_title.h
- include/ext_action.h
- include/ext_api.h
- include/ext_buf.h
- include/ext_inject.h
- include/ext_install.h
- include/ext_menu.h
- include/header_ops.h
- include/json_lite.h
- include/link_sheets.h
- include/req_meta.h
- include/settings_page.h
- include/textfield.h
- include/utf8_step.h
- include/web_request.h
- include/webext.h
- include/zip_read.h
- src/about_page.c
- src/bookmark_io.c
- src/bookmark_page.c
- src/bookmarks.c
- src/browser.c
- src/dnr.c
- src/dnr_redirect.c
- src/dnr_regex.c
- src/doc_title.c
- src/ext_action.c
- src/ext_api.c
- src/ext_inject.c
- src/ext_install.c
- src/ext_menu.c
- src/header_ops.c
- src/json_lite.c
- src/link_sheets.c
- src/req_meta.c
- src/settings_page.c
- src/tab_child_css.c
- src/textfield.c
- src/web_request.c
- src/webext.c
- src/webext_store.c
- src/zip_read.c
- tests/test_about_page.c
- tests/test_bookmark_io.c
- tests/test_bookmark_page.c
- tests/test_bookmarks.c
- tests/test_browser.c
- tests/test_dnr.c
- tests/test_dnr_regex.c
- tests/test_doc_title.c
- tests/test_ext_action.c
- tests/test_ext_api.c
- tests/test_ext_inject.c
- tests/test_ext_install.c
- tests/test_ext_menu.c
- tests/test_json_lite.c
- tests/test_link_sheets.c
- tests/test_req_meta.c
- tests/test_settings_page.c
- tests/test_textfield.c
- tests/test_web_request.c
- tests/test_zip_read.c
