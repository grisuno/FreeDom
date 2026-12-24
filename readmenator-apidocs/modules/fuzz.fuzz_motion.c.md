# `fuzz/fuzz_motion.c`

> Source: [fuzz/fuzz_motion.c:1](../../fuzz/fuzz_motion.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_motion_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_src_css_expand_fx_c__shorthand["css_expand_fx.shorthand"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_motion_c__LLVMFuzzerTestOneInput -.-> n_src_css_expand_fx_c__shorthand
    n_fuzz_fuzz_motion_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_motion.c:156](../../fuzz/fuzz_motion.c#L156)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`shorthand`](src.css_expand_fx.c.md#shorthand), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="check"></a>

### `CHECK`

`macro` | [fuzz/fuzz_motion.c:17](../../fuzz/fuzz_motion.c#L17)

```c
#define CHECK(c)
```

---
