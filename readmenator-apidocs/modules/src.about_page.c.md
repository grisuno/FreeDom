# `src/about_page.c`

> Source: [src/about_page.c:1](../../src/about_page.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`ab_name`](#ab_name)
- **Functions:** [`ab_classify`](#ab_classify), [`ab_query_len`](#ab_query_len), [`ab_canonical`](#ab_canonical)

## Structs

<a id="ab_name"></a>

### `ab_name`

`struct` | [src/about_page.c:10](../../src/about_page.c#L10)

```c
typedef struct ab_name
```

---

## Functions

<a id="ab_classify"></a>

### `ab_classify`

`function` | [src/about_page.c:37](../../src/about_page.c#L37)

```c
ab_page ab_classify(const char *url, const char **query)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `query` | `char **` |  |  |

**Returns:** `ab_page`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput), [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="ab_query_len"></a>

### `ab_query_len`

`function` | [src/about_page.c:54](../../src/about_page.c#L54)

```c
unsigned long ab_query_len(const char *query)
```

Length of the query ab_classify returned (stops at '#' or the end); 0 for NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `query` | `char *` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`ab_query_len`](#ab_query_len) (include/about_page.h:28).

---

<a id="ab_canonical"></a>

### `ab_canonical`

`function` `const` | [src/about_page.c:61](../../src/about_page.c#L61)

```c
const char *ab_canonical(ab_page p)
```

The canonical address of an internal page ("about:preferences"), or NULL for AB_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `ab_page` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`ab_canonical`](#ab_canonical) (include/about_page.h:31).

---
