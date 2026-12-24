# `src/pres_hints.c`

> Source: [src/pres_hints.c:1](../../src/pres_hints.c#L1) | language `c` | coverage 83.3% | [API index](../index.md)

pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md.

## Contents

- **Functions:** [`ph_parse_dimension`](#ph_parse_dimension), [`ph_top_layer`](#ph_top_layer), [`ph_apply`](#ph_apply), [`ph_parse_nonneg`](#ph_parse_nonneg), [`ph_parse_valign`](#ph_parse_valign), [`ph_table_cellpadding`](#ph_table_cellpadding), [`ph_cell_padding`](#ph_cell_padding), [`ph_table_border`](#ph_table_border), [`ph_frame`](#ph_frame), [`ph_row_box`](#ph_row_box)
- **Macros:** [`PH_PER_MILLE_MAX`](#ph_per_mille_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pres_hints_c__ph_top_layer(["ph_top_layer"])
    n_src_pres_hints_c__ph_frame(["ph_frame"])
    n_src_pres_hints_c__ph_apply(["ph_apply"])
    n_src_pres_hints_c__ph_parse_nonneg(["ph_parse_nonneg"])
    n_src_pres_hints_c__ph_table_border(["ph_table_border"])
    n_src_pres_hints_c__ph_table_cellpadding(["ph_table_cellpadding"])
    n_src_shims_worker_js__get["worker.get"]
    n_src_pres_hints_c__ph_top_layer --> n_src_pres_hints_c__ph_frame
    n_src_pres_hints_c__ph_apply --> n_src_pres_hints_c__ph_frame
    n_src_pres_hints_c__ph_apply --> n_src_pres_hints_c__ph_parse_nonneg
    n_src_pres_hints_c__ph_apply --> n_src_pres_hints_c__ph_table_border
    n_src_pres_hints_c__ph_table_cellpadding --> n_src_pres_hints_c__ph_parse_nonneg
    n_src_pres_hints_c__ph_table_border --> n_src_pres_hints_c__ph_parse_nonneg
    n_src_pres_hints_c__ph_apply -.-> n_src_shims_worker_js__get
    n_src_pres_hints_c__ph_table_cellpadding -.-> n_src_shims_worker_js__get
    n_src_pres_hints_c__ph_table_border -.-> n_src_shims_worker_js__get
```

## Functions

<a id="ph_parse_dimension"></a>

### `ph_parse_dimension`

`function` | [src/pres_hints.c:15](../../src/pres_hints.c#L15)

```c
int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)
```

Parses an HTML dimension: 1 with *px set (percent 0), 2 with *per_mille set, 0 = invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `px` | `int *` |  |  |
| `per_mille` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ph_parse_dimension`](#ph_parse_dimension) (include/pres_hints.h:24).

---

<a id="ph_top_layer"></a>

### `ph_top_layer`

`function` | [src/pres_hints.c:174](../../src/pres_hints.c#L174)

```c
void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop)
```

em: the element's font-size in px. backdrop: its resolved ::backdrop, or NULL; the backdrop is painted as one more outer shadow layer, wide enough to cover any window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |
| `kind` | `ph_top` |  |  |
| `em` | `int` |  |  |
| `backdrop` | `css_style *` |  |  |

> **Inherited:** Documentation from [`ph_top_layer`](#ph_top_layer) (include/pres_hints.h:35).

*Calls:* [`ph_frame`](#ph_frame)

---

<a id="ph_apply"></a>

### `ph_apply`

`function` | [src/pres_hints.c:212](../../src/pres_hints.c#L212)

```c
void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tag` | `char *` |  |  |
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |
| `flags` | `unsigned` |  |  |
| `cs` | `css_style *` |  |  |

*Calls:* [`ph_frame`](#ph_frame), [`ph_parse_nonneg`](#ph_parse_nonneg), [`ph_table_border`](#ph_table_border), [`get`](src.shims.worker.js.md#get)

---

<a id="ph_parse_nonneg"></a>

### `ph_parse_nonneg`

`function` | [src/pres_hints.c:268](../../src/pres_hints.c#L268)

```c
int ph_parse_nonneg(const char *s, size_t len, int *out)
```

HTML "rules for parsing non-negative integers": 1 with *out set (0 is valid), 0 = invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ph_parse_nonneg`](#ph_parse_nonneg) (include/pres_hints.h:40).

*Called by:* [`ph_apply`](#ph_apply), [`ph_table_border`](#ph_table_border), [`ph_table_cellpadding`](#ph_table_cellpadding)

---

<a id="ph_parse_valign"></a>

### `ph_parse_valign`

`function` | [src/pres_hints.c:284](../../src/pres_hints.c#L284)

```c
int ph_parse_valign(const char *s, size_t len)
```

The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent or unknown.

`baseline` is laid out as the top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ph_parse_valign`](#ph_parse_valign) (include/pres_hints.h:44).

---

<a id="ph_table_cellpadding"></a>

### `ph_table_cellpadding`

`function` | [src/pres_hints.c:294](../../src/pres_hints.c#L294)

```c
int ph_table_cellpadding(ph_attr_fn get, void *ctx)
```

The cellpadding of a <table> whose attributes [`get`](src.shims.worker.js.md#get) reads: px, or -1 when absent/invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ph_table_cellpadding`](#ph_table_cellpadding) (include/pres_hints.h:47).

*Calls:* [`ph_parse_nonneg`](#ph_parse_nonneg), [`get`](src.shims.worker.js.md#get)

---

<a id="ph_cell_padding"></a>

### `ph_cell_padding`

`function` | [src/pres_hints.c:302](../../src/pres_hints.c#L302)

```c
void ph_cell_padding(int cellpad, css_style *cs)
```

A table cell's padding: every side the cascade left unset takes cellpad px, or the UA sheet's 1px when cellpad < 0.

No-op on a NULL style.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cellpad` | `int` |  |  |
| `cs` | `css_style *` |  |  |

> **Inherited:** Documentation from [`ph_cell_padding`](#ph_cell_padding) (include/pres_hints.h:51).

---

<a id="ph_table_border"></a>

### `ph_table_border`

`function` | [src/pres_hints.c:312](../../src/pres_hints.c#L312)

```c
int ph_table_border(ph_attr_fn get, void *ctx, int *color)
```

<table border>: the frame width it asks for (absent 0, no number 1), and *color, its bordercolor or PH_FRAME_COLOR.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |
| `color` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ph_table_border`](#ph_table_border) (include/pres_hints.h:58).

*Calls:* [`ph_parse_nonneg`](#ph_parse_nonneg), [`get`](src.shims.worker.js.md#get)

*Called by:* [`ph_apply`](#ph_apply)

---

<a id="ph_frame"></a>

### `ph_frame`

`function` | [src/pres_hints.c:325](../../src/pres_hints.c#L325)

```c
void ph_frame(int width, int style, int color, css_style *cs)
```

Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style CSS_BST_OUTSET for the table and CSS_BST_INSET for its cells. width <= 0 does nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `style` | `int` |  |  |
| `color` | `int` |  |  |
| `cs` | `css_style *` |  |  |

> **Inherited:** Documentation from [`ph_frame`](#ph_frame) (include/pres_hints.h:62).

*Called by:* [`ph_apply`](#ph_apply), [`ph_top_layer`](#ph_top_layer)

---

<a id="ph_row_box"></a>

### `ph_row_box`

`function` | [src/pres_hints.c:340](../../src/pres_hints.c#L340)

```c
void ph_row_box(css_style *cs)
```

A table row or row group has neither margin nor padding, whatever it declares (CSS 2.1 8.3, 8.4).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

> **Inherited:** Documentation from [`ph_row_box`](#ph_row_box) (include/pres_hints.h:65).

---

## Macros

<a id="ph_per_mille_max"></a>

### `PH_PER_MILLE_MAX`

`macro` | [src/pres_hints.c:9](../../src/pres_hints.c#L9)

```c
#define PH_PER_MILLE_MAX
```

---
