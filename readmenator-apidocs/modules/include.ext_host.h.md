# `include/ext_host.h`

> Source: [include/ext_host.h:1](../../include/ext_host.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

## Contents

- **Structs:** [`xh_out`](#xh_out)
- **Type Aliases:** [`xh_group`](#xh_group), [`ext`](#ext)
- **Functions:** [`xh_group_start`](#xh_group_start), [`xh_group_fd`](#xh_group_fd), [`xh_group_has`](#xh_group_has), [`xh_group_post`](#xh_group_post), [`xh_group_take`](#xh_group_take), [`xh_group_free`](#xh_group_free)
- **Macros:** [`XH_MAX_INBOX`](#xh_max_inbox), [`XH_MAX_OUTBOX`](#xh_max_outbox)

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
```

## Structs

<a id="xh_out"></a>

### `xh_out`

`struct` | [include/ext_host.h:24](../../include/ext_host.h#L24)

```c
typedef struct xh_out
```

A message a background produced; data == NULL means that background is gone (crashed or never loaded): its pending requests can be failed.

---

## Type Aliases

<a id="xh_group"></a>

### `xh_group`

`type_alias` | [include/ext_host.h:19](../../include/ext_host.h#L19)

```c
typedef struct xh_group xh_group;
```

messages waiting for the caller, all backgrounds

---

<a id="ext"></a>

### `ext`

`type_alias` | [include/ext_host.h:24](../../include/ext_host.h#L24)

```c
typedef struct xh_out { uint16_t ext;
```

A message a background produced; data == NULL means that background is gone (crashed or never loaded): its pending requests can be failed.

---

## Functions

<a id="xh_group_start"></a>

### `xh_group_start`

`function` | [include/ext_host.h:32](../../include/ext_host.h#L32)

```c
xh_group *xh_group_start(const wxs_store *s, int verbose);
```

Starts a host for every extension of s that has a background.

The store must outlive the group. Returns NULL when there is none (or on OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `verbose` | `int` |  |  |

**Returns:** `xh_group *`

---

<a id="xh_group_fd"></a>

### `xh_group_fd`

`function` | [include/ext_host.h:35](../../include/ext_host.h#L35)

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

`function` | [include/ext_host.h:38](../../include/ext_host.h#L38)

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

`function` | [include/ext_host.h:42](../../include/ext_host.h#L42)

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

`function` | [include/ext_host.h:45](../../include/ext_host.h#L45)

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

<a id="xh_group_free"></a>

### `xh_group_free`

`function` | [include/ext_host.h:48](../../include/ext_host.h#L48)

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

`macro` | [include/ext_host.h:17](../../include/ext_host.h#L17)

```c
#define XH_MAX_INBOX
```

---

<a id="xh_max_outbox"></a>

### `XH_MAX_OUTBOX`

`macro` | [include/ext_host.h:18](../../include/ext_host.h#L18)

```c
#define XH_MAX_OUTBOX
```

messages waiting for one background (answers to a burst of API calls)

---
