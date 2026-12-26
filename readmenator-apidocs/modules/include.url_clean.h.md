# `include/url_clean.h`

> Source: [include/url_clean.h:1](../../include/url_clean.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

url_clean (ucl_) -- an address without the per-person click identifiers of ad networks (spec/url_clean.md).

Pure.

## Contents

- **Functions:** [`ucl_strip`](#ucl_strip)

## Functions

<a id="ucl_strip"></a>

### `ucl_strip`

`function` | [include/url_clean.h:13](../../include/url_clean.h#L13)

```c
int ucl_strip(const char *url, char *out, size_t cap);
```

1: out holds url without them.

0: nothing to remove, NULL, or cap too small; out untouched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url_clean.c.md#llvmfuzzertestoneinput)

---
