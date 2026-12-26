# `src/data_refs.c`

> Source: [src/data_refs.c:1](../../src/data_refs.c#L1) | language `c` | coverage 62.5% | [API index](../index.md)

data_refs -- see include/data_refs.h and spec/data_refs.md.

## Contents

- **Functions:** [`dr_is_ref`](#dr_is_ref), [`dr_find`](#dr_find), [`dr_add`](#dr_add), [`dr_clear`](#dr_clear), [`dr_lift`](#dr_lift), [`dr_expand`](#dr_expand)
- **Macros:** [`IMG_LEN`](#img_len)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_data_refs_c__dr_find(["dr_find"])
    n_src_data_refs_c__dr_is_ref(["dr_is_ref"])
    n_src_data_refs_c__dr_lift(["dr_lift"])
    n_src_data_refs_c__dr_add(["dr_add"])
    n_src_data_refs_c__dr_expand(["dr_expand"])
    n_src_data_refs_c__IMG_LEN(["IMG_LEN"])
    n_src_csp_internal_h__is_ws["csp_internal.is_ws"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_data_refs_c__dr_find --> n_src_data_refs_c__dr_is_ref
    n_src_data_refs_c__dr_lift --> n_src_data_refs_c__dr_add
    n_src_data_refs_c__dr_expand --> n_src_data_refs_c__dr_is_ref
    n_src_data_refs_c__IMG_LEN -.-> n_src_csp_internal_h__is_ws
    n_src_data_refs_c__dr_is_ref -.-> n_src_css_color_c__strncmp
    n_src_data_refs_c__dr_add -.-> n_src_wamr_glue_c__memcpy
    n_src_data_refs_c__dr_lift -.-> n_src_wamr_glue_c__memcpy
    n_src_data_refs_c__dr_expand -.-> n_src_css_color_c__strncmp
```

## Functions

<a id="dr_is_ref"></a>

### `dr_is_ref`

`function` | [src/data_refs.c:26](../../src/data_refs.c#L26)

```c
int dr_is_ref(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`dr_expand`](#dr_expand), [`dr_find`](#dr_find)

---

<a id="dr_find"></a>

### `dr_find`

`function` `const` | [src/data_refs.c:28](../../src/data_refs.c#L28)

```c
const char *dr_find(const dr_table *t, const char *ref)
```

The content behind a reference; NULL when ref is none, or not of this table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `ref` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dr_find`](#dr_find) (include/data_refs.h:36).

*Calls:* [`dr_is_ref`](#dr_is_ref)

---

<a id="dr_add"></a>

### `dr_add`

`function` `const` | [src/data_refs.c:34](../../src/data_refs.c#L34)

```c
const char *dr_add(dr_table *t, const char *url, size_t len)
```

Stores url[0, len) once.

Its reference (borrowed from t), or NULL when refused: not a data:image/ URL, an embedded NUL, the table full, OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dr_add`](#dr_add) (include/data_refs.h:33).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`dr_lift`](#dr_lift)

---

<a id="dr_clear"></a>

### `dr_clear`

`function` | [src/data_refs.c:62](../../src/data_refs.c#L62)

```c
void dr_clear(dr_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |

---

<a id="dr_lift"></a>

### `dr_lift`

`function` | [src/data_refs.c:147](../../src/data_refs.c#L147)

```c
char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)
```

css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text (*outlen bytes), or NULL when there is nothing to replace (or OOM) and css stands as it is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dr_lift`](#dr_lift) (include/data_refs.h:42).

*Calls:* [`dr_add`](#dr_add), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="dr_expand"></a>

### `dr_expand`

`function` | [src/data_refs.c:181](../../src/data_refs.c#L181)

```c
int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)
```

text with every reference of t written out again.

Length, or -1 (out empty) when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `text` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dr_expand`](#dr_expand) (include/data_refs.h:45).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`dr_is_ref`](#dr_is_ref)

---

## Macros

<a id="img_len"></a>

### `IMG_LEN`

`macro` | [src/data_refs.c:10](../../src/data_refs.c#L10)

```c
#define IMG_LEN
```

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws)

---
