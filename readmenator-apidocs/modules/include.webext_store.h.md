# `include/webext_store.h`

> Source: [include/webext_store.h:1](../../include/webext_store.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

## Contents

- **Type Aliases:** [`wxs_store`](#wxs_store)
- **Functions:** [`wxs_load_root`](#wxs_load_root), [`wxs_load_dirs`](#wxs_load_dirs), [`wxs_count`](#wxs_count), [`wxs_id`](#wxs_id), [`wxs_name`](#wxs_name), [`wxs_bundle_for`](#wxs_bundle_for), [`wxs_styles`](#wxs_styles), [`make`](#make), [`wxs_redirect_body`](#wxs_redirect_body), [`wxs_mime_of`](#wxs_mime_of), [`wxs_net_rule_count`](#wxs_net_rule_count), [`wxs_free`](#wxs_free), [`wxs_ext_id`](#wxs_ext_id), [`none`](#none)

## Type Aliases

<a id="wxs_store"></a>

### `wxs_store`

`type_alias` | [include/webext_store.h:20](../../include/webext_store.h#L20)

```c
typedef struct wxs_store wxs_store;
```

webext_store -- the trusted side of WebExtensions: loads the user's unpacked extensions from <dir>/extensions/<name>/ once, and picks the per-load bundle (webext.h) for a URL.

Reads only regular files inside each extension directory (O_NOFOLLOW, no "..", bounded). Read-only after load, so one store may serve several threads. See spec/webext.md.

---

## Functions

<a id="wxs_load_root"></a>

### `wxs_load_root`

`function` | [include/webext_store.h:26](../../include/webext_store.h#L26)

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

`function` | [include/webext_store.h:29](../../include/webext_store.h#L29)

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

`function` | [include/webext_store.h:31](../../include/webext_store.h#L31)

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

`function` `const` | [include/webext_store.h:32](../../include/webext_store.h#L32)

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

`function` `const` | [include/webext_store.h:33](../../include/webext_store.h#L33)

```c
const char *wxs_name(const wxs_store *s, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="wxs_bundle_for"></a>

### `wxs_bundle_for`

`function` | [include/webext_store.h:37](../../include/webext_store.h#L37)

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

`function` | [include/webext_store.h:41](../../include/webext_store.h#L41)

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

<a id="make"></a>

### `make`

`function` | [include/webext_store.h:44](../../include/webext_store.h#L44)

```c
* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user), method NULL = GET. A NULL store passes. */ dnr_result wxs_net_decide(const wxs_store *s
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/dnr.` |  |  |

**Returns:** `dest is an rqm_dest, initiator the asking document * (NULL`

---

<a id="wxs_redirect_body"></a>

### `wxs_redirect_body`

`function` `const` | [include/webext_store.h:50](../../include/webext_store.h#L50)

```c
const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);
```

The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL when the extension does not ship that file.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `int` |  |  |
| `path` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="wxs_mime_of"></a>

### `wxs_mime_of`

`function` `const` | [include/webext_store.h:53](../../include/webext_store.h#L53)

```c
const char *wxs_mime_of(const char *path);
```

The Content-Type a redirect target is served with, by its file extension.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `char *`

---

<a id="wxs_net_rule_count"></a>

### `wxs_net_rule_count`

`function` | [include/webext_store.h:56](../../include/webext_store.h#L56)

```c
size_t wxs_net_rule_count(const wxs_store *s);
```

Number of network rules the extensions brought.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_free"></a>

### `wxs_free`

`function` | [include/webext_store.h:59](../../include/webext_store.h#L59)

```c
void wxs_free(wxs_store *s);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

---

<a id="wxs_ext_id"></a>

### `wxs_ext_id`

`function` `const` | [include/webext_store.h:62](../../include/webext_store.h#L62)

```c
const char *wxs_ext_id(const wxs_store *s, size_t ext);
```

The id of extension ext, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="none"></a>

### `none`

`function` | [include/webext_store.h:65](../../include/webext_store.h#L65)

```c
* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/ext_background.` |  |  |

**Returns:** `* when it has`

---
