# `src/svg_render.c`

> Source: [src/svg_render.c:1](../../src/svg_render.c#L1) | language `c` | coverage 38.1% | [API index](../index.md)

svg_render — inline <svg> markup -> a bounded list of geometric shapes.

## Contents

- **Structs:** [`sv_attr`](#sv_attr), [`sv_span`](#sv_span), [`sv_ctx`](#sv_ctx), [`sv_rule`](#sv_rule), [`sv_sheet`](#sv_sheet), [`sv_id`](#sv_id), [`sv_parser`](#sv_parser), [`sv_tag`](#sv_tag)
- **Type Aliases:** [`stroke`](#stroke), [`r`](#r)
- **Functions:** [`id`](#id), [`point`](#point), [`sv_fit`](#sv_fit), [`sv_parse`](#sv_parse), [`sv_parse_ex`](#sv_parse_ex), [`sv_walk`](#sv_walk), [`stack`](#stack), [`sv_walk`](#sv_walk)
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
    n_src_svg_render_c__sv_walk_1516(["sv_walk"])
    n_src_svg_render_c__sv_walk(["sv_walk"])
    n_src_svg_render_c__sv_walk_1516 --> n_src_svg_render_c__sv_walk
```

## Structs

<a id="sv_attr"></a>

### `sv_attr`

`struct` | [src/svg_render.c:95](../../src/svg_render.c#L95)

```c
typedef struct sv_attr
```

One attribute of the tag currently being scanned.

---

<a id="sv_span"></a>

### `sv_span`

`struct` `const` | [src/svg_render.c:158](../../src/svg_render.c#L158)

```c
typedef struct sv_span { const char *s; size_t n; } sv_span;
```

---

<a id="sv_ctx"></a>

### `sv_ctx`

`struct` | [src/svg_render.c:184](../../src/svg_render.c#L184)

```c
typedef struct sv_ctx
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="sv_rule"></a>

### `sv_rule`

`struct` | [src/svg_render.c:358](../../src/svg_render.c#L358)

```c
typedef struct sv_rule
```

---

<a id="sv_sheet"></a>

### `sv_sheet`

`struct` | [src/svg_render.c:366](../../src/svg_render.c#L366)

```c
typedef struct sv_sheet
```

---

<a id="sv_id"></a>

### `sv_id`

`struct` `const` | [src/svg_render.c:547](../../src/svg_render.c#L547)

```c
typedef struct sv_id { const char *s; size_t n, at; } sv_id;
```

---

<a id="sv_parser"></a>

### `sv_parser`

`struct` | [src/svg_render.c:551](../../src/svg_render.c#L551)

```c
typedef struct sv_parser
```

One parse: the markup, its [`id`](#id) index (built on the first reference) and the work budget.

A chain of <use> multiplies the elements visited, so visits are counted and not just nesting.

---

<a id="sv_tag"></a>

### `sv_tag`

`struct` | [src/svg_render.c:1064](../../src/svg_render.c#L1064)

```c
typedef struct sv_tag
```

One open tag: its name, its attributes and where its content starts.

---

## Type Aliases

<a id="stroke"></a>

### `stroke`

`type_alias` | [src/svg_render.c:184](../../src/svg_render.c#L184)

```c
typedef struct sv_ctx { int fill, stroke;
```

The presentation context an element inherits from its <g> chain, plus the accumulated transform.

Copied by value at each level, so a group can never leak its state to a later sibling.

---

<a id="r"></a>

### `r`

`type_alias` | [src/svg_render.c:365](../../src/svg_render.c#L365)

```c
typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];
```

---

## Functions

<a id="id"></a>

### `id`

`function` | [src/svg_render.c:352](../../src/svg_render.c#L352)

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

`function` | [src/svg_render.c:816](../../src/svg_render.c#L816)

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

`function` | [src/svg_render.c:1001](../../src/svg_render.c#L1001)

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

> **Inherited:** Documentation from [`sv_fit`](#sv_fit) (include/svg_render.h:164).

---

<a id="sv_parse"></a>

### `sv_parse`

`function` | [src/svg_render.c:1025](../../src/svg_render.c#L1025)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput), [`sr_rasterize`](src.svg_raster.c.md#sr_rasterize)

---

<a id="sv_parse_ex"></a>

### `sv_parse_ex`

`function` | [src/svg_render.c:1029](../../src/svg_render.c#L1029)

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

<a id="sv_walk"></a>

### `sv_walk`

`function` | [src/svg_render.c:1263](../../src/svg_render.c#L1263)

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

`function` | [src/svg_render.c:1286](../../src/svg_render.c#L1286)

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

`function` | [src/svg_render.c:1516](../../src/svg_render.c#L1516)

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

`macro` | [src/svg_render.c:100](../../src/svg_render.c#L100)

```c
#define SV_MAX_ATTRS
```

---

<a id="sv_max_rules"></a>

### `SV_MAX_RULES`

`macro` | [src/svg_render.c:356](../../src/svg_render.c#L356)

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
