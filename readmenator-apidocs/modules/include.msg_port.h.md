# `include/msg_port.h`

> Source: [include/msg_port.h:1](../../include/msg_port.h#L1) | language `h` | coverage 37.5% | [API index](../index.md)

## Contents

- **Structs:** [`mp_chan`](#mp_chan), [`mp_table`](#mp_table), [`mp_ref`](#mp_ref)
- **Type Aliases:** [`gid`](#gid), [`c`](#c), [`gid`](#gid)
- **Functions:** [`mp_init`](#mp_init), [`mp_transfer`](#mp_transfer), [`mp_route`](#mp_route), [`mp_close`](#mp_close), [`mp_gone`](#mp_gone), [`mp_parse`](#mp_parse)
- **Macros:** [`MP_MAX_CHANNELS`](#mp_max_channels), [`MP_MAX_PER_MSG`](#mp_max_per_msg), [`MP_GID_MAX`](#mp_gid_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class gid
    <<type_alias>> gid
    class mp_chan
    <<struct>> mp_chan
    class c
    <<type_alias>> c
    class mp_table
    <<struct>> mp_table
    class gid
    <<type_alias>> gid
    class mp_ref
    <<struct>> mp_ref
```

## Structs

<a id="mp_chan"></a>

### `mp_chan`

`struct` | [include/msg_port.h:21](../../include/msg_port.h#L21)

```c
typedef struct mp_chan
```

---

<a id="mp_table"></a>

### `mp_table`

`struct` | [include/msg_port.h:26](../../include/msg_port.h#L26)

```c
typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS]; } mp_table;
```

---

<a id="mp_ref"></a>

### `mp_ref`

`struct` | [include/msg_port.h:28](../../include/msg_port.h#L28)

```c
typedef struct mp_ref { uint64_t gid; int side; } mp_ref;
```

---

## Type Aliases

<a id="gid"></a>

### `gid`

`type_alias` | [include/msg_port.h:20](../../include/msg_port.h#L20)

```c
typedef struct mp_chan { uint64_t gid;
```

2^53 - 1: an exact JS number

---

<a id="c"></a>

### `c`

`type_alias` | [include/msg_port.h:25](../../include/msg_port.h#L25)

```c
typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS];
```

---

<a id="gid"></a>

### `gid`

`type_alias` | [include/msg_port.h:27](../../include/msg_port.h#L27)

```c
typedef struct mp_ref { uint64_t gid;
```

---

## Functions

<a id="mp_init"></a>

### `mp_init`

`function` | [include/msg_port.h:30](../../include/msg_port.h#L30)

```c
void mp_init(mp_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

<a id="mp_transfer"></a>

### `mp_transfer`

`function` | [include/msg_port.h:34](../../include/msg_port.h#L34)

```c
int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

<a id="mp_route"></a>

### `mp_route`

`function` | [include/msg_port.h:37](../../include/msg_port.h#L37)

```c
int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

<a id="mp_close"></a>

### `mp_close`

`function` | [include/msg_port.h:40](../../include/msg_port.h#L40)

```c
void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

<a id="mp_gone"></a>

### `mp_gone`

`function` | [include/msg_port.h:43](../../include/msg_port.h#L43)

```c
void mp_gone(mp_table *t, uint32_t uid);
```

Window uid is gone: every channel with an end held by it is forgotten.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `mp_table *` |  |  |
| `uid` | `uint32_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

<a id="mp_parse"></a>

### `mp_parse`

`function` | [include/msg_port.h:48](../../include/msg_port.h#L48)

```c
int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_msg_port.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="mp_max_channels"></a>

### `MP_MAX_CHANNELS`

`macro` | [include/msg_port.h:17](../../include/msg_port.h#L17)

```c
#define MP_MAX_CHANNELS
```

---

<a id="mp_max_per_msg"></a>

### `MP_MAX_PER_MSG`

`macro` | [include/msg_port.h:18](../../include/msg_port.h#L18)

```c
#define MP_MAX_PER_MSG
```

---

<a id="mp_gid_max"></a>

### `MP_GID_MAX`

`macro` | [include/msg_port.h:19](../../include/msg_port.h#L19)

```c
#define MP_GID_MAX
```

---
