# `src/app_menu.c`

> Source: [src/app_menu.c:1](../../src/app_menu.c#L1) | language `c` | coverage 62.5% | [API index](../index.md)

## Contents

- **Functions:** [`am_count`](#am_count), [`am_item_at`](#am_item_at), [`am_row_of`](#am_row_of), [`am_compute`](#am_compute), [`am_hit`](#am_hit), [`am_step`](#am_step)
- **Macros:** [`AM_N`](#am_n)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_app_menu_c__am_compute(["am_compute"])
    n_src_app_menu_c__am_row_of(["am_row_of"])
    n_src_app_menu_c__am_compute --> n_src_app_menu_c__am_row_of
```

## Functions

<a id="am_count"></a>

### `am_count`

`function` | [src/app_menu.c:35](../../src/app_menu.c#L35)

```c
int am_count(void)
```

Number of rows (separators included).

**Returns:** `int`

> **Inherited:** Documentation from [`am_count`](#am_count) (include/app_menu.h:68).

---

<a id="am_item_at"></a>

### `am_item_at`

`function` `const` | [src/app_menu.c:37](../../src/app_menu.c#L37)

```c
const am_item *am_item_at(int row)
```

Row i, or NULL when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `row` | `int` |  |  |

**Returns:** `am_item *`

> **Inherited:** Documentation from [`am_item_at`](#am_item_at) (include/app_menu.h:71).

---

<a id="am_row_of"></a>

### `am_row_of`

`function` | [src/app_menu.c:41](../../src/app_menu.c#L41)

```c
int am_row_of(am_action a)
```

The row of an action (its first occurrence), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `am_action` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`am_row_of`](#am_row_of) (include/app_menu.h:74).

*Called by:* [`am_compute`](#am_compute)

---

<a id="am_compute"></a>

### `am_compute`

`function` | [src/app_menu.c:55](../../src/app_menu.c#L55)

```c
void am_compute(double right, double top, double max_h, am_layout *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `right` | `double` |  |  |
| `top` | `double` |  |  |
| `max_h` | `double` |  |  |
| `out` | `am_layout *` |  |  |

*Calls:* [`am_row_of`](#am_row_of)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_app_menu.c.md#llvmfuzzertestoneinput), [`menu_layout_of`](gui.bui_tabs.c.md#menu_layout_of)

---

<a id="am_hit"></a>

### `am_hit`

`function` | [src/app_menu.c:110](../../src/app_menu.c#L110)

```c
int am_hit(const am_layout *l, double x, double y, am_part *part)
```

The row under (x, y), or -1 outside the panel. *part (may be NULL) receives which part: AM_PART_ROW for an action row, a zoom part on the zoom row, AM_PART_NONE on a separator, the zoom row's gaps or the panel padding.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `am_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `part` | `am_part *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`am_hit`](#am_hit) (include/app_menu.h:84).

---

<a id="am_step"></a>

### `am_step`

`function` | [src/app_menu.c:131](../../src/app_menu.c#L131)

```c
int am_step(int row, int dir)
```

Keyboard focus: the next row in direction dir (+1 / -1) after `row` that is not a separator, wrapping around. row = -1 starts from the edge (dir +1 => first).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `row` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`am_step`](#am_step) (include/app_menu.h:88).

---

## Macros

<a id="am_n"></a>

### `AM_N`

`macro` | [src/app_menu.c:32](../../src/app_menu.c#L32)

```c
#define AM_N
```

---
