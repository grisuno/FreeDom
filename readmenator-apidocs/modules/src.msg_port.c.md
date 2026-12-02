# `src/msg_port.c`

> Source: [src/msg_port.c:1](../../src/msg_port.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

## Contents

- **Functions:** [`mp_init`](#mp_init), [`mp_transfer`](#mp_transfer), [`mp_route`](#mp_route), [`mp_close`](#mp_close), [`mp_gone`](#mp_gone), [`mp_parse`](#mp_parse)

## Functions

<a id="mp_init"></a>

### `mp_init`

`function` | [src/msg_port.c:9](../../src/msg_port.c#L9)

```c
void mp_init(mp_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |

---

<a id="mp_transfer"></a>

### `mp_transfer`

`function` | [src/msg_port.c:23](../../src/msg_port.c#L23)

```c
int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)
```

End `side` of channel gid moves from window [`from`](include.smooth_scroll.h.md#from) to window [`to`](include.render_doc.h.md#rd_block-to) (registers a new channel whose other end stays with [`from`](include.smooth_scroll.h.md#from)).

0 / -1 (fail-closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |
| `from` | `uint32_t` |  |  |
| `to` | `uint32_t` |  |  |
| `gid` | `uint64_t` |  |  |
| `side` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mp_transfer`](#mp_transfer) (include/msg_port.h:34).

---

<a id="mp_route"></a>

### `mp_route`

`function` | [src/msg_port.c:39](../../src/msg_port.c#L39)

```c
int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)
```

Window [`from`](include.smooth_scroll.h.md#from) sends through its end `side`: *dest is the holder of the other end.

0 / -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |
| `from` | `uint32_t` |  |  |
| `gid` | `uint64_t` |  |  |
| `side` | `int` |  |  |
| `dest` | `uint32_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mp_route`](#mp_route) (include/msg_port.h:37).

---

<a id="mp_close"></a>

### `mp_close`

`function` | [src/msg_port.c:47](../../src/msg_port.c#L47)

```c
void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)
```

The holder of end `side` closes it: the channel is forgotten.

No-op for a non-holder.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |
| `from` | `uint32_t` |  |  |
| `gid` | `uint64_t` |  |  |
| `side` | `int` |  |  |

> **Inherited:** Documentation from [`mp_close`](#mp_close) (include/msg_port.h:40).

---

<a id="mp_gone"></a>

### `mp_gone`

`function` | [src/msg_port.c:53](../../src/msg_port.c#L53)

```c
void mp_gone(mp_table *t, uint32_t uid)
```

Window uid is gone: every channel with an end held by it is forgotten.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |
| `uid` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`mp_gone`](#mp_gone) (include/msg_port.h:43).

---

<a id="mp_parse"></a>

### `mp_parse`

`function` | [src/msg_port.c:60](../../src/msg_port.c#L60)

```c
int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)
```

Parses "gid:side,gid:side" (n bytes, may be empty) into out.

Returns the count, or -1 on any byte outside the grammar, more than cap entries, a gid of 0 or above MP_GID_MAX, or a side other than 0/1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `mp_ref *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mp_parse`](#mp_parse) (include/msg_port.h:48).

---
