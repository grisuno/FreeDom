# `src/css_atrule.c`

> Source: [src/css_atrule.c:1](../../src/css_atrule.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`car_supports`](#car_supports), [`car_layer_rank`](#car_layer_rank), [`css_defang_origin`](#css_defang_origin), [`car_effective_spec`](#car_effective_spec)
- **Macros:** [`CAR_TEXT_MAX`](#car_text_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_atrule_c__CAR_TEXT_MAX(["CAR_TEXT_MAX"])
    n_src_csp_internal_h__is_ws["csp_internal.is_ws"]
    n_src_css_atrule_c__car_layer_rank(["car_layer_rank"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_atrule_c__CAR_TEXT_MAX -.-> n_src_csp_internal_h__is_ws
    n_src_css_atrule_c__car_layer_rank -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="car_supports"></a>

### `car_supports`

`function` | [src/css_atrule.c:142](../../src/css_atrule.c#L142)

```c
int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)
```

Evaluates the @supports prelude s[a,b).

1 = true, 0 = false or malformed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `ops` | `car_ops *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`car_supports`](#car_supports) (include/css_atrule.h:30).

---

<a id="car_layer_rank"></a>

### `car_layer_rank`

`function` | [src/css_atrule.c:149](../../src/css_atrule.c#L149)

```c
int car_layer_rank(car_layers *L, const char *name, size_t len)
```

Rank (1..CAR_MAX_LAYERS) of the layer whose full dotted name is name[0,len), registering it on first sight. len == 0 registers a fresh anonymous layer.

A name at/over CAR_LAYER_NAME_MAX, or a full registry, maps to CAR_MAX_LAYERS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `car_layers *` |  |  |
| `name` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`car_layer_rank`](#car_layer_rank) (include/css_atrule.h:41).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="css_defang_origin"></a>

### `css_defang_origin`

`function` | [src/css_atrule.c:172](../../src/css_atrule.c#L172)

```c
size_t css_defang_origin(char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`collect_page_css`](src.page_view.c.md#collect_page_css), [`child_user_css`](src.tab_child_css.c.md#child_user_css)

---

<a id="car_effective_spec"></a>

### `car_effective_spec`

`function` | [src/css_atrule.c:183](../../src/css_atrule.c#L183)

```c
int car_effective_spec(int spec, int layer, int important)
```

Folds layer rank and specificity into one comparable value (layer first). layer 0 = unlayered.

Important declarations reverse the layer order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `spec` | `int` |  |  |
| `layer` | `int` |  |  |
| `important` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`car_effective_spec`](#car_effective_spec) (include/css_atrule.h:45).

---

## Macros

<a id="car_text_max"></a>

### `CAR_TEXT_MAX`

`macro` | [src/css_atrule.c:14](../../src/css_atrule.c#L14)

```c
#define CAR_TEXT_MAX
```

Scratch size for one declaration or selector handed to the caller.

Longer text cannot be a declaration this engine accepts (CSS_URL_MAX-sized values) and is answered false.

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws)

---
