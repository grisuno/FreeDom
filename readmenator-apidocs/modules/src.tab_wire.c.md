# `src/tab_wire.c`

> Source: [src/tab_wire.c:1](../../src/tab_wire.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`tab_wflush`](#tab_wflush), [`tab_write_full`](#tab_write_full), [`tab_read_full`](#tab_read_full), [`read_field`](#read_field), [`read_field_max`](#read_field_max), [`write_field`](#write_field)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_wire_c__tab_write_full(["tab_write_full"])
    n_src_tab_wire_c__tab_wflush(["tab_wflush"])
    n_src_tab_wire_c__read_field(["read_field"])
    n_src_tab_wire_c__read_field_max(["read_field_max"])
    n_src_tab_wire_c__tab_read_full(["tab_read_full"])
    n_src_tab_wire_c__write_field(["write_field"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_util_h__read_full["util.read_full"]
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_src_tab_wire_c__tab_write_full --> n_src_tab_wire_c__tab_wflush
    n_src_tab_wire_c__read_field --> n_src_tab_wire_c__read_field_max
    n_src_tab_wire_c__read_field_max --> n_src_tab_wire_c__tab_read_full
    n_src_tab_wire_c__write_field --> n_src_tab_wire_c__tab_write_full
    n_src_tab_wire_c__tab_write_full -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_wire_c__tab_read_full -.-> n_include_util_h__read_full
    n_src_tab_wire_c__tab_read_full -.-> n_src_shims_dom_more_js__read
    n_src_tab_wire_c__tab_read_full -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="tab_wflush"></a>

### `tab_wflush`

`function` | [src/tab_wire.c:12](../../src/tab_wire.c#L12)

```c
int tab_wflush(void)
```

**Returns:** `int`

*Called by:* [`tab_write_full`](#tab_write_full)

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab_wire.c:23](../../src/tab_wire.c#L23)

```c
int tab_write_full(int fd, const void *buf, size_t n)
```

The buffered pipe I/O of the tab protocol.

Every tab unit calls tab_read_full / tab_write_full by name; only these wrappers reach util.h's raw read_full/write_full. (A macro that renamed the raw calls further down the file used to do this, and turned these wrappers into self-recursion as soon as it was visible above them.)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tab_wflush`](#tab_wflush), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`write_field`](#write_field)

---

<a id="tab_read_full"></a>

### `tab_read_full`

`function` | [src/tab_wire.c:35](../../src/tab_wire.c#L35)

```c
int tab_read_full(int fd, void *buf, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`read_full`](include.util.h.md#read_full), [`read`](src.shims.dom_more.js.md#read), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`read_field_max`](#read_field_max)

---

<a id="read_field"></a>

### `read_field`

`function` | [src/tab_wire.c:63](../../src/tab_wire.c#L63)

```c
int read_field(int fd, char **out, size_t *out_len)
```

Read one length-prefixed owned field from the child, capped against amplification. *out is NUL-terminated.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`read_field_max`](#read_field_max)

---

<a id="read_field_max"></a>

### `read_field_max`

`function` | [src/tab_wire.c:65](../../src/tab_wire.c#L65)

```c
int read_field_max(int fd, char **out, size_t *out_len, size_t max)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `max` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tab_read_full`](#tab_read_full)

*Called by:* [`read_field`](#read_field)

---

<a id="write_field"></a>

### `write_field`

`function` | [src/tab_wire.c:80](../../src/tab_wire.c#L80)

```c
int write_field(int fd, const char *s)
```

Writes one length-prefixed string field (the write mirror of read_field): a size_t length then the bytes, with NULL/empty encoded as length 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `s` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_wire.c:5](../../src/tab_wire.c#L5)

```c
#define _GNU_SOURCE
```

tab_wire -- the buffered pipe I/O and the length-prefixed text field of the tab protocol (spec/ipc_codec.md).

Both ends of the pipe use exactly this unit.

---
