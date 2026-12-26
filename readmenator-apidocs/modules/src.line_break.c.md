# `src/line_break.c`

> Source: [src/line_break.c:1](../../src/line_break.c#L1) | language `c` | coverage 91.7% | [API index](../index.md)

line_break.c - see line_break.h and spec/line_break.md.

## Contents

- **Structs:** [`lbk_range`](#lbk_range)
- **Functions:** [`lbk_init`](#lbk_init), [`lbk_next`](#lbk_next), [`lbk_between`](#lbk_between), [`lbk_last`](#lbk_last), [`lbk_soft_hyphen`](#lbk_soft_hyphen)
- **Macros:** [`F_ZWJ`](#f_zwj), [`F_RI_ODD`](#f_ri_odd), [`F_WIDE`](#f_wide), [`F_NUM`](#f_num), [`F_LEAD`](#f_lead)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_line_break_c__lbk_between(["lbk_between"])
    n_src_line_break_c__lbk_last(["lbk_last"])
    n_src_line_break_c__lbk_init(["lbk_init"])
    n_src_line_break_c__lbk_next(["lbk_next"])
    n_include_dbg_core_h__breaks["dbg_core.breaks"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_line_break_c__lbk_between --> n_src_line_break_c__lbk_last
    n_src_line_break_c__lbk_last --> n_src_line_break_c__lbk_init
    n_src_line_break_c__lbk_last --> n_src_line_break_c__lbk_next
    n_src_line_break_c__lbk_next -.-> n_include_dbg_core_h__breaks
    n_src_line_break_c__lbk_between -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="lbk_range"></a>

### `lbk_range`

`struct` | [src/line_break.c:12](../../src/line_break.c#L12)

```c
typedef struct { uint32_t lo, hi; unsigned char c; } lbk_range;
```

---

## Functions

<a id="lbk_init"></a>

### `lbk_init`

`function` | [src/line_break.c:211](../../src/line_break.c#L211)

```c
void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all)
```

Starts at s[0, n), which holds no space.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `lbk_iter *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

> **Inherited:** Documentation from [`lbk_init`](#lbk_init) (include/line_break.h:25).

*Called by:* [`lbk_last`](#lbk_last)

---

<a id="lbk_next"></a>

### `lbk_next`

`function` | [src/line_break.c:215](../../src/line_break.c#L215)

```c
size_t lbk_next(lbk_iter *it)
```

Byte offset of the next opportunity: strictly growing, on a code point boundary, n at the end of the text and ever after.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `lbk_iter *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`lbk_next`](#lbk_next) (include/line_break.h:29).

*Calls:* [`breaks`](include.dbg_core.h.md#breaks)

*Called by:* [`lbk_last`](#lbk_last)

---

<a id="lbk_between"></a>

### `lbk_between`

`function` | [src/line_break.c:250](../../src/line_break.c#L250)

```c
int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all)
```

1 when a line may break between the end of a and the start of b, two pieces of one word that different inline elements hold.

An empty piece never breaks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `na` | `size_t` |  |  |
| `b` | `char *` |  |  |
| `nb` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lbk_between`](#lbk_between) (include/line_break.h:33).

*Calls:* [`lbk_last`](#lbk_last), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="lbk_last"></a>

### `lbk_last`

`function` | [src/line_break.c:263](../../src/line_break.c#L263)

```c
size_t lbk_last(const char *s, size_t n, int keep_all)
```

Offset of the last opportunity inside s[0, n), 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`lbk_last`](#lbk_last) (include/line_break.h:36).

*Calls:* [`lbk_init`](#lbk_init), [`lbk_next`](#lbk_next)

*Called by:* [`lbk_between`](#lbk_between)

---

<a id="lbk_soft_hyphen"></a>

### `lbk_soft_hyphen`

`function` | [src/line_break.c:271](../../src/line_break.c#L271)

```c
int lbk_soft_hyphen(const char *s, size_t cut)
```

1 when s[0, cut) ends with a soft hyphen, which shows a hyphen when the line breaks there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `cut` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lbk_soft_hyphen`](#lbk_soft_hyphen) (include/line_break.h:39).

---

## Macros

<a id="f_zwj"></a>

### `F_ZWJ`

`macro` | [src/line_break.c:165](../../src/line_break.c#L165)

```c
#define F_ZWJ
```

lbk_iter.flags

---

<a id="f_ri_odd"></a>

### `F_RI_ODD`

`macro` | [src/line_break.c:166](../../src/line_break.c#L166)

```c
#define F_RI_ODD
```

the last code point was a ZWJ: it joins what follows (LB8a)

---

<a id="f_wide"></a>

### `F_WIDE`

`macro` | [src/line_break.c:167](../../src/line_break.c#L167)

```c
#define F_WIDE
```

an odd number of regional indicators so far (LB30a)

---

<a id="f_num"></a>

### `F_NUM`

`macro` | [src/line_break.c:168](../../src/line_break.c#L168)

```c
#define F_NUM
```

the last base is an East Asian wide opening or closing mark (LB30)

---

<a id="f_lead"></a>

### `F_LEAD`

`macro` | [src/line_break.c:169](../../src/line_break.c#L169)

```c
#define F_LEAD
```

inside a number: digits, then only SY and IS (LB25)

---
