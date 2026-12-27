# `fuzz/fuzz_site_lists.c`

> Source: [fuzz/fuzz_site_lists.c:1](../../fuzz/fuzz_site_lists.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

The sealed site lists (spec/site_lists.md): parsed whole or not at all, and byte-identical back.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_site_lists.c:6](../../fuzz/fuzz_site_lists.c#L6)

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
