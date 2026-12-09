# `src/svg_render.c`

> Source: [src/svg_render.c:1](../../src/svg_render.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

svg_render — inline <svg> markup -> a bounded list of geometric shapes.

## Contents

- **Structs:** [`sv_attr`](#sv_attr), [`sv_ctx`](#sv_ctx), [`sv_rule`](#sv_rule), [`sv_sheet`](#sv_sheet)
- **Type Aliases:** [`stroke`](#stroke), [`r`](#r)
- **Functions:** [`id`](#id), [`point`](#point), [`sv_fit`](#sv_fit), [`sv_parse`](#sv_parse), [`sv_parse_ex`](#sv_parse_ex)
- **Macros:** [`SV_MAX_ATTRS`](#sv_max_attrs), [`SV_MAX_RULES`](#sv_max_rules)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sv_attr
    <<struct>> sv_attr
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
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_svg_render_c__sv_parse(["sv_parse"])
    n_src_svg_render_c__sv_parse_ex(["sv_parse_ex"])
    n_src_svg_render_c__sv_parse --> n_src_svg_render_c__sv_parse_ex
```

## Structs

<a id="sv_attr"></a>

### `sv_attr`

`struct` | [src/svg_render.c:93](../../src/svg_render.c#L93)

```c
typedef struct sv_attr
```

One attribute of the tag currently being scanned.

---

<a id="sv_ctx"></a>

### `sv_ctx`

`struct` | [src/svg_render.c:153](../../src/svg_render.c#L153)

```c
typedef struct sv_ctx
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="sv_rule"></a>

### `sv_rule`

`struct` | [src/svg_render.c:318](../../src/svg_render.c#L318)

```c
typedef struct sv_rule
```

---

<a id="sv_sheet"></a>

### `sv_sheet`

`struct` | [src/svg_render.c:326](../../src/svg_render.c#L326)

```c
typedef struct sv_sheet
```

---

## Type Aliases

<a id="stroke"></a>

### `stroke`

`type_alias` | [src/svg_render.c:153](../../src/svg_render.c#L153)

```c
typedef struct sv_ctx { int fill, stroke;
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="r"></a>

### `r`

`type_alias` | [src/svg_render.c:325](../../src/svg_render.c#L325)

```c
typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];
```

---

## Functions

<a id="id"></a>

### `id`

`function` | [src/svg_render.c:312](../../src/svg_render.c#L312)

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

`function` | [src/svg_render.c:732](../../src/svg_render.c#L732)

```c
* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `SVG` |  |  |  |

**Returns:** `* current`

---

<a id="sv_fit"></a>

### `sv_fit`

`function` | [src/svg_render.c:919](../../src/svg_render.c#L919)

```c
void sv_fit(const sv_image *img, double dw, double dh, double *scale, double *off_x, double *off_y)
```

Maps the image's user space onto the destination rect [dx, dy, dw, dh] the way a `preserveAspectRatio="xMidYMid meet"` SVG does: uniform scale, centred.

Writes the scale and the translation the painter must apply. Never divides by zero (a degenerate viewBox yields scale 1 and no offset).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `sv_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |
| `scale` | `double *` |  |  |
| `off_x` | `double *` |  |  |
| `off_y` | `double *` |  |  |

> **Inherited:** Documentation from [`sv_fit`](#sv_fit) (include/svg_render.h:131).

---

<a id="sv_parse"></a>

### `sv_parse`

`function` | [src/svg_render.c:939](../../src/svg_render.c#L939)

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

*Calls:* [`sv_parse_ex`](#sv_parse_ex)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput), [`sr_rasterize`](src.svg_raster.c.md#sr_rasterize)

---

<a id="sv_parse_ex"></a>

### `sv_parse_ex`

`function` | [src/svg_render.c:943](../../src/svg_render.c#L943)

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

*Called by:* [`sv_parse`](#sv_parse)

---

## Macros

<a id="sv_max_attrs"></a>

### `SV_MAX_ATTRS`

`macro` | [src/svg_render.c:98](../../src/svg_render.c#L98)

```c
#define SV_MAX_ATTRS
```

---

<a id="sv_max_rules"></a>

### `SV_MAX_RULES`

`macro` | [src/svg_render.c:316](../../src/svg_render.c#L316)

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
