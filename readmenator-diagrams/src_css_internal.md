# src: css_internal

src: css_internal groups 72 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed...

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

fuzz groups 4 files (c) around fuzz_root_match, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, there, LLVMFuzzerTestOneInput. fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed...

## include (3.2)

include groups 21 files (h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. cx_style: A box's resolved style, in the SAME value-spaces as css.h: position uses...

## src (3.3)

src groups 29 files (c, h) around FREEDOM_CSS_INTERNAL_H, CSS_INIT_SELS, CSS_INIT_DECLS, emit, CSS_DECL_SLOTS_MIN. layout_block: Block container: stack non-none children vertically, collapsing each...

## tests (3.4)

tests groups 18 files (c) around test_sc_opacity, test_sc_mix_blend, test_sc_isolation, test_sc_transform, test_sc_positioned_z. test_sort_matches_zindex_only_ordering: The positioned subset the painter already...

**Files**:

- fuzz/fuzz_css.c
- fuzz/fuzz_css_counter.c
- fuzz/fuzz_css_nest.c
- fuzz/fuzz_text_case.c
- include/compositor.h
- include/css.h
- include/css_atrule.h
- include/css_box.h
- include/css_chain.h
- include/css_color.h
- include/css_counter.h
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
- include/flat_tree.h
- include/pres_hints.h
- include/text_case.h
- src/box_tree.c
- src/compositor.c
- src/css.c
- src/css_atrule.c
- src/css_box.c
- src/css_cascade.c
- src/css_chain.c
- src/css_color.c
- src/css_counter.c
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
- src/flat_tree.c
- src/pres_hints.c
- src/pv_live.c
- src/text_case.c
- tests/test_compositor.c
- tests/test_css.c
- tests/test_css_atrule.c
- tests/test_css_box.c
- tests/test_css_color.c
- tests/test_css_counter.c
- tests/test_css_drops.c
- tests/test_css_gradient.c
- tests/test_css_index.c
- tests/test_css_length.c
- tests/test_css_mask.c
- tests/test_css_mq.c
- tests/test_css_nest.c
- tests/test_css_text.c
- tests/test_css_values.c
- tests/test_css_vars.c
- tests/test_pres_hints.c
- tests/test_text_case.c
