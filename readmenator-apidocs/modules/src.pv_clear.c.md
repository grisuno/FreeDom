# `src/pv_clear.c`

> Source: [src/pv_clear.c:1](../../src/pv_clear.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).

## Contents

- **Functions:** [`pv_clear_pass`](#pv_clear_pass)

## Functions

<a id="pv_clear_pass"></a>

### `pv_clear_pass`

`function` | [src/pv_clear.c:23](../../src/pv_clear.c#L23)

```c
int pv_clear_pass(pv_view *v, const pv_node_map *map)
```

Keeps `clear` on the first run of its block only. -1 on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `map` | `pv_node_map *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_clear_pass`](#pv_clear_pass) (src/page_view_internal.h:512).

---
