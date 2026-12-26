# `include/ext_pin.h`

> Source: [include/ext_pin.h:1](../../include/ext_pin.h#L1) | language `h` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`xpn_rec`](#xpn_rec), [`xpn_list`](#xpn_list)
- **Type Aliases:** [`id`](#id), [`v`](#v)
- **Functions:** [`xpn_version_cmp`](#xpn_version_cmp), [`xpn_judge`](#xpn_judge), [`xpn_say`](#xpn_say), [`xpn_find`](#xpn_find), [`xpn_put`](#xpn_put), [`xpn_drop`](#xpn_drop), [`xpn_write`](#xpn_write), [`xpn_read`](#xpn_read)
- **Macros:** [`XPN_MAX`](#xpn_max), [`XPN_ID_MAX`](#xpn_id_max), [`XPN_VER_MAX`](#xpn_ver_max), [`XPN_FROM_MAX`](#xpn_from_max), [`XPN_HEX`](#xpn_hex), [`XPN_TEXT_MAX`](#xpn_text_max), [`XPN_SAY_MAX`](#xpn_say_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class id
    <<type_alias>> id
    class xpn_rec
    <<struct>> xpn_rec
    class v
    <<type_alias>> v
    class xpn_list
    <<struct>> xpn_list
```

## Structs

<a id="xpn_rec"></a>

### `xpn_rec`

`struct` | [include/ext_pin.h:24](../../include/ext_pin.h#L24)

```c
typedef struct xpn_rec
```

---

<a id="xpn_list"></a>

### `xpn_list`

`struct` | [include/ext_pin.h:31](../../include/ext_pin.h#L31)

```c
typedef struct xpn_list
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [include/ext_pin.h:23](../../include/ext_pin.h#L23)

```c
typedef struct xpn_rec { char id[XPN_ID_MAX];
```

ext_pin (xpn_) -- trust on first use for extension packages: what was installed under an id (its version, SHA-256 and where it came from) and what has to be said when another package claims the same id.

Pure: no I/O; the caller seals the list. Contract: spec/ext_install.md section "Pin".  #include <stddef.h> #define XPN_MAX       128u    /* remembered extensions; the oldest leaves first define XPN_ID_MAX    128u define XPN_VER_MAX   64u define XPN_FROM_MAX  256u define XPN_HEX       64u define XPN_TEXT_MAX  (XPN_MAX * (XPN_ID_MAX + XPN_VER_MAX + XPN_FROM_MAX + XPN_HEX + 4u) + 8u) define XPN_SAY_MAX   640u

---

<a id="v"></a>

### `v`

`type_alias` | [include/ext_pin.h:30](../../include/ext_pin.h#L30)

```c
typedef struct xpn_list { xpn_rec v[XPN_MAX];
```

---

## Functions

<a id="xpn_version_cmp"></a>

### `xpn_version_cmp`

`function` | [include/ext_pin.h:46](../../include/ext_pin.h#L46)

```c
int xpn_version_cmp(const char *a, const char *b);
```

<0, 0, >0 as version a is before, equal to or after b: dot-separated numbers, as Chrome and Firefox.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

---

<a id="xpn_judge"></a>

### `xpn_judge`

`function` | [include/ext_pin.h:50](../../include/ext_pin.h#L50)

```c
unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms);
```

The flags of next against had. proven: the id of next is backed by a verified signature, so the place it came from says nothing about who made it.

NULL perms are empty lists.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `had` | `xpn_rec *` |  |  |
| `next` | `xpn_rec *` |  |  |
| `proven` | `int` |  |  |
| `had_perms` | `char *` |  |  |
| `next_perms` | `char *` |  |  |

**Returns:** `unsigned`

---

<a id="xpn_say"></a>

### `xpn_say`

`function` | [include/ext_pin.h:53](../../include/ext_pin.h#L53)

```c
size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX]);
```

What to tell the user about flags, or "" for an ordinary update.

Returns its length.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `unsigned` |  |  |
| `had` | `xpn_rec *` |  |  |
| `next` | `xpn_rec *` |  |  |
| `XPN_SAY_MAX` | `char out[ ]` |  |  |

**Returns:** `size_t`

---

<a id="xpn_find"></a>

### `xpn_find`

`function` `const` | [include/ext_pin.h:55](../../include/ext_pin.h#L55)

```c
const xpn_rec *xpn_find(const xpn_list *l, const char *id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `xpn_rec *`

---

<a id="xpn_put"></a>

### `xpn_put`

`function` | [include/ext_pin.h:56](../../include/ext_pin.h#L56)

```c
int xpn_put(xpn_list *l, const xpn_rec *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `r` | `xpn_rec *` |  |  |

**Returns:** `int`

---

<a id="xpn_drop"></a>

### `xpn_drop`

`function` | [include/ext_pin.h:57](../../include/ext_pin.h#L57)

```c
void xpn_drop(xpn_list *l, const char *id);
```

replaces the one of the same id.

0, or -1 not storable

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `id` | `char *` |  |  |

*Called by:* [`addons_remove`](gui.bui_addons.c.md#addons_remove)

---

<a id="xpn_write"></a>

### `xpn_write`

`function` | [include/ext_pin.h:60](../../include/ext_pin.h#L60)

```c
size_t xpn_write(const xpn_list *l, char *out, size_t cap);
```

The list as text (NUL-terminated) into out.

Its length, or (size_t)-1 when cap is short.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="xpn_read"></a>

### `xpn_read`

`function` | [include/ext_pin.h:62](../../include/ext_pin.h#L62)

```c
int xpn_read(const char *s, size_t n, xpn_list *l);
```

Reads it back whole: 0, or -1 and an empty list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `l` | `xpn_list *` |  |  |

**Returns:** `int`

---

## Macros

<a id="xpn_max"></a>

### `XPN_MAX`

`macro` | [include/ext_pin.h:16](../../include/ext_pin.h#L16)

```c
#define XPN_MAX
```

---

<a id="xpn_id_max"></a>

### `XPN_ID_MAX`

`macro` | [include/ext_pin.h:17](../../include/ext_pin.h#L17)

```c
#define XPN_ID_MAX
```

remembered extensions; the oldest leaves first

---

<a id="xpn_ver_max"></a>

### `XPN_VER_MAX`

`macro` | [include/ext_pin.h:18](../../include/ext_pin.h#L18)

```c
#define XPN_VER_MAX
```

---

<a id="xpn_from_max"></a>

### `XPN_FROM_MAX`

`macro` | [include/ext_pin.h:19](../../include/ext_pin.h#L19)

```c
#define XPN_FROM_MAX
```

---

<a id="xpn_hex"></a>

### `XPN_HEX`

`macro` | [include/ext_pin.h:20](../../include/ext_pin.h#L20)

```c
#define XPN_HEX
```

---

<a id="xpn_text_max"></a>

### `XPN_TEXT_MAX`

`macro` | [include/ext_pin.h:21](../../include/ext_pin.h#L21)

```c
#define XPN_TEXT_MAX
```

---

<a id="xpn_say_max"></a>

### `XPN_SAY_MAX`

`macro` | [include/ext_pin.h:22](../../include/ext_pin.h#L22)

```c
#define XPN_SAY_MAX
```

---
