# `gui/bui_grow.c`

> Source: [gui/bui_grow.c:1](../../gui/bui_grow.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

A nested flex container is laid out before the line it sits on has a height.

When that line

## Contents

- **Functions:** [`grow_record`](#grow_record), [`grow_container`](#grow_container)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_grow_c__grow_record(["grow_record"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_grow_c__grow_record -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="grow_record"></a>

### `grow_record`

`function` | [gui/bui_grow.c:18](../../gui/bui_grow.c#L18)

```c
void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `c` | `rc_grow_cont *` |  |  |
| `items` | `rc_grow_item *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="grow_container"></a>

### `grow_container`

`function` | [gui/bui_grow.c:42](../../gui/bui_grow.c#L42)

```c
int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)
```

Spends `extra` px of new cross space inside the recorded flex container [`cont_id`](gui.bui_layout.h.md#cont_id) (its own box already grew).

0 = no such container.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `cont_id` | `int` |  |  |
| `extra` | `double` |  |  |
| `depth` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`grow_container`](#grow_container) (gui/bui_shared.h:309).

---
