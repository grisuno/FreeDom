# `include/file_grant.h`

> Source: [include/file_grant.h:1](../../include/file_grant.h#L1) | language `h` | coverage 45.5% | [API index](../index.md)

## Contents

- **Type Aliases:** [`fg_set`](#fg_set)
- **Functions:** [`fg_new`](#fg_new), [`fg_free`](#fg_free), [`fg_clear`](#fg_clear), [`out`](#out), [`fg_read`](#fg_read)
- **Macros:** [`FG_SCHEME`](#fg_scheme), [`FG_TOKEN_HEX`](#fg_token_hex), [`FG_MAX_FILES`](#fg_max_files), [`FG_MAX_PIECE`](#fg_max_piece)

## Type Aliases

<a id="fg_set"></a>

### `fg_set`

`type_alias` | [include/file_grant.h:20](../../include/file_grant.h#L20)

```c
typedef struct fg_set fg_set;
```

one read

---

## Functions

<a id="fg_new"></a>

### `fg_new`

`function` | [include/file_grant.h:23](../../include/file_grant.h#L23)

```c
fg_set *fg_new(void);
```

**Returns:** `fg_set *`

*Called by:* [`tab_grant_file`](src.tab_parent.c.md#tab_grant_file)

---

<a id="fg_free"></a>

### `fg_free`

`function` | [include/file_grant.h:24](../../include/file_grant.h#L24)

```c
void fg_free(fg_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |

*Called by:* [`tab_close`](src.tab_parent.c.md#tab_close)

---

<a id="fg_clear"></a>

### `fg_clear`

`function` | [include/file_grant.h:26](../../include/file_grant.h#L26)

```c
void fg_clear(fg_set *s);
```

Forgets every grant: the page is gone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |

*Called by:* [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="out"></a>

### `out`

`function` | [include/file_grant.h:29](../../include/file_grant.h#L29)

```c
* at out (NUL-terminated). Returns its length, 0 when it was not granted. */ size_t fg_add(fg_set *s, const char *path, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminated` | `NUL-` |  |  |

**Returns:** `* at`

---

<a id="fg_read"></a>

### `fg_read`

`function` | [include/file_grant.h:34](../../include/file_grant.h#L34)

```c
int fg_read(fg_set *s, const char *url, char **out, size_t *len);
```

"freedom-file:TOKEN/OFFSET/LENGTH" -> exactly LENGTH bytes in *out (owned).

0, or -1: not a request, not granted, changed since, or out of its range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`tab_serve_subreq`](src.tab.c.md#tab_serve_subreq)

---

## Macros

<a id="fg_scheme"></a>

### `FG_SCHEME`

`macro` | [include/file_grant.h:16](../../include/file_grant.h#L16)

```c
#define FG_SCHEME
```

---

<a id="fg_token_hex"></a>

### `FG_TOKEN_HEX`

`macro` | [include/file_grant.h:17](../../include/file_grant.h#L17)

```c
#define FG_TOKEN_HEX
```

---

<a id="fg_max_files"></a>

### `FG_MAX_FILES`

`macro` | [include/file_grant.h:18](../../include/file_grant.h#L18)

```c
#define FG_MAX_FILES
```

128 random bits

---

<a id="fg_max_piece"></a>

### `FG_MAX_PIECE`

`macro` | [include/file_grant.h:19](../../include/file_grant.h#L19)

```c
#define FG_MAX_PIECE
```

grants alive in one page

---
