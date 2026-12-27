# `src/pv_container.c`

> Source: [src/pv_container.c:1](../../src/pv_container.c#L1) | language `c` | coverage 58.3% | [API index](../index.md)

## Contents

- **Functions:** [`node_next`](#node_next), [`is_block_tag`](#is_block_tag), [`is_block_like`](#is_block_like), [`resolves`](#resolves), [`is_block_like_style`](#is_block_like_style), [`generates_box_style`](#generates_box_style), [`causes_block_break`](#causes_block_break), [`pre_ancestor`](#pre_ancestor), [`text_node_is_blank`](#text_node_is_blank), [`ua_tag_of`](#ua_tag_of), [`heading_level`](#heading_level), [`node_tag`](#node_tag), [`content`](#content), [`in_skipped_subtree`](#in_skipped_subtree), [`font_color_attr`](#font_color_attr), [`item_ordinal`](#item_ordinal), [`it`](#it), [`pv_content_hidden`](#pv_content_hidden), [`pv_text_ext_reset`](#pv_text_ext_reset), [`pv_text_ext_merge`](#pv_text_ext_merge), [`css_has_hbox`](#css_has_hbox), [`pv_mauto_of`](#pv_mauto_of), [`css_hbox_resolve`](#css_hbox_resolve), [`pv_control_frame_cleared`](#pv_control_frame_cleared), [`ua_field_background`](#ua_field_background), [`css_has_boxdeco`](#css_has_boxdeco), [`cont_reg_init`](#cont_reg_init), [`cont_reg_free`](#cont_reg_free), [`container_id`](#container_id), [`annotate_flow_run`](#annotate_flow_run), [`after_pending_emit`](#after_pending_emit), [`trying`](#trying), [`box_reg_find`](#box_reg_find), [`box_reg_has`](#box_reg_has), [`box_reg_free`](#box_reg_free), [`boxdef_from_style`](#boxdef_from_style), [`here`](#here), [`glyphs`](#glyphs), [`box_reg_id`](#box_reg_id), [`pseudo_box_reg`](#pseudo_box_reg), [`pv_motion_elements`](#pv_motion_elements), [`pseudo_inline_reg`](#pseudo_inline_reg), [`pseudo_generates_box`](#pseudo_generates_box), [`pv_link_table`](#pv_link_table), [`pv_lift_style`](#pv_lift_style), [`pv_keep_data`](#pv_keep_data)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_container_c__is_block_like(["is_block_like"])
    n_src_pv_container_c__is_block_tag(["is_block_tag"])
    n_src_pv_container_c__is_block_like_style(["is_block_like_style"])
    n_src_pv_container_c__causes_block_break(["causes_block_break"])
    n_src_pv_container_c__pre_ancestor(["pre_ancestor"])
    n_src_pv_container_c__node_tag(["node_tag"])
    n_src_pv_container_c__in_skipped_subtree(["in_skipped_subtree"])
    n_src_pv_container_c__annotate_flow_run(["annotate_flow_run"])
    n_src_pv_container_c__item_ordinal(["item_ordinal"])
    n_src_pv_container_c__after_pending_emit(["after_pending_emit"])
    n_src_pv_container_c__box_reg_has(["box_reg_has"])
    n_src_pv_container_c__box_reg_find(["box_reg_find"])
    n_src_pv_container_c__boxdef_from_style(["boxdef_from_style"])
    n_src_pv_container_c__css_hbox_resolve(["css_hbox_resolve"])
    n_src_pv_container_c__pv_mauto_of(["pv_mauto_of"])
    n_src_pv_container_c__box_reg_id(["box_reg_id"])
    n_src_pv_container_c__ua_tag_of(["ua_tag_of"])
    n_src_pv_container_c__pseudo_box_reg(["pseudo_box_reg"])
    n_src_pv_container_c__pseudo_inline_reg(["pseudo_inline_reg"])
    n_src_pv_container_c__pseudo_generates_box(["pseudo_generates_box"])
    n_src_pv_container_c__css_has_boxdeco(["css_has_boxdeco"])
    n_src_pv_container_c__pv_link_table(["pv_link_table"])
    n_src_pv_container_c__node_next(["node_next"])
    n_src_pv_container_c__resolves(["resolves"])
    n_src_page_view_internal_h__is_out_of_flow["page_view_internal.is_out_of_flow"]
    n_src_pv_container_c__generates_box_style(["generates_box_style"])
    n_src_pv_container_c__pv_text_ext_merge(["pv_text_ext_merge"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_css_h__CSS_LEN_IS_INTRINSIC["css.CSS_LEN_IS_INTRINSIC"]
    n_src_page_view_internal_h__link_cont_chain["page_view_internal.link_cont_chain"]
    n_src_pv_container_c__is_block_like --> n_src_pv_container_c__is_block_tag
    n_src_pv_container_c__is_block_like_style --> n_src_pv_container_c__is_block_like
    n_src_pv_container_c__causes_block_break --> n_src_pv_container_c__is_block_tag
    n_src_pv_container_c__pre_ancestor --> n_src_pv_container_c__node_tag
    n_src_pv_container_c__in_skipped_subtree --> n_src_pv_container_c__node_tag
    n_src_pv_container_c__annotate_flow_run --> n_src_pv_container_c__item_ordinal
    n_src_pv_container_c__after_pending_emit --> n_src_pv_container_c__annotate_flow_run
    n_src_pv_container_c__box_reg_has --> n_src_pv_container_c__box_reg_find
    n_src_pv_container_c__boxdef_from_style --> n_src_pv_container_c__css_hbox_resolve
    n_src_pv_container_c__boxdef_from_style --> n_src_pv_container_c__pv_mauto_of
    n_src_pv_container_c__box_reg_id --> n_src_pv_container_c__box_reg_find
    n_src_pv_container_c__box_reg_id --> n_src_pv_container_c__boxdef_from_style
    n_src_pv_container_c__box_reg_id --> n_src_pv_container_c__ua_tag_of
    n_src_pv_container_c__pseudo_box_reg --> n_src_pv_container_c__box_reg_find
    n_src_pv_container_c__pseudo_box_reg --> n_src_pv_container_c__boxdef_from_style
    n_src_pv_container_c__pseudo_inline_reg --> n_src_pv_container_c__pseudo_box_reg
    n_src_pv_container_c__pseudo_generates_box --> n_src_pv_container_c__css_has_boxdeco
    n_src_pv_container_c__pv_link_table --> n_src_pv_container_c__node_next
    n_src_pv_container_c__resolves -.-> n_src_page_view_internal_h__is_out_of_flow
    n_src_pv_container_c__is_block_like_style -.-> n_src_page_view_internal_h__is_out_of_flow
    n_src_pv_container_c__generates_box_style -.-> n_src_page_view_internal_h__is_out_of_flow
    n_src_pv_container_c__pv_text_ext_merge -.-> n_src_wamr_glue_c__memcpy
    n_src_pv_container_c__css_hbox_resolve -.-> n_include_css_h__CSS_LEN_IS_INTRINSIC
    n_src_pv_container_c__annotate_flow_run -.-> n_src_page_view_internal_h__link_cont_chain
```

## Functions

<a id="node_next"></a>

### `node_next`

`function` | [src/pv_container.c:15](../../src/pv_container.c#L15)

```c
lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)
```

Iterative pre-order successor of node within the subtree rooted at root.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_dom_node_t *`

*Called by:* [`pv_link_table`](#pv_link_table)

---

<a id="is_block_tag"></a>

### `is_block_tag`

`function` | [src/pv_container.c:25](../../src/pv_container.c#L25)

```c
int is_block_tag(lxb_tag_id_t t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `int`

*Called by:* [`causes_block_break`](#causes_block_break), [`is_block_like`](#is_block_like)

---

<a id="is_block_like"></a>

### `is_block_like`

`function` | [src/pv_container.c:50](../../src/pv_container.c#L50)

```c
int is_block_like(lxb_tag_id_t t, css_display display)
```

An element should be treated as block-like (eligible for box registration, hbox, float) when its CSS display property indicates a block-level box, even if the tag itself is normally inline.

This lets author CSS like a { display: inline-block; width: 22px; } actually create a box for the <a> tag.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `display` | `css_display` |  |  |

**Returns:** `int`

*Calls:* [`is_block_tag`](#is_block_tag)

*Called by:* [`is_block_like_style`](#is_block_like_style)

---

<a id="resolves"></a>

### `resolves`

`function` | [src/pv_container.c:79](../../src/pv_container.c#L79)

```c
* box_tree already resolves (R4/R8) had nothing to place -- every badge/close * button/tooltip w...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `R8` | `R4/` |  |  |

**Returns:** `* box_tree already`

*Calls:* [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow)

---

<a id="is_block_like_style"></a>

### `is_block_like_style`

`function` | [src/pv_container.c:91](../../src/pv_container.c#L91)

```c
int is_block_like_style(lxb_tag_id_t t, const css_style *cs)
```

is_block_like with the out-of-flow coercion applied.

Takes the resolved style because the answer depends on position/float, not just the declared display.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Calls:* [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow), [`is_block_like`](#is_block_like)

---

<a id="generates_box_style"></a>

### `generates_box_style`

`function` | [src/pv_container.c:107](../../src/pv_container.c#L107)

```c
int generates_box_style(lxb_tag_id_t t, const css_style *cs)
```

generates_box with the out-of-flow coercion (see is_block_like_style).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Calls:* [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow)

---

<a id="causes_block_break"></a>

### `causes_block_break`

`function` | [src/pv_container.c:114](../../src/pv_container.c#L114)

```c
int causes_block_break(lxb_tag_id_t t, css_display display)
```

Returns 1 when the element should cause a block break (start a new line). display:inline-block and display:inline do NOT cause a break; they flow inline while still being eligible for box registration.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `display` | `css_display` |  |  |

**Returns:** `int`

*Calls:* [`is_block_tag`](#is_block_tag)

---

<a id="pre_ancestor"></a>

### `pre_ancestor`

`function` | [src/pv_container.c:127](../../src/pv_container.c#L127)

```c
int pre_ancestor(const lxb_dom_node_t *n)
```

True when an ancestor element of `n` (inclusive) is one whose UA style is `white-space: pre` (HTML Rendering 15.3.3: pre, listing, xmp, plaintext).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](#node_tag)

---

<a id="text_node_is_blank"></a>

### `text_node_is_blank`

`function` | [src/pv_container.c:138](../../src/pv_container.c#L138)

```c
int text_node_is_blank(const lxb_dom_node_t *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="ua_tag_of"></a>

### `ua_tag_of`

`function` | [src/pv_container.c:159](../../src/pv_container.c#L159)

```c
bx_ua_tag ua_tag_of(lxb_tag_id_t t)
```

User-agent box identity of a block-level element, from its lexbor tag id.

Only the tags the UA sheet gives a vertical margin need naming; everything else -- div, section, header, article, footer, nav, main, the table family, the form family -- is BX_UA_NONE, which is the correct answer (no UA margin) and the fail-closed one.

The lexbor id is page_view's own vocabulary, so the mapping lives here; the METRICS
behind each code stay in box_style's one table. spec/box_style.md 4d.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `bx_ua_tag`

*Called by:* [`box_reg_id`](#box_reg_id), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="heading_level"></a>

### `heading_level`

`function` | [src/pv_container.c:181](../../src/pv_container.c#L181)

```c
int heading_level(lxb_tag_id_t t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `int`

---

<a id="node_tag"></a>

### `node_tag`

`function` | [src/pv_container.c:214](../../src/pv_container.c#L214)

```c
lxb_tag_id_t node_tag(const lxb_dom_node_t *n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_tag_id_t`

*Called by:* [`in_skipped_subtree`](#in_skipped_subtree), [`pre_ancestor`](#pre_ancestor)

---

<a id="content"></a>

### `content`

`function` | [src/pv_container.c:219](../../src/pv_container.c#L219)

```c
* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `run` | `the script would` |  |  |
| `hidden` | `so the * fallback is` |  |  |

**Returns:** `* a <noscript> ancestor also suppresses`

---

<a id="in_skipped_subtree"></a>

### `in_skipped_subtree`

`function` | [src/pv_container.c:222](../../src/pv_container.c#L222)

```c
int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled)
```

Nonzero if any ancestor up to base is a non-rendered container.

When js_enabled, a <noscript> ancestor also suppresses content (the script would run, so the fallback is hidden); when JS is off, <noscript> content IS rendered (a no-JS browser shows the fallback).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](#node_tag)

---

<a id="font_color_attr"></a>

### `font_color_attr`

`function` | [src/pv_container.c:258](../../src/pv_container.c#L258)

```c
int font_color_attr(lxb_dom_element_t *el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

---

<a id="item_ordinal"></a>

### `item_ordinal`

`function` | [src/pv_container.c:276](../../src/pv_container.c#L276)

```c
int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)
```

Ordinal for a run of container [`cid`](gui.bui_layout.h.md#cid) whose direct-child item is [`item`](src.canvas_text.c.md#item) (NULL = anonymous: every such run is its own item). -1 when the run has no container.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tr` | `pv_item_track *` |  |  |
| `cid` | `int` |  |  |
| `item` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`annotate_flow_run`](#annotate_flow_run)

---

<a id="it"></a>

### `it`

`function` | [src/pv_container.c:299](../../src/pv_container.c#L299)

```c
* it (they inherit in CSS). list_style drives the <li> marker (structural);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` | `they inherit in` |  |  |

**Returns:** `*`

---

<a id="pv_content_hidden"></a>

### `pv_content_hidden`

`function` | [src/pv_container.c:303](../../src/pv_container.c#L303)

```c
int pv_content_hidden(int box_hidden, int run_visibility)
```

CSS 2.1 11.2, pure: see the contract in page_view.h.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `box_hidden` | `int` |  |  |
| `run_visibility` | `int` |  |  |

**Returns:** `int`

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`flow_emit_frag`](gui.bui_text.c.md#flow_emit_frag)

---

<a id="pv_text_ext_reset"></a>

### `pv_text_ext_reset`

`function` | [src/pv_container.c:309](../../src/pv_container.c#L309)

```c
void pv_text_ext_reset(pv_text_ext *e)
```

Initialises every field of *e to its "unset" sentinel.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |

> **Inherited:** Documentation from [`pv_text_ext_reset`](#pv_text_ext_reset) (include/page_view.h:1299).

---

<a id="pv_text_ext_merge"></a>

### `pv_text_ext_merge`

`function` | [src/pv_container.c:341](../../src/pv_container.c#L341)

```c
void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)
```

Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field already set is not overwritten — keeps the nearest, matching inheritance).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |
| `cs` | `css_style *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="css_has_hbox"></a>

### `css_has_hbox`

`function` | [src/pv_container.c:416](../../src/pv_container.c#L416)

```c
int css_has_hbox(const css_style *cs)
```

True if the resolved style declares any HORIZONTAL box property, in either half of the <length-percentage>: `width: 50%` states a width just as much as `width: 400px` does.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="pv_mauto_of"></a>

### `pv_mauto_of`

`function` | [src/pv_container.c:430](../../src/pv_container.c#L430)

```c
int pv_mauto_of(const css_style *cs)
```

The PV_MAUTO_* bits of an element's own horizontal auto margins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`boxdef_from_style`](#boxdef_from_style)

---

<a id="css_hbox_resolve"></a>

### `css_hbox_resolve`

`function` | [src/pv_container.c:441](../../src/pv_container.c#L441)

```c
void css_hbox_resolve(const css_style *cs, pv_box_info *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |
| `out` | `pv_box_info *` |  |  |

*Calls:* [`CSS_LEN_IS_INTRINSIC`](include.css.h.md#css_len_is_intrinsic)

*Called by:* [`boxdef_from_style`](#boxdef_from_style)

---

<a id="pv_control_frame_cleared"></a>

### `pv_control_frame_cleared`

`function` | [src/pv_container.c:520](../../src/pv_container.c#L520)

```c
int pv_control_frame_cleared(const css_style *cs)
```

The author cleared the control's frame on all four sides (pure): Firefox then paints no native field chrome at all.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="ua_field_background"></a>

### `ua_field_background`

`function` | [src/pv_container.c:532](../../src/pv_container.c#L532)

```c
void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)
```

A text field whose author frame replaces the native chrome (frame cleared, a border or a radius: the painter then draws no field of its own) still has the UA's `background-color: Field` unless the author set one (HTML Rendering 15.5.15): Firefox paints jkanime's `border:0;border-radius:25px` search box white, not see-through.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `frame_cleared` | `int` |  |  |
| `ua_color` | `int` |  |  |

---

<a id="css_has_boxdeco"></a>

### `css_has_boxdeco`

`function` | [src/pv_container.c:543](../../src/pv_container.c#L543)

```c
int css_has_boxdeco(const css_style *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_generates_box`](#pseudo_generates_box)

---

<a id="cont_reg_init"></a>

### `cont_reg_init`

`function` | [src/pv_container.c:697](../../src/pv_container.c#L697)

```c
int cont_reg_init(pv_container_reg *reg, size_t cap)
```

Allocates a registry of `cap` slots.

0 on success; on OOM the registry stays empty with cap 0, so every container_id() fails closed to -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="cont_reg_free"></a>

### `cont_reg_free`

`function` | [src/pv_container.c:710](../../src/pv_container.c#L710)

```c
void cont_reg_free(pv_container_reg *reg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |

---

<a id="container_id"></a>

### `container_id`

`function` | [src/pv_container.c:716](../../src/pv_container.c#L716)

```c
int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)
```

Id of node in reg, registering it on first sight. -1 when reg is full.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="annotate_flow_run"></a>

### `annotate_flow_run`

`function` | [src/pv_container.c:805](../../src/pv_container.c#L805)

```c
void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const pv_box_info *box)
```

Stamps the last run with its element's layout annotation: container membership and item slot, flex/grid item properties, float band and author box.

Shared by a text run and by the ::before run that opens the same element's first line (CSS 2.1 12.1): the marker must ride the SAME float/container/box or the painter separates the two -- a floated upvote triangle became a full-width row.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `items` | `pv_item_track *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `box` | `pv_box_info *` |  |  |

*Calls:* [`link_cont_chain`](src.page_view_internal.h.md#link_cont_chain), [`pv_set_block_node`](src.page_view_internal.h.md#pv_set_block_node), [`pv_set_box`](src.page_view_internal.h.md#pv_set_box), [`pv_set_box_maxw`](src.page_view_internal.h.md#pv_set_box_maxw), [`pv_set_box_pct`](src.page_view_internal.h.md#pv_set_box_pct), [`pv_set_cont_box`](src.page_view_internal.h.md#pv_set_cont_box), [`pv_set_cont_item`](src.page_view_internal.h.md#pv_set_cont_item), [`pv_set_container`](src.page_view_internal.h.md#pv_set_container), [`pv_set_flex`](src.page_view_internal.h.md#pv_set_flex), [`pv_set_flex_mauto`](src.page_view_internal.h.md#pv_set_flex_mauto), [`pv_set_float`](src.page_view_internal.h.md#pv_set_float), [`pv_set_float_w`](src.page_view_internal.h.md#pv_set_float_w) and 7 more

*Called by:* [`after_pending_emit`](#after_pending_emit)

---

<a id="after_pending_emit"></a>

### `after_pending_emit`

`function` | [src/pv_container.c:834](../../src/pv_container.c#L834)

```c
pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_after_pending *ap, int node_id, int *pending_break)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `items` | `pv_item_track *` |  |  |
| `ap` | `pv_after_pending *` |  |  |
| `node_id` | `int` |  |  |
| `pending_break` | `int *` |  |  |

**Returns:** `pv_status`

*Calls:* [`pv_append`](src.page_view.c.md#pv_append), [`pv_set_bgcolor`](src.page_view_internal.h.md#pv_set_bgcolor), [`pv_set_block_id`](src.page_view_internal.h.md#pv_set_block_id), [`pv_set_color`](src.page_view_internal.h.md#pv_set_color), [`pv_set_emphasis`](src.page_view_internal.h.md#pv_set_emphasis), [`pv_set_indent`](src.page_view_internal.h.md#pv_set_indent), [`pv_set_node_id`](src.page_view_internal.h.md#pv_set_node_id), [`pv_set_text_ext`](src.page_view_internal.h.md#pv_set_text_ext), [`pv_set_text_style`](src.page_view_internal.h.md#pv_set_text_style), [`annotate_flow_run`](#annotate_flow_run)

---

<a id="trying"></a>

### `trying`

`function` | [src/pv_container.c:862](../../src/pv_container.c#L862)

```c
* a real page passes without trying (slashdot's front page saturates it), and past * it box_reg_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `slashdot's front page saturates` |  |  |

**Returns:** `* a real page passes without`

---

<a id="box_reg_find"></a>

### `box_reg_find`

`function` | [src/pv_container.c:892](../../src/pv_container.c#L892)

```c
int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)
```

The id registered under key, or -1.

An index that lost an entry to OOM is not trusted.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `key` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`pv_ptrmap_get`](src.page_view_internal.h.md#pv_ptrmap_get)

*Called by:* [`box_reg_has`](#box_reg_has), [`box_reg_id`](#box_reg_id), [`pseudo_box_reg`](#pseudo_box_reg)

---

<a id="box_reg_has"></a>

### `box_reg_has`

`function` | [src/pv_container.c:900](../../src/pv_container.c#L900)

```c
int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)
```

Nonzero iff `node` registered a box (which then paints the node's own background).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`box_reg_has`](#box_reg_has) (src/page_view_internal.h:654).

*Calls:* [`box_reg_find`](#box_reg_find)

---

<a id="box_reg_free"></a>

### `box_reg_free`

`function` | [src/pv_container.c:904](../../src/pv_container.c#L904)

```c
void box_reg_free(pv_box_reg *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |

*Calls:* [`pv_ptrmap_free`](src.page_view_internal.h.md#pv_ptrmap_free)

---

<a id="boxdef_from_style"></a>

### `boxdef_from_style`

`function` | [src/pv_container.c:918](../../src/pv_container.c#L918)

```c
void boxdef_from_style(pv_box_def *d, const css_style *cs)
```

Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.

Padding unset -> 0 (geometry default); the rest keep the css module's sentinels (PV_LEN_UNSET width/radius/outline width, -1 colors, 0 the rest).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cs` | `css_style *` |  |  |

*Calls:* [`CSS_LEN_IS_INTRINSIC`](include.css.h.md#css_len_is_intrinsic), [`PV_VALIGN_LEN`](include.page_view.h.md#pv_valign_len), [`cbl_resolve`](src.css_bg_layers.c.md#cbl_resolve), [`css_hbox_resolve`](#css_hbox_resolve), [`pv_mauto_of`](#pv_mauto_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`box_reg_id`](#box_reg_id), [`pseudo_box_reg`](#pseudo_box_reg)

---

<a id="here"></a>

### `here`

`function` | [src/pv_container.c:1033](../../src/pv_container.c#L1033)

```c
* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3 section 5.1) is content height * with indefinite available space, i.e. `auto`: letting
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content` | `the engine sizes boxes by their` |  |  |

**Returns:** `* always 0`

---

<a id="glyphs"></a>

### `glyphs`

`function` | [src/pv_container.c:1095](../../src/pv_container.c#L1095)

```c
* glyphs (the runs carry it as their fill source);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `source` | `the runs carry it as their fill` |  |  |

**Returns:** `*`

---

<a id="box_reg_id"></a>

### `box_reg_id`

`function` | [src/pv_container.c:1167](../../src/pv_container.c#L1167)

```c
int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px)
```

Registers (or finds) the box for `node`. font_px is the element's COMPUTED font-size, needed because the user-agent margins this box may fall back on are expressed in em; <= 0 means the caller could not resolve it and the painter uses the theme's body size instead.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

*Calls:* [`pv_ptrmap_put`](src.page_view_internal.h.md#pv_ptrmap_put), [`box_reg_find`](#box_reg_find), [`boxdef_from_style`](#boxdef_from_style), [`ua_tag_of`](#ua_tag_of)

---

<a id="pseudo_box_reg"></a>

### `pseudo_box_reg`

`function` | [src/pv_container.c:1226](../../src/pv_container.c#L1226)

```c
int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |
| `ps` | `css_style *` |  |  |
| `parent` | `int` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

*Calls:* [`pv_motion_key`](include.page_view.h.md#pv_motion_key), [`is_inline_container_style`](src.page_view_internal.h.md#is_inline_container_style), [`pseudo_is_block`](src.page_view_internal.h.md#pseudo_is_block), [`pseudo_is_oof`](src.page_view_internal.h.md#pseudo_is_oof), [`pv_ptrmap_put`](src.page_view_internal.h.md#pv_ptrmap_put), [`box_reg_find`](#box_reg_find), [`boxdef_from_style`](#boxdef_from_style)

*Called by:* [`pseudo_inline_reg`](#pseudo_inline_reg)

---

<a id="pv_motion_elements"></a>

### `pv_motion_elements`

`function` | [src/pv_container.c:1251](../../src/pv_container.c#L1251)

```c
void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet)
```

The elements whose style was asked for, each with an animation or a transition (spec/motion.md 3).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `ids` | `pv_node_map *` |  |  |
| `sheet` | `css_sheet *` |  |  |

---

<a id="pseudo_inline_reg"></a>

### `pseudo_inline_reg`

`function` | [src/pv_container.c:1260](../../src/pv_container.c#L1260)

```c
int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px)
```

Registers the inline box of a generated TEXT (pseudo_inline_box).

Returns its id or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |
| `ps` | `css_style *` |  |  |
| `parent` | `int` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pseudo_inline_reg`](#pseudo_inline_reg) (src/page_view_internal.h:662).

*Calls:* [`pseudo_box_reg`](#pseudo_box_reg)

---

<a id="pseudo_generates_box"></a>

### `pseudo_generates_box`

`function` | [src/pv_container.c:1271](../../src/pv_container.c#L1271)

```c
int pseudo_generates_box(const css_style *ps)
```

True iff a generated box paints or sizes something of its own: the same gate as any element's box, plus a declared width or a plain background colour (a `content:""` bar or swatch is nothing but that). display:none never does.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Calls:* [`css_has_boxdeco`](#css_has_boxdeco)

---

<a id="pv_link_table"></a>

### `pv_link_table`

`function` | [src/pv_container.c:1322](../../src/pv_container.c#L1322)

```c
void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `boxes` | `pv_box_reg *` |  |  |
| `ids` | `pv_node_map *` |  |  |

*Calls:* [`PV_LINK_POLICY`](include.page_view.h.md#pv_link_policy), [`pv_ptrmap_free`](src.page_view_internal.h.md#pv_ptrmap_free), [`pv_ptrmap_get`](src.page_view_internal.h.md#pv_ptrmap_get), [`pv_ptrmap_put`](src.page_view_internal.h.md#pv_ptrmap_put), [`node_next`](#node_next), [`pv_links_href`](src.pv_links.c.md#pv_links_href)

---

<a id="pv_lift_style"></a>

### `pv_lift_style`

`function` | [src/pv_container.c:1353](../../src/pv_container.c#L1353)

```c
char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)
```

cch_style_fn over a dr_table: the long data: images of a style="" (spec/data_refs.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `void *` |  |  |
| `style` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`pv_lift_style`](#pv_lift_style) (src/page_view_internal.h:884).

---

<a id="pv_keep_data"></a>

### `pv_keep_data`

`function` | [src/pv_container.c:1357](../../src/pv_container.c#L1357)

```c
void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)
```

The view takes from refs what the images of box d name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `refs` | `dr_table *` |  |  |
| `d` | `pv_box_def *` |  |  |

> **Inherited:** Documentation from [`pv_keep_data`](#pv_keep_data) (src/page_view_internal.h:886).

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_container.c:6](../../src/pv_container.c#L6)

```c
#define _POSIX_C_SOURCE
```

---
