# `include/inner_scroll.h`

> Source: [include/inner_scroll.h:1](../../include/inner_scroll.h#L1) | language `h` | coverage 46.7% | [API index](../index.md)

## Contents

- **Structs:** [`isc_entry`](#isc_entry), [`isc_table`](#isc_table)
- **Type Aliases:** [`node`](#node), [`e`](#e)
- **Functions:** [`isc_clear`](#isc_clear), [`isc_get`](#isc_get), [`isc_set`](#isc_set), [`isc_clamp`](#isc_clamp), [`isc_can_move`](#isc_can_move), [`isc_thumb`](#isc_thumb), [`isc_from_thumb`](#isc_from_thumb), [`isc_stick`](#isc_stick)
- **Macros:** [`ISC_MAX`](#isc_max), [`ISC_THUMB_MIN`](#isc_thumb_min)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class node
    <<type_alias>> node
    class isc_entry
    <<struct>> isc_entry
    class e
    <<type_alias>> e
    class isc_table
    <<struct>> isc_table
```

## Structs

<a id="isc_entry"></a>

### `isc_entry`

`struct` | [include/inner_scroll.h:22](../../include/inner_scroll.h#L22)

```c
typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry;
```

---

<a id="isc_table"></a>

### `isc_table`

`struct` | [include/inner_scroll.h:24](../../include/inner_scroll.h#L24)

```c
typedef struct isc_table
```

---

## Type Aliases

<a id="node"></a>

### `node`

`type_alias` | [include/inner_scroll.h:21](../../include/inner_scroll.h#L21)

```c
typedef struct isc_entry { uint32_t node;
```

px: shortest thumb that can still be grabbed

---

<a id="e"></a>

### `e`

`type_alias` | [include/inner_scroll.h:23](../../include/inner_scroll.h#L23)

```c
typedef struct isc_table { isc_entry e[ISC_MAX];
```

---

## Functions

<a id="isc_clear"></a>

### `isc_clear`

`function` | [include/inner_scroll.h:30](../../include/inner_scroll.h#L30)

```c
void isc_clear(isc_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_get"></a>

### `isc_get`

`function` | [include/inner_scroll.h:31](../../include/inner_scroll.h#L31)

```c
double isc_get(const isc_table *t, uint32_t node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |
| `node` | `uint32_t` |  |  |

**Returns:** `double`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_set"></a>

### `isc_set`

`function` | [include/inner_scroll.h:32](../../include/inner_scroll.h#L32)

```c
void isc_set(isc_table *t, uint32_t node, double top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `isc_table *` |  |  |
| `node` | `uint32_t` |  |  |
| `top` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_clamp"></a>

### `isc_clamp`

`function` | [include/inner_scroll.h:35](../../include/inner_scroll.h#L35)

```c
double isc_clamp(double top, double max);
```

top brought into [0, max].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `double` |  |  |
| `max` | `double` |  |  |

**Returns:** `double`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_can_move"></a>

### `isc_can_move`

`function` | [include/inner_scroll.h:38](../../include/inner_scroll.h#L38)

```c
int isc_can_move(double top, double max, double delta);
```

1 when a container at top can still move in the direction of delta.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `double` |  |  |
| `max` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_thumb"></a>

### `isc_thumb`

`function` | [include/inner_scroll.h:42](../../include/inner_scroll.h#L42)

```c
int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_from_thumb"></a>

### `isc_from_thumb`

`function` | [include/inner_scroll.h:45](../../include/inner_scroll.h#L45)

```c
double isc_from_thumb(double track_h, double thumb_h, double max, double y);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

<a id="isc_stick"></a>

### `isc_stick`

`function` | [include/inner_scroll.h:50](../../include/inner_scroll.h#L50)

```c
double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom, double cb_top, double cb_bottom);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_inner_scroll.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="isc_max"></a>

### `ISC_MAX`

`macro` | [include/inner_scroll.h:19](../../include/inner_scroll.h#L19)

```c
#define ISC_MAX
```

---

<a id="isc_thumb_min"></a>

### `ISC_THUMB_MIN`

`macro` | [include/inner_scroll.h:20](../../include/inner_scroll.h#L20)

```c
#define ISC_THUMB_MIN
```

containers of one page that remember an offset

---
