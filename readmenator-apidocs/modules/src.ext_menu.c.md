# `src/ext_menu.c`

> Source: [src/ext_menu.c:1](../../src/ext_menu.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

ext_menu (xu_) -- contextMenus items of an extension. spec/ext_menu.md.

## Contents

- **Structs:** [`xu_list`](#xu_list), [`xu_item`](#xu_item), [`xu_menu`](#xu_menu), [`walk`](#walk)
- **Functions:** [`xu_new`](#xu_new), [`xu_clear`](#xu_clear), [`xu_free`](#xu_free), [`xu_create`](#xu_create), [`xu_update`](#xu_update), [`xu_remove`](#xu_remove), [`xu_rows`](#xu_rows), [`xu_click`](#xu_click), [`xu_dump`](#xu_dump), [`xu_restore`](#xu_restore)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xu_list
    <<struct>> xu_list
    class xu_item
    <<struct>> xu_item
    class xu_menu
    <<struct>> xu_menu
    class walk
    <<struct>> walk
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_menu_c__xu_free(["xu_free"])
    n_src_ext_menu_c__xu_clear(["xu_clear"])
    n_src_ext_menu_c__xu_restore(["xu_restore"])
    n_src_ext_menu_c__xu_create(["xu_create"])
    n_src_ext_menu_c__xu_new(["xu_new"])
    n_gui_bui_stack_c__fill["bui_stack.fill"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_ext_menu_c__xu_update(["xu_update"])
    n_src_ext_menu_c__xu_click(["xu_click"])
    n_include_ext_buf_h__xb_puts["ext_buf.xb_puts"]
    n_src_ext_menu_c__xu_dump(["xu_dump"])
    n_src_ext_menu_c__xu_free --> n_src_ext_menu_c__xu_clear
    n_src_ext_menu_c__xu_restore --> n_src_ext_menu_c__xu_create
    n_src_ext_menu_c__xu_restore --> n_src_ext_menu_c__xu_free
    n_src_ext_menu_c__xu_restore --> n_src_ext_menu_c__xu_new
    n_src_ext_menu_c__xu_create -.-> n_gui_bui_stack_c__fill
    n_src_ext_menu_c__xu_create -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_menu_c__xu_update -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_menu_c__xu_click -.-> n_include_ext_buf_h__xb_puts
    n_src_ext_menu_c__xu_dump -.-> n_include_ext_buf_h__xb_puts
    n_src_ext_menu_c__xu_restore -.-> n_src_json_lite_c__jsl_type_of
```

## Structs

<a id="xu_list"></a>

### `xu_list`

`struct` | [src/ext_menu.c:10](../../src/ext_menu.c#L10)

```c
typedef struct xu_list { char **v; size_t n; } xu_list;
```

---

<a id="xu_item"></a>

### `xu_item`

`struct` | [src/ext_menu.c:12](../../src/ext_menu.c#L12)

```c
typedef struct xu_item
```

---

<a id="xu_menu"></a>

### `xu_menu`

`struct` | [src/ext_menu.c:21](../../src/ext_menu.c#L21)

```c
struct xu_menu { xu_item *v; size_t n, cap; };
```

---

<a id="walk"></a>

### `walk`

`struct` `const` | [src/ext_menu.c:297](../../src/ext_menu.c#L297)

```c
typedef struct walk { const xu_menu *m; const xu_ctx *c; xu_row *rows; size_t cap, n; } walk;
```

---

## Functions

<a id="xu_new"></a>

### `xu_new`

`function` | [src/ext_menu.c:54](../../src/ext_menu.c#L54)

```c
xu_menu *xu_new(void)
```

**Returns:** `xu_menu *`

*Called by:* [`xu_restore`](#xu_restore)

---

<a id="xu_clear"></a>

### `xu_clear`

`function` | [src/ext_menu.c:56](../../src/ext_menu.c#L56)

```c
void xu_clear(xu_menu *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

*Called by:* [`xu_free`](#xu_free)

---

<a id="xu_free"></a>

### `xu_free`

`function` | [src/ext_menu.c:62](../../src/ext_menu.c#L62)

```c
void xu_free(xu_menu *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

*Calls:* [`xu_clear`](#xu_clear)

*Called by:* [`xu_restore`](#xu_restore)

---

<a id="xu_create"></a>

### `xu_create`

`function` | [src/ext_menu.c:183](../../src/ext_menu.c#L183)

```c
int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why)
```

The API calls, on nodes of a parsed call.

0, or -1 with *why the message and nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `props` | `int` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xu_create`](#xu_create) (include/ext_menu.h:48).

*Calls:* [`fill`](gui.bui_stack.c.md#fill), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

*Called by:* [`xu_restore`](#xu_restore)

---

<a id="xu_update"></a>

### `xu_update`

`function` | [src/ext_menu.c:210](../../src/ext_menu.c#L210)

```c
int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `id` | `int` |  |  |
| `props` | `int` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

<a id="xu_remove"></a>

### `xu_remove`

`function` | [src/ext_menu.c:231](../../src/ext_menu.c#L231)

```c
int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `id` | `int` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

---

<a id="xu_rows"></a>

### `xu_rows`

`function` | [src/ext_menu.c:323](../../src/ext_menu.c#L323)

```c
size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap)
```

The rows a click shows, at most cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |
| `c` | `xu_ctx *` |  |  |
| `rows` | `xu_row *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`xu_rows`](#xu_rows) (include/ext_menu.h:53).

---

<a id="xu_click"></a>

### `xu_click`

`function` | [src/ext_menu.c:346](../../src/ext_menu.c#L346)

```c
char *xu_click(xu_menu *m, const char *id, const xu_ctx *c)
```

The user chose id: its new state, and the `info` object as JSON (owned).

NULL when it is no longer there to be chosen.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |
| `id` | `char *` |  |  |
| `c` | `xu_ctx *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xu_click`](#xu_click) (include/ext_menu.h:57).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xu_dump"></a>

### `xu_dump`

`function` | [src/ext_menu.c:416](../../src/ext_menu.c#L416)

```c
char *xu_dump(const xu_menu *m)
```

All the items as JSON (owned), NULL when there are none; and back, NULL when it is not that.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xu_dump`](#xu_dump) (include/ext_menu.h:60).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xu_restore"></a>

### `xu_restore`

`function` | [src/ext_menu.c:428](../../src/ext_menu.c#L428)

```c
xu_menu *xu_restore(const char *json, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `json` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `xu_menu *`

*Calls:* [`xu_create`](#xu_create), [`xu_free`](#xu_free), [`xu_new`](#xu_new), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---
