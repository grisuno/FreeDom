# `include/css_nest.h`

> Source: [include/css_nest.h:1](../../include/css_nest.h#L1) | language `h` | coverage 57.1% | [API index](../index.md)

## Contents

- **Enums:** [`cn_status`](#cn_status)
- **Functions:** [`cn_has_nesting`](#cn_has_nesting)
- **Macros:** [`CN_MAX_DEPTH`](#cn_max_depth), [`CN_MAX_SELECTORS`](#cn_max_selectors), [`CN_MAX_OUT_FACTOR`](#cn_max_out_factor), [`CN_OUT_SLACK`](#cn_out_slack)

## Enums

<a id="cn_status"></a>

### `cn_status`

`enum` | [include/css_nest.h:23](../../include/css_nest.h#L23)

```c
typedef enum cn_status { CN_OK = 0, CN_ERR_ARG = -1, CN_ERR_OOM = -2 } cn_status;
```

---

## Functions

<a id="cn_has_nesting"></a>

### `cn_has_nesting`

`function` | [include/css_nest.h:27](../../include/css_nest.h#L27)

```c
int cn_has_nesting(const char *css, size_t len);
```

1 iff some style rule's block holds a nested block (a rule or a conditional at-rule).

Linear, allocation-free. 0 => the caller keeps the text as it is. NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`there`](fuzz.fuzz_css_nest.c.md#there)

---

## Macros

<a id="cn_max_depth"></a>

### `CN_MAX_DEPTH`

`macro` | [include/css_nest.h:18](../../include/css_nest.h#L18)

```c
#define CN_MAX_DEPTH
```

---

<a id="cn_max_selectors"></a>

### `CN_MAX_SELECTORS`

`macro` | [include/css_nest.h:19](../../include/css_nest.h#L19)

```c
#define CN_MAX_SELECTORS
```

nesting levels followed; deeper blocks are dropped

---

<a id="cn_max_out_factor"></a>

### `CN_MAX_OUT_FACTOR`

`macro` | [include/css_nest.h:20](../../include/css_nest.h#L20)

```c
#define CN_MAX_OUT_FACTOR
```

resolved selectors of one nested rule (cross product)

---

<a id="cn_out_slack"></a>

### `CN_OUT_SLACK`

`macro` | [include/css_nest.h:21](../../include/css_nest.h#L21)

```c
#define CN_OUT_SLACK
```

output bound: factor x input + CN_OUT_SLACK

---
