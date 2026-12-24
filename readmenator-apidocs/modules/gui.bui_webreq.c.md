# `gui/bui_webreq.c`

> Source: [gui/bui_webreq.c:1](../../gui/bui_webreq.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`ext_gate_set`](#ext_gate_set), [`ext_request_ask`](#ext_request_ask), [`ext_request_done`](#ext_request_done), [`ext_request_headers`](#ext_request_headers), [`ext_hop`](#ext_hop), [`ext_response_judge`](#ext_response_judge), [`ext_request_file`](#ext_request_file)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_webreq_c__ext_hop(["ext_hop"])
    n_gui_bui_webreq_c__ext_request_ask(["ext_request_ask"])
    n_src_ext_host_c__xh_gate_request["ext_host.xh_gate_request"]
    n_gui_bui_webreq_c__ext_request_done(["ext_request_done"])
    n_gui_bui_webreq_c__ext_request_headers(["ext_request_headers"])
    n_gui_bui_shared_h__net_host_refused["bui_shared.net_host_refused"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webext_store_c__wxs_net_route["webext_store.wxs_net_route"]
    n_gui_bui_webreq_c__ext_response_judge(["ext_response_judge"])
    n_gui_bui_webreq_c__ext_hop --> n_gui_bui_webreq_c__ext_request_ask
    n_gui_bui_webreq_c__ext_request_ask -.-> n_src_ext_host_c__xh_gate_request
    n_gui_bui_webreq_c__ext_request_done -.-> n_src_ext_host_c__xh_gate_request
    n_gui_bui_webreq_c__ext_request_headers -.-> n_src_ext_host_c__xh_gate_request
    n_gui_bui_webreq_c__ext_hop -.-> n_gui_bui_shared_h__net_host_refused
    n_gui_bui_webreq_c__ext_hop -.-> n_src_ext_host_c__xh_gate_request
    n_gui_bui_webreq_c__ext_hop -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_webreq_c__ext_hop -.-> n_src_webext_store_c__wxs_net_route
    n_gui_bui_webreq_c__ext_response_judge -.-> n_src_ext_host_c__xh_gate_request
```

## Functions

<a id="ext_gate_set"></a>

### `ext_gate_set`

`function` | [gui/bui_webreq.c:19](../../gui/bui_webreq.c#L19)

```c
void ext_gate_set(xh_group *g)
```

The current backgrounds (NULL none); returns when no network thread is inside the previous ones.

On the window's thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

> **Inherited:** Documentation from [`ext_gate_set`](#ext_gate_set) (gui/bui_shared.h:191).

---

<a id="ext_request_ask"></a>

### `ext_request_ask`

`function` | [gui/bui_webreq.c:63](../../gui/bui_webreq.c#L63)

```c
wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `ext_req *` |  |  |
| `ext` | `uint16_t *` |  |  |
| `to` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `wr_verdict`

*Calls:* [`xh_gate_request`](src.ext_host.c.md#xh_gate_request)

*Called by:* [`ext_hop`](#ext_hop)

---

<a id="ext_request_done"></a>

### `ext_request_done`

`function` | [gui/bui_webreq.c:70](../../gui/bui_webreq.c#L70)

```c
void ext_request_done(ext_req *q, int status)
```

Tells them how it ended: the HTTP status, or 0 when it failed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `ext_req *` |  |  |
| `status` | `int` |  |  |

> **Inherited:** Documentation from [`ext_request_done`](#ext_request_done) (gui/bui_shared.h:195).

*Calls:* [`xh_gate_request`](src.ext_host.c.md#xh_gate_request)

---

<a id="ext_request_headers"></a>

### `ext_request_headers`

`function` | [gui/bui_webreq.c:76](../../gui/bui_webreq.c#L76)

```c
size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap)
```

sf_config.hdr_cb: modifyHeaders rules, then onBeforeSendHeaders.

On the transfer's thread, each hop.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `url` | `char *` |  |  |
| `method` | `char *` |  |  |
| `lines` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ext_request_headers`](#ext_request_headers) (gui/bui_shared.h:214).

*Calls:* [`xh_gate_request`](src.ext_host.c.md#xh_gate_request)

---

<a id="ext_hop"></a>

### `ext_hop`

`function` | [gui/bui_webreq.c:113](../../gui/bui_webreq.c#L113)

```c
int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers)
```

sf_config.hop_cb: a redirect is a new request to its target, judged by the block list, the network rules and webRequest before anything is asked of it. a NULL: by the block list alone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `from` | `char *` |  |  |
| `to` | `char *` |  |  |
| `method` | `char *` |  |  |
| `code` | `long` |  |  |
| `headers` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_hop`](#ext_hop) (gui/bui_shared.h:217).

*Calls:* [`net_host_refused`](gui.bui_shared.h.md#net_host_refused), [`ext_request_ask`](#ext_request_ask), [`xh_gate_request`](src.ext_host.c.md#xh_gate_request), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wxs_net_route`](src.webext_store.c.md#wxs_net_route)

---

<a id="ext_response_judge"></a>

### `ext_response_judge`

`function` | [gui/bui_webreq.c:162](../../gui/bui_webreq.c#L162)

```c
wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `ext_hdr_ask *` |  |  |
| `resp` | `sf_response *` |  |  |
| `to` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `wr_verdict`

*Calls:* [`xh_gate_request`](src.ext_host.c.md#xh_gate_request)

---

<a id="ext_request_file"></a>

### `ext_request_file`

`function` | [gui/bui_webreq.c:193](../../gui/bui_webreq.c#L193)

```c
char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime)
```

The file of ext's OWN package a redirect names, malloc'd; NULL for any other address.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wx` | `wxs_store *` |  |  |
| `ext` | `uint16_t` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t *` |  |  |
| `mime` | `char **` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`ext_request_file`](#ext_request_file) (gui/bui_shared.h:224).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_webreq.c:6](../../gui/bui_webreq.c#L6)

```c
#define _GNU_SOURCE
```

bui_webreq -- webRequest on the window's network paths (spec/web_request.md): the network threads ask the extensions' backgrounds here, after the parent's own policy let the request through.

Reads no window state: what a request needs travels in ext_req.

---
