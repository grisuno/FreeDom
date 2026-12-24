# `include/js_web.h`

> Source: [include/js_web.h:1](../../include/js_web.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

## Contents

- **Functions:** [`jwb_install`](#jwb_install), [`jwb_install_page`](#jwb_install_page), [`jwb_install_workers`](#jwb_install_workers), [`jwb_no_network`](#jwb_no_network)
- **Macros:** [`JWB_MAX_INFLATE`](#jwb_max_inflate)

## Functions

<a id="jwb_install"></a>

### `jwb_install`

`function` | [include/js_web.h:22](../../include/js_web.h#L22)

```c
int jwb_install(js_context *ctx);
```

The page-independent part, after every other shim of the document.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jwb_install_page"></a>

### `jwb_install_page`

`function` | [include/js_web.h:24](../../include/js_web.h#L24)

```c
int jwb_install_page(js_context *ctx);
```

The members of `performance` and `navigator`, once the page's identity made them.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jwb_install_workers"></a>

### `jwb_install_workers`

`function` | [include/js_web.h:26](../../include/js_web.h#L26)

```c
int jwb_install_workers(js_context *ctx);
```

Worker, for a trusted page, over the realm natives js_install_realms just made.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

*Called by:* [`jt_enable_worker`](src.js_trusted.c.md#jt_enable_worker)

---

<a id="jwb_no_network"></a>

### `jwb_no_network`

`function` | [include/js_web.h:28](../../include/js_web.h#L28)

```c
int jwb_no_network(js_context *ctx);
```

A page without a network: the interfaces whose only use is one are not there.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

## Macros

<a id="jwb_max_inflate"></a>

### `JWB_MAX_INFLATE`

`macro` | [include/js_web.h:19](../../include/js_web.h#L19)

```c
#define JWB_MAX_INFLATE
```

Most bytes one chunk may inflate to before the stream errors.

---
