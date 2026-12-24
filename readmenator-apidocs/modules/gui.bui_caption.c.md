# `gui/bui_caption.c`

> Source: [gui/bui_caption.c:1](../../gui/bui_caption.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

bui_caption -- a <caption> is outside its table's borders and background (CSS 2.1 17.4).

## Contents

- **Functions:** [`caption_note`](#caption_note), [`caption_place`](#caption_place)

## Functions

<a id="caption_note"></a>

### `caption_note`

`function` | [gui/bui_caption.c:9](../../gui/bui_caption.c#L9)

```c
void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)
```

[`clear`](src.shims.perf.js.md#clear) (css_clear) of an element whose collapsed top margin is [`margin`](gui.bui_docflow.c.md#margin): forgets the floats it clears and puts cur_top where the margin ends at their bottom, if that is lower (CSS 2.1 9.5.2).

1 when the clearance moved it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `cap` | `rc_open_box *` |  |  |
| `bottom` | `double` |  |  |

> **Inherited:** Documentation from [`caption_note`](#caption_note) (gui/bui_shared.h:304).

---

<a id="caption_place"></a>

### `caption_place`

`function` | [gui/bui_caption.c:20](../../gui/bui_caption.c#L20)

```c
void caption_place(rc_layout *L, const rc_open_box *tbl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `tbl` | `rc_open_box *` |  |  |

---
