# `include/js_trusted.h`

> Source: [include/js_trusted.h:1](../../include/js_trusted.h#L1) | language `h` | coverage 42.1% | [API index](../index.md)

## Contents

- **Structs:** [`jt_ws_op`](#jt_ws_op)
- **Enums:** [`jt_ws_kind`](#jt_ws_kind), [`jt_ws_event_kind`](#jt_ws_event_kind)
- **Type Aliases:** [`kind`](#kind)
- **Functions:** [`null`](#null), [`jt_scan_frames`](#jt_scan_frames), [`scripts`](#scripts), [`jt_take_opens`](#jt_take_opens), [`parent`](#parent), [`jt_take_ws`](#jt_take_ws), [`jt_ws_ops_free`](#jt_ws_ops_free), [`jt_ws_event`](#jt_ws_event), [`jt_take_storage`](#jt_take_storage), [`realm`](#realm)
- **Macros:** [`JT_WS_MAX`](#jt_ws_max), [`JT_WS_MAX_OPS`](#jt_ws_max_ops), [`JT_WS_MAX_UPLOAD`](#jt_ws_max_upload), [`JT_WS_MAX_BYTES`](#jt_ws_max_bytes)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jt_ws_kind
    <<enum>> jt_ws_kind
    class kind
    <<type_alias>> kind
    class jt_ws_op
    <<struct>> jt_ws_op
    class jt_ws_event_kind
    <<enum>> jt_ws_event_kind
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_js_trusted_h__JT_WS_MAX_BYTES(["JT_WS_MAX_BYTES"])
    n_include_tab_h__bytes["tab.bytes"]
    n_src_file_grant_c__token["file_grant.token"]
    n_include_js_trusted_h__JT_WS_MAX_BYTES -.-> n_include_tab_h__bytes
    n_include_js_trusted_h__JT_WS_MAX_BYTES -.-> n_src_file_grant_c__token
```

## Structs

<a id="jt_ws_op"></a>

### `jt_ws_op`

`struct` | [include/js_trusted.h:87](../../include/js_trusted.h#L87)

```c
typedef struct jt_ws_op
```

---

## Enums

<a id="jt_ws_kind"></a>

### `jt_ws_kind`

`enum` | [include/js_trusted.h:61](../../include/js_trusted.h#L61)

```c
typedef enum jt_ws_kind
```

---

<a id="jt_ws_event_kind"></a>

### `jt_ws_event_kind`

`enum` | [include/js_trusted.h:94](../../include/js_trusted.h#L94)

```c
typedef enum jt_ws_event_kind
```

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/js_trusted.h:86](../../include/js_trusted.h#L86)

```c
typedef struct jt_ws_op { int kind;
```

---

## Functions

<a id="null"></a>

### `null`

`function` | [include/js_trusted.h:25](../../include/js_trusted.h#L25)

```c
* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up to 4 raw targets per operation for the parent, which * gates each like a navigation a
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reference` | `no cross-window` |  |  |
| `channel` | `so no same-origin *` |  |  |

**Returns:** `* noopener semantics: it returns`

---

<a id="jt_scan_frames"></a>

### `jt_scan_frames`

`function` | [include/js_trusted.h:44](../../include/js_trusted.h#L44)

```c
void jt_scan_frames(js_context *ctx);
```

Marks the <iframe> elements added since the last scan and queues their opens and closes.

Before a view is derived, so the view that travels with an open already has the frame's box (spec/frame_broker.md 12).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

---

<a id="scripts"></a>

### `scripts`

`function` | [include/js_trusted.h:47](../../include/js_trusted.h#L47)

```c
* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status jt_viewport_hint(js_context *ctx, int width, int height);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `them` | `the first geometry table only exists after` |  |  |

**Returns:** `*`

---

<a id="jt_take_opens"></a>

### `jt_take_opens`

`function` | [include/js_trusted.h:52](../../include/js_trusted.h#L52)

```c
char *jt_take_opens(js_context *ctx);
```

Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url "" = about:blank), or NULL when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `char *`

---

<a id="parent"></a>

### `parent`

`function` | [include/js_trusted.h:119](../../include/js_trusted.h#L119)

```c
* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);
```

**Returns:** `* socket: the object records operations for the`

---

<a id="jt_take_ws"></a>

### `jt_take_ws`

`function` | [include/js_trusted.h:125](../../include/js_trusted.h#L125)

```c
size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);
```

Drains up to cap recorded operations into ops (each data owned; release with jt_ws_ops_free).

Returns the count. Operations past JT_WS_MAX_OPS/JT_WS_MAX_BYTES are dropped and their socket is errored+closed on the page side.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `ops` | `jt_ws_op *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="jt_ws_ops_free"></a>

### `jt_ws_ops_free`

`function` | [include/js_trusted.h:126](../../include/js_trusted.h#L126)

```c
void jt_ws_ops_free(jt_ws_op *ops, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ops` | `jt_ws_op *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="jt_ws_event"></a>

### `jt_ws_event`

`function` | [include/js_trusted.h:131](../../include/js_trusted.h#L131)

```c
int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);
```

Delivers a socket event from the parent: data enters JS as a VALUE (a string for text, an ArrayBuffer for binary, the reason for close), never as source.

Returns 1 when a live socket with that id received it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `id` | `int` |  |  |
| `kind` | `int` |  |  |
| `code` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="jt_take_storage"></a>

### `jt_take_storage`

`function` | [include/js_trusted.h:145](../../include/js_trusted.h#L145)

```c
int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len);
```

When the store changed since the last call, returns 1 with an owned snapshot of the whole store in *out (length *len) and clears the dirty bit; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `area` | `wst_area` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="realm"></a>

### `realm`

`function` | [include/js_trusted.h:148](../../include/js_trusted.h#L148)

```c
* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and budget. ctx NULL => JD_ERR_NULL_ARG. */ jd_status jt_enable_worker(js_context *ctx);
```

**Returns:** `* runs in its own`

---

## Macros

<a id="jt_ws_max"></a>

### `JT_WS_MAX`

`macro` | [include/js_trusted.h:56](../../include/js_trusted.h#L56)

```c
#define JT_WS_MAX
```

---

<a id="jt_ws_max_ops"></a>

### `JT_WS_MAX_OPS`

`macro` | [include/js_trusted.h:57](../../include/js_trusted.h#L57)

```c
#define JT_WS_MAX_OPS
```

sockets per page

---

<a id="jt_ws_max_upload"></a>

### `JT_WS_MAX_UPLOAD`

`macro` | [include/js_trusted.h:58](../../include/js_trusted.h#L58)

```c
#define JT_WS_MAX_UPLOAD
```

ops per response

---

<a id="jt_ws_max_bytes"></a>

### `JT_WS_MAX_BYTES`

`macro` | [include/js_trusted.h:59](../../include/js_trusted.h#L59)

```c
#define JT_WS_MAX_BYTES
```

one JT_WS_FORM_MULTIPART, beside JT_WS_MAX_BYTES

*Calls:* [`bytes`](include.tab.h.md#bytes), [`token`](src.file_grant.c.md#token)

---
