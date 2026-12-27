# `include/render_doc.h`

> Source: [include/render_doc.h:1](../../include/render_doc.h#L1) | language `h` | coverage 48.6% | [API index](../index.md)

## Contents

- **Structs:** [`rd_block`](#rd_block), [`rd_doc`](#rd_doc)
- **Enums:** [`img_fail_reason`](#img_fail_reason), [`rd_kind`](#rd_kind), [`rd_status`](#rd_status)
- **Type Aliases:** [`kind`](#kind)
- **Functions:** [`list`](#list), [`RD_IMAGE`](#rd_image), [`form`](#form), [`rdp_images_warning`](#rdp_images_warning), [`rd_free`](#rd_free), [`rd_count`](#rd_count), [`rd_at`](#rd_at), [`rd_link_of`](#rd_link_of), [`rd_link_blank`](#rd_link_blank), [`rd_image_rpolicy`](#rd_image_rpolicy), [`rd_link_rpolicy`](#rd_link_rpolicy), [`rd_image_url`](#rd_image_url), [`rd_canvas_find`](#rd_canvas_find), [`rd_box_count`](#rd_box_count), [`rd_box_at`](#rd_box_at), [`rd_motion`](#rd_motion), [`rd_motion_show`](#rd_motion_show), [`rd_cont_count`](#rd_cont_count), [`rd_cont_at`](#rd_cont_at), [`rd_kind_name`](#rd_kind_name), [`rd_block_tag`](#rd_block_tag), [`rd_block_heading_level`](#rd_block_heading_level), [`decision`](#decision), [`IMG_FAIL_OK`](#img_fail_ok), [`rd_input_label`](#rd_input_label), [`rd_input_invisible`](#rd_input_invisible)
- **Macros:** [`RD_UA_CONTROL_FONT`](#rd_ua_control_font), [`RD_UA_CONTROL_INK`](#rd_ua_control_ink)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class img_fail_reason
    <<enum>> img_fail_reason
    class rd_kind
    <<enum>> rd_kind
    class kind
    <<type_alias>> kind
    class rd_block
    <<struct>> rd_block
    rd_block : default()
    rd_block : to()
    class rd_doc
    <<struct>> rd_doc
    class rd_status
    <<enum>> rd_status
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_render_doc_h__RD_UA_CONTROL_INK(["RD_UA_CONTROL_INK"])
    n_include_page_view_h__pv_box_def_CSS_LEN_UNSET["page_view.pv_box_def.CSS_LEN_UNSET"]
    n_include_page_view_h__pv_run_bx_display["page_view.pv_run.bx_display"]
    n_include_render_policy_h__size["render_policy.size"]
    n_src_tab_child_ev_c__depth["tab_child_ev.depth"]
    n_include_render_doc_h__RD_UA_CONTROL_INK -.-> n_include_page_view_h__pv_box_def_CSS_LEN_UNSET
    n_include_render_doc_h__RD_UA_CONTROL_INK -.-> n_include_page_view_h__pv_run_bx_display
    n_include_render_doc_h__RD_UA_CONTROL_INK -.-> n_include_render_policy_h__size
    n_include_render_doc_h__RD_UA_CONTROL_INK -.-> n_src_tab_child_ev_c__depth
```

## Structs

<a id="rd_block"></a>

### `rd_block`

`struct` | [include/render_doc.h:69](../../include/render_doc.h#L69)

```c
typedef struct rd_block
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`default`](#rd_block-default) | method |  |
| [`to`](#rd_block-to) | method |  |

<a id="rd_block-default"></a>

#### `rd_block.default`

`method` | [include/render_doc.h:165](../../include/render_doc.h#L165)

```c
* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer can lay it out with box_tree/flex_layout. * cont_id groups blocks of one container (-1
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `structure` | `layout is` |  |  |
| `styling` | `not author` |  |  |
| `network` | `and leaks nothing to the *` |  |  |

**Returns:** `*`

<a id="rd_block-to"></a>

#### `rd_block.to`

`method` | [include/render_doc.h:271](../../include/render_doc.h#L271)

```c
* belongs to (-1 = none);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `none` |  |

**Returns:** `* belongs`

---

<a id="rd_doc"></a>

### `rd_doc`

`struct` | [include/render_doc.h:285](../../include/render_doc.h#L285)

```c
typedef struct rd_doc
```

---

## Enums

<a id="img_fail_reason"></a>

### `img_fail_reason`

`enum` | [include/render_doc.h:35](../../include/render_doc.h#L35)

```c
typedef enum img_fail_reason
```

Reason an ALLOWed image could not be loaded (post-decision failure).

Zero means no failure (loaded OK or not yet attempted). Fetched images that fail network/TLS get IMG_FAIL_FETCH; those that the worker cannot decode get IMG_FAIL_DECODE; local file reads that fail get IMG_FAIL_LOCAL_READ. Stored per block so the painter can give a diagnostic (e.g. "image (TLS/network error)") instead of a generic placeholder.

---

<a id="rd_kind"></a>

### `rd_kind`

`enum` | [include/render_doc.h:43](../../include/render_doc.h#L43)

```c
typedef enum rd_kind
```

---

<a id="rd_status"></a>

### `rd_status`

`enum` | [include/render_doc.h:326](../../include/render_doc.h#L326)

```c
typedef enum rd_status
```

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/render_doc.h:68](../../include/render_doc.h#L68)

```c
typedef struct rd_block { rd_kind kind;
```

One paint-ready block in document order. text is owned, NUL-terminated and valid UTF-8. href is owned and NUL-terminated for RD_LINK (link target), RD_IMAGE (image src) and RD_INPUT (the owning form's action); NULL otherwise. img_decision is meaningful only for RD_IMAGE.

The input_* fields are meaningful only for RD_INPUT: input_type is a pv_input_type; name/value are owned (NULL when absent) and carry the submitted bytes verbatim; form_id groups controls of one * form (-1 = none); form_method is a pv_form_method. /* A control's own font without author CSS: 13.3333px, in CSS_FONT_ONE units of 16px. define RD_UA_CONTROL_FONT 8333 define RD_UA_CONTROL_INK  0x000001

---

## Functions

<a id="list"></a>

### `list`

`function` | [include/render_doc.h:19](../../include/render_doc.h#L19)

```c
* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides WHAT to show and HOW to label it (a semantic * style plus, for images, the render_p
```

**Returns:** `* inert display`

---

<a id="rd_image"></a>

### `RD_IMAGE`

`function` | [include/render_doc.h:60](../../include/render_doc.h#L60)

```c
* RD_IMAGE (image src) and RD_INPUT (the owning form's action);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `image` |  |  |

**Returns:** `*`

---

<a id="form"></a>

### `form`

`function` | [include/render_doc.h:64](../../include/render_doc.h#L64)

```c
* form (-1 = none);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `none` |  |

**Returns:** `*`

---

<a id="rdp_images_warning"></a>

### `rdp_images_warning`

`function` | [include/render_doc.h:335](../../include/render_doc.h#L335)

```c
* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose img_decision is computed with * rdp_image_decision(caps, top_level_url, src, img_w, img_h)
```

Fixed warning shown when the user enables images.

Never NULL or empty.

**Returns:** `*`

> **Inherited:** Documentation from [`rdp_images_warning`](#rdp_images_warning) (include/render_policy.h:69).

*Called by:* [`rd_build`](src.render_doc.c.md#rd_build)

---

<a id="rd_free"></a>

### `rd_free`

`function` | [include/render_doc.h:345](../../include/render_doc.h#L345)

```c
void rd_free(rd_doc *d);
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_view_wire.c.md#llvmfuzzertestoneinput)

---

<a id="rd_count"></a>

### `rd_count`

`function` | [include/render_doc.h:348](../../include/render_doc.h#L348)

```c
size_t rd_count(const rd_doc *d);
```

Read accessors.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

---

<a id="rd_at"></a>

### `rd_at`

`function` `const` | [include/render_doc.h:349](../../include/render_doc.h#L349)

```c
const rd_block *rd_at(const rd_doc *d, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `rd_block *`

---

<a id="rd_link_of"></a>

### `rd_link_of`

`function` `const` | [include/render_doc.h:354](../../include/render_doc.h#L354)

```c
const char *rd_link_of(const rd_doc *d, dom_node_id node);
```

The href of the hyperlink the picture or box of `node` is in, as written, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `char *`

---

<a id="rd_link_blank"></a>

### `rd_link_blank`

`function` | [include/render_doc.h:356](../../include/render_doc.h#L356)

```c
int rd_link_blank(const rd_doc *d, const char *href);
```

1 when a link written with that href asks for a new window (<a target=_blank>).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="rd_image_rpolicy"></a>

### `rd_image_rpolicy`

`function` | [include/render_doc.h:358](../../include/render_doc.h#L358)

```c
int rd_image_rpolicy(const rd_doc *d, const char *url);
```

The Referrer Policy (rqm_rpolicy) of its own a link or an image of that address has, 0 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

---

<a id="rd_link_rpolicy"></a>

### `rd_link_rpolicy`

`function` | [include/render_doc.h:359](../../include/render_doc.h#L359)

```c
int rd_link_rpolicy(const rd_doc *d, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="rd_image_url"></a>

### `rd_image_url`

`function` `const` | [include/render_doc.h:363](../../include/render_doc.h#L363)

```c
const char *rd_image_url(const rd_doc *d, const char *url);
```

What a box image field asks for: itself, or the long data: URL it is a reference to (NULL when the document has none by that name; spec/data_refs.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

---

<a id="rd_canvas_find"></a>

### `rd_canvas_find`

`function` `const` | [include/render_doc.h:364](../../include/render_doc.h#L364)

```c
const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `pv_canvas *`

---

<a id="rd_box_count"></a>

### `rd_box_count`

`function` | [include/render_doc.h:365](../../include/render_doc.h#L365)

```c
size_t rd_box_count(const rd_doc *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

---

<a id="rd_box_at"></a>

### `rd_box_at`

`function` `const` | [include/render_doc.h:366](../../include/render_doc.h#L366)

```c
const pv_box_def *rd_box_at(const rd_doc *d, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_box_def *`

---

<a id="rd_motion"></a>

### `rd_motion`

`function` `const` | [include/render_doc.h:368](../../include/render_doc.h#L368)

```c
const cmo_table *rd_motion(const rd_doc *d);
```

What moves in d, or NULL; borrowed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `cmo_table *`

---

<a id="rd_motion_show"></a>

### `rd_motion_show`

`function` | [include/render_doc.h:371](../../include/render_doc.h#L371)

```c
void rd_motion_show(rd_doc *d, const mo_state *s);
```

Points each box of d at what s shows of it now (mo_get).

Again after every mo_frame or mo_update: the boxes borrow from s. s NULL = nothing moves.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |
| `s` | `mo_state *` |  |  |

---

<a id="rd_cont_count"></a>

### `rd_cont_count`

`function` | [include/render_doc.h:375](../../include/render_doc.h#L375)

```c
size_t rd_cont_count(const rd_doc *d);
```

Container table accessors. rd_cont_count is the number of containers; rd_cont_at returns conts[i] (i == a run's cont_id) or NULL when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rd_doc *` |  |  |

**Returns:** `size_t`

---

<a id="rd_cont_at"></a>

### `rd_cont_at`

`function` `const` | [include/render_doc.h:376](../../include/render_doc.h#L376)

```c
const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);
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

`function` `const` | [include/render_doc.h:380](../../include/render_doc.h#L380)

```c
const char *rd_kind_name(rd_kind k);
```

Stable, short English name of a block kind for structured/agent output.

Never NULL; an unknown enum value yields "block".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `rd_kind` |  |  |

**Returns:** `char *`

---

<a id="rd_block_tag"></a>

### `rd_block_tag`

`function` `const` | [include/render_doc.h:388](../../include/render_doc.h#L388)

```c
const char *rd_block_tag(const rd_block *b);
```

Canonical HTML tag name for a block, so the presentation layer can look up its user-agent box (box_style) without re-deriving the kind->tag mapping at the call site.

RD_HEADING -> "h1".."h6" (heading_level clamped to 1..6), RD_PARAGRAPH -> "p", RD_LINK -> "a", RD_IMAGE -> "img", RD_INPUT -> "textarea"/"button"/"input" by input_type. RD_NOTICE (a user-agent banner, not an HTML element) and a NULL block yield NULL. The returned string is a static literal (not owned).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `char *`

---

<a id="rd_block_heading_level"></a>

### `rd_block_heading_level`

`function` | [include/render_doc.h:395](../../include/render_doc.h#L395)

```c
int rd_block_heading_level(const rd_block *b);
```

Effective heading level of a block, 0 when it is not heading content.

RD_HEADING yields its heading_level clamped to 1..6; an RD_LINK carrying heading_level >= 1 (an <a> wrapping or inside an <h2>) yields that level clamped, because the link only changes colour and underline -- the UA sheet still gives its text the heading's size and margins. Anything else, or NULL, yields 0. Pure and total.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `int`

---

<a id="decision"></a>

### `decision`

`function` | [include/render_doc.h:398](../../include/render_doc.h#L398)

```c
* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char *rd_image_label(rdp_img_decision d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pixel` | `e.g. "image (allowed)" / "image blocked: tracking "` |  |  |

**Returns:** `*`

---

<a id="img_fail_ok"></a>

### `IMG_FAIL_OK`

`function` | [include/render_doc.h:404](../../include/render_doc.h#L404)

```c
* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `failure` | `not a` |  |  |

**Returns:** `*`

---

<a id="rd_input_label"></a>

### `rd_input_label`

`function` `const` | [include/render_doc.h:409](../../include/render_doc.h#L409)

```c
const char *rd_input_label(int input_type);
```

Stable, short English name of a form control type (a pv_input_type value), e.g.

"text" / "password" / "submit". Never NULL; an unknown value yields "field".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `char *`

---

<a id="rd_input_invisible"></a>

### `rd_input_invisible`

`function` | [include/render_doc.h:414](../../include/render_doc.h#L414)

```c
int rd_input_invisible(int input_type);
```

Nonzero iff a control of this type has no face of its own and is therefore never laid out or painted: a hidden field, or the submit proxy of a <button> whose face is its own content box.

Its data still takes part in form submission.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `int`

---

## Macros

<a id="rd_ua_control_font"></a>

### `RD_UA_CONTROL_FONT`

`macro` | [include/render_doc.h:66](../../include/render_doc.h#L66)

```c
#define RD_UA_CONTROL_FONT
```

A control's own font without author CSS: 13.3333px, in CSS_FONT_ONE units of 16px.

---

<a id="rd_ua_control_ink"></a>

### `RD_UA_CONTROL_INK`

`macro` | [include/render_doc.h:67](../../include/render_doc.h#L67)

```c
#define RD_UA_CONTROL_INK
```

*Calls:* [`pv_box_def.CSS_LEN_UNSET`](include.page_view.h.md#pv_box_def-css_len_unset), [`pv_run.bx_display`](include.page_view.h.md#pv_run-bx_display), [`size`](include.render_policy.h.md#size), [`depth`](src.tab_child_ev.c.md#depth)

---
