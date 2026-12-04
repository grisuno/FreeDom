# `src/input_queue.c`

> Source: [src/input_queue.c:1](../../src/input_queue.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`iq_item_init`](#iq_item_init), [`iq_item_free`](#iq_item_free), [`iq_push`](#iq_push), [`iq_pop`](#iq_pop), [`iq_has_text`](#iq_has_text), [`iq_take_key`](#iq_take_key), [`iq_clear`](#iq_clear)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_input_queue_c__iq_push(["iq_push"])
    n_src_input_queue_c__iq_item_free(["iq_item_free"])
    n_src_input_queue_c__iq_clear(["iq_clear"])
    n_src_input_queue_c__iq_push --> n_src_input_queue_c__iq_item_free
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

*Called by:* [`iq_clear`](#iq_clear), [`iq_push`](#iq_push)

---

<a id="iq_push"></a>

### `iq_push`

`function` | [src/input_queue.c:62](../../src/input_queue.c#L62)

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

> **Inherited:** Documentation from [`iq_push`](#iq_push) (include/input_queue.h:44).

*Calls:* [`iq_item_free`](#iq_item_free)

---

<a id="iq_pop"></a>

### `iq_pop`

`function` | [src/input_queue.c:78](../../src/input_queue.c#L78)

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

> **Inherited:** Documentation from [`iq_pop`](#iq_pop) (include/input_queue.h:46).

---

<a id="iq_has_text"></a>

### `iq_has_text`

`function` | [src/input_queue.c:88](../../src/input_queue.c#L88)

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

> **Inherited:** Documentation from [`iq_has_text`](#iq_has_text) (include/input_queue.h:48).

---

<a id="iq_take_key"></a>

### `iq_take_key`

`function` | [src/input_queue.c:94](../../src/input_queue.c#L94)

```c
unsigned iq_take_key(iq_queue *q)
```

Takes the window's action off the oldest queued key that still has one: its sym, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`iq_take_key`](#iq_take_key) (include/input_queue.h:50).

---

<a id="iq_clear"></a>

### `iq_clear`

`function` | [src/input_queue.c:104](../../src/input_queue.c#L104)

```c
void iq_clear(iq_queue *q)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

*Calls:* [`iq_item_free`](#iq_item_free)

---
