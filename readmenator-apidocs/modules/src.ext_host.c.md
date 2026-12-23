# `src/ext_host.c`

> Source: [src/ext_host.c:1](../../src/ext_host.c#L1) | language `c` | coverage 61.1% | [API index](../index.md)

## Contents

- **Structs:** [`xh_msg`](#xh_msg), [`xh_host`](#xh_host), [`xh_wait`](#xh_wait), [`xh_group`](#xh_group)
- **Type Aliases:** [`id`](#id)
- **Functions:** [`xh_group_start`](#xh_group_start), [`xh_group_fd`](#xh_group_fd), [`xh_group_has`](#xh_group_has), [`xh_group_post`](#xh_group_post), [`xh_filter_body`](#xh_filter_body), [`xh_web_request`](#xh_web_request), [`xh_gate_set`](#xh_gate_set), [`xh_gate_request`](#xh_gate_request), [`xh_gate_filter`](#xh_gate_filter), [`xh_group_take`](#xh_group_take), [`xh_group_free`](#xh_group_free)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xh_msg
    <<struct>> xh_msg
    class xh_host
    <<struct>> xh_host
    class id
    <<type_alias>> id
    class xh_wait
    <<struct>> xh_wait
    class xh_group
    <<struct>> xh_group
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_host_c__xh_group_start(["xh_group_start"])
    n_src_ext_host_c__xh_group_free(["xh_group_free"])
    n_src_ext_host_c__xh_gate_request(["xh_gate_request"])
    n_src_ext_host_c__xh_web_request(["xh_web_request"])
    n_src_ext_host_c__xh_gate_filter(["xh_gate_filter"])
    n_src_ext_host_c__xh_filter_body(["xh_filter_body"])
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_include_webext_store_h__wxs_bg_doc["webext_store.wxs_bg_doc"]
    n_include_webext_store_h__wxs_bg_path["webext_store.wxs_bg_path"]
    n_include_webext_store_h__wxs_count["webext_store.wxs_count"]
    n_include_webext_store_h__wxs_ext_id["webext_store.wxs_ext_id"]
    n_include_webext_store_h__wxs_manifest_json["webext_store.wxs_manifest_json"]
    n_src_webext_store_c__wxs_bg_bundle["webext_store.wxs_bg_bundle"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_request_c__wr_filter_take["web_request.wr_filter_take"]
    n_src_ext_host_c__xh_group_take(["xh_group_take"])
    n_src_ext_host_c__xh_group_start --> n_src_ext_host_c__xh_group_free
    n_src_ext_host_c__xh_gate_request --> n_src_ext_host_c__xh_web_request
    n_src_ext_host_c__xh_gate_filter --> n_src_ext_host_c__xh_filter_body
    n_src_ext_host_c__xh_group_start -.-> n_include_chrome_layout_h__close
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_bg_doc
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_bg_path
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_count
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_ext_id
    n_src_ext_host_c__xh_group_start -.-> n_include_webext_store_h__wxs_manifest_json
    n_src_ext_host_c__xh_group_start -.-> n_src_webext_store_c__wxs_bg_bundle
    n_src_ext_host_c__xh_web_request -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_host_c__xh_web_request -.-> n_src_web_request_c__wr_filter_take
    n_src_ext_host_c__xh_group_take -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_host_c__xh_group_free -.-> n_include_chrome_layout_h__close
```

## Structs

<a id="xh_msg"></a>

### `xh_msg`

`struct` | [src/ext_host.c:29](../../src/ext_host.c#L29)

```c
typedef struct xh_msg { char *data; size_t len; } xh_msg;
```

---

<a id="xh_host"></a>

### `xh_host`

`struct` | [src/ext_host.c:31](../../src/ext_host.c#L31)

```c
typedef struct xh_host
```

---

<a id="xh_wait"></a>

### `xh_wait`

`struct` | [src/ext_host.c:52](../../src/ext_host.c#L52)

```c
typedef struct xh_wait
```

A network thread waiting for one answer; lives on its stack, linked under g->mu.

---

<a id="xh_group"></a>

### `xh_group`

`struct` | [src/ext_host.c:68](../../src/ext_host.c#L68)

```c
struct xh_group
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/ext_host.c:52](../../src/ext_host.c#L52)

```c
typedef struct xh_wait { uint64_t id;
```

A network thread waiting for one answer; lives on its stack, linked under g->mu.

---

## Functions

<a id="xh_group_start"></a>

### `xh_group_start`

`function` | [src/ext_host.c:343](../../src/ext_host.c#L343)

```c
xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose)
```

Starts a host for every extension of s that has a background.

The store and what net points to must outlive the group; net == NULL: backgrounds have no network. Returns NULL when there is none (or on OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `net` | `xh_net *` |  |  |
| `verbose` | `int` |  |  |

**Returns:** `xh_group *`

> **Inherited:** Documentation from [`xh_group_start`](#xh_group_start) (include/ext_host.h:47).

*Calls:* [`close`](include.chrome_layout.h.md#close), [`wxs_bg_doc`](include.webext_store.h.md#wxs_bg_doc), [`wxs_bg_path`](include.webext_store.h.md#wxs_bg_path), [`wxs_count`](include.webext_store.h.md#wxs_count), [`wxs_ext_id`](include.webext_store.h.md#wxs_ext_id), [`wxs_manifest_json`](include.webext_store.h.md#wxs_manifest_json), [`xh_group_free`](#xh_group_free), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle)

---

<a id="xh_group_fd"></a>

### `xh_group_fd`

`function` | [src/ext_host.c:395](../../src/ext_host.c#L395)

```c
int xh_group_fd(const xh_group *g)
```

Readable while messages wait (eventfd), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xh_group_fd`](#xh_group_fd) (include/ext_host.h:50).

---

<a id="xh_group_has"></a>

### `xh_group_has`

`function` | [src/ext_host.c:403](../../src/ext_host.c#L403)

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

> **Inherited:** Documentation from [`xh_group_has`](#xh_group_has) (include/ext_host.h:53).

---

<a id="xh_group_post"></a>

### `xh_group_post`

`function` | [src/ext_host.c:423](../../src/ext_host.c#L423)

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

> **Inherited:** Documentation from [`xh_group_post`](#xh_group_post) (include/ext_host.h:57).

---

<a id="xh_filter_body"></a>

### `xh_filter_body`

`function` | [src/ext_host.c:503](../../src/ext_host.c#L503)

```c
int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len)
```

filterResponseData: hands the body of answered request r to every background that asked for it, in install order, and leaves in its place what they wrote (*body malloc'd, NUL-terminated).

Waits like xh_web_request. 0, or -1 with *ext set: the request must fail.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `body` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xh_filter_body`](#xh_filter_body) (include/ext_host.h:72).

*Called by:* [`xh_gate_filter`](#xh_gate_filter)

---

<a id="xh_web_request"></a>

### `xh_web_request`

`function` | [src/ext_host.c:515](../../src/ext_host.c#L515)

```c
wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `ev` | `wr_event` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `url` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `wr_verdict`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy), [`wr_filter_take`](src.web_request.c.md#wr_filter_take)

*Called by:* [`xh_gate_request`](#xh_gate_request)

---

<a id="xh_gate_set"></a>

### `xh_gate_set`

`function` | [src/ext_host.c:544](../../src/ext_host.c#L544)

```c
void xh_gate_set(xh_gate *t, xh_group *g)
```

define XH_GATE_INIT { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, NULL, 0, 0 }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xh_gate *` |  |  |
| `g` | `xh_group *` |  |  |

> **Inherited:** Documentation from [`xh_gate_set`](#xh_gate_set) (include/ext_host.h:85).

---

<a id="xh_gate_request"></a>

### `xh_gate_request`

`function` | [src/ext_host.c:575](../../src/ext_host.c#L575)

```c
wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xh_gate *` |  |  |
| `ev` | `wr_event` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `url` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `wr_verdict`

*Calls:* [`xh_web_request`](#xh_web_request)

*Called by:* [`ext_hop`](gui.bui_webreq.c.md#ext_hop), [`ext_request_ask`](gui.bui_webreq.c.md#ext_request_ask), [`ext_request_done`](gui.bui_webreq.c.md#ext_request_done), [`ext_request_headers`](gui.bui_webreq.c.md#ext_request_headers), [`ext_response_judge`](gui.bui_webreq.c.md#ext_response_judge)

---

<a id="xh_gate_filter"></a>

### `xh_gate_filter`

`function` | [src/ext_host.c:586](../../src/ext_host.c#L586)

```c
int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xh_gate *` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `body` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`xh_filter_body`](#xh_filter_body)

---

<a id="xh_group_take"></a>

### `xh_group_take`

`function` | [src/ext_host.c:594](../../src/ext_host.c#L594)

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

> **Inherited:** Documentation from [`xh_group_take`](#xh_group_take) (include/ext_host.h:60).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xh_group_free"></a>

### `xh_group_free`

`function` | [src/ext_host.c:609](../../src/ext_host.c#L609)

```c
void xh_group_free(xh_group *g)
```

Stops every host (joins the threads, kills the workers).

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

> **Inherited:** Documentation from [`xh_group_free`](#xh_group_free) (include/ext_host.h:92).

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
