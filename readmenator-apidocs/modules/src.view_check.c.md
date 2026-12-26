# `src/view_check.c`

> Source: [src/view_check.c:1](../../src/view_check.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

view_check -- see include/view_check.h and spec/ipc_codec.md.

## Contents

- **Functions:** [`vck_links`](#vck_links)

## Functions

<a id="vck_links"></a>

### `vck_links`

`function` | [src/view_check.c:30](../../src/view_check.c#L30)

```c
int vck_links(pv_view *v)
```

Turns every link to a record that does not exist into "none" and checks that no box and no container is its own ancestor.

0; -1 when one is (or memory ran out): the view must be dropped whole.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`vck_links`](#vck_links) (include/view_check.h:18).

---
