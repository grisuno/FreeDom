# `src/bookmarks.c`

> Source: [src/bookmarks.c:1](../../src/bookmarks.c#L1) | language `c` | coverage 17.9% | [API index](../index.md)

## Contents

- **Structs:** [`node`](#node), [`bm_tree`](#bm_tree), [`sort_key`](#sort_key), [`sink`](#sink)
- **Functions:** [`bm_url_ok`](#bm_url_ok), [`bm_new`](#bm_new), [`bm_free`](#bm_free), [`bm_clone`](#bm_clone), [`bm_count`](#bm_count), [`bm_get`](#bm_get), [`bm_first`](#bm_first), [`bm_next`](#bm_next), [`bm_prev`](#bm_prev), [`bm_add`](#bm_add), [`bm_set`](#bm_set), [`bm_remove`](#bm_remove), [`bm_move`](#bm_move), [`bm_sort`](#bm_sort), [`bm_find_url`](#bm_find_url), [`bm_search`](#bm_search), [`bm_merge`](#bm_merge), [`bm_format`](#bm_format), [`bm_parse`](#bm_parse)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`BM_MAGIC`](#bm_magic), [`BM_VERSION`](#bm_version), [`BUCKETS`](#buckets)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class node
    <<struct>> node
    class bm_tree
    <<struct>> bm_tree
    class sort_key
    <<struct>> sort_key
    class sink
    <<struct>> sink
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_bookmarks_c__bm_clone(["bm_clone"])
    n_src_bookmarks_c__bm_free(["bm_free"])
    n_src_bookmarks_c__bm_add(["bm_add"])
    n_src_bookmarks_c__bm_url_ok(["bm_url_ok"])
    n_src_bookmarks_c__bm_set(["bm_set"])
    n_src_bookmarks_c__bm_merge(["bm_merge"])
    n_src_bookmarks_c__bm_remove(["bm_remove"])
    n_src_bookmarks_c__bm_parse(["bm_parse"])
    n_src_bookmarks_c__bm_new(["bm_new"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_bookmarks_c__bm_search(["bm_search"])
    n_gui_bui_shared_h__holds["bui_shared.holds"]
    n_src_bookmarks_c__bm_clone --> n_src_bookmarks_c__bm_free
    n_src_bookmarks_c__bm_add --> n_src_bookmarks_c__bm_url_ok
    n_src_bookmarks_c__bm_set --> n_src_bookmarks_c__bm_url_ok
    n_src_bookmarks_c__bm_merge --> n_src_bookmarks_c__bm_add
    n_src_bookmarks_c__bm_merge --> n_src_bookmarks_c__bm_remove
    n_src_bookmarks_c__bm_parse --> n_src_bookmarks_c__bm_add
    n_src_bookmarks_c__bm_parse --> n_src_bookmarks_c__bm_free
    n_src_bookmarks_c__bm_parse --> n_src_bookmarks_c__bm_new
    n_src_bookmarks_c__bm_clone -.-> n_src_wamr_glue_c__memcpy
    n_src_bookmarks_c__bm_search -.-> n_gui_bui_shared_h__holds
    n_src_bookmarks_c__bm_parse -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="node"></a>

### `node`

`struct` | [src/bookmarks.c:22](../../src/bookmarks.c#L22)

```c
typedef struct node
```

---

<a id="bm_tree"></a>

### `bm_tree`

`struct` | [src/bookmarks.c:30](../../src/bookmarks.c#L30)

```c
struct bm_tree
```

---

<a id="sort_key"></a>

### `sort_key`

`struct` `const` | [src/bookmarks.c:316](../../src/bookmarks.c#L316)

```c
typedef struct sort_key { const char *title; int link; size_t i; bm_id id; } sort_key;
```

---

<a id="sink"></a>

### `sink`

`struct` | [src/bookmarks.c:415](../../src/bookmarks.c#L415)

```c
typedef struct sink { char *buf; size_t n; } sink;
```

Writes into buf, or only measures when buf is NULL.

---

## Functions

<a id="bm_url_ok"></a>

### `bm_url_ok`

`function` | [src/bookmarks.c:40](../../src/bookmarks.c#L40)

```c
int bm_url_ok(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`bm_add`](#bm_add), [`bm_set`](#bm_set)

---

<a id="bm_new"></a>

### `bm_new`

`function` | [src/bookmarks.c:129](../../src/bookmarks.c#L129)

```c
bm_tree *bm_new(void)
```

**Returns:** `bm_tree *`

*Called by:* [`bm_parse`](#bm_parse)

---

<a id="bm_free"></a>

### `bm_free`

`function` | [src/bookmarks.c:142](../../src/bookmarks.c#L142)

```c
void bm_free(bm_tree *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |

*Called by:* [`bm_clone`](#bm_clone), [`bm_parse`](#bm_parse)

---

<a id="bm_clone"></a>

### `bm_clone`

`function` | [src/bookmarks.c:153](../../src/bookmarks.c#L153)

```c
bm_tree *bm_clone(const bm_tree *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |

**Returns:** `bm_tree *`

*Calls:* [`bm_free`](#bm_free), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="bm_count"></a>

### `bm_count`

`function` | [src/bookmarks.c:173](../../src/bookmarks.c#L173)

```c
void bm_count(const bm_tree *t, size_t *links, size_t *folders)
```

Links and folders, the root apart.

Either may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `links` | `size_t *` |  |  |
| `folders` | `size_t *` |  |  |

> **Inherited:** Documentation from [`bm_count`](#bm_count) (include/bookmarks.h:55).

---

<a id="bm_get"></a>

### `bm_get`

`function` | [src/bookmarks.c:178](../../src/bookmarks.c#L178)

```c
int bm_get(const bm_tree *t, bm_id id, bm_info *out)
```

0 and *out, or -1 when id is not there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |
| `out` | `bm_info *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bm_get`](#bm_get) (include/bookmarks.h:58).

---

<a id="bm_first"></a>

### `bm_first`

`function` | [src/bookmarks.c:185](../../src/bookmarks.c#L185)

```c
bm_id bm_first(const bm_tree *t, bm_id folder)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `folder` | `bm_id` |  |  |

**Returns:** `bm_id`

*Called by:* [`bkp_build`](src.bookmark_page.c.md#bkp_build)

---

<a id="bm_next"></a>

### `bm_next`

`function` | [src/bookmarks.c:186](../../src/bookmarks.c#L186)

```c
bm_id bm_next(const bm_tree *t, bm_id id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |

**Returns:** `bm_id`

*Called by:* [`bkp_build`](src.bookmark_page.c.md#bkp_build)

---

<a id="bm_prev"></a>

### `bm_prev`

`function` | [src/bookmarks.c:187](../../src/bookmarks.c#L187)

```c
bm_id bm_prev(const bm_tree *t, bm_id id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |

**Returns:** `bm_id`

---

<a id="bm_add"></a>

### `bm_add`

`function` | [src/bookmarks.c:240](../../src/bookmarks.c#L240)

```c
bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_id *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `folder` | `bm_id` |  |  |
| `title` | `char *` |  |  |
| `url` | `char *` |  |  |
| `added` | `int64_t` |  |  |
| `out` | `bm_id *` |  |  |

**Returns:** `bm_status`

*Calls:* [`bm_url_ok`](#bm_url_ok)

*Called by:* [`bookmarks_load`](gui.bui_bookmarks.c.md#bookmarks_load), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`bm_merge`](#bm_merge), [`bm_parse`](#bm_parse)

---

<a id="bm_set"></a>

### `bm_set`

`function` | [src/bookmarks.c:262](../../src/bookmarks.c#L262)

```c
bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |
| `title` | `char *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `bm_status`

*Calls:* [`bm_url_ok`](#bm_url_ok)

*Called by:* [`star_close`](gui.bui_bookmarks.c.md#star_close)

---

<a id="bm_remove"></a>

### `bm_remove`

`function` | [src/bookmarks.c:286](../../src/bookmarks.c#L286)

```c
bm_status bm_remove(bm_tree *t, bm_id id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |

**Returns:** `bm_status`

*Called by:* [`bm_merge`](#bm_merge)

---

<a id="bm_move"></a>

### `bm_move`

`function` | [src/bookmarks.c:297](../../src/bookmarks.c#L297)

```c
bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |
| `folder` | `bm_id` |  |  |
| `before` | `bm_id` |  |  |

**Returns:** `bm_status`

---

<a id="bm_sort"></a>

### `bm_sort`

`function` | [src/bookmarks.c:327](../../src/bookmarks.c#L327)

```c
bm_status bm_sort(bm_tree *t, bm_id folder)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `folder` | `bm_id` |  |  |

**Returns:** `bm_status`

---

<a id="bm_find_url"></a>

### `bm_find_url`

`function` | [src/bookmarks.c:346](../../src/bookmarks.c#L346)

```c
bm_id bm_find_url(const bm_tree *t, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `bm_id`

*Called by:* [`bookmarks_load`](gui.bui_bookmarks.c.md#bookmarks_load), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`bookmark_star_state`](gui.bui_load.c.md#bookmark_star_state)

---

<a id="bm_search"></a>

### `bm_search`

`function` | [src/bookmarks.c:362](../../src/bookmarks.c#L362)

```c
size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap)
```

Links whose title or address holds every word of query (ASCII case-insensitive), in tree order, at most cap.

Returns how many. An empty query finds nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `query` | `char *` |  |  |
| `out` | `bm_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`bm_search`](#bm_search) (include/bookmarks.h:85).

*Calls:* [`holds`](gui.bui_shared.h.md#holds)

---

<a id="bm_merge"></a>

### `bm_merge`

`function` | [src/bookmarks.c:381](../../src/bookmarks.c#L381)

```c
bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `bm_tree *` |  |  |
| `folder` | `bm_id` |  |  |
| `src` | `bm_tree *` |  |  |
| `what` | `bm_merged *` |  |  |

**Returns:** `bm_status`

*Calls:* [`bm_add`](#bm_add), [`bm_remove`](#bm_remove)

---

<a id="bm_format"></a>

### `bm_format`

`function` | [src/bookmarks.c:445](../../src/bookmarks.c#L445)

```c
char *bm_format(const bm_tree *t, size_t *len)
```

The codec of the sealed file. bm_format: owned, NUL-terminated, NULL on failure. bm_parse: a line it does not know is skipped; NULL and *st on a foreign header, a text over the cap or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`bm_format`](#bm_format) (include/bookmarks.h:95).

---

<a id="bm_parse"></a>

### `bm_parse`

`function` | [src/bookmarks.c:469](../../src/bookmarks.c#L469)

```c
bm_tree *bm_parse(const char *text, size_t len, bm_status *st)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `st` | `bm_status *` |  |  |

**Returns:** `bm_tree *`

*Calls:* [`bm_add`](#bm_add), [`bm_free`](#bm_free), [`bm_new`](#bm_new), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/bookmarks.c:8](../../src/bookmarks.c#L8)

```c
#define _POSIX_C_SOURCE
```

---

<a id="bm_magic"></a>

### `BM_MAGIC`

`macro` | [src/bookmarks.c:18](../../src/bookmarks.c#L18)

```c
#define BM_MAGIC
```

---

<a id="bm_version"></a>

### `BM_VERSION`

`macro` | [src/bookmarks.c:19](../../src/bookmarks.c#L19)

```c
#define BM_VERSION
```

---

<a id="buckets"></a>

### `BUCKETS`

`macro` | [src/bookmarks.c:20](../../src/bookmarks.c#L20)

```c
#define BUCKETS
```

---
