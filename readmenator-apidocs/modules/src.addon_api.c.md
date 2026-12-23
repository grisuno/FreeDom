# `src/addon_api.c`

> Source: [src/addon_api.c:1](../../src/addon_api.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

addon_api -- see include/addon_api.h and spec/ext_prompt.md.

## Contents

- **Functions:** [`aap_origin_ok`](#aap_origin_ok), [`aap_parse`](#aap_parse)
- **Macros:** [`MAX_FIELDS`](#max_fields)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_addon_api_c__aap_parse(["aap_parse"])
    n_src_addon_api_c__aap_origin_ok(["aap_origin_ok"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_addon_api_c__aap_parse --> n_src_addon_api_c__aap_origin_ok
    n_src_addon_api_c__aap_origin_ok -.-> n_src_css_color_c__strncmp
```

## Functions

<a id="aap_origin_ok"></a>

### `aap_origin_ok`

`function` | [src/addon_api.c:8](../../src/addon_api.c#L8)

```c
int aap_origin_ok(const char *url)
```

1 when a top-level document at url may use the API.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`aap_origin_ok`](#aap_origin_ok) (include/addon_api.h:32).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`aap_parse`](#aap_parse)

---

<a id="aap_parse"></a>

### `aap_parse`

`function` | [src/addon_api.c:34](../../src/addon_api.c#L34)

```c
int aap_parse(const char *data, size_t len, aap_req *out)
```

One request.

0 on success; -1 (*out zeroed) for anything that is not exactly one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `aap_req *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`aap_parse`](#aap_parse) (include/addon_api.h:35).

*Calls:* [`aap_origin_ok`](#aap_origin_ok)

---

## Macros

<a id="max_fields"></a>

### `MAX_FIELDS`

`macro` | [src/addon_api.c:6](../../src/addon_api.c#L6)

```c
#define MAX_FIELDS
```

---
