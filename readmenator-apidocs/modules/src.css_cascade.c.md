# `src/css_cascade.c`

> Source: [src/css_cascade.c:1](../../src/css_cascade.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Functions:** [`css_resolve_anim_keyframes`](#css_resolve_anim_keyframes), [`css_resolve_el`](#css_resolve_el), [`css_resolve_el_ex`](#css_resolve_el_ex), [`css_resolve_pseudo`](#css_resolve_pseudo), [`css_resolve`](#css_resolve), [`NULL`](#null), [`css_font_face_count`](#css_font_face_count), [`css_font_face_at`](#css_font_face_at), [`css_parse_inline`](#css_parse_inline), [`css_sheet_uses_containers`](#css_sheet_uses_containers), [`css_sheet_uses_counters`](#css_sheet_uses_counters), [`css_sheet_state_hit`](#css_sheet_state_hit), [`css_custom_value`](#css_custom_value)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_cascade_c__css_resolve_el(["css_resolve_el"])
    n_src_css_cascade_c__css_resolve_el_ex(["css_resolve_el_ex"])
    n_src_css_cascade_c__css_resolve(["css_resolve"])
    n_src_css_cascade_c__NULL(["NULL"])
    n_src_css_cascade_c__css_resolve_anim_keyframes(["css_resolve_anim_keyframes"])
    n_src_css_cascade_c__css_parse_inline(["css_parse_inline"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_cascade_c__css_custom_value(["css_custom_value"])
    n_src_css_vars_c__cvr_resolve["css_vars.cvr_resolve"]
    n_src_css_cascade_c__css_resolve_el --> n_src_css_cascade_c__css_resolve_el_ex
    n_src_css_cascade_c__css_resolve --> n_src_css_cascade_c__css_resolve_el
    n_src_css_cascade_c__NULL --> n_src_css_cascade_c__css_resolve_anim_keyframes
    n_src_css_cascade_c__css_parse_inline --> n_src_css_cascade_c__css_resolve
    n_src_css_cascade_c__NULL -.-> n_src_wamr_glue_c__memcpy
    n_src_css_cascade_c__css_custom_value -.-> n_src_css_vars_c__cvr_resolve
```

## Functions

<a id="css_resolve_anim_keyframes"></a>

### `css_resolve_anim_keyframes`

`function` | [src/css_cascade.c:14](../../src/css_cascade.c#L14)

```c
void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);
```

Resolve @keyframes: scans sheet->keyframes[] for a name matching s->anim_name (first-char match).

If found, copies the stops into s->anim_kf_* fields and updates s->anim_name with the full name. NULL-safe on both parameters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_style *` |  |  |
| `sheet` | `css_sheet *` |  |  |

> **Inherited:** Documentation from [`css_resolve_anim_keyframes`](#css_resolve_anim_keyframes) (include/css.h:1406).

*Called by:* [`NULL`](#null)

---

<a id="css_resolve_el"></a>

### `css_resolve_el`

`function` | [src/css_cascade.c:237](../../src/css_cascade.c#L237)

```c
css_style css_resolve_el(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t inline_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `el` | `css_element *` |  |  |
| `inline_style` | `char *` |  |  |
| `inline_len` | `size_t` |  |  |

**Returns:** `css_style`

*Calls:* [`css_resolve_el_ex`](#css_resolve_el_ex)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput), [`css_resolve`](#css_resolve)

---

<a id="css_resolve_el_ex"></a>

### `css_resolve_el_ex`

`function` | [src/css_cascade.c:242](../../src/css_cascade.c#L242)

```c
css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t inline_len, cvr_table *own_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `el` | `css_element *` |  |  |
| `inline_style` | `char *` |  |  |
| `inline_len` | `size_t` |  |  |
| `own_out` | `cvr_table *` |  |  |

**Returns:** `css_style`

*Called by:* [`css_resolve_el`](#css_resolve_el), [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path)

---

<a id="css_resolve_pseudo"></a>

### `css_resolve_pseudo`

`function` | [src/css_cascade.c:258](../../src/css_cascade.c#L258)

```c
css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `el` | `css_element *` |  |  |
| `which` | `int` |  |  |

**Returns:** `css_style`

*Called by:* [`cch_pseudo_style`](src.css_chain.c.md#cch_pseudo_style)

---

<a id="css_resolve"></a>

### `css_resolve`

`function` | [src/css_cascade.c:580](../../src/css_cascade.c#L580)

```c
css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id, const char *const *classes, size_t nclasses, const char *inline_style, size_t inline_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `tag` | `char *` |  |  |
| `id` | `char *` |  |  |
| `classes` | `char *const *` |  |  |
| `nclasses` | `size_t` |  |  |
| `inline_style` | `char *` |  |  |
| `inline_len` | `size_t` |  |  |

**Returns:** `css_style`

*Calls:* [`css_resolve_el`](#css_resolve_el)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput), [`css_parse_inline`](#css_parse_inline)

---

<a id="null"></a>

### `NULL`

`function` | [src/css_cascade.c:604](../../src/css_cascade.c#L604)

```c
* Sheet can be NULL (inline style, no @keyframes). */ void css_resolve_anim_keyframes(css_style *...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `inline` |  |  |
| `keyframes` | `no @` |  |  |

**Returns:** `* Sheet can be`

*Calls:* [`css_resolve_anim_keyframes`](#css_resolve_anim_keyframes), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="css_font_face_count"></a>

### `css_font_face_count`

`function` | [src/css_cascade.c:636](../../src/css_cascade.c#L636)

```c
size_t css_font_face_count(const css_sheet *sheet)
```

Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th declaration's family and src URL into the caller's buffers (both sized CSS_TOK_MAX / CSS_URL_MAX).

Returns 0 on success, -1 if i is out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`css_font_face_count`](#css_font_face_count) (include/css.h:1397).

---

<a id="css_font_face_at"></a>

### `css_font_face_at`

`function` | [src/css_cascade.c:640](../../src/css_cascade.c#L640)

```c
int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `i` | `size_t` |  |  |
| `family` | `char *` |  |  |
| `fam_cap` | `size_t` |  |  |
| `src_url` | `char *` |  |  |
| `url_cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="css_parse_inline"></a>

### `css_parse_inline`

`function` | [src/css_cascade.c:650](../../src/css_cascade.c#L650)

```c
css_style css_parse_inline(const char *style, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `css_style`

*Calls:* [`css_resolve`](#css_resolve)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput), [`pv_ua_control_def`](src.pv_style.c.md#pv_ua_control_def)

---

<a id="css_sheet_uses_containers"></a>

### `css_sheet_uses_containers`

`function` | [src/css_cascade.c:654](../../src/css_cascade.c#L654)

```c
int css_sheet_uses_containers(const css_sheet *sheet)
```

1 when the sheet holds any rule gated by an @container condition: only then does the engine need to track query containers and their widths.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_sheet_uses_containers`](#css_sheet_uses_containers) (include/css.h:1163).

---

<a id="css_sheet_uses_counters"></a>

### `css_sheet_uses_counters`

`function` | [src/css_cascade.c:662](../../src/css_cascade.c#L662)

```c
int css_sheet_uses_counters(const css_sheet *sheet)
```

1 when any rule of the sheet declares counter-reset / counter-increment. page_view runs its document-order counter pass only then (it costs a second tree walk).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_sheet_uses_counters`](#css_sheet_uses_counters) (include/css.h:1156).

---

<a id="css_sheet_state_hit"></a>

### `css_sheet_state_hit`

`function` | [src/css_cascade.c:672](../../src/css_cascade.c#L672)

```c
int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)
```

True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and its type, id and classes are el's.

Conservative: attributes and structure are not looked at. NULL sheet: 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `bits` | `unsigned` |  |  |
| `el` | `css_element *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_sheet_state_hit`](#css_sheet_state_hit) (include/css.h:1411).

---

<a id="css_custom_value"></a>

### `css_custom_value`

`function` | [src/css_cascade.c:678](../../src/css_cascade.c#L678)

```c
int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, size_t cap)
```

The computed value of custom property `name` where `vars` is in scope: 1 and the text, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `vars` | `cvr_chain *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_custom_value`](#css_custom_value) (include/css.h:1344).

*Calls:* [`cvr_resolve`](src.css_vars.c.md#cvr_resolve)

---
