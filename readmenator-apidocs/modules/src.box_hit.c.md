# `src/box_hit.c`

> Source: [src/box_hit.c:1](../../src/box_hit.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`bh_pick`](#bh_pick)

## Functions

<a id="bh_pick"></a>

### `bh_pick`

`function` | [src/box_hit.c:8](../../src/box_hit.c#L8)

```c
dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `bh_rect *` |  |  |
| `n` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_hit.c.md#llvmfuzzertestoneinput)

---
