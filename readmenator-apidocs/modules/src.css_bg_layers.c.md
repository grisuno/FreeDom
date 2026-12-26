# `src/css_bg_layers.c`

> Source: [src/css_bg_layers.c:1](../../src/css_bg_layers.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

The layers of `background` (CSS Backgrounds 3 section 2.4).

Two are painted: the first that names an image this engine draws, and the next. spec/css_bg_layers.md.

## Contents

- **Functions:** [`css_layer_slot`](#css_layer_slot), [`css_remap_layer`](#css_remap_layer), [`cbl_geometry`](#cbl_geometry), [`cbl_image`](#cbl_image), [`cbl_second_of_shorthand`](#cbl_second_of_shorthand), [`cbl_resolve`](#cbl_resolve)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_bg_layers_c__css_remap_layer(["css_remap_layer"])
    n_src_css_bg_layers_c__css_layer_slot(["css_layer_slot"])
    n_src_css_bg_layers_c__cbl_geometry(["cbl_geometry"])
    n_src_css_internal_h__css_wide_keyword["css_internal.css_wide_keyword"]
    n_src_css_internal_h__first_comma_item["css_internal.first_comma_item"]
    n_src_css_internal_h__interp_bg_repeat2["css_internal.interp_bg_repeat2"]
    n_src_css_bg_layers_c__cbl_image(["cbl_image"])
    n_src_css_internal_h__expand_bg_image["css_internal.expand_bg_image"]
    n_src_css_bg_layers_c__css_remap_layer --> n_src_css_bg_layers_c__css_layer_slot
    n_src_css_bg_layers_c__cbl_geometry --> n_src_css_bg_layers_c__css_remap_layer
    n_src_css_bg_layers_c__cbl_geometry -.-> n_src_css_internal_h__css_wide_keyword
    n_src_css_bg_layers_c__cbl_geometry -.-> n_src_css_internal_h__first_comma_item
    n_src_css_bg_layers_c__cbl_geometry -.-> n_src_css_internal_h__interp_bg_repeat2
    n_src_css_bg_layers_c__cbl_image -.-> n_src_css_internal_h__expand_bg_image
    n_src_css_bg_layers_c__cbl_image -.-> n_src_css_internal_h__first_comma_item
```

## Functions

<a id="css_layer_slot"></a>

### `css_layer_slot`

`function` | [src/css_bg_layers.c:8](../../src/css_bg_layers.c#L8)

```c
int css_layer_slot(int prop, int base)
```

css_bg_layers.c (spec/css_bg_layers.md).

A background longhand slot as the same component of the group of CSS_MG_* slots at [`base`](src.shims.waapi.js.md#base) (-1: it has none), and the same over n declarations (0: one had none).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `int` |  |  |
| `base` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_layer_slot`](#css_layer_slot) (src/css_internal.h:385).

*Called by:* [`css_remap_layer`](#css_remap_layer)

---

<a id="css_remap_layer"></a>

### `css_remap_layer`

`function` | [src/css_bg_layers.c:24](../../src/css_bg_layers.c#L24)

```c
int css_remap_layer(css_decl *dst, int n, int base)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `css_decl *` |  |  |
| `n` | `int` |  |  |
| `base` | `int` |  |  |

**Returns:** `int`

*Calls:* [`css_layer_slot`](#css_layer_slot)

*Called by:* [`cbl_geometry`](#cbl_geometry)

---

<a id="cbl_geometry"></a>

### `cbl_geometry`

`function` | [src/css_bg_layers.c:46](../../src/css_bg_layers.c#L46)

```c
int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap)
```

background-repeat/-size/-position with the geometry of the second layer too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cbl_geometry`](#cbl_geometry) (src/css_internal.h:388).

*Calls:* [`css_remap_layer`](#css_remap_layer), [`css_wide_keyword`](src.css_internal.h.md#css_wide_keyword), [`first_comma_item`](src.css_internal.h.md#first_comma_item), [`interp_bg_repeat2`](src.css_internal.h.md#interp_bg_repeat2)

---

<a id="cbl_image"></a>

### `cbl_image`

`function` | [src/css_bg_layers.c:122](../../src/css_bg_layers.c#L122)

```c
int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl,...
```

background-image: the two painted layers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `...` |  |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cbl_image`](#cbl_image) (src/css_internal.h:390).

*Calls:* [`expand_bg_image`](src.css_internal.h.md#expand_bg_image), [`first_comma_item`](src.css_internal.h.md#first_comma_item)

---

<a id="cbl_second_of_shorthand"></a>

### `cbl_second_of_shorthand`

`function` | [src/css_bg_layers.c:152](../../src/css_bg_layers.c#L152)

```c
int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap)
```

The second painted layer of the `background` list val, after the n declarations of its first item.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `n` | `int` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cbl_second_of_shorthand`](#cbl_second_of_shorthand) (src/css_internal.h:392).

---

<a id="cbl_resolve"></a>

### `cbl_resolve`

`function` | [src/css_bg_layers.c:157](../../src/css_bg_layers.c#L157)

```c
void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |
| `CSS_MASK_GEO_N` | `int geo[ ]` |  |  |

*Called by:* [`boxdef_from_style`](src.pv_container.c.md#boxdef_from_style)

---
