# `src/js_web.c`

> Source: [src/js_web.c:1](../../src/js_web.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`jwb_z`](#jwb_z)
- **Type Aliases:** [`z`](#z)
- **Functions:** [`jwb_install_workers`](#jwb_install_workers), [`jwb_install_inline`](#jwb_install_inline), [`jwb_install_audio`](#jwb_install_audio), [`jwb_install`](#jwb_install), [`jwb_install_page`](#jwb_install_page), [`jwb_no_network`](#jwb_no_network)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class z
    <<type_alias>> z
    class jwb_z
    <<struct>> jwb_z
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_web_c__jwb_install(["jwb_install"])
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_web_c__jwb_install_page(["jwb_install_page"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_js_web_c__jwb_no_network(["jwb_no_network"])
    n_src_js_web_c__jwb_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_web_c__jwb_install_page -.-> n_src_css_expand_fx_c__function
    n_src_js_web_c__jwb_install_page -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_web_c__jwb_no_network -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="jwb_z"></a>

### `jwb_z`

`struct` | [src/js_web.c:18](../../src/js_web.c#L18)

```c
typedef struct jwb_z
```

---

## Type Aliases

<a id="z"></a>

### `z`

`type_alias` | [src/js_web.c:17](../../src/js_web.c#L17)

```c
typedef struct jwb_z { z_stream z;
```

---

## Functions

<a id="jwb_install_workers"></a>

### `jwb_install_workers`

`function` | [src/js_web.c:140](../../src/js_web.c#L140)

```c
int jwb_install_workers(js_context *jc)
```

Worker, for a trusted page, over the realm natives js_install_realms just made.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_install_workers`](#jwb_install_workers) (include/js_web.h:26).

---

<a id="jwb_install_inline"></a>

### `jwb_install_inline`

`function` | [src/js_web.c:142](../../src/js_web.c#L142)

```c
int jwb_install_inline(js_context *jc)
```

Compiles the page's on<type>="..." attributes (spec/js_dom.md).

Only for a trusted page whose policy admits them; elsewhere they were removed at parsing. 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_install_inline`](#jwb_install_inline) (include/js_web.h:32).

---

<a id="jwb_install_audio"></a>

### `jwb_install_audio`

`function` | [src/js_web.c:144](../../src/js_web.c#L144)

```c
int jwb_install_audio(js_context *jc)
```

Web Audio over the natives jau_install just made (spec/web_audio.md).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_install_audio`](#jwb_install_audio) (include/js_web.h:35).

---

<a id="jwb_install"></a>

### `jwb_install`

`function` | [src/js_web.c:146](../../src/js_web.c#L146)

```c
int jwb_install(js_context *jc)
```

The page-independent part, after every other shim of the document.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_install`](#jwb_install) (include/js_web.h:22).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jwb_install_page"></a>

### `jwb_install_page`

`function` | [src/js_web.c:159](../../src/js_web.c#L159)

```c
int jwb_install_page(js_context *jc)
```

The members of `performance` and `navigator`, once the page's identity made them.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_install_page`](#jwb_install_page) (include/js_web.h:24).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jwb_no_network"></a>

### `jwb_no_network`

`function` | [src/js_web.c:166](../../src/js_web.c#L166)

```c
int jwb_no_network(js_context *jc)
```

A page without a network: the interfaces whose only use is one are not there.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwb_no_network`](#jwb_no_network) (include/js_web.h:28).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
