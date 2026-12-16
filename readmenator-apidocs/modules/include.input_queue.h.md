# `include/input_queue.h`

> Source: [include/input_queue.h:1](../../include/input_queue.h#L1) | language `h` | coverage 31.8% | [API index](../index.md)

## Contents

- **Structs:** [`iq_item`](#iq_item), [`iq_queue`](#iq_queue)
- **Enums:** [`iq_kind`](#iq_kind)
- **Type Aliases:** [`kind`](#kind)
- **Functions:** [`iq_item_init`](#iq_item_init), [`iq_item_free`](#iq_item_free), [`iq_push`](#iq_push), [`iq_pop`](#iq_pop), [`iq_has_text`](#iq_has_text), [`iq_take_key`](#iq_take_key), [`iq_clear`](#iq_clear), [`iq_hold`](#iq_hold), [`iq_release`](#iq_release)
- **Macros:** [`IQ_MAX`](#iq_max), [`IQ_MAX_BYTES`](#iq_max_bytes), [`IQ_KEPT_MAX`](#iq_kept_max), [`IQ_T_MOVE`](#iq_t_move), [`IQ_T_OVER`](#iq_t_over), [`IQ_T_OUT`](#iq_t_out), [`IQ_T_DOWN`](#iq_t_down), [`IQ_T_UP`](#iq_t_up)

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

`struct` | [include/input_queue.h:27](../../include/input_queue.h#L27)

```c
typedef struct iq_item
```

---

<a id="iq_queue"></a>

### `iq_queue`

`struct` | [include/input_queue.h:43](../../include/input_queue.h#L43)

```c
typedef struct iq_queue
```

---

## Enums

<a id="iq_kind"></a>

### `iq_kind`

`enum` | [include/input_queue.h:25](../../include/input_queue.h#L25)

```c
typedef enum iq_kind { IQ_MOUSE = 0, IQ_EVENT, IQ_CLICK, IQ_SUBMIT, IQ_MESSAGE } iq_kind;
```

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/input_queue.h:26](../../include/input_queue.h#L26)

```c
typedef struct iq_item { iq_kind kind;
```

---

## Functions

<a id="iq_item_init"></a>

### `iq_item_init`

`function` | [include/input_queue.h:51](../../include/input_queue.h#L51)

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

`function` | [include/input_queue.h:52](../../include/input_queue.h#L52)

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

`function` | [include/input_queue.h:55](../../include/input_queue.h#L55)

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

`function` | [include/input_queue.h:57](../../include/input_queue.h#L57)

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

`function` | [include/input_queue.h:59](../../include/input_queue.h#L59)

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

`function` | [include/input_queue.h:61](../../include/input_queue.h#L61)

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

`function` | [include/input_queue.h:62](../../include/input_queue.h#L62)

```c
void iq_clear(iq_queue *q);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_hold"></a>

### `iq_hold`

`function` | [include/input_queue.h:65](../../include/input_queue.h#L65)

```c
void iq_hold(iq_queue *q);
```

A press went down: an IQ_CLICK pushed from now on waits (past IQ_KEPT_MAX the oldest kept ones queue first, in order).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_input_queue.c.md#llvmfuzzertestoneinput)

---

<a id="iq_release"></a>

### `iq_release`

`function` | [include/input_queue.h:68](../../include/input_queue.h#L68)

```c
int iq_release(iq_queue *q, iq_item *up);
```

The press ended: queues `up` (taken; NULL = none), then the clicks it held, in order.

0, or -1 when something was refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `iq_queue *` |  |  |
| `up` | `iq_item *` |  |  |

**Returns:** `int`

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

<a id="iq_kept_max"></a>

### `IQ_KEPT_MAX`

`macro` | [include/input_queue.h:16](../../include/input_queue.h#L16)

```c
#define IQ_KEPT_MAX
```

---

<a id="iq_t_move"></a>

### `IQ_T_MOVE`

`macro` | [include/input_queue.h:19](../../include/input_queue.h#L19)

```c
#define IQ_T_MOVE
```

What one pointer action is, as Firefox fires it (UI Events 3.5, Pointer Events 4.1).

---

<a id="iq_t_over"></a>

### `IQ_T_OVER`

`macro` | [include/input_queue.h:20](../../include/input_queue.h#L20)

```c
#define IQ_T_OVER
```

---

<a id="iq_t_out"></a>

### `IQ_T_OUT`

`macro` | [include/input_queue.h:21](../../include/input_queue.h#L21)

```c
#define IQ_T_OUT
```

---

<a id="iq_t_down"></a>

### `IQ_T_DOWN`

`macro` | [include/input_queue.h:22](../../include/input_queue.h#L22)

```c
#define IQ_T_DOWN
```

---

<a id="iq_t_up"></a>

### `IQ_T_UP`

`macro` | [include/input_queue.h:23](../../include/input_queue.h#L23)

```c
#define IQ_T_UP
```

---
