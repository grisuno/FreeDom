# `src/link_sheets.c`

> Source: [src/link_sheets.c:1](../../src/link_sheets.c#L1) | language `c` | coverage 57.1% | [API index](../index.md)

## Contents

- **Structs:** [`lks_set`](#lks_set)
- **Functions:** [`lks_classify`](#lks_classify), [`lks_new`](#lks_new), [`lks_free`](#lks_free), [`lks_applies`](#lks_applies), [`lks_sync`](#lks_sync), [`lks_count`](#lks_count), [`lks_at`](#lks_at), [`lks_take_new`](#lks_take_new), [`lks_deliver`](#lks_deliver), [`lks_keep_source`](#lks_keep_source), [`lks_replace`](#lks_replace)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_link_sheets_c__lks_sync(["lks_sync"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_link_sheets_c__lks_sync -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="lks_set"></a>

### `lks_set`

`struct` | [src/link_sheets.c:11](../../src/link_sheets.c#L11)

```c
struct lks_set
```

---

## Functions

<a id="lks_classify"></a>

### `lks_classify`

`function` | [src/link_sheets.c:36](../../src/link_sheets.c#L36)

```c
lks_kind lks_classify(const char *rel, const char *href, const char *as)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rel` | `char *` |  |  |
| `href` | `char *` |  |  |
| `as` | `char *` |  |  |

**Returns:** `lks_kind`

---

<a id="lks_new"></a>

### `lks_new`

`function` | [src/link_sheets.c:54](../../src/link_sheets.c#L54)

```c
lks_set *lks_new(void)
```

**Returns:** `lks_set *`

---

<a id="lks_free"></a>

### `lks_free`

`function` | [src/link_sheets.c:60](../../src/link_sheets.c#L60)

```c
void lks_free(lks_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

---

<a id="lks_applies"></a>

### `lks_applies`

`function` | [src/link_sheets.c:70](../../src/link_sheets.c#L70)

```c
int lks_applies(const lks_entry *e)
```

Nonzero iff e contributes text to the cascade.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `lks_entry *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lks_applies`](#lks_applies) (include/link_sheets.h:75).

---

<a id="lks_sync"></a>

### `lks_sync`

`function` | [src/link_sheets.c:96](../../src/link_sheets.c#L96)

```c
int lks_sync(lks_set *s, const lks_item *items, size_t n)
```

Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id, state and text; the others are dropped; the rest start LKS_NEW.

Returns 1 when the composed text may have changed, 0 when it cannot have, -1 on OOM / NULL (set untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |
| `items` | `lks_item *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lks_sync`](#lks_sync) (include/link_sheets.h:55).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="lks_count"></a>

### `lks_count`

`function` | [src/link_sheets.c:144](../../src/link_sheets.c#L144)

```c
size_t lks_count(const lks_set *s)
```

The entries in tree order.

The pointer is valid until the next lks_sync.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`lks_count`](#lks_count) (include/link_sheets.h:58).

---

<a id="lks_at"></a>

### `lks_at`

`function` `const` | [src/link_sheets.c:146](../../src/link_sheets.c#L146)

```c
const lks_entry *lks_at(const lks_set *s, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `lks_entry *`

---

<a id="lks_take_new"></a>

### `lks_take_new`

`function` `const` | [src/link_sheets.c:150](../../src/link_sheets.c#L150)

```c
const lks_entry *lks_take_new(lks_set *s)
```

Moves the first LKS_NEW entry to LKS_PENDING and returns it, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

**Returns:** `lks_entry *`

> **Inherited:** Documentation from [`lks_take_new`](#lks_take_new) (include/link_sheets.h:62).

---

<a id="lks_deliver"></a>

### `lks_deliver`

`function` | [src/link_sheets.c:168](../../src/link_sheets.c#L168)

```c
int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)
```

The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.

Returns 0, or -1 when no such entry waits for one (a stale reply) or on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |
| `id` | `uint32_t` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lks_deliver`](#lks_deliver) (include/link_sheets.h:66).

---

<a id="lks_keep_source"></a>

### `lks_keep_source`

`function` | [src/link_sheets.c:188](../../src/link_sheets.c#L188)

```c
int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len)
```

Keeps src[0,len) as the author's text of READY sheet id (NULL = forget it).

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |
| `id` | `uint32_t` |  |  |
| `src` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lks_keep_source`](#lks_keep_source) (include/link_sheets.h:69).

---

<a id="lks_replace"></a>

### `lks_replace`

`function` | [src/link_sheets.c:199](../../src/link_sheets.c#L199)

```c
int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len)
```

Script edited READY sheet id: text[0,len) is what it contributes from now on.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |
| `id` | `uint32_t` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lks_replace`](#lks_replace) (include/link_sheets.h:72).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/link_sheets.c:4](../../src/link_sheets.c#L4)

```c
#define _GNU_SOURCE
```

link_sheets -- see include/link_sheets.h and spec/link_sheets.md.

---
