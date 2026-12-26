# `fuzz/fuzz_js_dom.c`

> Source: [fuzz/fuzz_js_dom.c:1](../../fuzz/fuzz_js_dom.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerInitialize`](#llvmfuzzerinitialize), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`PAGE_INPUTS`](#page_inputs), [`PAGE_MAX_NODES`](#page_max_nodes), [`TRAIL_MAX`](#trail_max), [`TRAIL_FILE`](#trail_file)

## Functions

<a id="llvmfuzzerinitialize"></a>

### `LLVMFuzzerInitialize`

`function` | [fuzz/fuzz_js_dom.c:253](../../fuzz/fuzz_js_dom.c#L253)

```c
int LLVMFuzzerInitialize(int *argc, char ***argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int *` |  |  |
| `argv` | `char ***` |  |  |

**Returns:** `int`

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_js_dom.c:263](../../fuzz/fuzz_js_dom.c#L263)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

---

## Macros

<a id="page_inputs"></a>

### `PAGE_INPUTS`

`macro` | [fuzz/fuzz_js_dom.c:45](../../fuzz/fuzz_js_dom.c#L45)

```c
#define PAGE_INPUTS
```

---

<a id="page_max_nodes"></a>

### `PAGE_MAX_NODES`

`macro` | [fuzz/fuzz_js_dom.c:46](../../fuzz/fuzz_js_dom.c#L46)

```c
#define PAGE_MAX_NODES
```

---

<a id="trail_max"></a>

### `TRAIL_MAX`

`macro` | [fuzz/fuzz_js_dom.c:47](../../fuzz/fuzz_js_dom.c#L47)

```c
#define TRAIL_MAX
```

---

<a id="trail_file"></a>

### `TRAIL_FILE`

`macro` | [fuzz/fuzz_js_dom.c:48](../../fuzz/fuzz_js_dom.c#L48)

```c
#define TRAIL_FILE
```

---
