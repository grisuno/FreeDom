# `src/ext_host.c`

> Source: [src/ext_host.c:1](../../src/ext_host.c#L1) | language `c` | coverage 63.6% | [API index](../index.md)

## Contents

- **Structs:** [`xh_msg`](#xh_msg), [`xh_host`](#xh_host), [`xh_group`](#xh_group)
- **Functions:** [`xh_group_start`](#xh_group_start), [`xh_group_fd`](#xh_group_fd), [`xh_group_has`](#xh_group_has), [`xh_group_post`](#xh_group_post), [`xh_group_take`](#xh_group_take), [`xh_group_free`](#xh_group_free)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xh_msg
    <<struct>> xh_msg
    class xh_host
    <<struct>> xh_host
    class xh_group
    <<struct>> xh_group
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_host_c__xh_group_start(["xh_group_start"])
    n_src_ext_host_c__xh_group_free(["xh_group_free"])
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_include_webext_store_h__wxs_bg_doc["webext_store.wxs_bg_doc"]
    n_include_webext_store_h__wxs_count["webext_store.wxs_count"]
    n_include_webext_store_h__wxs_ext_id["webext_store.wxs_ext_id"]
    n_src_webext_store_c__wxs_bg_bundle["webext_store.wxs_bg_bundle"]
    n_src_ext_host_c__xh_group_post(["xh_group_post"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_host_c__xh_group_take(["xh_group_take"])
    n_src_ext_host_c__xh_group_start --> n_src_ext_host_c__xh_group_free
    n_src_ext_host_c__xh_group_start -.-> n_include_chrome_layout_h__close
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_bg_doc
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_count
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_ext_id
    n_src_ext_host_c__xh_group_start -.-> n_src_webext_store_c__wxs_bg_bundle
    n_src_ext_host_c__xh_group_post -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_host_c__xh_group_take -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_host_c__xh_group_free -.-> n_include_chrome_layout_h__close
```

## Structs

<a id="xh_msg"></a>

### `xh_msg`

`struct` | [src/ext_host.c:22](../../src/ext_host.c#L22)

```c
typedef struct xh_msg { char *data; size_t len; } xh_msg;
```

---

<a id="xh_host"></a>

### `xh_host`

`struct` | [src/ext_host.c:24](../../src/ext_host.c#L24)

```c
typedef struct xh_host
```

---

<a id="xh_group"></a>

### `xh_group`

`struct` | [src/ext_host.c:42](../../src/ext_host.c#L42)

```c
struct xh_group
```

---

## Functions

<a id="xh_group_start"></a>

### `xh_group_start`

`function` | [src/ext_host.c:201](../../src/ext_host.c#L201)

```c
xh_group *xh_group_start(const wxs_store *s, int verbose)
```

Starts a host for every extension of s that has a background.

The store must outlive the group. Returns NULL when there is none (or on OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `verbose` | `int` |  |  |

**Returns:** `xh_group *`

> **Inherited:** Documentation from [`xh_group_start`](#xh_group_start) (include/ext_host.h:32).

*Calls:* [`close`](include.chrome_layout.h.md#close), [`wxs_bg_doc`](include.webext_store.h.md#wxs_bg_doc), [`wxs_count`](include.webext_store.h.md#wxs_count), [`wxs_ext_id`](include.webext_store.h.md#wxs_ext_id), [`xh_group_free`](#xh_group_free), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle)

---

<a id="xh_group_fd"></a>

### `xh_group_fd`

`function` | [src/ext_host.c:235](../../src/ext_host.c#L235)

```c
int xh_group_fd(const xh_group *g)
```

Readable while messages wait (eventfd), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xh_group_fd`](#xh_group_fd) (include/ext_host.h:35).

---

<a id="xh_group_has"></a>

### `xh_group_has`

`function` | [src/ext_host.c:243](../../src/ext_host.c#L243)

```c
int xh_group_has(const xh_group *g, uint16_t ext)
```

1 when extension ext has a live background.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `ext` | `uint16_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xh_group_has`](#xh_group_has) (include/ext_host.h:38).

---

<a id="xh_group_post"></a>

### `xh_group_post`

`function` | [src/ext_host.c:252](../../src/ext_host.c#L252)

```c
int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)
```

Queues one wire message for extension ext's background.

0, or -1 when it has none (gone) or its inbox is full.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xh_group_post`](#xh_group_post) (include/ext_host.h:42).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xh_group_take"></a>

### `xh_group_take`

`function` | [src/ext_host.c:267](../../src/ext_host.c#L267)

```c
size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)
```

Moves out up to cap messages (release each data with free).

Clears the fd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `out` | `xh_out *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`xh_group_take`](#xh_group_take) (include/ext_host.h:45).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xh_group_free"></a>

### `xh_group_free`

`function` | [src/ext_host.c:282](../../src/ext_host.c#L282)

```c
void xh_group_free(xh_group *g)
```

Stops every host (joins the threads, kills the workers).

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

> **Inherited:** Documentation from [`xh_group_free`](#xh_group_free) (include/ext_host.h:48).

*Calls:* [`close`](include.chrome_layout.h.md#close)

*Called by:* [`xh_group_start`](#xh_group_start)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/ext_host.c:6](../../src/ext_host.c#L6)

```c
#define _GNU_SOURCE
```

ext_host -- one thread + one confined worker per extension background (spec/ext_background.md).

The worker is a tab with no network and no page: a blank document whose extension bundle carries only the background scripts.

---
