# `src/css_computed_more.c`

> Source: [src/css_computed_more.c:1](../../src/css_computed_more.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`wr`](#wr), [`kw`](#kw)
- **Functions:** [`__attribute__`](#__attribute__), [`ccm_matrix`](#ccm_matrix), [`ccm_more`](#ccm_more)
- **Macros:** [`AT`](#at), [`IS`](#is)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wr
    <<struct>> wr
    class kw
    <<struct>> kw
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_computed_more_c__ccm_matrix(["ccm_matrix"])
    n_src_css_expand_fx_c__matrix["css_expand_fx.matrix"]
    n_src_css_computed_more_c__ccm_matrix -.-> n_src_css_expand_fx_c__matrix
```

## Structs

<a id="wr"></a>

### `wr`

`struct` | [src/css_computed_more.c:17](../../src/css_computed_more.c#L17)

```c
typedef struct wr { char *o; size_t n, cap; int bad; } wr;
```

---- output: all of it or nothing ----

---

<a id="kw"></a>

### `kw`

`struct` `const` | [src/css_computed_more.c:44](../../src/css_computed_more.c#L44)

```c
typedef struct kw { const char *prop; size_t at; const char *names[24]; } kw;
```

---- keywords ----

---

## Functions

<a id="__attribute__"></a>

### `__attribute__`

`function` | [src/css_computed_more.c:19](../../src/css_computed_more.c#L19)

```c
__attribute__((format(printf, 2, 3))) static void add(wr *w, const char *fmt, ...)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `printf` | `(format( , 2, 3))` |  |  |

---

<a id="ccm_matrix"></a>

### `ccm_matrix`

`function` | [src/css_computed_more.c:132](../../src/css_computed_more.c#L132)

```c
size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh)
```

v's transform group as matrix(…) for a box of bw x bh; its length, 0 when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `v` | `cmo_vals *` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ccm_matrix`](#ccm_matrix) (include/css_computed.h:34).

*Calls:* [`matrix`](src.css_expand_fx.c.md#matrix)

---

<a id="ccm_more"></a>

### `ccm_more`

`function` | [src/css_computed_more.c:291](../../src/css_computed_more.c#L291)

```c
size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)
```

The rest of the properties the cascade knows (src/css_computed_more.c); as ccm_get, which asks it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `ccm_input *` |  |  |
| `prop` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ccm_more`](#ccm_more) (include/css_computed.h:36).

---

## Macros

<a id="at"></a>

### `AT`

`macro` | [src/css_computed_more.c:45](../../src/css_computed_more.c#L45)

```c
#define AT(f)
```

---

<a id="is"></a>

### `IS`

`macro` | [src/css_computed_more.c:235](../../src/css_computed_more.c#L235)

```c
#define IS(x)
```

---
