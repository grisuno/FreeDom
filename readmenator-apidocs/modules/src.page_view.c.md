# `src/page_view.c`

> Source: [src/page_view.c:1](../../src/page_view.c#L1) | language `c` | coverage 60.4% | [API index](../index.md)

## Contents

- **Functions:** [`round_font`](#round_font), [`positions`](#positions), [`dup_n`](#dup_n), [`pv_ptrmap_get`](#pv_ptrmap_get), [`pv_ptrmap_put`](#pv_ptrmap_put), [`pv_ptrmap_free`](#pv_ptrmap_free), [`pv_node_map_free`](#pv_node_map_free), [`pv_node_map_build`](#pv_node_map_build), [`pv_new`](#pv_new), [`pv_append`](#pv_append), [`pv_append_image`](#pv_append_image), [`pv_append_input`](#pv_append_input), [`pv_append_video`](#pv_append_video), [`pv_append_svg`](#pv_append_svg), [`pv_set_emphasis`](#pv_set_emphasis), [`pv_set_indent`](#pv_set_indent), [`pv_set_color`](#pv_set_color), [`pv_set_bgcolor`](#pv_set_bgcolor), [`pv_set_text_style`](#pv_set_text_style), [`pv_set_grad_text`](#pv_set_grad_text), [`pv_settle_weights`](#pv_settle_weights), [`pv_set_text_ext`](#pv_set_text_ext), [`ignored`](#ignored), [`pv_set_container`](#pv_set_container), [`pv_set_row_span`](#pv_set_row_span), [`pv_set_grid_area`](#pv_set_grid_area), [`pv_set_grid`](#pv_set_grid), [`pv_set_grid_rows`](#pv_set_grid_rows), [`pv_set_cont_box`](#pv_set_cont_box), [`pv_set_flex`](#pv_set_flex), [`pv_set_flex_mauto`](#pv_set_flex_mauto), [`pv_set_cont_item`](#pv_set_cont_item), [`pv_set_float_w`](#pv_set_float_w), [`pv_set_float`](#pv_set_float), [`pv_set_box`](#pv_set_box), [`pv_set_box_pct`](#pv_set_box_pct), [`pv_set_box_maxw`](#pv_set_box_maxw), [`pv_set_ua_tag`](#pv_set_ua_tag), [`pv_set_node_id`](#pv_set_node_id), [`pv_set_block_id`](#pv_set_block_id), [`pv_set_own_box`](#pv_set_own_box), [`pv_set_replaced_valign`](#pv_set_replaced_valign), [`pv_set_oof`](#pv_set_oof), [`pv_set_justify_self`](#pv_set_justify_self), [`pv_set_block_node`](#pv_set_block_node), [`pv_set_br_line`](#pv_set_br_line), [`pv_set_input_checked`](#pv_set_input_checked), [`pv_set_input_extent`](#pv_set_input_extent), [`pv_set_input_placeholder`](#pv_set_input_placeholder), [`pv_svg_append_root_attrs`](#pv_svg_append_root_attrs), [`pv_placeholder_color`](#pv_placeholder_color), [`pv_set_input_select_opts`](#pv_set_input_select_opts), [`pv_add_cont_def`](#pv_add_cont_def), [`pv_cont_count`](#pv_cont_count), [`pv_cont_at`](#pv_cont_at), [`pv_add_box_def`](#pv_add_box_def), [`pv_free`](#pv_free), [`pv_count`](#pv_count), [`pv_at`](#pv_at), [`pv_box_count`](#pv_box_count), [`pv_box_at`](#pv_box_at), [`list_marker`](#list_marker), [`node_table_role`](#node_table_role), [`parent_is_table_internal`](#parent_is_table_internal), [`cell_has_nested_table`](#cell_has_nested_table), [`cell_span_attr`](#cell_span_attr), [`table_cell_slot`](#table_cell_slot), [`cell_content_align`](#cell_content_align), [`cell_is_walked`](#cell_is_walked), [`cell_is_grid_item`](#cell_is_grid_item), [`in_collected_cell`](#in_collected_cell), [`table_columns`](#table_columns), [`in_hidden_subtree`](#in_hidden_subtree), [`in_boilerplate_subtree`](#in_boilerplate_subtree), [`in_closed_details_subtree`](#in_closed_details_subtree), [`pv_build`](#pv_build), [`pv_build_ex`](#pv_build_ex), [`pv_build_full`](#pv_build_full), [`annotate_replaced_run`](#annotate_replaced_run), [`pv_root_insets`](#pv_root_insets), [`collect_page_css`](#collect_page_css), [`pv_build_styled`](#pv_build_styled), [`bg_from_inline`](#bg_from_inline), [`pv_build_cached`](#pv_build_cached), [`pv_build_cq`](#pv_build_cq), [`append_hidden_controls`](#append_hidden_controls), [`pv_css_drops`](#pv_css_drops), [`pv_computed_new`](#pv_computed_new), [`pv_computed_new_cached`](#pv_computed_new_cached), [`pv_computed_stamp`](#pv_computed_stamp), [`pv_computed_get`](#pv_computed_get), [`pv_computed_var`](#pv_computed_var), [`pv_computed_pseudo`](#pv_computed_pseudo), [`pv_computed_free`](#pv_computed_free)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_page_view_c__pv_node_map_free(["pv_node_map_free"])
    n_src_page_view_c__pv_ptrmap_free(["pv_ptrmap_free"])
    n_src_page_view_c__pv_append(["pv_append"])
    n_src_page_view_c__dup_n(["dup_n"])
    n_src_page_view_c__pv_append_input(["pv_append_input"])
    n_src_page_view_c__pv_set_text_ext(["pv_set_text_ext"])
    n_src_page_view_c__pv_set_input_select_opts(["pv_set_input_select_opts"])
    n_src_page_view_c__parent_is_table_internal(["parent_is_table_internal"])
    n_src_page_view_c__node_table_role(["node_table_role"])
    n_src_page_view_c__cell_has_nested_table(["cell_has_nested_table"])
    n_src_page_view_c__table_cell_slot(["table_cell_slot"])
    n_src_page_view_c__cell_span_attr(["cell_span_attr"])
    n_src_page_view_c__pv_ptrmap_get(["pv_ptrmap_get"])
    n_src_page_view_c__table_columns(["table_columns"])
    n_src_page_view_c__in_collected_cell(["in_collected_cell"])
    n_src_page_view_c__pv_ptrmap_put(["pv_ptrmap_put"])
    n_src_page_view_c__in_hidden_subtree(["in_hidden_subtree"])
    n_src_page_view_c__pv_build(["pv_build"])
    n_src_page_view_c__pv_build_full(["pv_build_full"])
    n_src_page_view_c__pv_build_ex(["pv_build_ex"])
    n_src_page_view_c__pv_build_styled(["pv_build_styled"])
    n_src_page_view_c__annotate_replaced_run(["annotate_replaced_run"])
    n_src_page_view_c__pv_set_cont_box(["pv_set_cont_box"])
    n_src_page_view_c__pv_set_cont_item(["pv_set_cont_item"])
    n_src_page_view_c__pv_set_container(["pv_set_container"])
    n_src_page_view_c__pv_set_flex(["pv_set_flex"])
    n_src_page_view_c__pv_set_flex_mauto(["pv_set_flex_mauto"])
    n_src_page_view_c__pv_node_map_free --> n_src_page_view_c__pv_ptrmap_free
    n_src_page_view_c__pv_append --> n_src_page_view_c__dup_n
    n_src_page_view_c__pv_append_input --> n_src_page_view_c__dup_n
    n_src_page_view_c__pv_set_text_ext --> n_src_page_view_c__dup_n
    n_src_page_view_c__pv_set_input_select_opts --> n_src_page_view_c__dup_n
    n_src_page_view_c__parent_is_table_internal --> n_src_page_view_c__node_table_role
    n_src_page_view_c__cell_has_nested_table --> n_src_page_view_c__node_table_role
    n_src_page_view_c__table_cell_slot --> n_src_page_view_c__cell_span_attr
    n_src_page_view_c__table_cell_slot --> n_src_page_view_c__pv_ptrmap_get
    n_src_page_view_c__table_cell_slot --> n_src_page_view_c__table_columns
    n_src_page_view_c__in_collected_cell --> n_src_page_view_c__node_table_role
    n_src_page_view_c__table_columns --> n_src_page_view_c__pv_ptrmap_get
    n_src_page_view_c__table_columns --> n_src_page_view_c__pv_ptrmap_put
    n_src_page_view_c__in_hidden_subtree --> n_src_page_view_c__pv_ptrmap_free
    n_src_page_view_c__in_hidden_subtree --> n_src_page_view_c__pv_ptrmap_get
    n_src_page_view_c__in_hidden_subtree --> n_src_page_view_c__pv_ptrmap_put
    n_src_page_view_c__pv_build --> n_src_page_view_c__pv_build_full
    n_src_page_view_c__pv_build_ex --> n_src_page_view_c__pv_build_full
    n_src_page_view_c__pv_build_full --> n_src_page_view_c__pv_build_styled
    n_src_page_view_c__annotate_replaced_run --> n_src_page_view_c__pv_set_cont_box
    n_src_page_view_c__annotate_replaced_run --> n_src_page_view_c__pv_set_cont_item
    n_src_page_view_c__annotate_replaced_run --> n_src_page_view_c__pv_set_container
    n_src_page_view_c__annotate_replaced_run --> n_src_page_view_c__pv_set_flex
    n_src_page_view_c__annotate_replaced_run --> n_src_page_view_c__pv_set_flex_mauto
```

## Functions

<a id="round_font"></a>

### `round_font`

`function` | [src/page_view.c:34](../../src/page_view.c#L34)

```c
int round_font(double units)
```

Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one declaration gets.

Clamping BEFORE the cast keeps the conversion defined for any input (a double past INT_MAX is undefined behaviour when cast directly).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `units` | `double` |  |  |

**Returns:** `int`

---

<a id="positions"></a>

### `positions`

`function` | [src/page_view.c:103](../../src/page_view.c#L103)

```c
* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);
```

**Returns:** `*`

---

<a id="dup_n"></a>

### `dup_n`

`function` | [src/page_view.c:114](../../src/page_view.c#L114)

```c
char *dup_n(const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `char *`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`pv_append`](#pv_append), [`pv_append_input`](#pv_append_input), [`pv_set_input_select_opts`](#pv_set_input_select_opts), [`pv_set_text_ext`](#pv_set_text_ext)

---

<a id="pv_ptrmap_get"></a>

### `pv_ptrmap_get`

`function` | [src/page_view.c:188](../../src/page_view.c#L188)

```c
int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |
| `k` | `void *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`in_hidden_subtree`](#in_hidden_subtree), [`table_cell_slot`](#table_cell_slot), [`table_columns`](#table_columns)

---

<a id="pv_ptrmap_put"></a>

### `pv_ptrmap_put`

`function` | [src/page_view.c:196](../../src/page_view.c#L196)

```c
void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |
| `k` | `void *` |  |  |
| `v` | `int` |  |  |

*Called by:* [`in_hidden_subtree`](#in_hidden_subtree), [`table_columns`](#table_columns)

---

<a id="pv_ptrmap_free"></a>

### `pv_ptrmap_free`

`function` | [src/page_view.c:218](../../src/page_view.c#L218)

```c
void pv_ptrmap_free(pv_ptrmap *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |

*Called by:* [`in_hidden_subtree`](#in_hidden_subtree), [`pv_node_map_free`](#pv_node_map_free)

---

<a id="pv_node_map_free"></a>

### `pv_node_map_free`

`function` | [src/page_view.c:234](../../src/page_view.c#L234)

```c
void pv_node_map_free(pv_node_map *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_node_map *` |  |  |

*Calls:* [`pv_ptrmap_free`](#pv_ptrmap_free)

---

<a id="pv_node_map_build"></a>

### `pv_node_map_build`

`function` | [src/page_view.c:286](../../src/page_view.c#L286)

```c
int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids)
```

Builds a document-order map of all element nodes under root.

Returns 0, or -1 on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_node_map *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `ids` | `pv_node_ids *` |  |  |

**Returns:** `int`

*Calls:* [`node_next`](src.page_view_internal.h.md#node_next)

---

<a id="pv_new"></a>

### `pv_new`

`function` | [src/page_view.c:297](../../src/page_view.c#L297)

```c
pv_view *pv_new(void)
```

Allocates an empty view (used by the IPC deserialiser to rebuild a view on the receiving side).

Returns NULL on allocation failure.

**Returns:** `pv_view *`

> **Inherited:** Documentation from [`pv_new`](#pv_new) (include/page_view.h:1151).

---

<a id="pv_append"></a>

### `pv_append`

`function` | [src/page_view.c:311](../../src/page_view.c#L311)

```c
pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break, const char *text, const char *href)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `kind` | `pv_kind` |  |  |
| `heading` | `int` |  |  |
| `block_break` | `int` |  |  |
| `text` | `char *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `pv_status`

*Calls:* [`dup_n`](#dup_n)

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_append_image"></a>

### `pv_append_image`

`function` | [src/page_view.c:335](../../src/page_view.c#L335)

```c
pv_status pv_append_image(pv_view *v, int heading, int block_break, const char *alt, const char *src, int w, int h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `heading` | `int` |  |  |
| `block_break` | `int` |  |  |
| `alt` | `char *` |  |  |
| `src` | `char *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `pv_status`

---

<a id="pv_append_input"></a>

### `pv_append_input`

`function` | [src/page_view.c:358](../../src/page_view.c#L358)

```c
pv_status pv_append_input(pv_view *v, int heading, int block_break, pv_input_type input_type, const char *text, const char *name, const char *value, const char *action, int form_id, int method)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `heading` | `int` |  |  |
| `block_break` | `int` |  |  |
| `input_type` | `pv_input_type` |  |  |
| `text` | `char *` |  |  |
| `name` | `char *` |  |  |
| `value` | `char *` |  |  |
| `action` | `char *` |  |  |
| `form_id` | `int` |  |  |
| `method` | `int` |  |  |

**Returns:** `pv_status`

*Calls:* [`dup_n`](#dup_n)

*Called by:* [`append_hidden_controls`](#append_hidden_controls)

---

<a id="pv_append_video"></a>

### `pv_append_video`

`function` | [src/page_view.c:392](../../src/page_view.c#L392)

```c
pv_status pv_append_video(pv_view *v, int heading, int block_break, const char *alt, const char *src, const char *poster, int w, int h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `heading` | `int` |  |  |
| `block_break` | `int` |  |  |
| `alt` | `char *` |  |  |
| `src` | `char *` |  |  |
| `poster` | `char *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `pv_status`

*Called by:* [`run`](src.tab_child.c.md#run)

---

<a id="pv_append_svg"></a>

### `pv_append_svg`

`function` | [src/page_view.c:422](../../src/page_view.c#L422)

```c
pv_status pv_append_svg(pv_view *v, int heading, int block_break, const char *markup, int w, int h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `heading` | `int` |  |  |
| `block_break` | `int` |  |  |
| `markup` | `char *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `pv_status`

---

<a id="pv_set_emphasis"></a>

### `pv_set_emphasis`

`function` | [src/page_view.c:445](../../src/page_view.c#L445)

```c
void pv_set_emphasis(pv_view *v, int bold, int italic)
```

Sets the inline emphasis flags (bold from <b>/<strong>/<th>, italic from <i>/<em>) on the most recently appended run.

No-op on an empty or NULL view. Both append helpers default a new run to bold=0, italic=0. Emphasis is structure (which glyph weight/slant), not author styling, so it is carried by default and is not gated by caps.css.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_emphasis`](#pv_set_emphasis) (include/page_view.h:1202).

---

<a id="pv_set_indent"></a>

### `pv_set_indent`

`function` | [src/page_view.c:452](../../src/page_view.c#L452)

```c
void pv_set_indent(pv_view *v, int indent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `indent` | `int` |  |  |

---

<a id="pv_set_color"></a>

### `pv_set_color`

`function` | [src/page_view.c:457](../../src/page_view.c#L457)

```c
void pv_set_color(pv_view *v, int fg_rgb)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `fg_rgb` | `int` |  |  |

---

<a id="pv_set_bgcolor"></a>

### `pv_set_bgcolor`

`function` | [src/page_view.c:462](../../src/page_view.c#L462)

```c
void pv_set_bgcolor(pv_view *v, int bg_rgb)
```

Sets the author background-color (packed 0xRRGGBB, or -1 for none) on the most recently appended run.

No-op when the view is empty or NULL. Both append helpers default a new run's bg_rgb to -1. background-color does not inherit in CSS; in this flat model pv_build resolves it from the nearest ancestor that sets one, so a block's background shows behind its text runs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `bg_rgb` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_bgcolor`](#pv_set_bgcolor) (include/page_view.h:1217).

---

<a id="pv_set_text_style"></a>

### `pv_set_text_style`

`function` | [src/page_view.c:467](../../src/page_view.c#L467)

```c
void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration)
```

Sets the author text presentation (text_align as a css_align, font_scale as a font-size percent or 0, font_abs as 1 when that percent is of the 16px root, line_scale as a line-height percent or 0, text_decoration as an OR of CSS_DECO_* / 0 none / -1 unset) on the most recently appended run.

No-op on an empty or NULL view. The append helpers default text_align/font_scale/ font_abs/line_scale to 0 and text_decoration to -1. Like author colors, render_doc applies these only with caps.css.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `text_align` | `int` |  |  |
| `font_scale` | `int` |  |  |
| `font_abs` | `int` |  |  |
| `line_scale` | `int` |  |  |
| `text_decoration` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_text_style`](#pv_set_text_style) (include/page_view.h:1226).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_grad_text"></a>

### `pv_set_grad_text`

`function` | [src/page_view.c:478](../../src/page_view.c#L478)

```c
void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)
```

Sets the gradient-text fill (grad_text_*) verbatim on the most recently appended run. n < 2 is a no-op (no gradient).

Used by the IPC read path, which receives the already-resolved fields; the build path engages gradient text through pv_set_text_ext's bg-clip:text + transparent-fill rule.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `n` | `int` |  |  |
| `angle` | `int` |  |  |
| `c4` | `int *` |  |  |

> **Inherited:** Documentation from [`pv_set_grad_text`](#pv_set_grad_text) (include/page_view.h:1318).

---

<a id="pv_settle_weights"></a>

### `pv_settle_weights`

`function` | [src/page_view.c:486](../../src/page_view.c#L486)

```c
void pv_settle_weights(pv_view *v)
```

Names the @font-face instance of every run whose weight is neither 400 nor 700 (wf_weight_face).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

> **Inherited:** Documentation from [`pv_settle_weights`](#pv_settle_weights) (src/page_view_internal.h:551).

*Calls:* [`wf_weight_face`](include.webfont.h.md#wf_weight_face)

---

<a id="pv_set_text_ext"></a>

### `pv_set_text_ext`

`function` | [src/page_view.c:496](../../src/page_view.c#L496)

```c
void pv_set_text_ext(pv_view *v, const pv_text_ext *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `e` | `pv_text_ext *` |  |  |

*Calls:* [`dup_n`](#dup_n)

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="ignored"></a>

### `ignored`

`function` | [src/page_view.c:542](../../src/page_view.c#L542)

```c
* source is ignored (fail-visible: never invisible text from half a * pattern). A real text-...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pattern` | `fail-visible: never invisible text from half a *` |  |  |

**Returns:** `* source is`

---

<a id="pv_set_container"></a>

### `pv_set_container`

`function` | [src/page_view.c:557](../../src/page_view.c#L557)

```c
void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int cont_wrap, int cont_row_gap, int cont_align_items)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_id` | `int` |  |  |
| `cont_display` | `int` |  |  |
| `cont_gap` | `int` |  |  |
| `cont_justify` | `int` |  |  |
| `cont_cols` | `int` |  |  |
| `cont_wrap` | `int` |  |  |
| `cont_row_gap` | `int` |  |  |
| `cont_align_items` | `int` |  |  |

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_row_span"></a>

### `pv_set_row_span`

`function` | [src/page_view.c:572](../../src/page_view.c#L572)

```c
void pv_set_row_span(pv_view *v, int row_span)
```

Sets the container's grid track sizes and this run's ITEM column span on the most recently appended run (2026-07-11). col_w points at up to PV_GRID_TRACKS encoded sizes (0 auto / >0 px / <0 fr x100; NULL or n <= 0 leaves all-auto); col_span is the item's `grid-column: span N` (<= 0 = 1).

No-op on an empty or NULL view. The append helpers default everything to 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `row_span` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_row_span`](#pv_set_row_span) (include/page_view.h:1334).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_grid_area"></a>

### `pv_set_grid_area`

`function` | [src/page_view.c:576](../../src/page_view.c#L576)

```c
void pv_set_grid_area(pv_view *v, int row_start, int col_start)
```

Sets the last run's RESOLVED named-grid cell (-1, -1 = auto-placed).

See spec/grid_areas.md; the name matching happens in pv_build, never downstream.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `row_start` | `int` |  |  |
| `col_start` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_grid_area`](#pv_set_grid_area) (include/page_view.h:1338).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_grid"></a>

### `pv_set_grid`

`function` | [src/page_view.c:583](../../src/page_view.c#L583)

```c
void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `col_w` | `int *` |  |  |
| `n` | `int` |  |  |
| `col_span` | `int` |  |  |

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_grid_rows"></a>

### `pv_set_grid_rows`

`function` | [src/page_view.c:593](../../src/page_view.c#L593)

```c
void pv_set_grid_rows(pv_view *v, int grid_rows)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `grid_rows` | `int` |  |  |

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_cont_box"></a>

### `pv_set_cont_box`

`function` | [src/page_view.c:597](../../src/page_view.c#L597)

```c
void pv_set_cont_box(pv_view *v, int cont_box_id)
```

Sets the last run's cont_box_id (the box enclosing its container's items; -1 = none).

No-op on an empty view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_box_id` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_cont_box`](#pv_set_cont_box) (include/page_view.h:1348).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_flex"></a>

### `pv_set_flex`

`function` | [src/page_view.c:601](../../src/page_view.c#L601)

```c
void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int flex_align_self)
```

Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1 unset), basis (px / CSS_LEN_AUTO / CSS_LEN_UNSET), order (CSS_LEN_UNSET unset) and align-self (css_align_kw, 0 unset), plus the CONTAINER's flex-direction (css_flex_direction, 0 unset -> row).

No-op on an empty or NULL view. The append helpers default them to the unset sentinels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `flex_grow` | `int` |  |  |
| `flex_shrink` | `int` |  |  |
| `flex_basis` | `int` |  |  |
| `flex_order` | `int` |  |  |
| `flex_direction` | `int` |  |  |
| `flex_align_self` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_flex`](#pv_set_flex) (include/page_view.h:1357).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_flex_mauto"></a>

### `pv_set_flex_mauto`

`function` | [src/page_view.c:613](../../src/page_view.c#L613)

```c
void pv_set_flex_mauto(pv_view *v, int mauto)
```

Stamps the last run's PV_MAUTO_* bits (other bits dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `mauto` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_flex_mauto`](#pv_set_flex_mauto) (include/page_view.h:1360).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_cont_item"></a>

### `pv_set_cont_item`

`function` | [src/page_view.c:619](../../src/page_view.c#L619)

```c
void pv_set_cont_item(pv_view *v, int cont_item)
```

Sets the container-item ordinal on the most recently appended run (-1 = none).

No-op on an empty or NULL view; the append helpers default cont_item to -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_item` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_cont_item`](#pv_set_cont_item) (include/page_view.h:1364).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_float_w"></a>

### `pv_set_float_w`

`function` | [src/page_view.c:624](../../src/page_view.c#L624)

```c
void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int float_obox)
```

Stamps the float founder's own declared width halves (pv_run.float_w) on the most recently appended run.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `float_w` | `int` |  |  |
| `float_w_pct` | `int` |  |  |
| `float_box` | `int` |  |  |
| `float_ow` | `int` |  |  |
| `float_ow_pct` | `int` |  |  |
| `float_obox` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_float_w`](#pv_set_float_w) (include/page_view.h:1375).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_float"></a>

### `pv_set_float`

`function` | [src/page_view.c:635](../../src/page_view.c#L635)

```c
void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int float_mr, int float_mr_pct, int float_oid, int float_oside, int float_oml, int float_oml_pct, int float_omr, int float_omr_pct)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `float_side` | `int` |  |  |
| `float_id` | `int` |  |  |
| `float_clear` | `int` |  |  |
| `float_ml` | `int` |  |  |
| `float_ml_pct` | `int` |  |  |
| `float_mr` | `int` |  |  |
| `float_mr_pct` | `int` |  |  |
| `float_oid` | `int` |  |  |
| `float_oside` | `int` |  |  |
| `float_oml` | `int` |  |  |
| `float_oml_pct` | `int` |  |  |
| `float_omr` | `int` |  |  |
| `float_omr_pct` | `int` |  |  |

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_box"></a>

### `pv_set_box`

`function` | [src/page_view.c:657](../../src/page_view.c#L657)

```c
void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb)
```

Sets the author box model on the most recently appended run (left/right insets, width cap, centered flag, and top/bottom margin overrides in px; box_mt/box_mb may be PV_LEN_UNSET).

No-op on an empty or NULL view. The append helpers default box_l/r/w/center to 0 and box_mt/box_mb to PV_LEN_UNSET.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_l` | `int` |  |  |
| `box_r` | `int` |  |  |
| `box_w` | `int` |  |  |
| `box_center` | `int` |  |  |
| `box_mt` | `int` |  |  |
| `box_mb` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_box`](#pv_set_box) (include/page_view.h:1388).

---

<a id="pv_set_box_pct"></a>

### `pv_set_box_pct`

`function` | [src/page_view.c:669](../../src/page_view.c#L669)

```c
void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct)
```

Sets the symbolic percentage width cap (per-mille, 0 = none; Hito 32) on the most recently appended run.

No-op on an empty or NULL view; the append helpers default box_w_pct to 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_w_pct` | `int` |  |  |
| `box_l_pct` | `int` |  |  |
| `box_r_pct` | `int` |  |  |
| `box_mt_pct` | `int` |  |  |
| `box_mb_pct` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_box_pct`](#pv_set_box_pct) (include/page_view.h:1394).

---

<a id="pv_set_box_maxw"></a>

### `pv_set_box_maxw`

`function` | [src/page_view.c:680](../../src/page_view.c#L680)

```c
void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)
```

Sets the max-width cap (px half, 0 = none; per-mille half, 0 = none) on the most recently appended run.

No-op on an empty or NULL view; appends default to 0/0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_mw` | `int` |  |  |
| `box_mw_pct` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_box_maxw`](#pv_set_box_maxw) (include/page_view.h:1399).

---

<a id="pv_set_ua_tag"></a>

### `pv_set_ua_tag`

`function` | [src/page_view.c:687](../../src/page_view.c#L687)

```c
void pv_set_ua_tag(pv_view *v, int ua_tag)
```

Sets the last run's ua_tag (a bx_ua_tag code: the user-agent box identity of its nearest block-level ancestor).

Out-of-range values fail closed to BX_UA_NONE, i.e. no user-agent margin. No-op on an empty view. spec/box_style.md 4d.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `ua_tag` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_ua_tag`](#pv_set_ua_tag) (include/page_view.h:1344).

---

<a id="pv_set_node_id"></a>

### `pv_set_node_id`

`function` | [src/page_view.c:693](../../src/page_view.c#L693)

```c
void pv_set_node_id(pv_view *v, dom_node_id node_id)
```

Keystone (Stage 0) setter for the most recently appended run: the dom_node_id of the source element.

No-op on an empty or NULL view; the append helpers default node_id to DOM_NODE_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `node_id` | `dom_node_id` |  |  |

> **Inherited:** Documentation from [`pv_set_node_id`](#pv_set_node_id) (include/page_view.h:1404).

*Called by:* [`append_hidden_controls`](#append_hidden_controls)

---

<a id="pv_set_block_id"></a>

### `pv_set_block_id`

`function` | [src/page_view.c:698](../../src/page_view.c#L698)

```c
void pv_set_block_id(pv_view *v, int block_id)
```

Box engine (Hito 23b-8) setter for the most recently appended run: the block_id of the box-carrying block it belongs to (-1 = none).

No-op on an empty or NULL view; the append helpers default block_id to -1. The box's decoration is on pv_box_def.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `block_id` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_block_id`](#pv_set_block_id) (include/page_view.h:1409).

---

<a id="pv_set_own_box"></a>

### `pv_set_own_box`

`function` | [src/page_view.c:703](../../src/page_view.c#L703)

```c
void pv_set_own_box(pv_view *v, int box_id)
```

Records the replaced element's own box def index on the last appended run.

See pv_run.own_box_id for why this is separate from pv_set_block_id.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_id` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_own_box`](#pv_set_own_box) (include/page_view.h:1413).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_replaced_valign"></a>

### `pv_set_replaced_valign`

`function` | [src/page_view.c:708](../../src/page_view.c#L708)

```c
void pv_set_replaced_valign(pv_view *v, const css_style *cs)
```

The element's own vertical-align on its replaced run (pv_run.valign).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cs` | `css_style *` |  |  |

> **Inherited:** Documentation from [`pv_set_replaced_valign`](#pv_set_replaced_valign) (src/page_view_internal.h:582).

*Calls:* [`PV_VALIGN_LEN`](include.page_view.h.md#pv_valign_len)

---

<a id="pv_set_oof"></a>

### `pv_set_oof`

`function` | [src/page_view.c:717](../../src/page_view.c#L717)

```c
void pv_set_oof(pv_view *v, int oof)
```

Records out-of-flow subtree membership on the last appended run (see pv_run.oof_subtree).

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `oof` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_oof`](#pv_set_oof) (include/page_view.h:1417).

---

<a id="pv_set_justify_self"></a>

### `pv_set_justify_self`

`function` | [src/page_view.c:722](../../src/page_view.c#L722)

```c
void pv_set_justify_self(pv_view *v, int justify_self)
```

Sets the last appended run's justify_self (see pv_run.justify_self).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `justify_self` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_justify_self`](#pv_set_justify_self) (include/page_view.h:1420).

*Called by:* [`annotate_replaced_run`](#annotate_replaced_run)

---

<a id="pv_set_block_node"></a>

### `pv_set_block_node`

`function` | [src/page_view.c:727](../../src/page_view.c#L727)

```c
void pv_set_block_node(pv_view *v, dom_node_id id)
```

Sets the last appended run's block_node (see pv_run.block_node).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `id` | `dom_node_id` |  |  |

> **Inherited:** Documentation from [`pv_set_block_node`](#pv_set_block_node) (include/page_view.h:1423).

---

<a id="pv_set_br_line"></a>

### `pv_set_br_line`

`function` | [src/page_view.c:732](../../src/page_view.c#L732)

```c
void pv_set_br_line(pv_view *v, int br_line)
```

Sets the last appended run's PV_BR_* flags (see pv_run.br_line); other bits are dropped.

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `br_line` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_br_line`](#pv_set_br_line) (include/page_view.h:1437).

---

<a id="pv_set_input_checked"></a>

### `pv_set_input_checked`

`function` | [src/page_view.c:737](../../src/page_view.c#L737)

```c
void pv_set_input_checked(pv_view *v, int checked)
```

Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most recently appended run.

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `checked` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_input_checked`](#pv_set_input_checked) (include/page_view.h:1462).

---

<a id="pv_set_input_extent"></a>

### `pv_set_input_extent`

`function` | [src/page_view.c:742](../../src/page_view.c#L742)

```c
void pv_set_input_extent(pv_view *v, int cols, int rows)
```

Sets the last run's ph_color (PV_PH_THEME, PV_PH_HIDDEN or 0xRRGGBB).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cols` | `int` |  |  |
| `rows` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_input_extent`](#pv_set_input_extent) (include/page_view.h:1466).

---

<a id="pv_set_input_placeholder"></a>

### `pv_set_input_placeholder`

`function` | [src/page_view.c:749](../../src/page_view.c#L749)

```c
void pv_set_input_placeholder(pv_view *v, int ph_color)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `ph_color` | `int` |  |  |

---

<a id="pv_svg_append_root_attrs"></a>

### `pv_svg_append_root_attrs`

`function` | [src/page_view.c:754](../../src/page_view.c#L754)

```c
char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len)
```

Appends attrs (e.g.

` stroke="#ff0000"`) to the END of the root <svg> start tag of markup[0,len): the SVG parser applies attributes in order, so the CSS value the cascade resolved wins over the author's attribute, as CSS does. A new NUL-terminated string (caller frees) with its length in *out_len, or NULL on OOM or when markup has no start tag. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `attrs` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`pv_svg_append_root_attrs`](#pv_svg_append_root_attrs) (include/page_view.h:1473).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="pv_placeholder_color"></a>

### `pv_placeholder_color`

`function` | [src/page_view.c:783](../../src/page_view.c#L783)

```c
int pv_placeholder_color(const css_style *ph)
```

ph_color for a resolved ::placeholder style (pure).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ph` | `css_style *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_placeholder_color`](#pv_placeholder_color) (include/page_view.h:1476).

---

<a id="pv_set_input_select_opts"></a>

### `pv_set_input_select_opts`

`function` | [src/page_view.c:791](../../src/page_view.c#L791)

```c
void pv_set_input_select_opts(pv_view *v, const char *select_opts)
```

Sets the <select> options string ("opt||label||opt||label") on the most recently appended run, taking an owned copy.

No-op on a NULL view or empty cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `select_opts` | `char *` |  |  |

> **Inherited:** Documentation from [`pv_set_input_select_opts`](#pv_set_input_select_opts) (include/page_view.h:1480).

*Calls:* [`dup_n`](#dup_n)

---

<a id="pv_add_cont_def"></a>

### `pv_add_cont_def`

`function` | [src/page_view.c:799](../../src/page_view.c#L799)

```c
pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `d` | `pv_cont_def *` |  |  |

**Returns:** `pv_status`

---

<a id="pv_cont_count"></a>

### `pv_cont_count`

`function` | [src/page_view.c:812](../../src/page_view.c#L812)

```c
size_t pv_cont_count(const pv_view *v)
```

pv_cont_count is v->ncont (0 when v is NULL); pv_cont_at returns conts[i] (i == a cont_id) or NULL when out of range / NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`pv_cont_count`](#pv_cont_count) (include/page_view.h:1457).

---

<a id="pv_cont_at"></a>

### `pv_cont_at`

`function` `const` | [src/page_view.c:816](../../src/page_view.c#L816)

```c
const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_cont_def *`

---

<a id="pv_add_box_def"></a>

### `pv_add_box_def`

`function` | [src/page_view.c:821](../../src/page_view.c#L821)

```c
pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `d` | `pv_box_def *` |  |  |

**Returns:** `pv_status`

---

<a id="pv_free"></a>

### `pv_free`

`function` | [src/page_view.c:834](../../src/page_view.c#L834)

```c
void pv_free(pv_view *v)
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

> **Inherited:** Documentation from [`pv_free`](#pv_free) (include/page_view.h:1483).

---

<a id="pv_count"></a>

### `pv_count`

`function` | [src/page_view.c:856](../../src/page_view.c#L856)

```c
size_t pv_count(const pv_view *v)
```

Read accessors.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`pv_count`](#pv_count) (include/page_view.h:1486).

---

<a id="pv_at"></a>

### `pv_at`

`function` `const` | [src/page_view.c:860](../../src/page_view.c#L860)

```c
const pv_run *pv_at(const pv_view *v, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_run *`

---

<a id="pv_box_count"></a>

### `pv_box_count`

`function` | [src/page_view.c:865](../../src/page_view.c#L865)

```c
size_t pv_box_count(const pv_view *v)
```

Box tree accessors (Step D). pv_box_count is the number of box definitions; pv_box_at returns boxes[i] (i == a block_id) or NULL when out of range / NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`pv_box_count`](#pv_box_count) (include/page_view.h:1491).

---

<a id="pv_box_at"></a>

### `pv_box_at`

`function` `const` | [src/page_view.c:869](../../src/page_view.c#L869)

```c
const pv_box_def *pv_box_at(const pv_view *v, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_box_def *`

---

<a id="list_marker"></a>

### `list_marker`

`function` | [src/page_view.c:930](../../src/page_view.c#L930)

```c
void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap)
```

Builds the list marker for the first run of an <li>.

With no author list-style (CSS_LS_UNSET) it is the UA default: "N. " for an ordered list, "* " (bullet) otherwise. An author list-style-type selects the glyph/numbering (disc/circle/ square or decimal/alpha/roman). Written into out (size cap); ASCII or short UTF-8, so it is valid UTF-8 and safe to paint. CSS_LS_NONE is handled by the caller (no marker emitted at all).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ordered` | `int` |  |  |
| `li` | `lxb_dom_node_t *` |  |  |
| `list_style` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

---

<a id="node_table_role"></a>

### `node_table_role`

`function` | [src/page_view.c:959](../../src/page_view.c#L959)

```c
bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)
```

The table role of an element: its computed `display` when that names one, else the role the HTML user-agent sheet gives its tag.

Both halves live in box_style, so the user-agent sheet is not restated here -- this only supplies the two inputs.

With fr == NULL (or no sheet) the author display is unknown and the tag alone
answers, which is exactly the pre-CSS behaviour: <table>/<tr>/<td> still work.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `bx_table_role`

*Calls:* [`bx_table_role_of`](src.box_style.c.md#bx_table_role_of), [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`cell_has_nested_table`](#cell_has_nested_table), [`in_collected_cell`](#in_collected_cell), [`parent_is_table_internal`](#parent_is_table_internal), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="parent_is_table_internal"></a>

### `parent_is_table_internal`

`function` | [src/page_view.c:1020](../../src/page_view.c#L1020)

```c
int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)
```

Nonzero when n's DIRECT parent is table structure that is not a cell -- a table, a row group, a row or a column group.

Text there is "between cells/rows" rather than inside a cell. Per CSS 2.1 §17.2.1 (anonymous table objects) a whitespace-only such node generates no box -- UNLESS it flanks anonymous-cell material: an element with no table role (span/a/..., which will share one anonymous cell with the space) or text carrying non-whitespace (css-tables-3 fixup; WPT anonymous-table-ws-001 renders "a b", not "ab"). The flank walk looks through whitespace-only text (bounded: hostile sibling runs cannot spin it) and stops at anything else; an absent flank is structural. So `</td> <td>` still drops (cells both sides) while `<span>a</span> <span>b</span>` keeps its space. The caller drops the run so it does not split a data table's grid-container item run (which the layout engine gathers contiguously -- a stray run drops every cell onto its own line).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Calls:* [`node_table_role`](#node_table_role), [`text_node_is_blank`](src.page_view_internal.h.md#text_node_is_blank)

---

<a id="cell_has_nested_table"></a>

### `cell_has_nested_table`

`function` | [src/page_view.c:1052](../../src/page_view.c#L1052)

```c
int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)
```

Nonzero if cell has a descendant table box: it is then a structural CONTAINER, not a leaf cell.

Only leaf cells (no nested table) are collected as one text run; a container cell is walked so the inner table's cells are collected separately. This is what stops a legacy table-in-table layout (e.g. Hacker News: the story list is a <table> nested inside a <td> of the outer table) from flattening its whole subtree into one giant run. Early-exit on the first nested table (bounded by the subtree).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Calls:* [`node_table_role`](#node_table_role), [`node_next`](src.page_view_internal.h.md#node_next)

---

<a id="cell_span_attr"></a>

### `cell_span_attr`

`function` | [src/page_view.c:1076](../../src/page_view.c#L1076)

```c
int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)
```

A colspan/rowspan attribute of a cell as an int in [2, max] (a larger one is max), or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `name` | `char *` |  |  |
| `name_len` | `size_t` |  |  |
| `max` | `int` |  |  |

**Returns:** `int`

*Called by:* [`table_cell_slot`](#table_cell_slot)

---

<a id="table_cell_slot"></a>

### `table_cell_slot`

`function` | [src/page_view.c:1160](../../src/page_view.c#L1160)

```c
int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out)
```

The slot a cell occupies in its table.

0, with *out untouched, when it has no row of this table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fr` | `pv_flow_reg *` |  |  |
| `table` | `lxb_dom_node_t *` |  |  |
| `cell` | `lxb_dom_node_t *` |  |  |
| `out` | `pv_slot *` |  |  |

**Returns:** `int`

*Calls:* [`cell_span_attr`](#cell_span_attr), [`pv_ptrmap_get`](#pv_ptrmap_get), [`table_columns`](#table_columns)

---

<a id="cell_content_align"></a>

### `cell_content_align`

`function` | [src/page_view.c:1220](../../src/page_view.c#L1220)

```c
int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)
```

Where a cell's content sits when its row is taller (CSS 2.1 17.5.3), as a css_align_kw.

An HTML cell inherits from its row and its row group, which the UA sheet makes `middle`; a cell made by `display` alone starts at `baseline`, laid out here as the top. spec/table_layout.md 7.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="cell_is_walked"></a>

### `cell_is_walked`

`function` | [src/page_view.c:1236](../../src/page_view.c#L1236)

```c
int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)
```

A cell whose content is walked (rich or holding a nested table) rather than collected into one run: in_collected_cell suppresses nothing under it, so it must never be collected too, table or not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

---

<a id="cell_is_grid_item"></a>

### `cell_is_grid_item`

`function` | [src/page_view.c:1240](../../src/page_view.c#L1240)

```c
int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Calls:* [`nearest_table`](src.page_view_internal.h.md#nearest_table)

---

<a id="in_collected_cell"></a>

### `in_collected_cell`

`function` | [src/page_view.c:1250](../../src/page_view.c#L1250)

```c
int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr)
```

Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell: its text was already emitted as one collected cell run, so the normal walk must not re-emit it.

A container cell (one wrapping a nested table) and a rich cell (links, controls, blocks: walked as a grid item) do NOT suppress their content.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Calls:* [`node_table_role`](#node_table_role)

---

<a id="table_columns"></a>

### `table_columns`

`function` | [src/page_view.c:1264](../../src/page_view.c#L1264)

```c
int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)
```

Memoised per table: every run of every rich cell asks, and the scan is the whole table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Calls:* [`pv_ptrmap_get`](#pv_ptrmap_get), [`pv_ptrmap_put`](#pv_ptrmap_put)

*Called by:* [`table_cell_slot`](#table_cell_slot)

---

<a id="in_hidden_subtree"></a>

### `in_hidden_subtree`

`function` | [src/page_view.c:1435](../../src/page_view.c#L1435)

```c
int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *style_cache, int js_enabled)
```

The verdict is the element's own or its parent's, so it is kept per element: the walk stops at the first ancestor already answered, and the elements below it take the same answer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `style_cache` | `pv_style_cache *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

*Calls:* [`pv_ptrmap_free`](#pv_ptrmap_free), [`pv_ptrmap_get`](#pv_ptrmap_get), [`pv_ptrmap_put`](#pv_ptrmap_put)

*Called by:* [`append_hidden_controls`](#append_hidden_controls)

---

<a id="in_boilerplate_subtree"></a>

### `in_boilerplate_subtree`

`function` | [src/page_view.c:1465](../../src/page_view.c#L1465)

```c
int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)
```

Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/ <footer>/<aside>).

Used only in distraction-free (reader) mode to drop chrome and keep the main content. Deterministic, not heuristic article extraction.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="in_closed_details_subtree"></a>

### `in_closed_details_subtree`

`function` | [src/page_view.c:1480](../../src/page_view.c#L1480)

```c
int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`lxb_dom_element_has_attribute`](src.html_parse.c.md#lxb_dom_element_has_attribute), [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="pv_build"></a>

### `pv_build`

`function` | [src/page_view.c:1500](../../src/page_view.c#L1500)

```c
pv_status pv_build(const hp_document *doc, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_full`](#pv_build_full)

---

<a id="pv_build_ex"></a>

### `pv_build_ex`

`function` | [src/page_view.c:1504](../../src/page_view.c#L1504)

```c
pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_full`](#pv_build_full)

---

<a id="pv_build_full"></a>

### `pv_build_full`

`function` | [src/page_view.c:1508](../../src/page_view.c#L1508)

```c
pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader, int prefers_dark, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_styled`](#pv_build_styled)

*Called by:* [`pv_build`](#pv_build), [`pv_build_ex`](#pv_build_ex)

---

<a id="annotate_replaced_run"></a>

### `annotate_replaced_run`

`function` | [src/page_view.c:1530](../../src/page_view.c#L1530)

```c
void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const pv_text_ext *ext, int align, int fscale, int fs_abs, int lscale, int deco, int bdeco)
```

Attaches the layout membership a replaced run needs to take part in its surroundings: flex/grid container identity and item slot, float side/clear, the inherited text style, and the resolved text extensions.

It exists as ONE function because the alternative has failed repeatedly: every
replaced kind emitted this block by hand, and a kind that forgot part of it lost
exactly that much layout, silently. A <video> inside Wikipedia's `float:right`
<figure> was annotated with nothing at all, so it took a full-width band of its
own and pushed underneath it every line Firefox flows beside the figure. Adding a
kind now means calling this, not copying twelve setters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `items` | `pv_item_track *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `ext` | `pv_text_ext *` |  |  |
| `align` | `int` |  |  |
| `fscale` | `int` |  |  |
| `fs_abs` | `int` |  |  |
| `lscale` | `int` |  |  |
| `deco` | `int` |  |  |
| `bdeco` | `int` |  |  |

*Calls:* [`pv_set_cont_box`](#pv_set_cont_box), [`pv_set_cont_item`](#pv_set_cont_item), [`pv_set_container`](#pv_set_container), [`pv_set_flex`](#pv_set_flex), [`pv_set_flex_mauto`](#pv_set_flex_mauto), [`pv_set_float`](#pv_set_float), [`pv_set_float_w`](#pv_set_float_w), [`pv_set_grid`](#pv_set_grid), [`pv_set_grid_area`](#pv_set_grid_area), [`pv_set_grid_rows`](#pv_set_grid_rows), [`pv_set_justify_self`](#pv_set_justify_self), [`pv_set_own_box`](#pv_set_own_box) and 5 more

---

<a id="pv_root_insets"></a>

### `pv_root_insets`

`function` | [src/page_view.c:1633](../../src/page_view.c#L1633)

```c
void pv_root_insets(const css_style *body, int out[4])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `css_style *` |  |  |
| `out` | `int [4]` |  |  |

---

<a id="collect_page_css"></a>

### `collect_page_css`

`function` | [src/page_view.c:1684](../../src/page_view.c#L1684)

```c
char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen)
```

The page's whole CSS text: the external sheets, the <style> ones, then the adopted.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `dr_table *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`css_defang_origin`](src.css_atrule.c.md#css_defang_origin), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`pv_css_drops`](#pv_css_drops)

---

<a id="pv_build_styled"></a>

### `pv_build_styled`

`function` | [src/page_view.c:1718](../../src/page_view.c#L1718)

```c
pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_cached`](#pv_build_cached)

*Called by:* [`pv_build_full`](#pv_build_full)

---

<a id="bg_from_inline"></a>

### `bg_from_inline`

`function` | [src/page_view.c:1728](../../src/page_view.c#L1728)

```c
int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache)
```

True when the background a text run takes (resolve_context: the nearest ancestor's) is an INLINE element's: some element strictly between the text and its block declares one.

Such a background covers the element's own glyphs, not its block's whole line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `lxb_dom_node_t *` |  |  |
| `block` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref)

---

<a id="pv_build_cached"></a>

### `pv_build_cached`

`function` | [src/page_view.c:1739](../../src/page_view.c#L1739)

```c
pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, shc_cache *sheets, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `sheets` | `shc_cache *` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_cq`](#pv_build_cq)

*Called by:* [`pv_build_styled`](#pv_build_styled)

---

<a id="pv_build_cq"></a>

### `pv_build_cq`

`function` | [src/page_view.c:1746](../../src/page_view.c#L1746)

```c
pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, shc_cache *sheets, pv_cq_src *cq, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `sheets` | `shc_cache *` |  |  |
| `cq` | `pv_cq_src *` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_build_live`](src.pv_live.c.md#pv_build_live)

*Called by:* [`pv_build_cached`](#pv_build_cached)

---

<a id="append_hidden_controls"></a>

### `append_hidden_controls`

`function` | [src/page_view.c:1756](../../src/page_view.c#L1756)

```c
int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache, const form_table *forms, pv_node_map *node_map, int js_enabled)
```

display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a CSRF token in a hidden <div>, a captcha's answer.

Each one is a hidden field at the END of the view, where it takes no part in any line, item or container. A <select> is left to the DOM submission (spec/form.md 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `forms` | `form_table *` |  |  |
| `node_map` | `pv_node_map *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

*Calls:* [`in_hidden_subtree`](#in_hidden_subtree), [`pv_append_input`](#pv_append_input), [`pv_set_node_id`](#pv_set_node_id), [`describe_control`](src.page_view_internal.h.md#describe_control), [`form_for`](src.page_view_internal.h.md#form_for), [`in_skipped_subtree`](src.page_view_internal.h.md#in_skipped_subtree), [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="pv_css_drops"></a>

### `pv_css_drops`

`function` | [src/page_view.c:1786](../../src/page_view.c#L1786)

```c
pv_status pv_css_drops(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, css_drop_log *log)
```

Diagnostic counterpart to pv_build_styled: same document, same collected CSS text, same @media/root-scope context -- but the sheet is thrown away and only the parser's drop log is kept.

Nothing here can influence a render; see spec/css_drops.md for why the cause split (unknown property vs rejected value) is the whole point of the instrument.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `log` | `css_drop_log *` |  |  |

**Returns:** `pv_status`

*Calls:* [`PV_VIEWPORT_W`](include.page_view.h.md#pv_viewport_w), [`css_parse_logged`](src.css_rebase.c.md#css_parse_logged), [`collect_page_css`](#collect_page_css), [`collect_root_scope`](src.page_view_internal.h.md#collect_root_scope), [`root_style_dup`](src.page_view_internal.h.md#root_style_dup), [`find_root_els`](src.pv_media.c.md#find_root_els)

---

<a id="pv_computed_new"></a>

### `pv_computed_new`

`function` | [src/page_view.c:1816](../../src/page_view.c#L1816)

```c
pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |

**Returns:** `pv_computed *`

*Calls:* [`pv_computed_new_cached`](#pv_computed_new_cached)

---

<a id="pv_computed_new_cached"></a>

### `pv_computed_new_cached`

`function` | [src/page_view.c:1821](../../src/page_view.c#L1821)

```c
pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, shc_cache *sheets)
```

As pv_computed_new, sharing the parsed sheet with *sheets (NULL == pv_computed_new).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `sheets` | `shc_cache *` |  |  |

**Returns:** `pv_computed *`

> **Inherited:** Documentation from [`pv_computed_new_cached`](#pv_computed_new_cached) (include/page_view.h:1112).

*Calls:* [`acquire_page_sheet`](src.page_view_internal.h.md#acquire_page_sheet), [`pv_scheme_init`](src.page_view_internal.h.md#pv_scheme_init)

*Called by:* [`pv_computed_new`](#pv_computed_new)

---

<a id="pv_computed_stamp"></a>

### `pv_computed_stamp`

`function` | [src/page_view.c:1865](../../src/page_view.c#L1865)

```c
void pv_computed_stamp(pv_computed *pc, uint64_t stamp)
```

Says which tree and element states the next reads are about: a new stamp drops the styles kept.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `stamp` | `uint64_t` |  |  |

> **Inherited:** Documentation from [`pv_computed_stamp`](#pv_computed_stamp) (include/page_view.h:1133).

*Calls:* [`pv_style_cache_free`](src.page_view_internal.h.md#pv_style_cache_free)

---

<a id="pv_computed_get"></a>

### `pv_computed_get`

`function` | [src/page_view.c:1871](../../src/page_view.c#L1871)

```c
int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color, int *item)
```

Resolves native_el (a dom_native_node pointer of the SAME document) into *st; when non-NULL, *font_px receives its computed font-size and *inherited_color the nearest ancestor's declared color (-1 = none).

0 on success, -1 on a NULL argument, a non-element node or OOM (outputs untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `st` | `css_style *` |  |  |
| `font_px` | `double *` |  |  |
| `inherited_color` | `int *` |  |  |
| `item` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_computed_get`](#pv_computed_get) (include/page_view.h:1120).

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`inherited_text_color`](src.page_view_internal.h.md#inherited_text_color), [`pv_cached_font_px`](src.page_view_internal.h.md#pv_cached_font_px), [`pv_parent_element`](src.page_view_internal.h.md#pv_parent_element)

*Called by:* [`pv_computed_pseudo`](#pv_computed_pseudo)

---

<a id="pv_computed_var"></a>

### `pv_computed_var`

`function` | [src/page_view.c:1903](../../src/page_view.c#L1903)

```c
int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)
```

The computed value of the custom property `name` ("--x") of native_el, var() substituted.

Its length; 0 when it has none; -1 on a bad argument, OOM or an out too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_computed_var`](#pv_computed_var) (include/page_view.h:1125).

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`pv_cached_vars`](src.page_view_internal.h.md#pv_cached_vars)

---

<a id="pv_computed_pseudo"></a>

### `pv_computed_pseudo`

`function` | [src/page_view.c:1916](../../src/page_view.c#L1916)

```c
int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int *inherited_color)
```

The style of the element's `which` (CSS_PSEUDO_*) pseudo-element, what it inherits from the element included.

0, or -1 as pv_computed_get.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `which` | `int` |  |  |
| `st` | `css_style *` |  |  |
| `font_px` | `double *` |  |  |
| `inherited_color` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_computed_pseudo`](#pv_computed_pseudo) (include/page_view.h:1129).

*Calls:* [`css_computed_font_size_for_tag`](src.css_rebase.c.md#css_computed_font_size_for_tag), [`pv_computed_get`](#pv_computed_get), [`pv_cached_line_scale`](src.page_view_internal.h.md#pv_cached_line_scale), [`pv_cached_vars`](src.page_view_internal.h.md#pv_cached_vars)

---

<a id="pv_computed_free"></a>

### `pv_computed_free`

`function` | [src/page_view.c:1933](../../src/page_view.c#L1933)

```c
void pv_computed_free(pv_computed *pc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |

*Calls:* [`pv_style_cache_free`](src.page_view_internal.h.md#pv_style_cache_free)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/page_view.c:7](../../src/page_view.c#L7)

```c
#define _POSIX_C_SOURCE
```

---
