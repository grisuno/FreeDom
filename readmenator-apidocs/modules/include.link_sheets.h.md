# `include/link_sheets.h`

> Source: [include/link_sheets.h:1](../../include/link_sheets.h#L1) | language `h` | coverage 52.9% | [API index](../index.md)

## Contents

- **Structs:** [`lks_item`](#lks_item), [`lks_entry`](#lks_entry)
- **Type Aliases:** [`id`](#id), [`lks_set`](#lks_set)
- **Functions:** [`lks_new`](#lks_new), [`lks_free`](#lks_free), [`lks_sync`](#lks_sync), [`lks_count`](#lks_count), [`lks_at`](#lks_at), [`lks_take_new`](#lks_take_new), [`lks_deliver`](#lks_deliver), [`lks_keep_source`](#lks_keep_source), [`lks_replace`](#lks_replace), [`lks_applies`](#lks_applies)
- **Macros:** [`LKS_MAX`](#lks_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class lks_item
    <<struct>> lks_item
    class lks_item_node
    <<type_alias>> lks_item_node
    class id
    <<type_alias>> id
    class lks_entry
    <<struct>> lks_entry
    class lks_set
    <<type_alias>> lks_set
```

## Structs

<a id="lks_item"></a>

### `lks_item`

`struct` | [include/link_sheets.h:25](../../include/link_sheets.h#L25)

```c
typedef struct lks_item
```

One connected link, in tree order.

Strings are borrowed.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`node`](#lks_item-node) | type_alias | One connected link, in tree order. |

<a id="lks_item-node"></a>

#### `lks_item.node`

`type_alias` | [include/link_sheets.h:25](../../include/link_sheets.h#L25)

```c
typedef struct lks_item { uint32_t node;
```

One connected link, in tree order.

Strings are borrowed.

---

<a id="lks_entry"></a>

### `lks_entry`

`struct` | [include/link_sheets.h:33](../../include/link_sheets.h#L33)

```c
typedef struct lks_entry
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [include/link_sheets.h:32](../../include/link_sheets.h#L32)

```c
typedef struct lks_entry { uint32_t id;
```

---

<a id="lks_set"></a>

### `lks_set`

`type_alias` | [include/link_sheets.h:46](../../include/link_sheets.h#L46)

```c
typedef struct lks_set lks_set;
```

---

## Functions

<a id="lks_new"></a>

### `lks_new`

`function` | [include/link_sheets.h:49](../../include/link_sheets.h#L49)

```c
lks_set *lks_new(void);
```

**Returns:** `lks_set *`

*Called by:* [`window`](src.tab_child_css.c.md#window)

---

<a id="lks_free"></a>

### `lks_free`

`function` | [include/link_sheets.h:50](../../include/link_sheets.h#L50)

```c
void lks_free(lks_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

*Called by:* [`child_links_free`](src.tab_child_css.c.md#child_links_free)

---

<a id="lks_sync"></a>

### `lks_sync`

`function` | [include/link_sheets.h:55](../../include/link_sheets.h#L55)

```c
int lks_sync(lks_set *s, const lks_item *items, size_t n);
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

---

<a id="lks_count"></a>

### `lks_count`

`function` | [include/link_sheets.h:58](../../include/link_sheets.h#L58)

```c
size_t lks_count(const lks_set *s);
```

The entries in tree order.

The pointer is valid until the next lks_sync.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

**Returns:** `size_t`

---

<a id="lks_at"></a>

### `lks_at`

`function` `const` | [include/link_sheets.h:59](../../include/link_sheets.h#L59)

```c
const lks_entry *lks_at(const lks_set *s, size_t i);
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

`function` `const` | [include/link_sheets.h:62](../../include/link_sheets.h#L62)

```c
const lks_entry *lks_take_new(lks_set *s);
```

Moves the first LKS_NEW entry to LKS_PENDING and returns it, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lks_set *` |  |  |

**Returns:** `lks_entry *`

*Called by:* [`child_links_sync`](src.tab_child_css.c.md#child_links_sync), [`window`](src.tab_child_css.c.md#window)

---

<a id="lks_deliver"></a>

### `lks_deliver`

`function` | [include/link_sheets.h:66](../../include/link_sheets.h#L66)

```c
int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);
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

*Called by:* [`window`](src.tab_child_css.c.md#window)

---

<a id="lks_keep_source"></a>

### `lks_keep_source`

`function` | [include/link_sheets.h:69](../../include/link_sheets.h#L69)

```c
int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);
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

*Called by:* [`TAB_EXT_PATH_CAP`](src.tab_child_css.c.md#tab_ext_path_cap)

---

<a id="lks_replace"></a>

### `lks_replace`

`function` | [include/link_sheets.h:72](../../include/link_sheets.h#L72)

```c
int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);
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

---

<a id="lks_applies"></a>

### `lks_applies`

`function` | [include/link_sheets.h:75](../../include/link_sheets.h#L75)

```c
int lks_applies(const lks_entry *e);
```

Nonzero iff e contributes text to the cascade.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `lks_entry *` |  |  |

**Returns:** `int`

---

## Macros

<a id="lks_max"></a>

### `LKS_MAX`

`macro` | [include/link_sheets.h:16](../../include/link_sheets.h#L16)

```c
#define LKS_MAX
```

---
