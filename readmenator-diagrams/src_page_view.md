# src: page_view

src: page_view groups 25 files (c, h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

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
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (11.1)

fuzz groups 5 files (c) around fz_out, fz_emit, fz_resolve, LLVMFuzzerTestOneInput, FMZ_CANARY. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

## include (11.2)

include groups 5 files (h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).

## src (11.3)

src groups 7 files (c) around is_ws, lower, kw_at, is_ident_char, skip_ws. css_import -- @import prelude reader (spec/css_import.md).

## tests (11.4)

tests groups 8 files (c, h) around scan, test_plain_url, test_url_forms, test_lobsters_media, assert_string_equal. test_css_import -- @import prelude reader (spec/css_import.md).

**Files**:

- fuzz/fuzz_css_import.c
- fuzz/fuzz_html_parse.c
- fuzz/fuzz_media_convert.c
- fuzz/fuzz_media_frames.c
- fuzz/fuzz_style_set.c
- include/css_import.h
- include/media_convert.h
- include/media_decoder.h
- include/media_frames.h
- include/style_set.h
- src/css_import.c
- src/media_convert.c
- src/media_decoder.c
- src/media_frames.c
- src/media_frames_run.c
- src/page_view.c
- src/style_set.c
- tests/test_css_import.c
- tests/test_media_convert.c
- tests/test_media_decoder.c
- tests/test_media_frames.c
- tests/test_style_set.c
- tests/test_tab.c
- tests/tiny_mp4.h
- tests/tiny_ts.h
