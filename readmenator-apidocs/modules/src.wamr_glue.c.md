# `src/wamr_glue.c`

> Source: [src/wamr_glue.c:1](../../src/wamr_glue.c#L1) | language `c` | coverage 58.3% | [API index](../index.md)

## Contents

- **Functions:** [`configuration`](#configuration), [`wg_set_budget`](#wg_set_budget), [`wg_memory`](#wg_memory), [`wg_memory_grow`](#wg_memory_grow), [`wg_quiet`](#wg_quiet), [`wg_prime_stack`](#wg_prime_stack), [`memcpy`](#memcpy), [`memcpy`](#memcpy), [`wg_engine_new`](#wg_engine_new), [`wg_heap_used`](#wg_heap_used)
- **Macros:** [`WG_HDR`](#wg_hdr)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wamr_glue_c__memcpy_94(["memcpy"])
    n_src_wamr_glue_c__memcpy(["memcpy"])
    n_src_wamr_glue_c__memcpy_94 --> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="configuration"></a>

### `configuration`

`function` | [src/wamr_glue.c:3](../../src/wamr_glue.c#L3)

```c
* configuration (WAMR_CFLAGS);
```

**Returns:** `*`

---

<a id="wg_set_budget"></a>

### `wg_set_budget`

`function` | [src/wamr_glue.c:20](../../src/wamr_glue.c#L20)

```c
int wg_set_budget(struct wasm_instance_t *inst, int instructions)
```

Sets the instruction budget of the instance's next call (metering).

0 / -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inst` | `struct wasm_instance_t *` |  |  |
| `instructions` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wg_set_budget`](#wg_set_budget) (include/wamr_glue.h:30).

---

<a id="wg_memory"></a>

### `wg_memory`

`function` | [src/wamr_glue.c:29](../../src/wamr_glue.c#L29)

```c
int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)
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

> **Inherited:** Documentation from [`wg_memory`](#wg_memory) (include/wamr_glue.h:34).

---

<a id="wg_memory_grow"></a>

### `wg_memory_grow`

`function` | [src/wamr_glue.c:42](../../src/wamr_glue.c#L42)

```c
int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)
```

Grows the default memory by delta pages.

Returns the previous page count, or -1 (over the maximum, out of memory, no memory).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inst` | `struct wasm_instance_t *` |  |  |
| `delta` | `uint32_t` |  |  |

**Returns:** `int64_t`

> **Inherited:** Documentation from [`wg_memory_grow`](#wg_memory_grow) (include/wamr_glue.h:38).

---

<a id="wg_quiet"></a>

### `wg_quiet`

`function` | [src/wamr_glue.c:53](../../src/wamr_glue.c#L53)

```c
void wg_quiet(void)
```

Silences WAMR's own logging (it prints to stdout): errors reach the page as exceptions.

> **Inherited:** Documentation from [`wg_quiet`](#wg_quiet) (include/wamr_glue.h:45).

---

<a id="wg_prime_stack"></a>

### `wg_prime_stack`

`function` | [src/wamr_glue.c:57](../../src/wamr_glue.c#L57)

```c
void wg_prime_stack(void)
```

Computes and caches this thread's stack boundary for WAMR's stack-overflow check.

Must run in the worker BEFORE seccomp: the probe reads /proc/self/maps and calls getrlimit.

> **Inherited:** Documentation from [`wg_prime_stack`](#wg_prime_stack) (include/wamr_glue.h:42).

---

<a id="memcpy"></a>

### `memcpy`

`function` | [src/wamr_glue.c:71](../../src/wamr_glue.c#L71)

```c
memcpy(p, &(size_t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size_t` |  |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_blur_cache.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_blur.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_hit.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas_text.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerCustomMutator`](fuzz.fuzz_cert_log.c.md#llvmfuzzercustommutator), [`LLVMFuzzerCustomMutator`](fuzz.fuzz_cert_status.c.md#llvmfuzzercustommutator), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_clip_shape.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cookie.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_csp.c.md#llvmfuzzertestoneinput) and 304 more

---

<a id="memcpy"></a>

### `memcpy`

`function` | [src/wamr_glue.c:94](../../src/wamr_glue.c#L94)

```c
memcpy(q, &(size_t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size_t` |  |  |  |

*Calls:* [`memcpy`](#memcpy)

---

<a id="wg_engine_new"></a>

### `wg_engine_new`

`function` | [src/wamr_glue.c:99](../../src/wamr_glue.c#L99)

```c
struct wasm_engine_t *wg_engine_new(size_t budget)
```

WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts that make the loader ask for gigabytes -- found by fuzz-wasm).

Over budget an allocation fails and WAMR rejects the module cleanly. Linear memory is bounded separately (max_memory_pages). NULL when the engine cannot start.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `budget` | `size_t` |  |  |

**Returns:** `wasm_engine_t *`

> **Inherited:** Documentation from [`wg_engine_new`](#wg_engine_new) (include/wamr_glue.h:24).

---

<a id="wg_heap_used"></a>

### `wg_heap_used`

`function` | [src/wamr_glue.c:109](../../src/wamr_glue.c#L109)

```c
size_t wg_heap_used(void)
```

Bytes currently allocated through the budgeted allocator (tests).

**Returns:** `size_t`

> **Inherited:** Documentation from [`wg_heap_used`](#wg_heap_used) (include/wamr_glue.h:27).

---

## Macros

<a id="wg_hdr"></a>

### `WG_HDR`

`macro` | [src/wamr_glue.c:65](../../src/wamr_glue.c#L65)

```c
#define WG_HDR
```

---
