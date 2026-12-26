# src: css_internal

src: css_internal groups 96 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. any grid: no crash, refusal leaves the cells alone, and between two plain neighbours...

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "depends on" --> include
    include -- "calls into" --> src
    src -- "calls into" --> include
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (4.1)

fuzz groups 8 files (c) around NEXT, SIDE, num, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. any grid: no crash, refusal leaves the cells alone, and between two plain neighbours...

## gui (4.2)

gui groups 1 files (c) around valign_note_frag, valign_extend_line, valign_place_line, valign_half_ex, valign_raise_atom. Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).

## include (4.3)

include groups 25 files (h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. conflict resolution of the collapsing border model (CSS 2.1 17.6.2).

## src (4.4)

src groups 39 files (c, h) around FREEDOM_CSS_INTERNAL_H, CSS_INIT_SELS, CSS_INIT_DECLS, emit, CSS_DECL_SLOTS_MIN. see border_collapse.h and spec/border_collapse.md.

## tests (4.5)

tests groups 23 files (c) around line, cell, test_winner, test_shared_once, test_table_frame. spec/border_collapse.md.

**Files**:

- fuzz/fuzz_border_collapse.c
- fuzz/fuzz_canvas2d.c
- fuzz/fuzz_clip_shape.c
- fuzz/fuzz_css.c
- fuzz/fuzz_css_counter.c
- fuzz/fuzz_css_nest.c
- fuzz/fuzz_table_layout.c
- fuzz/fuzz_text_case.c
- gui/bui_valign.c
- include/border_collapse.h
- include/canvas2d.h
- include/clip_shape.h
- include/compositor.h
- include/css.h
- include/css_atrule.h
- include/css_box.h
- include/css_chain.h
- include/css_color.h
- include/css_computed.h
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
- include/pres_hints.h
- include/table_layout.h
- include/text_case.h
- src/border_collapse.c
- src/box_tree.c
- src/canvas2d.c
- src/clip_shape.c
- src/compositor.c
- src/css.c
- src/css_atrule.c
- src/css_bg_layers.c
- src/css_box.c
- src/css_cascade.c
- src/css_chain.c
- src/css_color.c
- src/css_computed.c
- src/css_computed_more.c
- src/css_counter.c
- src/css_dispatch.c
- src/css_expand.c
- src/css_expand_fx.c
- src/css_gradient.c
- src/css_has.c
- src/css_index.c
- src/css_internal.h
- src/css_keyframes.c
- src/css_length.c
- src/css_mask.c
- src/css_mq.c
- src/css_nest.c
- src/css_number.c
- src/css_rebase.c
- src/css_select.c
- src/css_text.c
- src/css_transform.c
- src/css_values.c
- src/css_vars.c
- src/dom.c
- src/pres_hints.c
- src/pv_collapse.c
- src/table_layout.c
- src/text_case.c
- tests/test_border_collapse.c
- tests/test_canvas2d.c
- tests/test_clip_shape.c
- tests/test_compositor.c
- tests/test_css.c
- tests/test_css_atrule.c
- tests/test_css_box.c
- tests/test_css_color.c
- tests/test_css_computed.c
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
- tests/test_table_layout.c
- tests/test_text_case.c
