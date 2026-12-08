# `src/pv_canvas.c`

> Source: [src/pv_canvas.c:1](../../src/pv_canvas.c#L1) | language `c` | coverage 14.3% | [API index](../index.md)

## Contents

- **Functions:** [`pv_canvas_add`](#pv_canvas_add), [`pv_canvas_find`](#pv_canvas_find), [`pv_canvas_count`](#pv_canvas_count), [`pv_canvas_at`](#pv_canvas_at), [`pv_canvas_clear`](#pv_canvas_clear), [`pv_canvas_src_node`](#pv_canvas_src_node)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_canvas_c__pv_canvas_add(["pv_canvas_add"])
    n_src_pv_canvas_c__pv_canvas_find(["pv_canvas_find"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_canvas_c__pv_canvas_src_node(["pv_canvas_src_node"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_pv_canvas_c__pv_canvas_add --> n_src_pv_canvas_c__pv_canvas_find
    n_src_pv_canvas_c__pv_canvas_add -.-> n_src_wamr_glue_c__memcpy
    n_src_pv_canvas_c__pv_canvas_src_node -.-> n_src_css_color_c__strncmp
```

## Functions

<a id="pv_canvas_add"></a>

### `pv_canvas_add`

`function` | [src/pv_canvas.c:12](../../src/pv_canvas.c#L12)

```c
pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `node` | `int32_t` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `argb` | `uint8_t *` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_canvas_find`](#pv_canvas_find), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`rd_build`](src.render_doc.c.md#rd_build), [`child_attach_canvases`](src.tab_child_ev.c.md#child_attach_canvases)

---

<a id="pv_canvas_find"></a>

### `pv_canvas_find`

`function` `const` | [src/pv_canvas.c:37](../../src/pv_canvas.c#L37)

```c
const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `node` | `int32_t` |  |  |

**Returns:** `pv_canvas *`

*Called by:* [`pv_canvas_add`](#pv_canvas_add)

---

<a id="pv_canvas_count"></a>

### `pv_canvas_count`

`function` | [src/pv_canvas.c:43](../../src/pv_canvas.c#L43)

```c
size_t pv_canvas_count(const pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

---

<a id="pv_canvas_at"></a>

### `pv_canvas_at`

`function` `const` | [src/pv_canvas.c:45](../../src/pv_canvas.c#L45)

```c
const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_canvas *`

---

<a id="pv_canvas_clear"></a>

### `pv_canvas_clear`

`function` | [src/pv_canvas.c:49](../../src/pv_canvas.c#L49)

```c
void pv_canvas_clear(pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

---

<a id="pv_canvas_src_node"></a>

### `pv_canvas_src_node`

`function` | [src/pv_canvas.c:58](../../src/pv_canvas.c#L58)

```c
int32_t pv_canvas_src_node(const char *src)
```

The node id a canvas src names, or -1 when src is not a well-formed PV_CANVAS_SCHEME.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |

**Returns:** `int32_t`

> **Inherited:** Documentation from [`pv_canvas_src_node`](#pv_canvas_src_node) (include/page_view.h:1385).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

---
