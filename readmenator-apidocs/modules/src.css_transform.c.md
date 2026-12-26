# `src/css_transform.c`

> Source: [src/css_transform.c:1](../../src/css_transform.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`expand_transform`](#expand_transform), [`other`](#other)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_transform_c__expand_transform(["expand_transform"])
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_internal_h__expand_transform_functions["css_internal.expand_transform_functions"]
    n_src_css_transform_c__other(["other"])
    n_src_css_internal_h__fold_individual_transforms["css_internal.fold_individual_transforms"]
    n_src_css_internal_h__tr_decompose["css_internal.tr_decompose"]
    n_src_css_internal_h__tr_mul["css_internal.tr_mul"]
    n_src_css_transform_c__expand_transform -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_transform_c__expand_transform -.-> n_src_css_internal_h__expand_transform_functions
    n_src_css_transform_c__other -.-> n_src_css_internal_h__fold_individual_transforms
    n_src_css_transform_c__other -.-> n_src_css_internal_h__tr_decompose
    n_src_css_transform_c__other -.-> n_src_css_internal_h__tr_mul
```

## Functions

<a id="expand_transform"></a>

### `expand_transform`

`function` | [src/css_transform.c:29](../../src/css_transform.c#L29)

```c
int expand_transform(const char *val, css_decl *dst, int cap)
```

[`transform`](include.js_geom.h.md#transform) replaces the whole transform of a weaker rule: every slot is claimed, the ones the value does not name with "unset".

Emitting only the named ones left `rotate(180deg)` under a later `transform: translateX(4px)`, and the text upside down.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`expand_transform_functions`](src.css_internal.h.md#expand_transform_functions)

---

<a id="other"></a>

### `other`

`function` | [src/css_transform.c:111](../../src/css_transform.c#L111)

```c
* other (they measure different sides), so a turn that is not a half one keeps only its own share...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sides` | `they measure different` |  |  |

**Returns:** `*`

*Calls:* [`fold_individual_transforms`](src.css_internal.h.md#fold_individual_transforms), [`tr_decompose`](src.css_internal.h.md#tr_decompose), [`tr_mul`](src.css_internal.h.md#tr_mul)

---
