# `include/ext_msg.h`

> Source: [include/ext_msg.h:1](../../include/ext_msg.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`xm_parsed`](#xm_parsed), [`xm_req`](#xm_req), [`xm_port`](#xm_port), [`xm_router`](#xm_router), [`xm_delivery`](#xm_delivery), [`xm_sender`](#xm_sender)
- **Type Aliases:** [`kind`](#kind), [`id`](#id), [`id`](#id), [`r`](#r), [`to_bg`](#to_bg), [`uid`](#uid)
- **Functions:** [`xm_parse`](#xm_parse), [`xm_format`](#xm_format), [`xm_init`](#xm_init), [`xm_open`](#xm_open), [`xm_close`](#xm_close), [`out`](#out), [`xm_bg_gone`](#xm_bg_gone), [`xm_live`](#xm_live), [`xm_ports_live`](#xm_ports_live), [`xm_from_window`](#xm_from_window), [`xm_from_bg`](#xm_from_bg), [`xm_notice`](#xm_notice), [`xm_delivery_free`](#xm_delivery_free)
- **Macros:** [`XM_MAX_MSG`](#xm_max_msg), [`XM_MAX_PENDING`](#xm_max_pending), [`XM_MAX_ID`](#xm_max_id), [`XM_BG_UID`](#xm_bg_uid), [`XM_MAX_PORTS`](#xm_max_ports), [`XM_MAX_GONE`](#xm_max_gone), [`XM_BG_KEY_BASE`](#xm_bg_key_base)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class kind
    <<type_alias>> kind
    class xm_parsed
    <<struct>> xm_parsed
    class id
    <<type_alias>> id
    class xm_req
    <<struct>> xm_req
    class id
    <<type_alias>> id
    class xm_port
    <<struct>> xm_port
    class r
    <<type_alias>> r
    class xm_router
    <<struct>> xm_router
    class to_bg
    <<type_alias>> to_bg
    class xm_delivery
    <<struct>> xm_delivery
    class uid
    <<type_alias>> uid
    class xm_sender
    <<struct>> xm_sender
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_ext_msg_h__XM_BG_KEY_BASE(["XM_BG_KEY_BASE"])
    n_include_ext_msg_h__XM_MAX_MSG(["XM_MAX_MSG"])
    n_include_ext_msg_h__XM_BG_KEY_BASE --> n_include_ext_msg_h__XM_MAX_MSG
```

## Structs

<a id="xm_parsed"></a>

### `xm_parsed`

`struct` | [include/ext_msg.h:24](../../include/ext_msg.h#L24)

```c
typedef struct xm_parsed
```

One wire message: "<kind>\t<n>\t<json>".

---

<a id="xm_req"></a>

### `xm_req`

`struct` | [include/ext_msg.h:43](../../include/ext_msg.h#L43)

```c
typedef struct xm_req
```

---

<a id="xm_port"></a>

### `xm_port`

`struct` | [include/ext_msg.h:55](../../include/ext_msg.h#L55)

```c
typedef struct xm_port
```

A port between a content script of window uid and the background of ext: opened by the content script (runtime.connect: bgkey = id) or by the background (tabs.connect: bgkey is the background's own name, >= XM_BG_KEY_BASE, and local = XM_BG_KEY_BASE + id).

---

<a id="xm_router"></a>

### `xm_router`

`struct` | [include/ext_msg.h:63](../../include/ext_msg.h#L63)

```c
typedef struct xm_router
```

---

<a id="xm_delivery"></a>

### `xm_delivery`

`struct` | [include/ext_msg.h:96](../../include/ext_msg.h#L96)

```c
typedef struct xm_delivery
```

A message to deliver: to the background of ext (to_bg) or to window uid. data is malloc'd "<kind>\t<n>\t<json>" (free it).

---

<a id="xm_sender"></a>

### `xm_sender`

`struct` | [include/ext_msg.h:105](../../include/ext_msg.h#L105)

```c
typedef struct xm_sender
```

Where a window's message came from, as the PARENT knows it (never as the worker says).

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/ext_msg.h:24](../../include/ext_msg.h#L24)

```c
typedef struct xm_parsed { char kind;
```

One wire message: "<kind>\t<n>\t<json>".

---

<a id="id"></a>

### `id`

`type_alias` | [include/ext_msg.h:42](../../include/ext_msg.h#L42)

```c
typedef struct xm_req { uint64_t id;
```

---

<a id="id"></a>

### `id`

`type_alias` | [include/ext_msg.h:55](../../include/ext_msg.h#L55)

```c
typedef struct xm_port { uint64_t id;
```

A port between a content script of window uid and the background of ext: opened by the content script (runtime.connect: bgkey = id) or by the background (tabs.connect: bgkey is the background's own name, >= XM_BG_KEY_BASE, and local = XM_BG_KEY_BASE + id).

---

<a id="r"></a>

### `r`

`type_alias` | [include/ext_msg.h:62](../../include/ext_msg.h#L62)

```c
typedef struct xm_router { xm_req r[XM_MAX_PENDING];
```

---

<a id="to_bg"></a>

### `to_bg`

`type_alias` | [include/ext_msg.h:96](../../include/ext_msg.h#L96)

```c
typedef struct xm_delivery { int to_bg;
```

A message to deliver: to the background of ext (to_bg) or to window uid. data is malloc'd "<kind>\t<n>\t<json>" (free it).

---

<a id="uid"></a>

### `uid`

`type_alias` | [include/ext_msg.h:105](../../include/ext_msg.h#L105)

```c
typedef struct xm_sender { uint32_t uid;
```

Where a window's message came from, as the PARENT knows it (never as the worker says).

---

## Functions

<a id="xm_parse"></a>

### `xm_parse`

`function` | [include/ext_msg.h:33](../../include/ext_msg.h#L33)

```c
int xm_parse(const char *d, size_t len, xm_parsed *out);
```

0 and *out for a well-formed message, -1 otherwise (unknown kind, bad or oversized id, missing separators, empty or oversized json).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xm_parsed *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_format"></a>

### `xm_format`

`function` | [include/ext_msg.h:37](../../include/ext_msg.h#L37)

```c
size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);
```

Writes "<kind>\t<n>\t" + json[0..jl) into out (cap bytes, NUL added).

Returns the length, or 0 when it does not fit or an argument is invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` | `char` |  |  |
| `n` | `uint64_t` |  |  |
| `json` | `char *` |  |  |
| `jl` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="xm_init"></a>

### `xm_init`

`function` | [include/ext_msg.h:69](../../include/ext_msg.h#L69)

```c
void xm_init(xm_router *x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_open"></a>

### `xm_open`

`function` | [include/ext_msg.h:73](../../include/ext_msg.h#L73)

```c
uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext);
```

Opens a request and returns its parent id (> 0), or 0 when the table is full or an argument is invalid (a to-tab request needs a nonzero to_uid; a to-bg one has to_uid 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `dir` | `xm_dir` |  |  |
| `from_uid` | `uint32_t` |  |  |
| `to_uid` | `uint32_t` |  |  |
| `local` | `uint64_t` |  |  |
| `ext` | `uint16_t` |  |  |

**Returns:** `uint64_t`

---

<a id="xm_close"></a>

### `xm_close`

`function` | [include/ext_msg.h:79](../../include/ext_msg.h#L79)

```c
int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);
```

Closes request id when `replier_uid` (XM_BG_UID for a background) answering for extension `ext` is exactly the one it waits for.

0 and *out (the closed request), or -1 (unknown, already answered, wrong replier or extension): the answer is dropped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `id` | `uint64_t` |  |  |
| `replier_uid` | `uint32_t` |  |  |
| `ext` | `uint16_t` |  |  |
| `out` | `xm_req *` |  |  |

**Returns:** `int`

---

<a id="out"></a>

### `out`

`function` | [include/ext_msg.h:82](../../include/ext_msg.h#L82)

```c
* answer is closed and copied to out (up to cap) so the asker can be told, and every port it * held is closed and copied (XM_PORT) so the background is told. Returns the count copied. */ size_t xm_gon
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cap` | `up to` |  |  |

**Returns:** `* answer is closed and copied to`

---

<a id="xm_bg_gone"></a>

### `xm_bg_gone`

`function` | [include/ext_msg.h:87](../../include/ext_msg.h#L87)

```c
size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);
```

The background of ext is gone (crashed, failed to load): same as xm_gone for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `ext` | `uint16_t` |  |  |
| `out` | `xm_req *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_live"></a>

### `xm_live`

`function` | [include/ext_msg.h:89](../../include/ext_msg.h#L89)

```c
size_t xm_live(const xm_router *x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_ports_live"></a>

### `xm_ports_live`

`function` | [include/ext_msg.h:90](../../include/ext_msg.h#L90)

```c
size_t xm_ports_live(const xm_router *x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_from_window"></a>

### `xm_from_window`

`function` | [include/ext_msg.h:116](../../include/ext_msg.h#L116)

```c
int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out);
```

A content script of extension ext in window s spoke (`d`, `len` = one wire message).

Returns 1 with *out filled, or 0 when the message is dropped. A request the table cannot hold is answered at once with "x\t<n>\t0" to the window (no receiver).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `s` | `xm_sender *` |  |  |
| `ext` | `uint16_t` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xm_delivery *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_from_bg"></a>

### `xm_from_bg`

`function` | [include/ext_msg.h:120](../../include/ext_msg.h#L120)

```c
int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);
```

The background of extension ext spoke.

Same contract.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `ext` | `uint16_t` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xm_delivery *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_notice"></a>

### `xm_notice`

`function` | [include/ext_msg.h:124](../../include/ext_msg.h#L124)

```c
int xm_notice(const xm_req *q, xm_delivery *out);
```

The notice for what xm_gone/xm_bg_gone closed: "x" (no answer) to whoever asked a request, "d" (disconnect) to the other end of a port.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `xm_req *` |  |  |
| `out` | `xm_delivery *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

<a id="xm_delivery_free"></a>

### `xm_delivery_free`

`function` | [include/ext_msg.h:126](../../include/ext_msg.h#L126)

```c
void xm_delivery_free(xm_delivery *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `xm_delivery *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="xm_max_msg"></a>

### `XM_MAX_MSG`

`macro` | [include/ext_msg.h:15](../../include/ext_msg.h#L15)

```c
#define XM_MAX_MSG
```

*Called by:* [`XM_BG_KEY_BASE`](#xm_bg_key_base)

---

<a id="xm_max_pending"></a>

### `XM_MAX_PENDING`

`macro` | [include/ext_msg.h:16](../../include/ext_msg.h#L16)

```c
#define XM_MAX_PENDING
```

bytes of one message's JSON

---

<a id="xm_max_id"></a>

### `XM_MAX_ID`

`macro` | [include/ext_msg.h:17](../../include/ext_msg.h#L17)

```c
#define XM_MAX_ID
```

live requests, whole window

---

<a id="xm_bg_uid"></a>

### `XM_BG_UID`

`macro` | [include/ext_msg.h:18](../../include/ext_msg.h#L18)

```c
#define XM_BG_UID
```

2^53 - 1: a JS-safe integer

---

<a id="xm_max_ports"></a>

### `XM_MAX_PORTS`

`macro` | [include/ext_msg.h:19](../../include/ext_msg.h#L19)

```c
#define XM_MAX_PORTS
```

the background is not a window: uid 0 + ext

---

<a id="xm_max_gone"></a>

### `XM_MAX_GONE`

`macro` | [include/ext_msg.h:20](../../include/ext_msg.h#L20)

```c
#define XM_MAX_GONE
```

open runtime.connect ports, whole window

---

<a id="xm_bg_key_base"></a>

### `XM_BG_KEY_BASE`

`macro` | [include/ext_msg.h:21](../../include/ext_msg.h#L21)

```c
#define XM_BG_KEY_BASE
```

what one xm_gone/xm_bg_gone can report

*Calls:* [`XM_MAX_MSG`](#xm_max_msg)

---
