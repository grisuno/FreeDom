# `include/select_menu.h`

> Source: [include/select_menu.h:1](../../include/select_menu.h#L1) | language `h` | coverage 52.4% | [API index](../index.md)

## Contents

- **Structs:** [`sm_opt`](#sm_opt), [`sm_buf`](#sm_buf), [`sm_box`](#sm_box)
- **Type Aliases:** [`h`](#h)
- **Functions:** [`sm_append`](#sm_append), [`sm_parse`](#sm_parse), [`sm_current`](#sm_current), [`sm_pickable`](#sm_pickable), [`sm_step`](#sm_step), [`sm_type`](#sm_type), [`sm_place`](#sm_place), [`sm_scroll`](#sm_scroll), [`sm_row_at`](#sm_row_at)
- **Macros:** [`SM_SELECTED`](#sm_selected), [`SM_DISABLED`](#sm_disabled), [`SM_GROUP`](#sm_group), [`SM_IN_GROUP`](#sm_in_group), [`SM_HIDDEN`](#sm_hidden), [`SM_FLAGS`](#sm_flags), [`SM_MAX_ROWS`](#sm_max_rows)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sm_opt
    <<struct>> sm_opt
    class sm_buf
    <<struct>> sm_buf
    class h
    <<type_alias>> h
    class sm_box
    <<struct>> sm_box
```

## Structs

<a id="sm_opt"></a>

### `sm_opt`

`struct` | [include/select_menu.h:24](../../include/select_menu.h#L24)

```c
typedef struct sm_opt
```

---

<a id="sm_buf"></a>

### `sm_buf`

`struct` | [include/select_menu.h:32](../../include/select_menu.h#L32)

```c
typedef struct sm_buf { char *s; size_t n, cap; } sm_buf;
```

A growing options string.

Zero it to start; free(s) when done.

---

<a id="sm_box"></a>

### `sm_box`

`struct` | [include/select_menu.h:56](../../include/select_menu.h#L56)

```c
typedef struct sm_box
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [include/select_menu.h:55](../../include/select_menu.h#L55)

```c
typedef struct sm_box { double x, y, w, h;
```

---

## Functions

<a id="sm_append"></a>

### `sm_append`

`function` | [include/select_menu.h:36](../../include/select_menu.h#L36)

```c
int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_parse"></a>

### `sm_parse`

`function` | [include/select_menu.h:40](../../include/select_menu.h#L40)

```c
size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_current"></a>

### `sm_current`

`function` | [include/select_menu.h:44](../../include/select_menu.h#L44)

```c
int sm_current(const char *opts, int choice, sm_opt *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_pickable"></a>

### `sm_pickable`

`function` | [include/select_menu.h:47](../../include/select_menu.h#L47)

```c
int sm_pickable(const sm_opt *o);
```

1 when row i can be picked.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `sm_opt *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_step"></a>

### `sm_step`

`function` | [include/select_menu.h:51](../../include/select_menu.h#L51)

```c
int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_type"></a>

### `sm_type`

`function` | [include/select_menu.h:54](../../include/select_menu.h#L54)

```c
int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_place"></a>

### `sm_place`

`function` | [include/select_menu.h:64](../../include/select_menu.h#L64)

```c
int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double vy, double vw, double vh, sm_box *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_scroll"></a>

### `sm_scroll`

`function` | [include/select_menu.h:68](../../include/select_menu.h#L68)

```c
size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

<a id="sm_row_at"></a>

### `sm_row_at`

`function` | [include/select_menu.h:71](../../include/select_menu.h#L71)

```c
int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_select_menu.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="sm_selected"></a>

### `SM_SELECTED`

`macro` | [include/select_menu.h:15](../../include/select_menu.h#L15)

```c
#define SM_SELECTED
```

---

<a id="sm_disabled"></a>

### `SM_DISABLED`

`macro` | [include/select_menu.h:16](../../include/select_menu.h#L16)

```c
#define SM_DISABLED
```

---

<a id="sm_group"></a>

### `SM_GROUP`

`macro` | [include/select_menu.h:17](../../include/select_menu.h#L17)

```c
#define SM_GROUP
```

---

<a id="sm_in_group"></a>

### `SM_IN_GROUP`

`macro` | [include/select_menu.h:18](../../include/select_menu.h#L18)

```c
#define SM_IN_GROUP
```

an <optgroup>'s label: not an option

---

<a id="sm_hidden"></a>

### `SM_HIDDEN`

`macro` | [include/select_menu.h:19](../../include/select_menu.h#L19)

```c
#define SM_HIDDEN
```

---

<a id="sm_flags"></a>

### `SM_FLAGS`

`macro` | [include/select_menu.h:20](../../include/select_menu.h#L20)

```c
#define SM_FLAGS
```

---

<a id="sm_max_rows"></a>

### `SM_MAX_ROWS`

`macro` | [include/select_menu.h:22](../../include/select_menu.h#L22)

```c
#define SM_MAX_ROWS
```

---
