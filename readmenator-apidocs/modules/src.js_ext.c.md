# `src/js_ext.c`

> Source: [src/js_ext.c:1](../../src/js_ext.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`jx_port`](#jx_port)
- **Functions:** [`jx_port_new`](#jx_port_new), [`jx_port_free`](#jx_port_free), [`jx_port_seq`](#jx_port_seq), [`jx_port_set_seq`](#jx_port_set_seq), [`jx_port_offer`](#jx_port_offer), [`jx_port_push`](#jx_port_push), [`jx_port_take`](#jx_port_take), [`jx_msgs_free`](#jx_msgs_free), [`jx_port_deliver`](#jx_port_deliver)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_ext_c__jx_port_new(["jx_port_new"])
    n_src_js_ext_c__jx_port_free(["jx_port_free"])
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_ext_c__jx_port_offer(["jx_port_offer"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_ext_c__jx_port_take(["jx_port_take"])
    n_src_js_ext_c__jx_port_new --> n_src_js_ext_c__jx_port_free
    n_src_js_ext_c__jx_port_new -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_ext_c__jx_port_offer -.-> n_src_wamr_glue_c__memcpy
    n_src_js_ext_c__jx_port_take -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="jx_port"></a>

### `jx_port`

`struct` | [src/js_ext.c:14](../../src/js_ext.c#L14)

```c
struct jx_port
```

---

## Functions

<a id="jx_port_new"></a>

### `jx_port_new`

`function` | [src/js_ext.c:22](../../src/js_ext.c#L22)

```c
jx_port *jx_port_new(js_context *ctx)
```

A port bound to ctx; NULL on OOM.

Free it before the context.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jx_port *`

> **Inherited:** Documentation from [`jx_port_new`](#jx_port_new) (include/js_ext.h:35).

*Calls:* [`jx_port_free`](#jx_port_free), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jx_port_free"></a>

### `jx_port_free`

`function` | [src/js_ext.c:40](../../src/js_ext.c#L40)

```c
void jx_port_free(jx_port *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |

*Called by:* [`jx_port_new`](#jx_port_new)

---

<a id="jx_port_seq"></a>

### `jx_port_seq`

`function` | [src/js_ext.c:48](../../src/js_ext.c#L48)

```c
int32_t jx_port_seq(const jx_port *p)
```

The last id ch() handed out, and seeding it: a worker carries it from one document's port to the next so a late answer meant for the old document never resolves a new one's request.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |

**Returns:** `int32_t`

> **Inherited:** Documentation from [`jx_port_seq`](#jx_port_seq) (include/js_ext.h:39).

---

<a id="jx_port_set_seq"></a>

### `jx_port_set_seq`

`function` | [src/js_ext.c:57](../../src/js_ext.c#L57)

```c
void jx_port_set_seq(jx_port *p, int32_t seq)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `seq` | `int32_t` |  |  |

---

<a id="jx_port_offer"></a>

### `jx_port_offer`

`function` | [src/js_ext.c:108](../../src/js_ext.c#L108)

```c
int jx_port_offer(jx_port *p, uint16_t ext, char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `ext` | `uint16_t` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_ext_run`](src.tab_child_js.c.md#child_ext_run)

---

<a id="jx_port_push"></a>

### `jx_port_push`

`function` | [src/js_ext.c:143](../../src/js_ext.c#L143)

```c
int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len)
```

Queues a message for ext from C (a "nobody listens" answer).

0, or -1 past the bounds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jx_port_push`](#jx_port_push) (include/js_ext.h:53).

---

<a id="jx_port_take"></a>

### `jx_port_take`

`function` | [src/js_ext.c:156](../../src/js_ext.c#L156)

```c
size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap)
```

Moves out up to cap queued messages and at most JX_MAX_QUEUE_BYTES of them (release with jx_msgs_free); the rest stays queued, in order, for the next response.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `out` | `jx_msg *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`jx_port_take`](#jx_port_take) (include/js_ext.h:57).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="jx_msgs_free"></a>

### `jx_msgs_free`

`function` | [src/js_ext.c:199](../../src/js_ext.c#L199)

```c
void jx_msgs_free(jx_msg *m, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `jx_msg *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="jx_port_deliver"></a>

### `jx_port_deliver`

`function` | [src/js_ext.c:204](../../src/js_ext.c#L204)

```c
int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len)
```

Calls every receiver of ext with data (a JS string VALUE, never source) and runs the microtasks.

Returns how many took it (0: nobody listens).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jx_port_deliver`](#jx_port_deliver) (include/js_ext.h:62).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_ext.c:4](../../src/js_ext.c#L4)

```c
#define _GNU_SOURCE
```

js_ext -- capability channel between WebExtension code and the worker (include/js_ext.h).

---
