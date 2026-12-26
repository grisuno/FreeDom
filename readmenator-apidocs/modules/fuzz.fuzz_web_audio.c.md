# `fuzz/fuzz_web_audio.c`

> Source: [fuzz/fuzz_web_audio.c:1](../../fuzz/fuzz_web_audio.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`in`](#in)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Structs

<a id="in"></a>

### `in`

`struct` `const` | [fuzz/fuzz_web_audio.c:16](../../fuzz/fuzz_web_audio.c#L16)

```c
typedef struct in { const uint8_t *p; size_t n, i; } in;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_web_audio.c:81](../../fuzz/fuzz_web_audio.c#L81)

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
