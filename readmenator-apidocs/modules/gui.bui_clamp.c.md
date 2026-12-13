# `gui/bui_clamp.c`

> Source: [gui/bui_clamp.c:1](../../gui/bui_clamp.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes

## Contents

- **Functions:** [`stack`](#stack), [`clamp_lines`](#clamp_lines)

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

`function` | [gui/bui_clamp.c:52](../../gui/bui_clamp.c#L52)

```c
void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)
```

Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes [box0, nbox), ending the last one with an ellipsis before x = right.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `row0` | `size_t` |  |  |
| `box0` | `size_t` |  |  |
| `lines` | `int` |  |  |
| `right` | `double` |  |  |

> **Inherited:** Documentation from [`clamp_lines`](#clamp_lines) (gui/bui_shared.h:173).

---
