# `include/csp.h`

> Source: [include/csp.h:1](../../include/csp.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`csp_inline_attr_ok`](#csp_inline_attr_ok), [`csp_headers_inline_attr_ok`](#csp_headers_inline_attr_ok)

## Functions

<a id="csp_inline_attr_ok"></a>

### `csp_inline_attr_ok`

`function` | [include/csp.h:16](../../include/csp.h#L16)

```c
int csp_inline_attr_ok(const char *list, size_t n);
```

A serialized policy list (comma separated).

1 when every policy admits inline handlers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_csp.c.md#llvmfuzzertestoneinput)

---

<a id="csp_headers_inline_attr_ok"></a>

### `csp_headers_inline_attr_ok`

`function` | [include/csp.h:19](../../include/csp.h#L19)

```c
int csp_headers_inline_attr_ok(const char *lines);
```

Response header lines ("name: value\n").

NULL = unknown = 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_csp.c.md#llvmfuzzertestoneinput), [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---
