# `include/pres_hints.h`

> Source: [include/pres_hints.h:1](../../include/pres_hints.h#L1) | language `h` | coverage 82.4% | [API index](../index.md)

pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.

## Contents

- **Enums:** [`ph_top`](#ph_top)
- **Functions:** [`ph_parse_dimension`](#ph_parse_dimension), [`ph_top_layer`](#ph_top_layer), [`ph_apply`](#ph_apply), [`ph_parse_nonneg`](#ph_parse_nonneg), [`ph_parse_valign`](#ph_parse_valign), [`ph_table_cellpadding`](#ph_table_cellpadding), [`ph_cell_padding`](#ph_cell_padding), [`ph_table_border`](#ph_table_border), [`ph_frame`](#ph_frame), [`ph_row_box`](#ph_row_box)
- **Macros:** [`PH_ATTR_MAX`](#ph_attr_max), [`PH_DIM_MAX_PX`](#ph_dim_max_px), [`PH_CENTERED`](#ph_centered), [`PH_QUIRKS`](#ph_quirks), [`PH_FRAME_COLOR`](#ph_frame_color)

## Enums

<a id="ph_top"></a>

### `ph_top`

`enum` | [include/pres_hints.h:32](../../include/pres_hints.h#L32)

```c
typedef enum ph_top { PH_TOP_NONE = 0, PH_TOP_DIALOG, PH_TOP_MODAL, PH_TOP_POPOVER } ph_top;
```

The UA sheet's box of a dialog or a popover (HTML 15.3.10, 15.3.3), on what the author left unset.

---

## Functions

<a id="ph_parse_dimension"></a>

### `ph_parse_dimension`

`function` | [include/pres_hints.h:24](../../include/pres_hints.h#L24)

```c
int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

<a id="ph_top_layer"></a>

### `ph_top_layer`

`function` | [include/pres_hints.h:35](../../include/pres_hints.h#L35)

```c
void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);
```

em: the element's font-size in px. backdrop: its resolved ::backdrop, or NULL; the backdrop is painted as one more outer shadow layer, wide enough to cover any window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |
| `kind` | `ph_top` |  |  |
| `em` | `int` |  |  |
| `backdrop` | `css_style *` |  |  |

---

<a id="ph_apply"></a>

### `ph_apply`

`function` | [include/pres_hints.h:37](../../include/pres_hints.h#L37)

```c
void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tag` | `char *` |  |  |
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |
| `flags` | `unsigned` |  |  |
| `cs` | `css_style *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

<a id="ph_parse_nonneg"></a>

### `ph_parse_nonneg`

`function` | [include/pres_hints.h:40](../../include/pres_hints.h#L40)

```c
int ph_parse_nonneg(const char *s, size_t len, int *out);
```

HTML "rules for parsing non-negative integers": 1 with *out set (0 is valid), 0 = invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

---

<a id="ph_parse_valign"></a>

### `ph_parse_valign`

`function` | [include/pres_hints.h:44](../../include/pres_hints.h#L44)

```c
int ph_parse_valign(const char *s, size_t len);
```

The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent or unknown.

`baseline` is laid out as the top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

<a id="ph_table_cellpadding"></a>

### `ph_table_cellpadding`

`function` | [include/pres_hints.h:47](../../include/pres_hints.h#L47)

```c
int ph_table_cellpadding(ph_attr_fn get, void *ctx);
```

The cellpadding of a <table> whose attributes [`get`](src.shims.worker.js.md#get) reads: px, or -1 when absent/invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `int`

---

<a id="ph_cell_padding"></a>

### `ph_cell_padding`

`function` | [include/pres_hints.h:51](../../include/pres_hints.h#L51)

```c
void ph_cell_padding(int cellpad, css_style *cs);
```

A table cell's padding: every side the cascade left unset takes cellpad px, or the UA sheet's 1px when cellpad < 0.

No-op on a NULL style.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cellpad` | `int` |  |  |
| `cs` | `css_style *` |  |  |

---

<a id="ph_table_border"></a>

### `ph_table_border`

`function` | [include/pres_hints.h:58](../../include/pres_hints.h#L58)

```c
int ph_table_border(ph_attr_fn get, void *ctx, int *color);
```

<table border>: the frame width it asks for (absent 0, no number 1), and *color, its bordercolor or PH_FRAME_COLOR.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `get` | `ph_attr_fn` |  |  |
| `ctx` | `void *` |  |  |
| `color` | `int *` |  |  |

**Returns:** `int`

---

<a id="ph_frame"></a>

### `ph_frame`

`function` | [include/pres_hints.h:62](../../include/pres_hints.h#L62)

```c
void ph_frame(int width, int style, int color, css_style *cs);
```

Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style CSS_BST_OUTSET for the table and CSS_BST_INSET for its cells. width <= 0 does nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `style` | `int` |  |  |
| `color` | `int` |  |  |
| `cs` | `css_style *` |  |  |

---

<a id="ph_row_box"></a>

### `ph_row_box`

`function` | [include/pres_hints.h:65](../../include/pres_hints.h#L65)

```c
void ph_row_box(css_style *cs);
```

A table row or row group has neither margin nor padding, whatever it declares (CSS 2.1 8.3, 8.4).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

---

## Macros

<a id="ph_attr_max"></a>

### `PH_ATTR_MAX`

`macro` | [include/pres_hints.h:17](../../include/pres_hints.h#L17)

```c
#define PH_ATTR_MAX
```

---

<a id="ph_dim_max_px"></a>

### `PH_DIM_MAX_PX`

`macro` | [include/pres_hints.h:18](../../include/pres_hints.h#L18)

```c
#define PH_DIM_MAX_PX
```

longest attribute value read; longer is ignored

---

<a id="ph_centered"></a>

### `PH_CENTERED`

`macro` | [include/pres_hints.h:26](../../include/pres_hints.h#L26)

```c
#define PH_CENTERED
```

---

<a id="ph_quirks"></a>

### `PH_QUIRKS`

`macro` | [include/pres_hints.h:27](../../include/pres_hints.h#L27)

```c
#define PH_QUIRKS
```

an ancestor centres its block children (<center>, align=center)

---

<a id="ph_frame_color"></a>

### `PH_FRAME_COLOR`

`macro` | [include/pres_hints.h:54](../../include/pres_hints.h#L54)

```c
#define PH_FRAME_COLOR
```

The colour of a table frame without bordercolor: the element's own.

---
