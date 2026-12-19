# `gui/bui_clamp.c`

> Source: [gui/bui_clamp.c:1](../../gui/bui_clamp.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes

## Contents

- **Functions:** [`stack`](#stack), [`clamp_lines`](#clamp_lines), [`drop_rows_past`](#drop_rows_past)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_clamp_c__stack(["stack"])
    n_gui_bui_shared_h__rc_add_frag["bui_shared.rc_add_frag"]
    n_gui_bui_shared_h__styled_advance["bui_shared.styled_advance"]
    n_gui_bui_shared_h__utf8_clen["bui_shared.utf8_clen"]
    n_gui_bui_clamp_c__stack -.-> n_gui_bui_shared_h__rc_add_frag
    n_gui_bui_clamp_c__stack -.-> n_gui_bui_shared_h__styled_advance
    n_gui_bui_clamp_c__stack -.-> n_gui_bui_shared_h__utf8_clen
```

## Functions

<a id="stack"></a>

### `stack`

`function` | [gui/bui_clamp.c:6](../../gui/bui_clamp.c#L6)

```c
* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */ #in...
```

**Returns:** `* box`

*Calls:* [`rc_add_frag`](gui.bui_shared.h.md#rc_add_frag), [`styled_advance`](gui.bui_shared.h.md#styled_advance), [`utf8_clen`](gui.bui_shared.h.md#utf8_clen)

---

<a id="clamp_lines"></a>

### `clamp_lines`

`function` | [gui/bui_clamp.c:55](../../gui/bui_clamp.c#L55)

```c
void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `row0` | `size_t` |  |  |
| `box0` | `size_t` |  |  |
| `lines` | `int` |  |  |
| `right` | `double` |  |  |

---

<a id="drop_rows_past"></a>

### `drop_rows_past`

`function` | [gui/bui_clamp.c:80](../../gui/bui_clamp.c#L80)

```c
void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)
```

Drops the rows from row0 and the boxes from box0 that start at or past [`bottom`](include.flex_layout.h.md#bottom): the scrolled-out part of a height-capped scroll container.

Each row is asked on its own -- the items of a nested container are not in top order -- and only a text row owns a fragment range: the `first` of a picture's row is 0, and cutting there erased every word of the list (YouTube's suggestions).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `row0` | `size_t` |  |  |
| `box0` | `size_t` |  |  |
| `bottom` | `double` |  |  |

---
