# `include/ext_menu.h`

> Source: [include/ext_menu.h:1](../../include/ext_menu.h#L1) | language `h` | coverage 34.8% | [API index](../index.md)

## Contents

- **Structs:** [`xu_ctx`](#xu_ctx), [`xu_row`](#xu_row)
- **Enums:** [`xu_type`](#xu_type)
- **Type Aliases:** [`xu_menu`](#xu_menu), [`on`](#on), [`label`](#label)
- **Functions:** [`xu_new`](#xu_new), [`xu_free`](#xu_free), [`xu_clear`](#xu_clear), [`xu_create`](#xu_create), [`xu_update`](#xu_update), [`xu_remove`](#xu_remove), [`xu_rows`](#xu_rows), [`xu_click`](#xu_click), [`xu_dump`](#xu_dump), [`xu_restore`](#xu_restore)
- **Macros:** [`XU_MAX_ITEMS`](#xu_max_items), [`XU_MAX_PATTERNS`](#xu_max_patterns), [`XU_MAX_DEPTH`](#xu_max_depth), [`XU_TITLE_MAX`](#xu_title_max), [`XU_ID_MAX`](#xu_id_max), [`XU_LABEL_MAX`](#xu_label_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xu_type
    <<enum>> xu_type
    class xu_menu
    <<type_alias>> xu_menu
    class on
    <<type_alias>> on
    class xu_ctx
    <<struct>> xu_ctx
    class label
    <<type_alias>> label
    class xu_row
    <<struct>> xu_row
```

## Structs

<a id="xu_ctx"></a>

### `xu_ctx`

`struct` | [include/ext_menu.h:30](../../include/ext_menu.h#L30)

```c
typedef struct xu_ctx
```

The click.

Strings may be NULL.

---

<a id="xu_row"></a>

### `xu_row`

`struct` | [include/ext_menu.h:35](../../include/ext_menu.h#L35)

```c
typedef struct xu_row
```

---

## Enums

<a id="xu_type"></a>

### `xu_type`

`enum` | [include/ext_menu.h:25](../../include/ext_menu.h#L25)

```c
typedef enum xu_type { XU_NORMAL = 0, XU_CHECKBOX, XU_RADIO, XU_SEPARATOR } xu_type;
```

---

## Type Aliases

<a id="xu_menu"></a>

### `xu_menu`

`type_alias` | [include/ext_menu.h:26](../../include/ext_menu.h#L26)

```c
typedef struct xu_menu xu_menu;
```

---

<a id="on"></a>

### `on`

`type_alias` | [include/ext_menu.h:30](../../include/ext_menu.h#L30)

```c
typedef struct xu_ctx { unsigned on;
```

The click.

Strings may be NULL.

---

<a id="label"></a>

### `label`

`type_alias` | [include/ext_menu.h:34](../../include/ext_menu.h#L34)

```c
typedef struct xu_row { char label[XU_LABEL_MAX];
```

---

## Functions

<a id="xu_new"></a>

### `xu_new`

`function` | [include/ext_menu.h:43](../../include/ext_menu.h#L43)

```c
xu_menu *xu_new(void);
```

**Returns:** `xu_menu *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_menu.c.md#llvmfuzzertestoneinput)

---

<a id="xu_free"></a>

### `xu_free`

`function` | [include/ext_menu.h:44](../../include/ext_menu.h#L44)

```c
void xu_free(xu_menu *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_menu.c.md#llvmfuzzertestoneinput), [`xa_storage_restore`](src.ext_api.c.md#xa_storage_restore)

---

<a id="xu_clear"></a>

### `xu_clear`

`function` | [include/ext_menu.h:45](../../include/ext_menu.h#L45)

```c
void xu_clear(xu_menu *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

---

<a id="xu_create"></a>

### `xu_create`

`function` | [include/ext_menu.h:48](../../include/ext_menu.h#L48)

```c
int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);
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

---

<a id="xu_update"></a>

### `xu_update`

`function` | [include/ext_menu.h:49](../../include/ext_menu.h#L49)

```c
int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);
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

---

<a id="xu_remove"></a>

### `xu_remove`

`function` | [include/ext_menu.h:50](../../include/ext_menu.h#L50)

```c
int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);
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

`function` | [include/ext_menu.h:53](../../include/ext_menu.h#L53)

```c
size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);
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

*Called by:* [`xa_menu_rows`](src.ext_api.c.md#xa_menu_rows)

---

<a id="xu_click"></a>

### `xu_click`

`function` | [include/ext_menu.h:57](../../include/ext_menu.h#L57)

```c
char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);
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

*Called by:* [`xa_menu_clicked`](src.ext_api.c.md#xa_menu_clicked)

---

<a id="xu_dump"></a>

### `xu_dump`

`function` | [include/ext_menu.h:60](../../include/ext_menu.h#L60)

```c
char *xu_dump(const xu_menu *m);
```

All the items as JSON (owned), NULL when there are none; and back, NULL when it is not that.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `xu_menu *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_menu.c.md#llvmfuzzertestoneinput), [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump)

---

<a id="xu_restore"></a>

### `xu_restore`

`function` | [include/ext_menu.h:61](../../include/ext_menu.h#L61)

```c
xu_menu *xu_restore(const char *json, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `json` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `xu_menu *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_menu.c.md#llvmfuzzertestoneinput), [`xa_storage_restore`](src.ext_api.c.md#xa_storage_restore)

---

## Macros

<a id="xu_max_items"></a>

### `XU_MAX_ITEMS`

`macro` | [include/ext_menu.h:12](../../include/ext_menu.h#L12)

```c
#define XU_MAX_ITEMS
```

---

<a id="xu_max_patterns"></a>

### `XU_MAX_PATTERNS`

`macro` | [include/ext_menu.h:13](../../include/ext_menu.h#L13)

```c
#define XU_MAX_PATTERNS
```

---

<a id="xu_max_depth"></a>

### `XU_MAX_DEPTH`

`macro` | [include/ext_menu.h:14](../../include/ext_menu.h#L14)

```c
#define XU_MAX_DEPTH
```

---

<a id="xu_title_max"></a>

### `XU_TITLE_MAX`

`macro` | [include/ext_menu.h:15](../../include/ext_menu.h#L15)

```c
#define XU_TITLE_MAX
```

---

<a id="xu_id_max"></a>

### `XU_ID_MAX`

`macro` | [include/ext_menu.h:16](../../include/ext_menu.h#L16)

```c
#define XU_ID_MAX
```

bytes kept of a title

---

<a id="xu_label_max"></a>

### `XU_LABEL_MAX`

`macro` | [include/ext_menu.h:17](../../include/ext_menu.h#L17)

```c
#define XU_LABEL_MAX
```

bytes of an id, as JSON

---
