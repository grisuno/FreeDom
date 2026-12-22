# `src/render_doc.c`

> Source: [src/render_doc.c:1](../../src/render_doc.c#L1) | language `c` | coverage 43.5% | [API index](../index.md)

## Contents

- **Functions:** [`place`](#place), [`too`](#too), [`rd_build`](#rd_build), [`unset`](#unset), [`rd_free`](#rd_free), [`rd_image_url`](#rd_image_url), [`rd_canvas_find`](#rd_canvas_find), [`rd_link_of`](#rd_link_of), [`rd_count`](#rd_count), [`rd_at`](#rd_at), [`rd_box_count`](#rd_box_count), [`rd_box_at`](#rd_box_at), [`rd_cont_count`](#rd_cont_count), [`rd_cont_at`](#rd_cont_at), [`rd_kind_name`](#rd_kind_name), [`rd_block_heading_level`](#rd_block_heading_level), [`rd_block_tag`](#rd_block_tag), [`rd_input_label`](#rd_input_label), [`rd_input_invisible`](#rd_input_invisible), [`rd_image_label`](#rd_image_label), [`rd_image_fail_label`](#rd_image_fail_label)
- **Macros:** [`UA_BOX`](#ua_box)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_render_doc_c__rd_build(["rd_build"])
    n_src_render_doc_c__rd_free(["rd_free"])
    n_src_render_doc_c__too(["too"])
    n_src_render_policy_c__rdp_image_decision["render_policy.rdp_image_decision"]
    n_include_render_doc_h__rdp_images_warning["render_doc.rdp_images_warning"]
    n_src_pv_canvas_c__pv_canvas_add["pv_canvas.pv_canvas_add"]
    n_src_url_c__url_resolve_page["url.url_resolve_page"]
    n_src_render_doc_c__rd_build --> n_src_render_doc_c__rd_free
    n_src_render_doc_c__too -.-> n_src_render_policy_c__rdp_image_decision
    n_src_render_doc_c__rd_build -.-> n_include_render_doc_h__rdp_images_warning
    n_src_render_doc_c__rd_build -.-> n_src_pv_canvas_c__pv_canvas_add
    n_src_render_doc_c__rd_build -.-> n_src_url_c__url_resolve_page
```

## Functions

<a id="place"></a>

### `place`

`function` | [src/render_doc.c:263](../../src/render_doc.c#L263)

```c
* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never resolved, never touches the network either way);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `never` |  |  |
| `way` | `never touches the network either` |  |  |

**Returns:** `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in`

---

<a id="too"></a>

### `too`

`function` | [src/render_doc.c:311](../../src/render_doc.c#L311)

```c
* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fetched` | `never truncated-and-` |  |  |

**Returns:** `* that would not fit is cleared`

*Calls:* [`rdp_image_decision`](src.render_policy.c.md#rdp_image_decision)

---

<a id="rd_build"></a>

### `rd_build`

`function` | [src/render_doc.c:412](../../src/render_doc.c#L412)

```c
rd_status rd_build(const pv_view *view, rdp_caps caps, const char *top_level_url, rd_doc **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `pv_view *` |  |  |
| `caps` | `rdp_caps` |  |  |
| `top_level_url` | `char *` |  |  |
| `out` | `rd_doc **` |  |  |

**Returns:** `rd_status`

*Calls:* [`rdp_images_warning`](include.render_doc.h.md#rdp_images_warning), [`pv_canvas_add`](src.pv_canvas.c.md#pv_canvas_add), [`rd_free`](#rd_free), [`url_resolve_page`](src.url.c.md#url_resolve_page)

*Called by:* [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`apply_click_result`](gui.bui_nav.c.md#apply_click_result), [`pane_set`](gui.bui_pane.c.md#pane_set)

---

<a id="unset"></a>

### `unset`

`function` | [src/render_doc.c:856](../../src/render_doc.c#L856)

```c
* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not content * with alt text, matching real-browser behaviour. */ gate_box_image_url(caps,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `placeholder` | `no border/box-shadow-style * "broken image"` |  |  |

**Returns:** `* background paints as if`

---

<a id="rd_free"></a>

### `rd_free`

`function` | [src/render_doc.c:896](../../src/render_doc.c#L896)

```c
void rd_free(rd_doc *d)
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

> **Inherited:** Documentation from [`rd_free`](#rd_free) (include/render_doc.h:338).

*Called by:* [`rd_build`](#rd_build)

---

<a id="rd_image_url"></a>

### `rd_image_url`

`function` `const` | [src/render_doc.c:914](../../src/render_doc.c#L914)

```c
const char *rd_image_url(const rd_doc *d, const char *url)
```

What a box image field asks for: itself, or the long data: URL it is a reference to (NULL when the document has none by that name; spec/data_refs.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rd_image_url`](#rd_image_url) (include/render_doc.h:351).

---

<a id="rd_canvas_find"></a>

### `rd_canvas_find`

`function` `const` | [src/render_doc.c:918](../../src/render_doc.c#L918)

```c
const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `pv_canvas *`

---

<a id="rd_link_of"></a>

### `rd_link_of`

`function` `const` | [src/render_doc.c:923](../../src/render_doc.c#L923)

```c
const char *rd_link_of(const rd_doc *d, dom_node_id node)
```

The href of the hyperlink the picture or box of `node` is in, as written, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rd_link_of`](#rd_link_of) (include/render_doc.h:347).

---

<a id="rd_count"></a>

### `rd_count`

`function` | [src/render_doc.c:927](../../src/render_doc.c#L927)

```c
size_t rd_count(const rd_doc *d)
```

Read accessors.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`rd_count`](#rd_count) (include/render_doc.h:341).

---

<a id="rd_at"></a>

### `rd_at`

`function` `const` | [src/render_doc.c:931](../../src/render_doc.c#L931)

```c
const rd_block *rd_at(const rd_doc *d, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `rd_block *`

---

<a id="rd_box_count"></a>

### `rd_box_count`

`function` | [src/render_doc.c:936](../../src/render_doc.c#L936)

```c
size_t rd_box_count(const rd_doc *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

---

<a id="rd_box_at"></a>

### `rd_box_at`

`function` `const` | [src/render_doc.c:940](../../src/render_doc.c#L940)

```c
const pv_box_def *rd_box_at(const rd_doc *d, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_box_def *`

---

<a id="rd_cont_count"></a>

### `rd_cont_count`

`function` | [src/render_doc.c:945](../../src/render_doc.c#L945)

```c
size_t rd_cont_count(const rd_doc *d)
```

Container table accessors. rd_cont_count is the number of containers; rd_cont_at returns conts[i] (i == a run's cont_id) or NULL when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`rd_cont_count`](#rd_cont_count) (include/render_doc.h:358).

---

<a id="rd_cont_at"></a>

### `rd_cont_at`

`function` `const` | [src/render_doc.c:949](../../src/render_doc.c#L949)

```c
const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_cont_def *`

---

<a id="rd_kind_name"></a>

### `rd_kind_name`

`function` `const` | [src/render_doc.c:954](../../src/render_doc.c#L954)

```c
const char *rd_kind_name(rd_kind k)
```

Stable, short English name of a block kind for structured/agent output.

Never NULL; an unknown enum value yields "block".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `rd_kind` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rd_kind_name`](#rd_kind_name) (include/render_doc.h:363).

---

<a id="rd_block_heading_level"></a>

### `rd_block_heading_level`

`function` | [src/render_doc.c:968](../../src/render_doc.c#L968)

```c
int rd_block_heading_level(const rd_block *b)
```

Effective heading level of a block, 0 when it is not heading content.

RD_HEADING yields its heading_level clamped to 1..6; an RD_LINK carrying heading_level >= 1 (an <a> wrapping or inside an <h2>) yields that level clamped, because the link only changes colour and underline -- the UA sheet still gives its text the heading's size and margins. Anything else, or NULL, yields 0. Pure and total.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rd_block_heading_level`](#rd_block_heading_level) (include/render_doc.h:378).

---

<a id="rd_block_tag"></a>

### `rd_block_tag`

`function` `const` | [src/render_doc.c:979](../../src/render_doc.c#L979)

```c
const char *rd_block_tag(const rd_block *b)
```

Canonical HTML tag name for a block, so the presentation layer can look up its user-agent box (box_style) without re-deriving the kind->tag mapping at the call site.

RD_HEADING -> "h1".."h6" (heading_level clamped to 1..6), RD_PARAGRAPH -> "p", RD_LINK -> "a", RD_IMAGE -> "img", RD_INPUT -> "textarea"/"button"/"input" by input_type. RD_NOTICE (a user-agent banner, not an HTML element) and a NULL block yield NULL. The returned string is a static literal (not owned).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rd_block_tag`](#rd_block_tag) (include/render_doc.h:371).

---

<a id="rd_input_label"></a>

### `rd_input_label`

`function` `const` | [src/render_doc.c:1009](../../src/render_doc.c#L1009)

```c
const char *rd_input_label(int input_type)
```

Stable, short English name of a form control type (a pv_input_type value), e.g.

"text" / "password" / "submit". Never NULL; an unknown value yields "field".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rd_input_label`](#rd_input_label) (include/render_doc.h:392).

---

<a id="rd_input_invisible"></a>

### `rd_input_invisible`

`function` | [src/render_doc.c:1029](../../src/render_doc.c#L1029)

```c
int rd_input_invisible(int input_type)
```

Nonzero iff a control of this type has no face of its own and is therefore never laid out or painted: a hidden field, or the submit proxy of a <button> whose face is its own content box.

Its data still takes part in form submission.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rd_input_invisible`](#rd_input_invisible) (include/render_doc.h:397).

---

<a id="rd_image_label"></a>

### `rd_image_label`

`function` `const` | [src/render_doc.c:1033](../../src/render_doc.c#L1033)

```c
const char *rd_image_label(rdp_img_decision d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rdp_img_decision` |  |  |

**Returns:** `char *`

---

<a id="rd_image_fail_label"></a>

### `rd_image_fail_label`

`function` `const` | [src/render_doc.c:1044](../../src/render_doc.c#L1044)

```c
const char *rd_image_fail_label(img_fail_reason reason)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reason` | `img_fail_reason` |  |  |

**Returns:** `char *`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

## Macros

<a id="ua_box"></a>

### `UA_BOX`

`macro` | [src/render_doc.c:377](../../src/render_doc.c#L377)

```c
#define UA_BOX(id)
```

---
