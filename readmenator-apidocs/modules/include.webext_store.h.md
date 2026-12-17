# `include/webext_store.h`

> Source: [include/webext_store.h:1](../../include/webext_store.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Type Aliases:** [`wxs_store`](#wxs_store)
- **Functions:** [`wxs_load_root`](#wxs_load_root), [`wxs_load_dirs`](#wxs_load_dirs), [`wxs_count`](#wxs_count), [`wxs_id`](#wxs_id), [`wxs_name`](#wxs_name), [`wxs_bundle_for`](#wxs_bundle_for), [`wxs_styles`](#wxs_styles), [`wxs_free`](#wxs_free)

## Type Aliases

<a id="wxs_store"></a>

### `wxs_store`

`type_alias` | [include/webext_store.h:19](../../include/webext_store.h#L19)

```c
typedef struct wxs_store wxs_store;
```

webext_store -- the trusted side of WebExtensions: loads the user's unpacked extensions from <dir>/extensions/<name>/ once, and picks the per-load bundle (webext.h) for a URL.

Reads only regular files inside each extension directory (O_NOFOLLOW, no "..", bounded). Read-only after load, so one store may serve several threads. See spec/webext.md.

---

## Functions

<a id="wxs_load_root"></a>

### `wxs_load_root`

`function` | [include/webext_store.h:25](../../include/webext_store.h#L25)

```c
wxs_store *wxs_load_root(const char *root);
```

Loads every extension under root (a directory whose subdirectories are extensions), in name order.

A broken extension is skipped (a line on stderr), never fatal. NULL only on OOM or root == NULL; a missing root gives an empty store.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `char *` |  |  |

**Returns:** `wxs_store *`

---

<a id="wxs_load_dirs"></a>

### `wxs_load_dirs`

`function` | [include/webext_store.h:28](../../include/webext_store.h#L28)

```c
wxs_store *wxs_load_dirs(const hcf_dirs *dirs);
```

Loads <d>/extensions for every directory of dirs (first wins on a repeated id).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |

**Returns:** `wxs_store *`

---

<a id="wxs_count"></a>

### `wxs_count`

`function` | [include/webext_store.h:30](../../include/webext_store.h#L30)

```c
size_t wxs_count(const wxs_store *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_id"></a>

### `wxs_id`

`function` `const` | [include/webext_store.h:31](../../include/webext_store.h#L31)

```c
const char *wxs_id(const wxs_store *s, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_name"></a>

### `wxs_name`

`function` `const` | [include/webext_store.h:32](../../include/webext_store.h#L32)

```c
const char *wxs_name(const wxs_store *s, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_bundle_for"></a>

### `wxs_bundle_for`

`function` | [include/webext_store.h:36](../../include/webext_store.h#L36)

```c
uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);
```

The bundle for a load of url (is_frame: an iframe document).

NULL (*len 0) when no extension applies. malloc'd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

---

<a id="wxs_styles"></a>

### `wxs_styles`

`function` | [include/webext_store.h:40](../../include/webext_store.h#L40)

```c
int wxs_styles(const wxs_store *s, const char *url, int is_frame);
```

1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open the page's presentation, never its network (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

---

<a id="wxs_free"></a>

### `wxs_free`

`function` | [include/webext_store.h:43](../../include/webext_store.h#L43)

```c
void wxs_free(wxs_store *s);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

---
