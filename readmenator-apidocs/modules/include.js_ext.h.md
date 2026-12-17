# `include/js_ext.h`

> Source: [include/js_ext.h:1](../../include/js_ext.h#L1) | language `h` | coverage 55.0% | [API index](../index.md)

## Contents

- **Structs:** [`jx_msg`](#jx_msg)
- **Type Aliases:** [`jx_port`](#jx_port), [`ext`](#ext)
- **Functions:** [`jx_port_new`](#jx_port_new), [`jx_port_seq`](#jx_port_seq), [`jx_port_set_seq`](#jx_port_set_seq), [`jx_port_free`](#jx_port_free), [`ch`](#ch), [`jx_port_push`](#jx_port_push), [`jx_port_take`](#jx_port_take), [`jx_msgs_free`](#jx_msgs_free), [`jx_port_deliver`](#jx_port_deliver)
- **Macros:** [`JX_NAME_LEN`](#jx_name_len), [`JX_MAX_QUEUE`](#jx_max_queue), [`JX_MAX_QUEUE_BYTES`](#jx_max_queue_bytes), [`JX_MAX_PENDING`](#jx_max_pending), [`JX_MAX_PENDING_BYTES`](#jx_max_pending_bytes), [`JX_MAX_LISTEN`](#jx_max_listen), [`JX_MAX_MSG`](#jx_max_msg)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jx_port
    <<type_alias>> jx_port
    class ext
    <<type_alias>> ext
    class jx_msg
    <<struct>> jx_msg
```

## Structs

<a id="jx_msg"></a>

### `jx_msg`

`struct` | [include/js_ext.h:28](../../include/js_ext.h#L28)

```c
typedef struct jx_msg
```

---

## Type Aliases

<a id="jx_port"></a>

### `jx_port`

`type_alias` | [include/js_ext.h:25](../../include/js_ext.h#L25)

```c
typedef struct jx_port jx_port;
```

#endif #include <stddef.h> #include <stdint.h> #include "js_sandbox.h" #define JX_NAME_LEN    36u   /* "__fx" + 32 hex digits #define JX_MAX_QUEUE   1024u   /* messages one response carries; the rest waits for the next #define JX_MAX_QUEUE_BYTES ((size_t)16u << 20)   /* and their bytes #define JX_MAX_PENDING 8192u   /* messages waiting in the worker (uBOL validates ~600 regexes at once) #define JX_MAX_PENDING_BYTES ((size_t)64u << 20) #define JX_MAX_LISTEN  64u   /* listeners per port (one per program) define JX_MAX_MSG     ((1u << 20) + 64u)

---

<a id="ext"></a>

### `ext`

`type_alias` | [include/js_ext.h:27](../../include/js_ext.h#L27)

```c
typedef struct jx_msg { uint16_t ext;
```

---

## Functions

<a id="jx_port_new"></a>

### `jx_port_new`

`function` | [include/js_ext.h:35](../../include/js_ext.h#L35)

```c
jx_port *jx_port_new(js_context *ctx);
```

A port bound to ctx; NULL on OOM.

Free it before the context.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jx_port *`

---

<a id="jx_port_seq"></a>

### `jx_port_seq`

`function` | [include/js_ext.h:39](../../include/js_ext.h#L39)

```c
int32_t jx_port_seq(const jx_port *p);
```

The last id ch() handed out, and seeding it: a worker carries it from one document's port to the next so a late answer meant for the old document never resolves a new one's request.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |

**Returns:** `int32_t`

---

<a id="jx_port_set_seq"></a>

### `jx_port_set_seq`

`function` | [include/js_ext.h:40](../../include/js_ext.h#L40)

```c
void jx_port_set_seq(jx_port *p, int32_t seq);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `seq` | `int32_t` |  |  |

---

<a id="jx_port_free"></a>

### `jx_port_free`

`function` | [include/js_ext.h:41](../../include/js_ext.h#L41)

```c
void jx_port_free(jx_port *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |

---

<a id="ch"></a>

### `ch`

`function` | [include/js_ext.h:46](../../include/js_ext.h#L46)

```c
* ch(string) queues one message (false past the bounds);
```

**Returns:** `*`

---

<a id="jx_port_push"></a>

### `jx_port_push`

`function` | [include/js_ext.h:53](../../include/js_ext.h#L53)

```c
int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);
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

---

<a id="jx_port_take"></a>

### `jx_port_take`

`function` | [include/js_ext.h:57](../../include/js_ext.h#L57)

```c
size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);
```

Moves out up to cap queued messages and at most JX_MAX_QUEUE_BYTES of them (release with jx_msgs_free); the rest stays queued, in order, for the next response.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `jx_port *` |  |  |
| `out` | `jx_msg *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="jx_msgs_free"></a>

### `jx_msgs_free`

`function` | [include/js_ext.h:58](../../include/js_ext.h#L58)

```c
void jx_msgs_free(jx_msg *m, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `jx_msg *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="jx_port_deliver"></a>

### `jx_port_deliver`

`function` | [include/js_ext.h:62](../../include/js_ext.h#L62)

```c
int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);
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

---

## Macros

<a id="jx_name_len"></a>

### `JX_NAME_LEN`

`macro` | [include/js_ext.h:18](../../include/js_ext.h#L18)

```c
#define JX_NAME_LEN
```

---

<a id="jx_max_queue"></a>

### `JX_MAX_QUEUE`

`macro` | [include/js_ext.h:19](../../include/js_ext.h#L19)

```c
#define JX_MAX_QUEUE
```

"__fx" + 32 hex digits

---

<a id="jx_max_queue_bytes"></a>

### `JX_MAX_QUEUE_BYTES`

`macro` | [include/js_ext.h:20](../../include/js_ext.h#L20)

```c
#define JX_MAX_QUEUE_BYTES
```

messages one response carries; the rest waits for the next

---

<a id="jx_max_pending"></a>

### `JX_MAX_PENDING`

`macro` | [include/js_ext.h:21](../../include/js_ext.h#L21)

```c
#define JX_MAX_PENDING
```

and their bytes

---

<a id="jx_max_pending_bytes"></a>

### `JX_MAX_PENDING_BYTES`

`macro` | [include/js_ext.h:22](../../include/js_ext.h#L22)

```c
#define JX_MAX_PENDING_BYTES
```

messages waiting in the worker (uBOL validates ~600 regexes at once)

---

<a id="jx_max_listen"></a>

### `JX_MAX_LISTEN`

`macro` | [include/js_ext.h:23](../../include/js_ext.h#L23)

```c
#define JX_MAX_LISTEN
```

---

<a id="jx_max_msg"></a>

### `JX_MAX_MSG`

`macro` | [include/js_ext.h:24](../../include/js_ext.h#L24)

```c
#define JX_MAX_MSG
```

listeners per port (one per program)

---
