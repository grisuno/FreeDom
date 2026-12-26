# `include/bookmarks.h`

> Source: [include/bookmarks.h:1](../../include/bookmarks.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`bm_info`](#bm_info), [`bm_merged`](#bm_merged)
- **Enums:** [`bm_status`](#bm_status)
- **Type Aliases:** [`bm_id`](#bm_id), [`bm_tree`](#bm_tree), [`dups`](#dups)
- **Functions:** [`bm_new`](#bm_new), [`bm_free`](#bm_free), [`bm_clone`](#bm_clone), [`bm_url_ok`](#bm_url_ok), [`bm_count`](#bm_count), [`bm_get`](#bm_get), [`bm_search`](#bm_search), [`bm_format`](#bm_format), [`bm_parse`](#bm_parse)
- **Macros:** [`BM_MAX_NODES`](#bm_max_nodes), [`BM_MAX_DEPTH`](#bm_max_depth), [`BM_MAX_URL`](#bm_max_url), [`BM_MAX_TITLE`](#bm_max_title), [`BM_MAX_TEXT`](#bm_max_text), [`BM_NONE`](#bm_none), [`BM_ROOT`](#bm_root)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bm_id
    <<type_alias>> bm_id
    class bm_status
    <<enum>> bm_status
    class bm_info
    <<struct>> bm_info
    class bm_info_parent
    <<type_alias>> bm_info_parent
    class bm_tree
    <<type_alias>> bm_tree
    class dups
    <<type_alias>> dups
    class bm_merged
    <<struct>> bm_merged
```

## Structs

<a id="bm_info"></a>

### `bm_info`

`struct` | [include/bookmarks.h:38](../../include/bookmarks.h#L38)

```c
typedef struct bm_info
```

What a node holds; strings are borrowed until the node changes.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`parent`](#bm_info-parent) | type_alias | What a node holds; strings are borrowed until the node changes. |

<a id="bm_info-parent"></a>

#### `bm_info.parent`

`type_alias` | [include/bookmarks.h:38](../../include/bookmarks.h#L38)

```c
typedef struct bm_info { bm_id parent;
```

What a node holds; strings are borrowed until the node changes.

---

<a id="bm_merged"></a>

### `bm_merged`

`struct` | [include/bookmarks.h:87](../../include/bookmarks.h#L87)

```c
typedef struct bm_merged { size_t links, folders, dups; } bm_merged;
```

---

## Enums

<a id="bm_status"></a>

### `bm_status`

`enum` | [include/bookmarks.h:27](../../include/bookmarks.h#L27)

```c
typedef enum bm_status
```

---

## Type Aliases

<a id="bm_id"></a>

### `bm_id`

`type_alias` | [include/bookmarks.h:22](../../include/bookmarks.h#L22)

```c
typedef uint32_t bm_id;
```

of the codec

---

<a id="bm_tree"></a>

### `bm_tree`

`type_alias` | [include/bookmarks.h:45](../../include/bookmarks.h#L45)

```c
typedef struct bm_tree bm_tree;
```

---

<a id="dups"></a>

### `dups`

`type_alias` | [include/bookmarks.h:86](../../include/bookmarks.h#L86)

```c
typedef struct bm_merged { size_t links, folders, dups;
```

---

## Functions

<a id="bm_new"></a>

### `bm_new`

`function` | [include/bookmarks.h:48](../../include/bookmarks.h#L48)

```c
bm_tree *bm_new(void);
```

**Returns:** `bm_tree *`

---

<a id="bm_free"></a>

### `bm_free`

`function` | [include/bookmarks.h:49](../../include/bookmarks.h#L49)

```c
void bm_free(bm_tree *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |

---

<a id="bm_clone"></a>

### `bm_clone`

`function` | [include/bookmarks.h:50](../../include/bookmarks.h#L50)

```c
bm_tree *bm_clone(const bm_tree *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |

**Returns:** `bm_tree *`

---

<a id="bm_url_ok"></a>

### `bm_url_ok`

`function` | [include/bookmarks.h:52](../../include/bookmarks.h#L52)

```c
int bm_url_ok(const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `int`

---

<a id="bm_count"></a>

### `bm_count`

`function` | [include/bookmarks.h:55](../../include/bookmarks.h#L55)

```c
void bm_count(const bm_tree *t, size_t *links, size_t *folders);
```

Links and folders, the root apart.

Either may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `links` | `size_t *` |  |  |
| `folders` | `size_t *` |  |  |

---

<a id="bm_get"></a>

### `bm_get`

`function` | [include/bookmarks.h:58](../../include/bookmarks.h#L58)

```c
int bm_get(const bm_tree *t, bm_id id, bm_info *out);
```

0 and *out, or -1 when id is not there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `id` | `bm_id` |  |  |
| `out` | `bm_info *` |  |  |

**Returns:** `int`

---

<a id="bm_search"></a>

### `bm_search`

`function` | [include/bookmarks.h:85](../../include/bookmarks.h#L85)

```c
size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap);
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

---

<a id="bm_format"></a>

### `bm_format`

`function` | [include/bookmarks.h:95](../../include/bookmarks.h#L95)

```c
char *bm_format(const bm_tree *t, size_t *len);
```

The codec of the sealed file. bm_format: owned, NUL-terminated, NULL on failure. bm_parse: a line it does not know is skipped; NULL and *st on a foreign header, a text over the cap or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="bm_parse"></a>

### `bm_parse`

`function` | [include/bookmarks.h:96](../../include/bookmarks.h#L96)

```c
bm_tree *bm_parse(const char *text, size_t len, bm_status *st);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `st` | `bm_status *` |  |  |

**Returns:** `bm_tree *`

---

## Macros

<a id="bm_max_nodes"></a>

### `BM_MAX_NODES`

`macro` | [include/bookmarks.h:17](../../include/bookmarks.h#L17)

```c
#define BM_MAX_NODES
```

---

<a id="bm_max_depth"></a>

### `BM_MAX_DEPTH`

`macro` | [include/bookmarks.h:18](../../include/bookmarks.h#L18)

```c
#define BM_MAX_DEPTH
```

folders and links, the root apart

---

<a id="bm_max_url"></a>

### `BM_MAX_URL`

`macro` | [include/bookmarks.h:19](../../include/bookmarks.h#L19)

```c
#define BM_MAX_URL
```

folders inside folders

---

<a id="bm_max_title"></a>

### `BM_MAX_TITLE`

`macro` | [include/bookmarks.h:20](../../include/bookmarks.h#L20)

```c
#define BM_MAX_TITLE
```

bytes, NUL included

---

<a id="bm_max_text"></a>

### `BM_MAX_TEXT`

`macro` | [include/bookmarks.h:21](../../include/bookmarks.h#L21)

```c
#define BM_MAX_TEXT
```

bytes, NUL included

---

<a id="bm_none"></a>

### `BM_NONE`

`macro` | [include/bookmarks.h:24](../../include/bookmarks.h#L24)

```c
#define BM_NONE
```

stable until the node is removed

---

<a id="bm_root"></a>

### `BM_ROOT`

`macro` | [include/bookmarks.h:25](../../include/bookmarks.h#L25)

```c
#define BM_ROOT
```

---
