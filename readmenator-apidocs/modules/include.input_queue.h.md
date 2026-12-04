# `include/input_queue.h`

> Source: [include/input_queue.h:1](../../include/input_queue.h#L1) | language `h` | coverage 28.6% | [API index](../index.md)

## Contents

- **Structs:** [`iq_item`](#iq_item), [`iq_queue`](#iq_queue)
- **Enums:** [`iq_kind`](#iq_kind)
- **Type Aliases:** [`kind`](#kind)
- **Functions:** [`iq_item_init`](#iq_item_init), [`iq_item_free`](#iq_item_free), [`iq_push`](#iq_push), [`iq_pop`](#iq_pop), [`iq_has_text`](#iq_has_text), [`iq_take_key`](#iq_take_key), [`iq_clear`](#iq_clear)
- **Macros:** [`IQ_MAX`](#iq_max), [`IQ_MAX_BYTES`](#iq_max_bytes)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class iq_kind
    <<enum>> iq_kind
    class kind
    <<type_alias>> kind
    class iq_item
    <<struct>> iq_item
    class iq_queue
    <<struct>> iq_queue
```

## Structs

<a id="iq_item"></a>

### `iq_item`

`struct` | [include/input_queue.h:19](../../include/input_queue.h#L19)

```c
typedef struct iq_item
```

---

<a id="iq_queue"></a>

### `iq_queue`

`struct` | [include/input_queue.h:35](../../include/input_queue.h#L35)

```c
typedef struct iq_queue
```

---

## Enums

<a id="iq_kind"></a>

### `iq_kind`

`enum` | [include/input_queue.h:17](../../include/input_queue.h#L17)

```c
typedef enum iq_kind { IQ_MOUSE = 0, IQ_EVENT, IQ_CLICK, IQ_SUBMIT, IQ_MESSAGE } iq_kind;
```

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/input_queue.h:18](../../include/input_queue.h#L18)

```c
typedef struct iq_item { iq_kind kind;
```

---

## Functions

<a id="iq_item_init"></a>

### `iq_item_init`

`function` | [include/input_queue.h:40](../../include/input_queue.h#L40)

```c
void iq_item_init(iq_item *it, iq_kind kind, int node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `iq_item *` |  |  |
| `kind` | `iq_kind` |  |  |
| `node` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_item_free"></a>

### `iq_item_free`

`function` | [include/input_queue.h:41](../../include/input_queue.h#L41)

```c
void iq_item_free(iq_item *it);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `iq_item *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_push"></a>

### `iq_push`

`function` | [include/input_queue.h:44](../../include/input_queue.h#L44)

```c
int iq_push(iq_queue *q, iq_item *it);
```

Takes it (strings included, whatever the result).

0 queued or coalesced, -1 refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `it` | `iq_item *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_pop"></a>

### `iq_pop`

`function` | [include/input_queue.h:46](../../include/input_queue.h#L46)

```c
int iq_pop(iq_queue *q, iq_item *out);
```

Moves the oldest item to *out.

1, or 0 when empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `out` | `iq_item *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_has_text"></a>

### `iq_has_text`

`function` | [include/input_queue.h:48](../../include/input_queue.h#L48)

```c
int iq_has_text(const iq_queue *q, int node);
```

1 while an event carrying text of `node` is still to be delivered.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `node` | `int` |  |  |

**Returns:** `int`

---

<a id="iq_take_key"></a>

### `iq_take_key`

`function` | [include/input_queue.h:50](../../include/input_queue.h#L50)

```c
unsigned iq_take_key(iq_queue *q);
```

Takes the window's action off the oldest queued key that still has one: its sym, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

**Returns:** `unsigned`

---

<a id="iq_clear"></a>

### `iq_clear`

`function` | [include/input_queue.h:51](../../include/input_queue.h#L51)

```c
void iq_clear(iq_queue *q);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="iq_max"></a>

### `IQ_MAX`

`macro` | [include/input_queue.h:14](../../include/input_queue.h#L14)

```c
#define IQ_MAX
```

---

<a id="iq_max_bytes"></a>

### `IQ_MAX_BYTES`

`macro` | [include/input_queue.h:15](../../include/input_queue.h#L15)

```c
#define IQ_MAX_BYTES
```

---
