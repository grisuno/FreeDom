# `include/wamr_glue.h`

> Source: [include/wamr_glue.h:1](../../include/wamr_glue.h#L1) | language `h` | coverage 70.0% | [API index](../index.md)

## Contents

- **Structs:** [`wasm_instance_t`](#wasm_instance_t), [`wasm_engine_t`](#wasm_engine_t)
- **Functions:** [`wg_engine_new`](#wg_engine_new), [`wg_heap_used`](#wg_heap_used), [`wg_set_budget`](#wg_set_budget), [`wg_memory`](#wg_memory), [`wg_memory_grow`](#wg_memory_grow), [`wg_prime_stack`](#wg_prime_stack), [`wg_quiet`](#wg_quiet)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wasm_instance_t
    <<struct>> wasm_instance_t
    class wasm_engine_t
    <<struct>> wasm_engine_t
```

## Structs

<a id="wasm_instance_t"></a>

### `wasm_instance_t`

`struct` | [include/wamr_glue.h:17](../../include/wamr_glue.h#L17)

```c
struct wasm_instance_t;
```

---

<a id="wasm_engine_t"></a>

### `wasm_engine_t`

`struct` | [include/wamr_glue.h:18](../../include/wamr_glue.h#L18)

```c
struct wasm_engine_t;
```

---

## Functions

<a id="wg_engine_new"></a>

### `wg_engine_new`

`function` | [include/wamr_glue.h:24](../../include/wamr_glue.h#L24)

```c
struct wasm_engine_t *wg_engine_new(size_t budget);
```

WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts that make the loader ask for gigabytes -- found by fuzz-wasm).

Over budget an allocation fails and WAMR rejects the module cleanly. Linear memory is bounded separately (max_memory_pages). NULL when the engine cannot start.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `budget` | `size_t` |  |  |

**Returns:** `wasm_engine_t *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wasm.c.md#llvmfuzzertestoneinput)

---

<a id="wg_heap_used"></a>

### `wg_heap_used`

`function` | [include/wamr_glue.h:27](../../include/wamr_glue.h#L27)

```c
size_t wg_heap_used(void);
```

Bytes currently allocated through the budgeted allocator (tests).

**Returns:** `size_t`

---

<a id="wg_set_budget"></a>

### `wg_set_budget`

`function` | [include/wamr_glue.h:30](../../include/wamr_glue.h#L30)

```c
int wg_set_budget(struct wasm_instance_t *inst, int instructions);
```

Sets the instruction budget of the instance's next call (metering).

0 / -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inst` | `struct wasm_instance_t *` |  |  |
| `instructions` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wasm.c.md#llvmfuzzertestoneinput)

---

<a id="wg_memory"></a>

### `wg_memory`

`function` | [include/wamr_glue.h:34](../../include/wamr_glue.h#L34)

```c
int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);
```

Base address and byte size of the instance's default memory; 0 when it has one, -1 otherwise.

The base may move after any growth: callers re-read it at every JS<->wasm transition.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inst` | `struct wasm_instance_t *` |  |  |
| `base` | `uint8_t **` |  |  |
| `size` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wasm.c.md#llvmfuzzertestoneinput)

---

<a id="wg_memory_grow"></a>

### `wg_memory_grow`

`function` | [include/wamr_glue.h:38](../../include/wamr_glue.h#L38)

```c
int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);
```

Grows the default memory by delta pages.

Returns the previous page count, or -1 (over the maximum, out of memory, no memory).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inst` | `struct wasm_instance_t *` |  |  |
| `delta` | `uint32_t` |  |  |

**Returns:** `int64_t`

---

<a id="wg_prime_stack"></a>

### `wg_prime_stack`

`function` | [include/wamr_glue.h:42](../../include/wamr_glue.h#L42)

```c
void wg_prime_stack(void);
```

Computes and caches this thread's stack boundary for WAMR's stack-overflow check.

Must run in the worker BEFORE seccomp: the probe reads /proc/self/maps and calls getrlimit.

---

<a id="wg_quiet"></a>

### `wg_quiet`

`function` | [include/wamr_glue.h:45](../../include/wamr_glue.h#L45)

```c
void wg_quiet(void);
```

Silences WAMR's own logging (it prints to stdout): errors reach the page as exceptions.

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wasm.c.md#llvmfuzzertestoneinput)

---
