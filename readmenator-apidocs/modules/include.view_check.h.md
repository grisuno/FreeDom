# `include/view_check.h`

> Source: [include/view_check.h:1](../../include/view_check.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`vck_links`](#vck_links)

## Functions

<a id="vck_links"></a>

### `vck_links`

`function` | [include/view_check.h:18](../../include/view_check.h#L18)

```c
int vck_links(pv_view *v);
```

Turns every link to a record that does not exist into "none" and checks that no box and no container is its own ancestor.

0; -1 when one is (or memory ran out): the view must be dropped whole.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Called by:* [`read_view`](src.tab_view_in.c.md#read_view)

---
