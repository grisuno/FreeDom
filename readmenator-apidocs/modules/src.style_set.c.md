# `src/style_set.c`

> Source: [src/style_set.c:1](../../src/style_set.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`sts_keep_mask`](#sts_keep_mask)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_style_set_c__sts_keep_mask(["sts_keep_mask"])
    n_include_util_h__fnv1a["util.fnv1a"]
    n_src_style_set_c__sts_keep_mask -.-> n_include_util_h__fnv1a
```

## Functions

<a id="sts_keep_mask"></a>

### `sts_keep_mask`

`function` | [src/style_set.c:30](../../src/style_set.c#L30)

```c
size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)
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

> **Inherited:** Documentation from [`sts_keep_mask`](#sts_keep_mask) (include/style_set.h:13).

*Calls:* [`fnv1a`](include.util.h.md#fnv1a)

---
