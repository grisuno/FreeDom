# `src/pv_svg_markup.c`

> Source: [src/pv_svg_markup.c:1](../../src/pv_svg_markup.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`svm_buf`](#svm_buf)
- **Functions:** [`pv_svg_markup`](#pv_svg_markup)
- **Macros:** [`SVM_MAX_DEFS`](#svm_max_defs)

## Structs

<a id="svm_buf"></a>

### `svm_buf`

`struct` | [src/pv_svg_markup.c:16](../../src/pv_svg_markup.c#L16)

```c
typedef struct svm_buf
```

---

## Functions

<a id="pv_svg_markup"></a>

### `pv_svg_markup`

`function` | [src/pv_svg_markup.c:182](../../src/pv_svg_markup.c#L182)

```c
char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

## Macros

<a id="svm_max_defs"></a>

### `SVM_MAX_DEFS`

`macro` | [src/pv_svg_markup.c:60](../../src/pv_svg_markup.c#L60)

```c
#define SVM_MAX_DEFS
```

---
