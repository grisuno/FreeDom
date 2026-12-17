# `src/ext_msg.c`

> Source: [src/ext_msg.c:1](../../src/ext_msg.c#L1) | language `c` | coverage 53.3% | [API index](../index.md)

## Contents

- **Functions:** [`xm_parse`](#xm_parse), [`xm_format`](#xm_format), [`xm_init`](#xm_init), [`xm_open`](#xm_open), [`xm_close`](#xm_close), [`xm_gone`](#xm_gone), [`xm_bg_gone`](#xm_bg_gone), [`xm_ports_live`](#xm_ports_live), [`xm_live`](#xm_live), [`xm_from_window`](#xm_from_window), [`xm_from_bg`](#xm_from_bg), [`xm_notice`](#xm_notice), [`xm_delivery_free`](#xm_delivery_free)
- **Macros:** [`XM_URL_JSON`](#xm_url_json)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_msg_c__xm_from_window(["xm_from_window"])
    n_src_ext_msg_c__xm_close(["xm_close"])
    n_src_ext_msg_c__xm_open(["xm_open"])
    n_src_ext_msg_c__xm_parse(["xm_parse"])
    n_src_ext_msg_c__xm_from_bg(["xm_from_bg"])
    n_src_ext_msg_c__xm_format(["xm_format"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_msg_c__xm_from_window --> n_src_ext_msg_c__xm_close
    n_src_ext_msg_c__xm_from_window --> n_src_ext_msg_c__xm_open
    n_src_ext_msg_c__xm_from_window --> n_src_ext_msg_c__xm_parse
    n_src_ext_msg_c__xm_from_bg --> n_src_ext_msg_c__xm_close
    n_src_ext_msg_c__xm_from_bg --> n_src_ext_msg_c__xm_open
    n_src_ext_msg_c__xm_from_bg --> n_src_ext_msg_c__xm_parse
    n_src_ext_msg_c__xm_format -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="xm_parse"></a>

### `xm_parse`

`function` | [src/ext_msg.c:13](../../src/ext_msg.c#L13)

```c
int xm_parse(const char *d, size_t len, xm_parsed *out)
```

0 and *out for a well-formed message, -1 otherwise (unknown kind, bad or oversized id, missing separators, empty or oversized json).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xm_parsed *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xm_parse`](#xm_parse) (include/ext_msg.h:32).

*Called by:* [`xm_from_bg`](#xm_from_bg), [`xm_from_window`](#xm_from_window)

---

<a id="xm_format"></a>

### `xm_format`

`function` | [src/ext_msg.c:36](../../src/ext_msg.c#L36)

```c
size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)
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

> **Inherited:** Documentation from [`xm_format`](#xm_format) (include/ext_msg.h:36).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xm_init"></a>

### `xm_init`

`function` | [src/ext_msg.c:47](../../src/ext_msg.c#L47)

```c
void xm_init(xm_router *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

---

<a id="xm_open"></a>

### `xm_open`

`function` | [src/ext_msg.c:51](../../src/ext_msg.c#L51)

```c
uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext)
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

> **Inherited:** Documentation from [`xm_open`](#xm_open) (include/ext_msg.h:69).

*Called by:* [`xm_from_bg`](#xm_from_bg), [`xm_from_window`](#xm_from_window)

---

<a id="xm_close"></a>

### `xm_close`

`function` | [src/ext_msg.c:72](../../src/ext_msg.c#L72)

```c
int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)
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

> **Inherited:** Documentation from [`xm_close`](#xm_close) (include/ext_msg.h:75).

*Called by:* [`xm_from_bg`](#xm_from_bg), [`xm_from_window`](#xm_from_window)

---

<a id="xm_gone"></a>

### `xm_gone`

`function` | [src/ext_msg.c:107](../../src/ext_msg.c#L107)

```c
size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |
| `uid` | `uint32_t` |  |  |
| `out` | `xm_req *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_msg.c.md#llvmfuzzertestoneinput), [`ext_window_gone`](gui.bui_ext.c.md#ext_window_gone)

---

<a id="xm_bg_gone"></a>

### `xm_bg_gone`

`function` | [src/ext_msg.c:112](../../src/ext_msg.c#L112)

```c
size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)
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

> **Inherited:** Documentation from [`xm_bg_gone`](#xm_bg_gone) (include/ext_msg.h:83).

---

<a id="xm_ports_live"></a>

### `xm_ports_live`

`function` | [src/ext_msg.c:116](../../src/ext_msg.c#L116)

```c
size_t xm_ports_live(const xm_router *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

**Returns:** `size_t`

---

<a id="xm_live"></a>

### `xm_live`

`function` | [src/ext_msg.c:135](../../src/ext_msg.c#L135)

```c
size_t xm_live(const xm_router *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `xm_router *` |  |  |

**Returns:** `size_t`

---

<a id="xm_from_window"></a>

### `xm_from_window`

`function` | [src/ext_msg.c:192](../../src/ext_msg.c#L192)

```c
int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out)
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

> **Inherited:** Documentation from [`xm_from_window`](#xm_from_window) (include/ext_msg.h:112).

*Calls:* [`xm_close`](#xm_close), [`xm_open`](#xm_open), [`xm_parse`](#xm_parse)

---

<a id="xm_from_bg"></a>

### `xm_from_bg`

`function` | [src/ext_msg.c:234](../../src/ext_msg.c#L234)

```c
int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)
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

> **Inherited:** Documentation from [`xm_from_bg`](#xm_from_bg) (include/ext_msg.h:116).

*Calls:* [`xm_close`](#xm_close), [`xm_open`](#xm_open), [`xm_parse`](#xm_parse)

---

<a id="xm_notice"></a>

### `xm_notice`

`function` | [src/ext_msg.c:269](../../src/ext_msg.c#L269)

```c
int xm_notice(const xm_req *q, xm_delivery *out)
```

The notice for what xm_gone/xm_bg_gone closed: "x" (no answer) to whoever asked a request, "d" (disconnect) to the other end of a port.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `xm_req *` |  |  |
| `out` | `xm_delivery *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xm_notice`](#xm_notice) (include/ext_msg.h:120).

---

<a id="xm_delivery_free"></a>

### `xm_delivery_free`

`function` | [src/ext_msg.c:278](../../src/ext_msg.c#L278)

```c
void xm_delivery_free(xm_delivery *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `xm_delivery *` |  |  |

---

## Macros

<a id="xm_url_json"></a>

### `XM_URL_JSON`

`macro` | [src/ext_msg.c:181](../../src/ext_msg.c#L181)

```c
#define XM_URL_JSON
```

---
