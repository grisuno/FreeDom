# `gui/bui_sticky.c`

> Source: [gui/bui_sticky.c:1](../../gui/bui_sticky.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`stick_ctx`](#stick_ctx)
- **Functions:** [`sticky_apply`](#sticky_apply)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_sticky_c__sticky_apply(["sticky_apply"])
    n_gui_bui_shared_h__iscroll_views["bui_shared.iscroll_views"]
    n_gui_bui_shared_h__page_layout_at["bui_shared.page_layout_at"]
    n_gui_bui_shared_h__page_layout_count["bui_shared.page_layout_count"]
    n_gui_bui_shared_h__row_owner_block_id["bui_shared.row_owner_block_id"]
    n_src_shims_waapi_js__settle["waapi.settle"]
    n_gui_bui_sticky_c__sticky_apply -.-> n_gui_bui_shared_h__iscroll_views
    n_gui_bui_sticky_c__sticky_apply -.-> n_gui_bui_shared_h__page_layout_at
    n_gui_bui_sticky_c__sticky_apply -.-> n_gui_bui_shared_h__page_layout_count
    n_gui_bui_sticky_c__sticky_apply -.-> n_gui_bui_shared_h__row_owner_block_id
    n_gui_bui_sticky_c__sticky_apply -.-> n_src_shims_waapi_js__settle
```

## Structs

<a id="stick_ctx"></a>

### `stick_ctx`

`struct` | [gui/bui_sticky.c:12](../../gui/bui_sticky.c#L12)

```c
typedef struct stick_ctx
```

---

## Functions

<a id="sticky_apply"></a>

### `sticky_apply`

`function` | [gui/bui_sticky.c:90](../../gui/bui_sticky.c#L90)

```c
int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)
```

Moves the sticky boxes to where a window showing [view_top, view_top + view_h) of the page keeps them; 1 when something moved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `view_top` | `double` |  |  |
| `view_h` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sticky_apply`](#sticky_apply) (gui/bui_shared.h:707).

*Calls:* [`iscroll_views`](gui.bui_shared.h.md#iscroll_views), [`page_layout_at`](gui.bui_shared.h.md#page_layout_at), [`page_layout_count`](gui.bui_shared.h.md#page_layout_count), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`settle`](src.shims.waapi.js.md#settle)

---
