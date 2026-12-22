# `include/ext_buf.h`

> Source: [include/ext_buf.h:1](../../include/ext_buf.h#L1) | language `h` | coverage 16.7% | [API index](../index.md)

## Contents

- **Structs:** [`xb`](#xb)
- **Functions:** [`xb_put`](#xb_put), [`xb_puts`](#xb_puts), [`xb_str`](#xb_str)
- **Macros:** [`XB_MAX`](#xb_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_ext_buf_h__xb_str(["xb_str"])
    n_include_ext_buf_h__xb_put(["xb_put"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_ext_buf_h__xb_str --> n_include_ext_buf_h__xb_put
    n_include_ext_buf_h__xb_put -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="xb"></a>

### `xb`

`struct` | [include/ext_buf.h:14](../../include/ext_buf.h#L14)

```c
typedef struct xb { char *p; size_t n, cap; int bad; } xb;
```

---

## Functions

<a id="xb_put"></a>

### `xb_put`

`function` `inline` `static` | [include/ext_buf.h:16](../../include/ext_buf.h#L16)

```c
static inline void xb_put(xb *b, const char *s, size_t l)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `xb *` |  |  |
| `s` | `char *` |  |  |
| `l` | `size_t` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`xb_str`](#xb_str), [`XA_IMG_MENUS`](src.ext_api.c.md#xa_img_menus), [`xa_inject_message`](src.ext_api.c.md#xa_inject_message), [`xa_net_state`](src.ext_api.c.md#xa_net_state), [`xa_scripts_manifest`](src.ext_api.c.md#xa_scripts_manifest), [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump)

---

<a id="xb_puts"></a>

### `xb_puts`

`function` `inline` `static` | [include/ext_buf.h:32](../../include/ext_buf.h#L32)

```c
static inline void xb_puts(xb *b, const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `xb *` |  |  |
| `s` | `char *` |  |  |

*Called by:* [`xa_action_clicked`](src.ext_api.c.md#xa_action_clicked), [`xa_inject_message`](src.ext_api.c.md#xa_inject_message), [`xa_menu_clicked`](src.ext_api.c.md#xa_menu_clicked), [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump), [`xa_tab_events`](src.ext_api.c.md#xa_tab_events), [`xu_click`](src.ext_menu.c.md#xu_click), [`xu_dump`](src.ext_menu.c.md#xu_dump)

---

<a id="xb_str"></a>

### `xb_str`

`function` `inline` `static` | [include/ext_buf.h:35](../../include/ext_buf.h#L35)

```c
static inline void xb_str(xb *b, const char *s, size_t l)
```

A JSON string, safe inside a script too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `xb *` |  |  |
| `s` | `char *` |  |  |
| `l` | `size_t` |  |  |

*Calls:* [`xb_put`](#xb_put)

*Called by:* [`xa_inject_message`](src.ext_api.c.md#xa_inject_message), [`xa_net_state`](src.ext_api.c.md#xa_net_state)

---

## Macros

<a id="xb_max"></a>

### `XB_MAX`

`macro` | [include/ext_buf.h:12](../../include/ext_buf.h#L12)

```c
#define XB_MAX
```

---
