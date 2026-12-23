# src: page_view

src: page_view groups 36 files (c, h, inc) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (9.1)

fuzz groups 8 files (c) around fz_out, fz_emit, fz_resolve, LLVMFuzzerTestOneInput, fres. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

## include (9.2)

include groups 8 files (h) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).

## src (9.3)

src groups 13 files (c, inc) around is_ws, lower, kw_at, is_ident_char, skip_ws. css_import -- @import prelude reader (spec/css_import.md).

## tests (9.4)

tests groups 7 files (c) around scan, test_plain_url, test_url_forms, test_lobsters_media, assert_string_equal. test_css_import -- @import prelude reader (spec/css_import.md).

**Files**:

- fuzz/fuzz_css_import.c
- fuzz/fuzz_html_parse.c
- fuzz/fuzz_import_map.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_style_set.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- include/css_import.h
- include/flat_tree.h
- include/import_map.h
- include/prefetch.h
- include/style_set.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/css_import.c
- src/emoji_pres.inc
- src/flat_tree.c
- src/import_map.c
- src/page_load.c
- src/page_view.c
- src/prefetch.c
- src/pv_live.c
- src/pv_style.c
- src/style_set.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_css_import.c
- tests/test_import_map.c
- tests/test_prefetch.c
- tests/test_style_set.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
