# `include/ext_host.h`

> Source: [include/ext_host.h:1](../../include/ext_host.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

## Contents

- **Structs:** [`xh_out`](#xh_out), [`xh_net`](#xh_net), [`xh_gate`](#xh_gate)
- **Type Aliases:** [`xh_group`](#xh_group), [`ext`](#ext), [`mu`](#mu)
- **Functions:** [`xh_group_start`](#xh_group_start), [`xh_group_fd`](#xh_group_fd), [`xh_group_has`](#xh_group_has), [`xh_group_post`](#xh_group_post), [`xh_group_take`](#xh_group_take), [`xh_filter_body`](#xh_filter_body), [`xh_gate_set`](#xh_gate_set), [`xh_gate_filter`](#xh_gate_filter), [`xh_group_free`](#xh_group_free)
- **Macros:** [`XH_MAX_INBOX`](#xh_max_inbox), [`XH_MAX_OUTBOX`](#xh_max_outbox), [`XH_MAX_FILTER`](#xh_max_filter), [`XH_GATE_INIT`](#xh_gate_init)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xh_group
    <<type_alias>> xh_group
    class ext
    <<type_alias>> ext
    class xh_out
    <<struct>> xh_out
    class xh_net
    <<struct>> xh_net
    class mu
    <<type_alias>> mu
    class xh_gate
    <<struct>> xh_gate
```

## Structs

<a id="xh_out"></a>

### `xh_out`

`struct` | [include/ext_host.h:28](../../include/ext_host.h#L28)

```c
typedef struct xh_out
```

A message a background produced; data == NULL means that background is gone (crashed or never loaded): its pending requests can be failed.

---

<a id="xh_net"></a>

### `xh_net`

`struct` | [include/ext_host.h:37](../../include/ext_host.h#L37)

```c
typedef struct xh_net
```

The caller's network for backgrounds (spec/ext_background.md "Red"): runs on the background's own thread, decides everything (page is the background's URL, the host permissions are its to check) and polls stop(stop_ctx) while it waits.

Same outputs as tab_fetch_fn; 0, or -1 when refused.

---

<a id="xh_gate"></a>

### `xh_gate`

`struct` | [include/ext_host.h:77](../../include/ext_host.h#L77)

```c
typedef struct xh_gate
```

A slot network threads read the current group from: they may outlive a group that is being replaced. xh_gate_set returns once no thread is inside the previous group, which the caller may then free.

Statically initialised with XH_GATE_INIT.

---

## Type Aliases

<a id="xh_group"></a>

### `xh_group`

`type_alias` | [include/ext_host.h:23](../../include/ext_host.h#L23)

```c
typedef struct xh_group xh_group;
```

body handed to, or taken from, filterResponseData

---

<a id="ext"></a>

### `ext`

`type_alias` | [include/ext_host.h:28](../../include/ext_host.h#L28)

```c
typedef struct xh_out { uint16_t ext;
```

A message a background produced; data == NULL means that background is gone (crashed or never loaded): its pending requests can be failed.

---

<a id="mu"></a>

### `mu`

`type_alias` | [include/ext_host.h:77](../../include/ext_host.h#L77)

```c
typedef struct xh_gate { pthread_mutex_t mu;
```

A slot network threads read the current group from: they may outlive a group that is being replaced. xh_gate_set returns once no thread is inside the previous group, which the caller may then free.

Statically initialised with XH_GATE_INIT.

---

## Functions

<a id="xh_group_start"></a>

### `xh_group_start`

`function` | [include/ext_host.h:47](../../include/ext_host.h#L47)

```c
xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);
```

Starts a host for every extension of s that has a background.

The store and what net points to must outlive the group; net == NULL: backgrounds have no network. Returns NULL when there is none (or on OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `net` | `xh_net *` |  |  |
| `verbose` | `int` |  |  |

**Returns:** `xh_group *`

---

<a id="xh_group_fd"></a>

### `xh_group_fd`

`function` | [include/ext_host.h:50](../../include/ext_host.h#L50)

```c
int xh_group_fd(const xh_group *g);
```

Readable while messages wait (eventfd), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

**Returns:** `int`

---

<a id="xh_group_has"></a>

### `xh_group_has`

`function` | [include/ext_host.h:53](../../include/ext_host.h#L53)

```c
int xh_group_has(const xh_group *g, uint16_t ext);
```

1 when extension ext has a live background.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `ext` | `uint16_t` |  |  |

**Returns:** `int`

---

<a id="xh_group_post"></a>

### `xh_group_post`

`function` | [include/ext_host.h:57](../../include/ext_host.h#L57)

```c
int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);
```

Queues one wire message for extension ext's background.

0, or -1 when it has none (gone) or its inbox is full.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="xh_group_take"></a>

### `xh_group_take`

`function` | [include/ext_host.h:60](../../include/ext_host.h#L60)

```c
size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);
```

Moves out up to cap messages (release each data with free).

Clears the fd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `out` | `xh_out *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="xh_filter_body"></a>

### `xh_filter_body`

`function` | [include/ext_host.h:72](../../include/ext_host.h#L72)

```c
int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);
```

filterResponseData: hands the body of answered request r to every background that asked for it, in install order, and leaves in its place what they wrote (*body malloc'd, NUL-terminated).

Waits like xh_web_request. 0, or -1 with *ext set: the request must fail.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `body` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="xh_gate_set"></a>

### `xh_gate_set`

`function` | [include/ext_host.h:85](../../include/ext_host.h#L85)

```c
void xh_gate_set(xh_gate *t, xh_group *g);
```

define XH_GATE_INIT { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, NULL, 0, 0 }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xh_gate *` |  |  |
| `g` | `xh_group *` |  |  |

---

<a id="xh_gate_filter"></a>

### `xh_gate_filter`

`function` | [include/ext_host.h:89](../../include/ext_host.h#L89)

```c
int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xh_gate *` |  |  |
| `r` | `wr_request *` |  |  |
| `wait_ms` | `unsigned` |  |  |
| `ext` | `uint16_t *` |  |  |
| `body` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="xh_group_free"></a>

### `xh_group_free`

`function` | [include/ext_host.h:92](../../include/ext_host.h#L92)

```c
void xh_group_free(xh_group *g);
```

Stops every host (joins the threads, kills the workers).

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

---

## Macros

<a id="xh_max_inbox"></a>

### `XH_MAX_INBOX`

`macro` | [include/ext_host.h:19](../../include/ext_host.h#L19)

```c
#define XH_MAX_INBOX
```

---

<a id="xh_max_outbox"></a>

### `XH_MAX_OUTBOX`

`macro` | [include/ext_host.h:20](../../include/ext_host.h#L20)

```c
#define XH_MAX_OUTBOX
```

messages waiting for one background (answers to a burst of API calls)

---

<a id="xh_max_filter"></a>

### `XH_MAX_FILTER`

`macro` | [include/ext_host.h:22](../../include/ext_host.h#L22)

```c
#define XH_MAX_FILTER
```

---

<a id="xh_gate_init"></a>

### `XH_GATE_INIT`

`macro` | [include/ext_host.h:84](../../include/ext_host.h#L84)

```c
#define XH_GATE_INIT
```

---
