# src: css_internal

src: css_internal groups 57 files (c, h) around FREEDOM_CSS_COLOR_H, b, cc_rgb, cc_status, cc_pack. libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.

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

## fuzz (3.1)

fuzz groups 2 files (c) around num, LLVMFuzzerTestOneInput, there. libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.

## include (3.2)

include groups 17 files (h) around FREEDOM_CSS_COLOR_H, b, cc_rgb, cc_status, cc_pack. c2d_save: Setting width/height: cleared to transparent and the context state reset...

## src (3.3)

src groups 24 files (c, h) around FREEDOM_CSS_INTERNAL_H, CSS_INIT_SELS, CSS_INIT_DECLS, emit, CSS_DECL_SLOTS_MIN. singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE...

## tests (3.4)

tests groups 14 files (c) around _GNU_SOURCE, px, assert_px, mk, set_fill. test_dash_work_is_bounded: A dash pattern with tiny segments over a huge path must not...

**Files**:

- fuzz/fuzz_canvas2d.c
- fuzz/fuzz_css_nest.c
- include/canvas2d.h
- include/css_atrule.h
- include/css_box.h
- include/css_chain.h
- include/css_color.h
- include/css_decl.h
- include/css_gradient.h
- include/css_index.h
- include/css_length.h
- include/css_mask.h
- include/css_mq.h
- include/css_nest.h
- include/css_select.h
- include/css_text.h
- include/css_values.h
- include/css_vars.h
- include/interp.h
- src/canvas2d.c
- src/css.c
- src/css_atrule.c
- src/css_box.c
- src/css_cascade.c
- src/css_chain.c
- src/css_color.c
- src/css_dispatch.c
- src/css_expand.c
- src/css_expand_fx.c
- src/css_gradient.c
- src/css_index.c
- src/css_internal.h
- src/css_length.c
- src/css_mask.c
- src/css_mq.c
- src/css_nest.c
- src/css_rebase.c
- src/css_select.c
- src/css_text.c
- src/css_values.c
- src/css_vars.c
- src/dom.c
- src/interp.c
- tests/test_canvas2d.c
- tests/test_css_atrule.c
- tests/test_css_box.c
- tests/test_css_color.c
- tests/test_css_gradient.c
- tests/test_css_index.c
- tests/test_css_length.c
- tests/test_css_mask.c
- tests/test_css_mq.c
- tests/test_css_nest.c
- tests/test_css_text.c
- tests/test_css_values.c
- tests/test_css_vars.c
- tests/test_interp.c
