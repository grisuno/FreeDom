# `include/style_set.h`

> Source: [include/style_set.h:1](../../include/style_set.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`sts_keep_mask`](#sts_keep_mask)

## Functions

<a id="sts_keep_mask"></a>

### `sts_keep_mask`

`function` | [include/style_set.h:13](../../include/style_set.h#L13)

```c
size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);
```

Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER text is byte-identical and text i has no @layer (the later copy dominates every declaration); 1 otherwise.

NULL/empty texts are kept. Returns the number kept; on table OOM every text is kept. NULL txt/len/keep or n == 0 => 0, nothing written. Pure and reentrant.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `txt` | `char *const *` |  |  |
| `len` | `size_t *` |  |  |
| `n` | `size_t` |  |  |
| `keep` | `unsigned char *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_style_set.c.md#llvmfuzzertestoneinput)

---
