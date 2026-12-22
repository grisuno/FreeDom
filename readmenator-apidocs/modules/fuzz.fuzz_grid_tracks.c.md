# `fuzz/fuzz_grid_tracks.c`

> Source: [fuzz/fuzz_grid_tracks.c:1](../../fuzz/fuzz_grid_tracks.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

libFuzzer harness for gtk_columns (spec/grid_tracks.md).

Oracles: every width is finite and not negative, a px minimum holds, the sum is the widths plus the gaps, min-content <= max-content.

## Contents

- **Structs:** [`rd`](#rd)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`NMAX`](#nmax)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_grid_tracks_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_grid_tracks_h__gtk_columns["grid_tracks.gtk_columns"]
    n_fuzz_fuzz_grid_tracks_c__LLVMFuzzerTestOneInput -.-> n_include_grid_tracks_h__gtk_columns
```

## Structs

<a id="rd"></a>

### `rd`

`struct` `const` | [fuzz/fuzz_grid_tracks.c:12](../../fuzz/fuzz_grid_tracks.c#L12)

```c
typedef struct rd { const uint8_t *p; size_t n; } rd;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_grid_tracks.c:47](../../fuzz/fuzz_grid_tracks.c#L47)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`gtk_columns`](include.grid_tracks.h.md#gtk_columns)

---

## Macros

<a id="nmax"></a>

### `NMAX`

`macro` | [fuzz/fuzz_grid_tracks.c:10](../../fuzz/fuzz_grid_tracks.c#L10)

```c
#define NMAX
```

---
