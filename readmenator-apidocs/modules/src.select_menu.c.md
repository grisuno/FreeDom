# `src/select_menu.c`

> Source: [src/select_menu.c:1](../../src/select_menu.c#L1) | language `c` | coverage 69.2% | [API index](../index.md)

## Contents

- **Functions:** [`sm_append`](#sm_append), [`sm_parse`](#sm_parse), [`sm_current`](#sm_current), [`sm_pickable`](#sm_pickable), [`sm_step`](#sm_step), [`sm_type`](#sm_type), [`sm_place`](#sm_place), [`sm_scroll`](#sm_scroll), [`sm_row_at`](#sm_row_at)
- **Macros:** [`SEP_VALUE`](#sep_value), [`SEP_LABEL`](#sep_label), [`SM_MAX_BYTES`](#sm_max_bytes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_select_menu_c__sm_step(["sm_step"])
    n_src_select_menu_c__sm_pickable(["sm_pickable"])
    n_src_select_menu_c__sm_type(["sm_type"])
    n_src_shims_dom_more_js__low["dom_more.low"]
    n_src_select_menu_c__sm_step --> n_src_select_menu_c__sm_pickable
    n_src_select_menu_c__sm_type --> n_src_select_menu_c__sm_pickable
    n_src_select_menu_c__sm_type -.-> n_src_shims_dom_more_js__low
```

## Functions

<a id="sm_append"></a>

### `sm_append`

`function` | [src/select_menu.c:15](../../src/select_menu.c#L15)

```c
int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen)
```

Appends one record; control bytes become spaces.

0, or -1 when out of memory or past SM_MAX_ROWS records' worth of space (the string is then as before).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `sm_buf *` |  |  |
| `flags` | `unsigned` |  |  |
| `value` | `char *` |  |  |
| `vlen` | `size_t` |  |  |
| `label` | `char *` |  |  |
| `llen` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_append`](#sm_append) (include/select_menu.h:36).

---

<a id="sm_parse"></a>

### `sm_parse`

`function` | [src/select_menu.c:57](../../src/select_menu.c#L57)

```c
size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)
```

The records of opts in order, up to cap in out (NULL to count).

Returns how many there are, at most SM_MAX_ROWS. NULL opts has none. visible: hidden ones are left out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `opts` | `char *` |  |  |
| `visible` | `int` |  |  |
| `out` | `sm_opt *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`sm_parse`](#sm_parse) (include/select_menu.h:40).

---

<a id="sm_current"></a>

### `sm_current`

`function` | [src/select_menu.c:70](../../src/select_menu.c#L70)

```c
int sm_current(const char *opts, int choice, sm_opt *out)
```

The option a select shows and submits: number [`choice`](src.shims.svg_attrs.js.md#choice) when it is one (what the user picked), else the last selected, else the first enabled.

1 and *out, or 0 when it has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `opts` | `char *` |  |  |
| `choice` | `int` |  |  |
| `out` | `sm_opt *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_current`](#sm_current) (include/select_menu.h:44).

---

<a id="sm_pickable"></a>

### `sm_pickable`

`function` | [src/select_menu.c:85](../../src/select_menu.c#L85)

```c
int sm_pickable(const sm_opt *o)
```

1 when row i can be picked.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `sm_opt *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_pickable`](#sm_pickable) (include/select_menu.h:47).

*Called by:* [`sm_step`](#sm_step), [`sm_type`](#sm_type)

---

<a id="sm_step"></a>

### `sm_step`

`function` | [src/select_menu.c:87](../../src/select_menu.c#L87)

```c
int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)
```

The next pickable row from [`from`](include.smooth_scroll.h.md#from) in direction dir (+-1), n steps; stays at the last one it can reach. from -1 starts before the first.

Returns from when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `sm_opt *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `int` |  |  |
| `dir` | `int` |  |  |
| `steps` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_step`](#sm_step) (include/select_menu.h:51).

*Calls:* [`sm_pickable`](#sm_pickable)

---

<a id="sm_type"></a>

### `sm_type`

`function` | [src/select_menu.c:102](../../src/select_menu.c#L102)

```c
int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)
```

The row typing `prefix` goes to, looking from [`from`](include.smooth_scroll.h.md#from) on and around (ASCII case ignored), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `sm_opt *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `int` |  |  |
| `prefix` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_type`](#sm_type) (include/select_menu.h:54).

*Calls:* [`sm_pickable`](#sm_pickable), [`low`](src.shims.dom_more.js.md#low)

---

<a id="sm_place"></a>

### `sm_place`

`function` | [src/select_menu.c:117](../../src/select_menu.c#L117)

```c
int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double vy, double vw, double vh, sm_box *out)
```

Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area (vx, vy, vw, vh).

0, or -1 when nothing fits or a number is not finite.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ax` | `double` |  |  |
| `ay` | `double` |  |  |
| `aw` | `double` |  |  |
| `ah` | `double` |  |  |
| `want_w` | `double` |  |  |
| `n` | `size_t` |  |  |
| `row_h` | `double` |  |  |
| `vx` | `double` |  |  |
| `vy` | `double` |  |  |
| `vw` | `double` |  |  |
| `vh` | `double` |  |  |
| `out` | `sm_box *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_place`](#sm_place) (include/select_menu.h:64).

---

<a id="sm_scroll"></a>

### `sm_scroll`

`function` | [src/select_menu.c:139](../../src/select_menu.c#L139)

```c
size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)
```

The first row shown so that `row` is in view, from the current first.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `sm_box *` |  |  |
| `n` | `size_t` |  |  |
| `first` | `size_t` |  |  |
| `row` | `int` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`sm_scroll`](#sm_scroll) (include/select_menu.h:68).

---

<a id="sm_row_at"></a>

### `sm_row_at`

`function` | [src/select_menu.c:146](../../src/select_menu.c#L146)

```c
int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)
```

The row under (px, py), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `sm_box *` |  |  |
| `n` | `size_t` |  |  |
| `first` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sm_row_at`](#sm_row_at) (include/select_menu.h:71).

---

## Macros

<a id="sep_value"></a>

### `SEP_VALUE`

`macro` | [src/select_menu.c:7](../../src/select_menu.c#L7)

```c
#define SEP_VALUE
```

---

<a id="sep_label"></a>

### `SEP_LABEL`

`macro` | [src/select_menu.c:8](../../src/select_menu.c#L8)

```c
#define SEP_LABEL
```

---

<a id="sm_max_bytes"></a>

### `SM_MAX_BYTES`

`macro` | [src/select_menu.c:9](../../src/select_menu.c#L9)

```c
#define SM_MAX_BYTES
```

---
