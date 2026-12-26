# `src/svg_render.c`

> Source: [src/svg_render.c:1](../../src/svg_render.c#L1) | language `c` | coverage 31.8% | [API index](../index.md)

svg_render — inline <svg> markup -> a bounded list of geometric shapes.

## Contents

- **Structs:** [`sv_attr`](#sv_attr), [`sv_span`](#sv_span), [`sv_ctx`](#sv_ctx), [`sv_rule`](#sv_rule), [`sv_sheet`](#sv_sheet), [`sv_id`](#sv_id), [`sv_parser`](#sv_parser), [`sv_tag`](#sv_tag)
- **Type Aliases:** [`stroke`](#stroke), [`r`](#r)
- **Functions:** [`id`](#id), [`point`](#point), [`sv_fit`](#sv_fit), [`sv_parse`](#sv_parse), [`sv_parse_ex`](#sv_parse_ex), [`sv_parse_box`](#sv_parse_box), [`sv_walk`](#sv_walk), [`stack`](#stack), [`sv_walk`](#sv_walk)
- **Macros:** [`SV_MAX_ATTRS`](#sv_max_attrs), [`SV_MAX_RULES`](#sv_max_rules)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sv_attr
    <<struct>> sv_attr
    class sv_span
    <<struct>> sv_span
    class stroke
    <<type_alias>> stroke
    class sv_ctx
    <<struct>> sv_ctx
    class sv_rule
    <<struct>> sv_rule
    class r
    <<type_alias>> r
    class sv_sheet
    <<struct>> sv_sheet
    class sv_id
    <<struct>> sv_id
    class sv_parser
    <<struct>> sv_parser
    class sv_tag
    <<struct>> sv_tag
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_svg_render_c__sv_walk_1683(["sv_walk"])
    n_src_svg_render_c__sv_walk(["sv_walk"])
    n_src_svg_render_c__sv_walk_1683 --> n_src_svg_render_c__sv_walk
```

## Structs

<a id="sv_attr"></a>

### `sv_attr`

`struct` | [src/svg_render.c:96](../../src/svg_render.c#L96)

```c
typedef struct sv_attr
```

One attribute of the tag currently being scanned.

---

<a id="sv_span"></a>

### `sv_span`

`struct` `const` | [src/svg_render.c:176](../../src/svg_render.c#L176)

```c
typedef struct sv_span { const char *s; size_t n; } sv_span;
```

---

<a id="sv_ctx"></a>

### `sv_ctx`

`struct` | [src/svg_render.c:202](../../src/svg_render.c#L202)

```c
typedef struct sv_ctx
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="sv_rule"></a>

### `sv_rule`

`struct` | [src/svg_render.c:426](../../src/svg_render.c#L426)

```c
typedef struct sv_rule
```

---

<a id="sv_sheet"></a>

### `sv_sheet`

`struct` | [src/svg_render.c:434](../../src/svg_render.c#L434)

```c
typedef struct sv_sheet
```

---

<a id="sv_id"></a>

### `sv_id`

`struct` `const` | [src/svg_render.c:615](../../src/svg_render.c#L615)

```c
typedef struct sv_id { const char *s; size_t n, at; } sv_id;
```

---

<a id="sv_parser"></a>

### `sv_parser`

`struct` | [src/svg_render.c:619](../../src/svg_render.c#L619)

```c
typedef struct sv_parser
```

One parse: the markup, its [`id`](#id) index (built on the first reference) and the work budget.

A chain of <use> multiplies the elements visited, so visits are counted and not just nesting.

---

<a id="sv_tag"></a>

### `sv_tag`

`struct` | [src/svg_render.c:1175](../../src/svg_render.c#L1175)

```c
typedef struct sv_tag
```

One open tag: its name, its attributes and where its content starts.

---

## Type Aliases

<a id="stroke"></a>

### `stroke`

`type_alias` | [src/svg_render.c:202](../../src/svg_render.c#L202)

```c
typedef struct sv_ctx { int fill, stroke;
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="r"></a>

### `r`

`type_alias` | [src/svg_render.c:433](../../src/svg_render.c#L433)

```c
typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];
```

---

## Functions

<a id="id"></a>

### `id`

`function` | [src/svg_render.c:420](../../src/svg_render.c#L420)

```c
* one optional class and one optional id (comma lists split);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `split` | `comma lists` |  |  |

**Returns:** `* one optional and one optional`

---

<a id="point"></a>

### `point`

`function` | [src/svg_render.c:892](../../src/svg_render.c#L892)

```c
* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `SVG` |  |  |  |

**Returns:** `* current`

*Called by:* [`DOMPointReadOnly.fromPoint`](src.shims.dom_more.js.md#dompointreadonly-frompoint)

---

<a id="sv_fit"></a>

### `sv_fit`

`function` | [src/svg_render.c:1077](../../src/svg_render.c#L1077)

```c
void sv_fit(const sv_image *img, double dw, double dh, double *scale_x, double *scale_y, double *off_x, double *off_y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `sv_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |
| `scale_x` | `double *` |  |  |
| `scale_y` | `double *` |  |  |
| `off_x` | `double *` |  |  |
| `off_y` | `double *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput), [`svp_draw_images`](src.svg_paint.c.md#svp_draw_images)

---

<a id="sv_parse"></a>

### `sv_parse`

`function` | [src/svg_render.c:1131](../../src/svg_render.c#L1131)

```c
sv_status sv_parse(const char *markup, size_t len, sv_image *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `sv_image *` |  |  |

**Returns:** `sv_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput), [`svg_embedded`](gui.bui_replaced.c.md#svg_embedded), [`sr_rasterize`](src.svg_raster.c.md#sr_rasterize)

---

<a id="sv_parse_ex"></a>

### `sv_parse_ex`

`function` | [src/svg_render.c:1135](../../src/svg_render.c#L1135)

```c
sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `sv_image *` |  |  |
| `root_fill` | `int` |  |  |

**Returns:** `sv_status`

---

<a id="sv_parse_box"></a>

### `sv_parse_box`

`function` | [src/svg_render.c:1139](../../src/svg_render.c#L1139)

```c
sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill, double box_w, double box_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `sv_image *` |  |  |
| `root_fill` | `int` |  |  |
| `box_w` | `double` |  |  |
| `box_h` | `double` |  |  |

**Returns:** `sv_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput)

---

<a id="sv_walk"></a>

### `sv_walk`

`function` | [src/svg_render.c:1424](../../src/svg_render.c#L1424)

```c
sv_walk(P, at, SV_WALK_ONE, (sv_span)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sv_span` |  |  |  |

*Called by:* [`sv_walk`](#sv_walk)

---

<a id="stack"></a>

### `stack`

`function` | [src/svg_render.c:1447](../../src/svg_render.c#L1447)

```c
* be able to drive the C stack (spec 2, SV_MAX_DEPTH);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `spec` |  |  |  |

**Returns:** `* be able to drive the C`

---

<a id="sv_walk"></a>

### `sv_walk`

`function` | [src/svg_render.c:1683](../../src/svg_render.c#L1683)

```c
sv_walk(&P, 0, SV_WALK_ALL, (sv_span)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `P` |  |  |  |
| `0` |  |  |  |
| `sv_span` |  |  |  |

*Calls:* [`sv_walk`](#sv_walk)

---

## Macros

<a id="sv_max_attrs"></a>

### `SV_MAX_ATTRS`

`macro` | [src/svg_render.c:101](../../src/svg_render.c#L101)

```c
#define SV_MAX_ATTRS
```

---

<a id="sv_max_rules"></a>

### `SV_MAX_RULES`

`macro` | [src/svg_render.c:424](../../src/svg_render.c#L424)

```c
#define SV_MAX_RULES
```

--- the SVG's own <style> (spec/svg_render.md section 4b) ------------------
Bounded, allocation-free: rules with one compound selector of an optional type,
one optional class and one optional id (comma lists split); anything with a
combinator, pseudo-class or attribute test is skipped, as is every at-rule. A
rule's declarations go through sv_apply_prop, exactly like style="": the sheet
adds no capability (no url() can fetch here, the same paint grammar applies).

---
