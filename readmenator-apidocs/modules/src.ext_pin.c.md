# `src/ext_pin.c`

> Source: [src/ext_pin.c:1](../../src/ext_pin.c#L1) | language `c` | coverage 77.8% | [API index](../index.md)

ext_pin -- see include/ext_pin.h and spec/ext_install.md.

## Contents

- **Functions:** [`xpn_version_cmp`](#xpn_version_cmp), [`xpn_judge`](#xpn_judge), [`xpn_say`](#xpn_say), [`xpn_find`](#xpn_find), [`xpn_drop`](#xpn_drop), [`xpn_put`](#xpn_put), [`xpn_write`](#xpn_write), [`xpn_read`](#xpn_read)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_pin_c__xpn_judge(["xpn_judge"])
    n_src_ext_pin_c__xpn_version_cmp(["xpn_version_cmp"])
    n_src_ext_pin_c__xpn_put(["xpn_put"])
    n_src_ext_pin_c__xpn_drop(["xpn_drop"])
    n_src_ext_pin_c__xpn_read(["xpn_read"])
    n_src_ext_pin_c__xpn_find(["xpn_find"])
    n_src_ext_pin_c__xpn_say(["xpn_say"])
    n_gui_bui_oof_c__have["bui_oof.have"]
    n_src_ext_pin_c__xpn_write(["xpn_write"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_js_named_h__field["js_named.field"]
    n_src_ext_pin_c__xpn_judge --> n_src_ext_pin_c__xpn_version_cmp
    n_src_ext_pin_c__xpn_put --> n_src_ext_pin_c__xpn_drop
    n_src_ext_pin_c__xpn_read --> n_src_ext_pin_c__xpn_find
    n_src_ext_pin_c__xpn_read --> n_src_ext_pin_c__xpn_put
    n_src_ext_pin_c__xpn_say -.-> n_gui_bui_oof_c__have
    n_src_ext_pin_c__xpn_write -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_pin_c__xpn_read -.-> n_include_js_named_h__field
```

## Functions

<a id="xpn_version_cmp"></a>

### `xpn_version_cmp`

`function` | [src/ext_pin.c:20](../../src/ext_pin.c#L20)

```c
int xpn_version_cmp(const char *a, const char *b)
```

<0, 0, >0 as version a is before, equal to or after b: dot-separated numbers, as Chrome and Firefox.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xpn_version_cmp`](#xpn_version_cmp) (include/ext_pin.h:46).

*Called by:* [`xpn_judge`](#xpn_judge)

---

<a id="xpn_judge"></a>

### `xpn_judge`

`function` | [src/ext_pin.c:53](../../src/ext_pin.c#L53)

```c
unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms)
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

> **Inherited:** Documentation from [`xpn_judge`](#xpn_judge) (include/ext_pin.h:50).

*Calls:* [`xpn_version_cmp`](#xpn_version_cmp)

---

<a id="xpn_say"></a>

### `xpn_say`

`function` | [src/ext_pin.c:73](../../src/ext_pin.c#L73)

```c
size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX])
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

> **Inherited:** Documentation from [`xpn_say`](#xpn_say) (include/ext_pin.h:53).

*Calls:* [`have`](gui.bui_oof.c.md#have)

---

<a id="xpn_find"></a>

### `xpn_find`

`function` `const` | [src/ext_pin.c:99](../../src/ext_pin.c#L99)

```c
const xpn_rec *xpn_find(const xpn_list *l, const char *id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `xpn_rec *`

*Called by:* [`xpn_read`](#xpn_read)

---

<a id="xpn_drop"></a>

### `xpn_drop`

`function` | [src/ext_pin.c:105](../../src/ext_pin.c#L105)

```c
void xpn_drop(xpn_list *l, const char *id)
```

replaces the one of the same id.

0, or -1 not storable

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `id` | `char *` |  |  |

> **Inherited:** Documentation from [`xpn_drop`](#xpn_drop) (include/ext_pin.h:57).

*Called by:* [`xpn_put`](#xpn_put)

---

<a id="xpn_put"></a>

### `xpn_put`

`function` | [src/ext_pin.c:131](../../src/ext_pin.c#L131)

```c
int xpn_put(xpn_list *l, const xpn_rec *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `xpn_list *` |  |  |
| `r` | `xpn_rec *` |  |  |

**Returns:** `int`

*Calls:* [`xpn_drop`](#xpn_drop)

*Called by:* [`xpn_read`](#xpn_read)

---

<a id="xpn_write"></a>

### `xpn_write`

`function` | [src/ext_pin.c:142](../../src/ext_pin.c#L142)

```c
size_t xpn_write(const xpn_list *l, char *out, size_t cap)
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

> **Inherited:** Documentation from [`xpn_write`](#xpn_write) (include/ext_pin.h:60).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xpn_read"></a>

### `xpn_read`

`function` | [src/ext_pin.c:164](../../src/ext_pin.c#L164)

```c
int xpn_read(const char *s, size_t n, xpn_list *l)
```

Reads it back whole: 0, or -1 and an empty list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `l` | `xpn_list *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xpn_read`](#xpn_read) (include/ext_pin.h:62).

*Calls:* [`field`](include.js_named.h.md#field), [`xpn_find`](#xpn_find), [`xpn_put`](#xpn_put)

---
