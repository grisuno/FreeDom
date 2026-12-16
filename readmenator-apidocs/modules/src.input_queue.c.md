# `src/input_queue.c`

> Source: [src/input_queue.c:1](../../src/input_queue.c#L1) | language `c` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`iq_item_init`](#iq_item_init), [`iq_item_free`](#iq_item_free), [`iq_push`](#iq_push), [`iq_pop`](#iq_pop), [`iq_has_text`](#iq_has_text), [`iq_take_key`](#iq_take_key), [`iq_hold`](#iq_hold), [`iq_release`](#iq_release), [`iq_clear`](#iq_clear)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_input_queue_c__iq_push(["iq_push"])
    n_src_input_queue_c__iq_item_free(["iq_item_free"])
    n_src_input_queue_c__iq_release(["iq_release"])
    n_src_input_queue_c__iq_clear(["iq_clear"])
    n_src_input_queue_c__iq_push --> n_src_input_queue_c__iq_item_free
    n_src_input_queue_c__iq_release --> n_src_input_queue_c__iq_item_free
    n_src_input_queue_c__iq_release --> n_src_input_queue_c__iq_push
    n_src_input_queue_c__iq_clear --> n_src_input_queue_c__iq_item_free
```

## Functions

<a id="iq_item_init"></a>

### `iq_item_init`

`function` | [src/input_queue.c:9](../../src/input_queue.c#L9)

```c
void iq_item_init(iq_item *it, iq_kind kind, int node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `iq_item *` |  |  |
| `kind` | `iq_kind` |  |  |
| `node` | `int` |  |  |

---

<a id="iq_item_free"></a>

### `iq_item_free`

`function` | [src/input_queue.c:16](../../src/input_queue.c#L16)

```c
void iq_item_free(iq_item *it)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `iq_item *` |  |  |

*Called by:* [`iq_clear`](#iq_clear), [`iq_push`](#iq_push), [`iq_release`](#iq_release)

---

<a id="iq_push"></a>

### `iq_push`

`function` | [src/input_queue.c:64](../../src/input_queue.c#L64)

```c
int iq_push(iq_queue *q, iq_item *it)
```

Takes it (strings included, whatever the result).

0 queued or coalesced, -1 refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `it` | `iq_item *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iq_push`](#iq_push) (include/input_queue.h:55).

*Calls:* [`iq_item_free`](#iq_item_free)

*Called by:* [`iq_release`](#iq_release)

---

<a id="iq_pop"></a>

### `iq_pop`

`function` | [src/input_queue.c:92](../../src/input_queue.c#L92)

```c
int iq_pop(iq_queue *q, iq_item *out)
```

Moves the oldest item to *out.

1, or 0 when empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `out` | `iq_item *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iq_pop`](#iq_pop) (include/input_queue.h:57).

---

<a id="iq_has_text"></a>

### `iq_has_text`

`function` | [src/input_queue.c:102](../../src/input_queue.c#L102)

```c
int iq_has_text(const iq_queue *q, int node)
```

1 while an event carrying text of `node` is still to be delivered.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `node` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iq_has_text`](#iq_has_text) (include/input_queue.h:59).

---

<a id="iq_take_key"></a>

### `iq_take_key`

`function` | [src/input_queue.c:108](../../src/input_queue.c#L108)

```c
unsigned iq_take_key(iq_queue *q)
```

Takes the window's action off the oldest queued key that still has one: its sym, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`iq_take_key`](#iq_take_key) (include/input_queue.h:61).

---

<a id="iq_hold"></a>

### `iq_hold`

`function` | [src/input_queue.c:118](../../src/input_queue.c#L118)

```c
void iq_hold(iq_queue *q)
```

A press went down: an IQ_CLICK pushed from now on waits (past IQ_KEPT_MAX the oldest kept ones queue first, in order).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

> **Inherited:** Documentation from [`iq_hold`](#iq_hold) (include/input_queue.h:65).

---

<a id="iq_release"></a>

### `iq_release`

`function` | [src/input_queue.c:122](../../src/input_queue.c#L122)

```c
int iq_release(iq_queue *q, iq_item *up)
```

The press ended: queues `up` (taken; NULL = none), then the clicks it held, in order.

0, or -1 when something was refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `up` | `iq_item *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iq_release`](#iq_release) (include/input_queue.h:68).

*Calls:* [`iq_item_free`](#iq_item_free), [`iq_push`](#iq_push)

---

<a id="iq_clear"></a>

### `iq_clear`

`function` | [src/input_queue.c:132](../../src/input_queue.c#L132)

```c
void iq_clear(iq_queue *q)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

*Calls:* [`iq_item_free`](#iq_item_free)

---
