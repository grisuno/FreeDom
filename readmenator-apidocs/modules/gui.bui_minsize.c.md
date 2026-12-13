# `gui/bui_minsize.c`

> Source: [gui/bui_minsize.c:1](../../gui/bui_minsize.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5, Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md.

## Contents

- **Functions:** [`flex_item_min_main`](#flex_item_min_main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_minsize_c__flex_item_min_main(["flex_item_min_main"])
    n_gui_bui_shared_h__item_declared_basis["bui_shared.item_declared_basis"]
    n_gui_bui_shared_h__ov_box_clips["bui_shared.ov_box_clips"]
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__ov_box_clips
```

## Functions

<a id="flex_item_min_main"></a>

### `flex_item_min_main`

`function` | [gui/bui_minsize.c:128](../../gui/bui_minsize.c#L128)

```c
double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, const item_sides *sd, double content_w, int cid, int cont_box)
```

Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis returns -- the floor fx_flex_line must not shrink it below.

The RULE lives in fx_auto_min_size (pure, unit-tested); this wrapper only supplies the three measured inputs: the author's own `min-width`, the item's min-content width, and whether the item clips (a scroll container's automatic minimum size is 0, which is what makes `overflow:hidden` truncation work). The min-content pass is skipped whenever it cannot affect the answer, so the common cases cost nothing extra.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `cid` | `int` |  |  |
| `cont_box` | `int` |  |  |

**Returns:** `double`

*Calls:* [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips)

---
