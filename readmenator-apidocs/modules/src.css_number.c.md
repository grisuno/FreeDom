# `src/css_number.c`

> Source: [src/css_number.c:1](../../src/css_number.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`cnum`](#cnum)
- **Functions:** [`css_fold_numbers`](#css_fold_numbers)
- **Macros:** [`CNUM_DEPTH_MAX`](#cnum_depth_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_number_c__css_fold_numbers(["css_fold_numbers"])
    n_include_cookie_h__value["cookie.value"]
    n_include_css_select_h__csel_lower_ch["css_select.csel_lower_ch"]
    n_src_css_number_c__css_fold_numbers -.-> n_include_cookie_h__value
    n_src_css_number_c__css_fold_numbers -.-> n_include_css_select_h__csel_lower_ch
```

## Structs

<a id="cnum"></a>

### `cnum`

`struct` `const` | [src/css_number.c:13](../../src/css_number.c#L13)

```c
typedef struct cnum { const char *p; int depth; } cnum;
```

---

## Functions

<a id="css_fold_numbers"></a>

### `css_fold_numbers`

`function` | [src/css_number.c:91](../../src/css_number.c#L91)

```c
int css_fold_numbers(const char *val, char *out, size_t cap)
```

Rewrites each math function of plain numbers in val as its value.

1 when it changed something.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_fold_numbers`](#css_fold_numbers) (src/css_internal.h:459).

*Calls:* [`value`](include.cookie.h.md#value), [`csel_lower_ch`](include.css_select.h.md#csel_lower_ch)

---

## Macros

<a id="cnum_depth_max"></a>

### `CNUM_DEPTH_MAX`

`macro` | [src/css_number.c:11](../../src/css_number.c#L11)

```c
#define CNUM_DEPTH_MAX
```

---
