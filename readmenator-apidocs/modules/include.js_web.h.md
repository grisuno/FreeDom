# `include/js_web.h`

> Source: [include/js_web.h:1](../../include/js_web.h#L1) | language `h` | coverage 87.5% | [API index](../index.md)

## Contents

- **Functions:** [`jwb_install`](#jwb_install), [`jwb_install_page`](#jwb_install_page), [`jwb_install_workers`](#jwb_install_workers), [`jwb_no_network`](#jwb_no_network), [`jwb_install_inline`](#jwb_install_inline), [`jwb_install_audio`](#jwb_install_audio)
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

<a id="jwb_install_inline"></a>

### `jwb_install_inline`

`function` | [include/js_web.h:32](../../include/js_web.h#L32)

```c
int jwb_install_inline(js_context *jc);
```

Compiles the page's on<type>="..." attributes (spec/js_dom.md).

Only for a trusted page whose policy admits them; elsewhere they were removed at parsing. 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jwb_install_audio"></a>

### `jwb_install_audio`

`function` | [include/js_web.h:35](../../include/js_web.h#L35)

```c
int jwb_install_audio(js_context *jc);
```

Web Audio over the natives jau_install just made (spec/web_audio.md).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

*Called by:* [`jau_install`](src.js_webaudio.c.md#jau_install)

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
