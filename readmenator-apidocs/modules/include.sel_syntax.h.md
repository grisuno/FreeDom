# `include/sel_syntax.h`

> Source: [include/sel_syntax.h:1](../../include/sel_syntax.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

sel_syntax (sx_) -- is a selectors string well formed?

(spec/sel_syntax.md)

## Contents

- **Functions:** [`sx_valid`](#sx_valid)
- **Macros:** [`SX_MAX_DEPTH`](#sx_max_depth)

## Functions

<a id="sx_valid"></a>

### `sx_valid`

`function` | [include/sel_syntax.h:14](../../include/sel_syntax.h#L14)

```c
int sx_valid(const char *s, size_t n);
```

1 when s[0,n) is a syntactically valid selector list, 0 when not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_sel_syntax.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="sx_max_depth"></a>

### `SX_MAX_DEPTH`

`macro` | [include/sel_syntax.h:11](../../include/sel_syntax.h#L11)

```c
#define SX_MAX_DEPTH
```

---
