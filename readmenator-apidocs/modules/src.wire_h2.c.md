# `src/wire_h2.c`

> Source: [src/wire_h2.c:1](../../src/wire_h2.c#L1) | language `c` | coverage 16.7% | [API index](../index.md)

## Contents

- **Functions:** [`nghttp2_submit_settings`](#nghttp2_submit_settings), [`nghttp2_session_set_local_window_size`](#nghttp2_session_set_local_window_size), [`nghttp2_submit_request`](#nghttp2_submit_request)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`WH2_EXPORT`](#wh2_export)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wire_h2_c__nghttp2_submit_settings(["nghttp2_submit_settings"])
    n_include_wire_identity_h__wid_h2_settings["wire_identity.wid_h2_settings"]
    n_src_wire_h2_c__nghttp2_submit_request(["nghttp2_submit_request"])
    n_include_wire_identity_h__wid_h2_order["wire_identity.wid_h2_order"]
    n_src_wire_h2_c__nghttp2_submit_settings -.-> n_include_wire_identity_h__wid_h2_settings
    n_src_wire_h2_c__nghttp2_submit_request -.-> n_include_wire_identity_h__wid_h2_order
```

## Functions

<a id="nghttp2_submit_settings"></a>

### `nghttp2_submit_settings`

`function` | [src/wire_h2.c:32](../../src/wire_h2.c#L32)

```c
WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags, const nghttp2_settings_entry *iv, size_t niv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `session` | `nghttp2_session *` |  |  |
| `flags` | `uint8_t` |  |  |
| `iv` | `nghttp2_settings_entry *` |  |  |
| `niv` | `size_t` |  |  |

**Returns:** `WH2_EXPORT int`

*Calls:* [`wid_h2_settings`](include.wire_identity.h.md#wid_h2_settings)

---

<a id="nghttp2_session_set_local_window_size"></a>

### `nghttp2_session_set_local_window_size`

`function` | [src/wire_h2.c:42](../../src/wire_h2.c#L42)

```c
WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags, int32_t stream_id, int32_t window_size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `session` | `nghttp2_session *` |  |  |
| `flags` | `uint8_t` |  |  |
| `stream_id` | `int32_t` |  |  |
| `window_size` | `int32_t` |  |  |

**Returns:** `WH2_EXPORT int`

---

<a id="nghttp2_submit_request"></a>

### `nghttp2_submit_request`

`function` | [src/wire_h2.c:50](../../src/wire_h2.c#L50)

```c
WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session, const nghttp2_priority_spec *pri_spec, const nghttp2_nv *nva, size_t nvlen, const nghttp2_data_provider *data_prd, void *stream_user_data)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `session` | `nghttp2_session *` |  |  |
| `pri_spec` | `nghttp2_priority_spec *` |  |  |
| `nva` | `nghttp2_nv *` |  |  |
| `nvlen` | `size_t` |  |  |
| `data_prd` | `nghttp2_data_provider *` |  |  |
| `stream_user_data` | `void *` |  |  |

**Returns:** `WH2_EXPORT int32_t`

*Calls:* [`wid_h2_order`](include.wire_identity.h.md#wid_h2_order)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/wire_h2.c:8](../../src/wire_h2.c#L8)

```c
#define _GNU_SOURCE
```

Firefox 153's HTTP/2 shape under libcurl (spec/wire_identity.md section 2.2).

libcurl offers no option for SETTINGS, the connection window or the header order, so the
executable defines the three nghttp2 entry points libcurl imports (default visibility: the
dynamic linker binds libcurl's references to the executable first) and forwards to the real
ones found with dlsym(RTLD_NEXT). Only what curl is about to SEND is touched; nghttp2 keeps its
flow-control accounting from what was really sent.

---

<a id="wh2_export"></a>

### `WH2_EXPORT`

`macro` | [src/wire_h2.c:15](../../src/wire_h2.c#L15)

```c
#define WH2_EXPORT
```

---
