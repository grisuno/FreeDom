# `include/image_loader.h`

> Source: [include/image_loader.h:1](../../include/image_loader.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Structs:** [`il_result`](#il_result)
- **Type Aliases:** [`il_loader`](#il_loader)
- **Functions:** [`il_new`](#il_new), [`il_request`](#il_request), [`il_uid`](#il_uid), [`il_close`](#il_close), [`il_result_free`](#il_result_free)
- **Macros:** [`IL_MAX_PENDING`](#il_max_pending)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class il_loader
    <<type_alias>> il_loader
    class il_result
    <<struct>> il_result
    class il_result_uid
    <<type_alias>> il_result_uid
```

## Structs

<a id="il_result"></a>

### `il_result`

`struct` | [include/image_loader.h:22](../../include/image_loader.h#L22)

```c
typedef struct il_result
```

Delivered as one pointer written to the loader's fd; the reader frees it (il_result_free).

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`uid`](#il_result-uid) | type_alias | Delivered as one pointer written to the loader's fd; the reader frees it (il_result_free). |

<a id="il_result-uid"></a>

#### `il_result.uid`

`type_alias` | [include/image_loader.h:22](../../include/image_loader.h#L22)

```c
typedef struct il_result { uint64_t uid;
```

Delivered as one pointer written to the loader's fd; the reader frees it (il_result_free).

---

## Type Aliases

<a id="il_loader"></a>

### `il_loader`

`type_alias` | [include/image_loader.h:18](../../include/image_loader.h#L18)

```c
typedef struct il_loader il_loader;
```

define IL_MAX_PENDING 1024u

---

## Functions

<a id="il_new"></a>

### `il_new`

`function` | [include/image_loader.h:30](../../include/image_loader.h#L30)

```c
il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);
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

---

<a id="il_request"></a>

### `il_request`

`function` | [include/image_loader.h:34](../../include/image_loader.h#L34)

```c
int il_request(il_loader *l, const char *href, const char *data);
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

---

<a id="il_uid"></a>

### `il_uid`

`function` | [include/image_loader.h:35](../../include/image_loader.h#L35)

```c
uint64_t il_uid(const il_loader *l);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `il_loader *` |  |  |

**Returns:** `uint64_t`

---

<a id="il_close"></a>

### `il_close`

`function` | [include/image_loader.h:38](../../include/image_loader.h#L38)

```c
void il_close(il_loader *l);
```

Drops what is queued and lets go: never waits for a transfer or a decode.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `il_loader *` |  |  |

---

<a id="il_result_free"></a>

### `il_result_free`

`function` | [include/image_loader.h:39](../../include/image_loader.h#L39)

```c
void il_result_free(il_result *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `il_result *` |  |  |

---

## Macros

<a id="il_max_pending"></a>

### `IL_MAX_PENDING`

`macro` | [include/image_loader.h:17](../../include/image_loader.h#L17)

```c
#define IL_MAX_PENDING
```

---
