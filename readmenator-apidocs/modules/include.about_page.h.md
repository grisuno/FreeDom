# `include/about_page.h`

> Source: [include/about_page.h:1](../../include/about_page.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Enums:** [`ab_page`](#ab_page)
- **Functions:** [`ab_query_len`](#ab_query_len), [`ab_canonical`](#ab_canonical)

## Enums

<a id="ab_page"></a>

### `ab_page`

`enum` | [include/about_page.h:14](../../include/about_page.h#L14)

```c
typedef enum ab_page
```

---

## Functions

<a id="ab_query_len"></a>

### `ab_query_len`

`function` | [include/about_page.h:28](../../include/about_page.h#L28)

```c
unsigned long ab_query_len(const char *query);
```

Length of the query ab_classify returned (stops at '#' or the end); 0 for NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `query` | `char *` |  |  |

**Returns:** `unsigned long`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="ab_canonical"></a>

### `ab_canonical`

`function` `const` | [include/about_page.h:31](../../include/about_page.h#L31)

```c
const char *ab_canonical(ab_page p);
```

The canonical address of an internal page ("about:preferences"), or NULL for AB_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `ab_page` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---
