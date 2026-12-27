# `src/image_loader.c`

> Source: [src/image_loader.c:1](../../src/image_loader.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

## Contents

- **Structs:** [`il_req`](#il_req), [`il_loader`](#il_loader)
- **Functions:** [`il_result_free`](#il_result_free), [`il_uid`](#il_uid), [`il_new`](#il_new), [`il_request`](#il_request), [`il_close`](#il_close)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class il_req
    <<struct>> il_req
    class il_loader
    <<struct>> il_loader
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_image_loader_c__il_new(["il_new"])
    n_include_tab_h__free_ctx["tab.free_ctx"]
    n_src_image_loader_c__il_request(["il_request"])
    n_include_req_meta_h__rqm_ask_own["req_meta.rqm_ask_own"]
    n_src_req_meta_c__rqm_get_ask["req_meta.rqm_get_ask"]
    n_src_image_loader_c__il_close(["il_close"])
    n_src_shims_top_layer_js__CloseWatcher_destroy["top_layer.CloseWatcher.destroy"]
    n_src_image_loader_c__il_new -.-> n_include_tab_h__free_ctx
    n_src_image_loader_c__il_request -.-> n_include_req_meta_h__rqm_ask_own
    n_src_image_loader_c__il_request -.-> n_src_req_meta_c__rqm_get_ask
    n_src_image_loader_c__il_close -.-> n_src_shims_top_layer_js__CloseWatcher_destroy
```

## Structs

<a id="il_req"></a>

### `il_req`

`struct` | [src/image_loader.c:18](../../src/image_loader.c#L18)

```c
typedef struct il_req
```

---

<a id="il_loader"></a>

### `il_loader`

`struct` | [src/image_loader.c:33](../../src/image_loader.c#L33)

```c
struct il_loader
```

---

## Functions

<a id="il_result_free"></a>

### `il_result_free`

`function` | [src/image_loader.c:49](../../src/image_loader.c#L49)

```c
void il_result_free(il_result *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `il_result *` |  |  |

---

<a id="il_uid"></a>

### `il_uid`

`function` | [src/image_loader.c:56](../../src/image_loader.c#L56)

```c
uint64_t il_uid(const il_loader *l)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `il_loader *` |  |  |

**Returns:** `uint64_t`

---

<a id="il_new"></a>

### `il_new`

`function` | [src/image_loader.c:58](../../src/image_loader.c#L58)

```c
il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)
```

fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread ends. write_fd is borrowed.

NULL on OOM (fetch_ctx is then released).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `void` | `void (*free_ctx)( *)` |  |  |
| `write_fd` | `int` |  |  |

**Returns:** `il_loader *`

> **Inherited:** Documentation from [`il_new`](#il_new) (include/image_loader.h:30).

*Calls:* [`free_ctx`](include.tab.h.md#free_ctx)

---

<a id="il_request"></a>

### `il_request`

`function` | [src/image_loader.c:141](../../src/image_loader.c#L141)

```c
int il_request(il_loader *l, const char *href, const char *data)
```

Queues href; its bytes come from data, a data: URL, when given (spec/data_refs.md).

0 on success, -1 refused (cap, OOM, no thread). It is fetched in the name of the calling thread's rqm_ask (an iframe's image is not the page's). Never blocks on network or decode.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `il_loader *` |  |  |
| `href` | `char *` |  |  |
| `data` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`il_request`](#il_request) (include/image_loader.h:34).

*Calls:* [`rqm_ask_own`](include.req_meta.h.md#rqm_ask_own), [`rqm_get_ask`](src.req_meta.c.md#rqm_get_ask)

---

<a id="il_close"></a>

### `il_close`

`function` | [src/image_loader.c:173](../../src/image_loader.c#L173)

```c
void il_close(il_loader *l)
```

Drops what is queued and lets go: never waits for a transfer or a decode.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `il_loader *` |  |  |

> **Inherited:** Documentation from [`il_close`](#il_close) (include/image_loader.h:38).

*Calls:* [`CloseWatcher.destroy`](src.shims.top_layer.js.md#closewatcher-destroy)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/image_loader.c:4](../../src/image_loader.c#L4)

```c
#define _GNU_SOURCE
```

image_loader -- see include/image_loader.h and spec/page_load.md.

---
