# `src/mse_wire.c`

> Source: [src/mse_wire.c:1](../../src/mse_wire.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

## Contents

- **Functions:** [`mw_req_ok`](#mw_req_ok), [`mw_write_req`](#mw_write_req), [`mw_read_req`](#mw_read_req), [`mw_write_rep`](#mw_write_rep), [`mw_read_rep`](#mw_read_rep)
- **Macros:** [`MOVE`](#move)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_mse_wire_c__mw_write_req(["mw_write_req"])
    n_src_mse_wire_c__mw_req_ok(["mw_req_ok"])
    n_src_mse_wire_c__mw_read_req(["mw_read_req"])
    n_src_shims_svg_dom_js__w["svg_dom.w"]
    n_src_mse_wire_c__mw_write_rep(["mw_write_rep"])
    n_src_mse_wire_c__mw_write_req --> n_src_mse_wire_c__mw_req_ok
    n_src_mse_wire_c__mw_read_req --> n_src_mse_wire_c__mw_req_ok
    n_src_mse_wire_c__mw_write_req -.-> n_src_shims_svg_dom_js__w
    n_src_mse_wire_c__mw_write_rep -.-> n_src_shims_svg_dom_js__w
```

## Functions

<a id="mw_req_ok"></a>

### `mw_req_ok`

`function` | [src/mse_wire.c:11](../../src/mse_wire.c#L11)

```c
int mw_req_ok(const mw_req *q)
```

Pure: whether a request obeys every bound.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `mw_req *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mw_req_ok`](#mw_req_ok) (include/mse_wire.h:67).

*Called by:* [`mw_read_req`](#mw_read_req), [`mw_write_req`](#mw_write_req)

---

<a id="mw_write_req"></a>

### `mw_write_req`

`function` | [src/mse_wire.c:36](../../src/mse_wire.c#L36)

```c
int mw_write_req(mw_io w, void *ctx, const mw_req *q)
```

0 or -1. mw_read_req allocates q->bytes when len > 0 and leaves nothing allocated on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mw_write_req`](#mw_write_req) (include/mse_wire.h:69).

*Calls:* [`mw_req_ok`](#mw_req_ok), [`w`](src.shims.svg_dom.js.md#w)

---

<a id="mw_read_req"></a>

### `mw_read_req`

`function` | [src/mse_wire.c:43](../../src/mse_wire.c#L43)

```c
int mw_read_req(mw_io r, void *ctx, mw_req *q)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |

**Returns:** `int`

*Calls:* [`mw_req_ok`](#mw_req_ok)

---

<a id="mw_write_rep"></a>

### `mw_write_rep`

`function` | [src/mse_wire.c:66](../../src/mse_wire.c#L66)

```c
int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `p` | `mw_rep *` |  |  |

**Returns:** `int`

*Calls:* [`w`](src.shims.svg_dom.js.md#w)

---

<a id="mw_read_rep"></a>

### `mw_read_rep`

`function` | [src/mse_wire.c:73](../../src/mse_wire.c#L73)

```c
int mw_read_rep(mw_io r, void *ctx, mw_rep *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `p` | `mw_rep *` |  |  |

**Returns:** `int`

---

## Macros

<a id="move"></a>

### `MOVE`

`macro` | [src/mse_wire.c:29](../../src/mse_wire.c#L29)

```c
#define MOVE(io, ctx, f)
```

---
