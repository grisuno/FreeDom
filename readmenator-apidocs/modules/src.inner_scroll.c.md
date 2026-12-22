# `src/inner_scroll.c`

> Source: [src/inner_scroll.c:1](../../src/inner_scroll.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

inner_scroll — offsets of the scroll containers inside a page (spec/inner_scroll.md).

Pure.

## Contents

- **Functions:** [`isc_clear`](#isc_clear), [`isc_get`](#isc_get), [`isc_set`](#isc_set), [`isc_clamp`](#isc_clamp), [`isc_can_move`](#isc_can_move), [`isc_thumb`](#isc_thumb), [`isc_from_thumb`](#isc_from_thumb), [`isc_stick`](#isc_stick)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_inner_scroll_c__isc_can_move(["isc_can_move"])
    n_src_inner_scroll_c__isc_clamp(["isc_clamp"])
    n_src_inner_scroll_c__isc_from_thumb(["isc_from_thumb"])
    n_src_inner_scroll_c__isc_can_move --> n_src_inner_scroll_c__isc_clamp
    n_src_inner_scroll_c__isc_from_thumb --> n_src_inner_scroll_c__isc_clamp
```

## Functions

<a id="isc_clear"></a>

### `isc_clear`

`function` | [src/inner_scroll.c:9](../../src/inner_scroll.c#L9)

```c
void isc_clear(isc_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |

---

<a id="isc_get"></a>

### `isc_get`

`function` | [src/inner_scroll.c:13](../../src/inner_scroll.c#L13)

```c
double isc_get(const isc_table *t, uint32_t node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |
| `node` | `uint32_t` |  |  |

**Returns:** `double`

---

<a id="isc_set"></a>

### `isc_set`

`function` | [src/inner_scroll.c:20](../../src/inner_scroll.c#L20)

```c
void isc_set(isc_table *t, uint32_t node, double top)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |
| `node` | `uint32_t` |  |  |
| `top` | `double` |  |  |

---

<a id="isc_clamp"></a>

### `isc_clamp`

`function` | [src/inner_scroll.c:34](../../src/inner_scroll.c#L34)

```c
double isc_clamp(double top, double max)
```

top brought into [0, max].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `double` |  |  |
| `max` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`isc_clamp`](#isc_clamp) (include/inner_scroll.h:35).

*Called by:* [`isc_can_move`](#isc_can_move), [`isc_from_thumb`](#isc_from_thumb)

---

<a id="isc_can_move"></a>

### `isc_can_move`

`function` | [src/inner_scroll.c:39](../../src/inner_scroll.c#L39)

```c
int isc_can_move(double top, double max, double delta)
```

1 when a container at top can still move in the direction of delta.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `double` |  |  |
| `max` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`isc_can_move`](#isc_can_move) (include/inner_scroll.h:38).

*Calls:* [`isc_clamp`](#isc_clamp)

---

<a id="isc_thumb"></a>

### `isc_thumb`

`function` | [src/inner_scroll.c:44](../../src/inner_scroll.c#L44)

```c
int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h)
```

The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is relative to the track.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `track_h` | `double` |  |  |
| `view_h` | `double` |  |  |
| `max` | `double` |  |  |
| `top` | `double` |  |  |
| `y` | `double *` |  |  |
| `h` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`isc_thumb`](#isc_thumb) (include/inner_scroll.h:42).

---

<a id="isc_from_thumb"></a>

### `isc_from_thumb`

`function` | [src/inner_scroll.c:55](../../src/inner_scroll.c#L55)

```c
double isc_from_thumb(double track_h, double thumb_h, double max, double y)
```

The offset a thumb of height thumb_h whose top is dragged to y stands for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `track_h` | `double` |  |  |
| `thumb_h` | `double` |  |  |
| `max` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`isc_from_thumb`](#isc_from_thumb) (include/inner_scroll.h:45).

*Calls:* [`isc_clamp`](#isc_clamp)

---

<a id="isc_stick"></a>

### `isc_stick`

`function` | [src/inner_scroll.c:61](../../src/inner_scroll.c#L61)

```c
double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom, double cb_top, double cb_bottom)
```

How far a sticky box of height h whose flow place is top moves (CSS Positioned 3 3.4): inset_top below the top of the scrollport [view_top, view_bottom), inset_bottom above its bottom (NAN: auto), and never out of its containing block [cb_top, cb_bottom).

The top edge wins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `double` |  |  |
| `h` | `double` |  |  |
| `view_top` | `double` |  |  |
| `view_bottom` | `double` |  |  |
| `inset_top` | `double` |  |  |
| `inset_bottom` | `double` |  |  |
| `cb_top` | `double` |  |  |
| `cb_bottom` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`isc_stick`](#isc_stick) (include/inner_scroll.h:50).

---
