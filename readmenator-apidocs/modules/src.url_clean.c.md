# `src/url_clean.c`

> Source: [src/url_clean.c:1](../../src/url_clean.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`ucl_strip`](#ucl_strip)

## Functions

<a id="ucl_strip"></a>

### `ucl_strip`

`function` | [src/url_clean.c:46](../../src/url_clean.c#L46)

```c
int ucl_strip(const char *url, char *out, size_t cap)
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

> **Inherited:** Documentation from [`ucl_strip`](#ucl_strip) (include/url_clean.h:13).

---
