# `include/flex_layout.h`

> Source: [include/flex_layout.h:1](../../include/flex_layout.h#L1) | language `h` | coverage 55.1% | [API index](../index.md)

## Contents

- **Structs:** [`fx_item`](#fx_item), [`fx_result`](#fx_result), [`fx_area_map`](#fx_area_map), [`fx_float_rect`](#fx_float_rect)
- **Enums:** [`fx_justify`](#fx_justify), [`fx_status`](#fx_status)
- **Type Aliases:** [`basis`](#basis), [`cols`](#cols), [`bottom`](#bottom)
- **Functions:** [`fx_abspos_static`](#fx_abspos_static), [`fx_hypothetical`](#fx_hypothetical), [`size`](#size), [`out`](#out), [`fx_grid_cell`](#fx_grid_cell), [`shrunk`](#shrunk), [`number`](#number), [`fx_grid_line_parse`](#fx_grid_line_parse), [`fx_grid_line_resolve`](#fx_grid_line_resolve), [`fx_autofill_count`](#fx_autofill_count), [`fx_grid_column_count`](#fx_grid_column_count), [`fx_grid_area_hash`](#fx_grid_area_hash), [`offset`](#offset), [`required`](#required), [`widths`](#widths), [`stored`](#stored), [`FX_ERR_NULL_ARG`](#fx_err_null_arg), [`space`](#space), [`fx_auto_min_size`](#fx_auto_min_size), [`fx_justify_name`](#fx_justify_name), [`height`](#height), [`it`](#it), [`win`](#win), [`fx_cross_offset`](#fx_cross_offset)
- **Macros:** [`FX_MAX_ITEMS`](#fx_max_items), [`FX_GL_AUTO`](#fx_gl_auto), [`FX_GL_SPAN_BASE`](#fx_gl_span_base), [`FX_GL_SPAN_MAX`](#fx_gl_span_max), [`FX_GL_LINE_MAX`](#fx_gl_line_max), [`FX_GRID_COLS_MAX`](#fx_grid_cols_max), [`FX_AREA_MAX_ROWS`](#fx_area_max_rows), [`FX_AREA_MAX_COLS`](#fx_area_max_cols), [`FX_AREA_MAX_CELLS`](#fx_area_max_cells), [`FX_AREA_NAME_MAX`](#fx_area_name_max), [`FX_FLOAT_MIN_LINE`](#fx_float_min_line), [`FX_MAX_COLUMNS`](#fx_max_columns), [`FX_MAUTO_TOP`](#fx_mauto_top), [`FX_MAUTO_BOTTOM`](#fx_mauto_bottom)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fx_justify
    <<enum>> fx_justify
    class basis
    <<type_alias>> basis
    class fx_item
    <<struct>> fx_item
    class fx_result
    <<struct>> fx_result
    class fx_result_pos
    <<type_alias>> fx_result_pos
    class fx_status
    <<enum>> fx_status
    class cols
    <<type_alias>> cols
    class fx_area_map
    <<struct>> fx_area_map
    class bottom
    <<type_alias>> bottom
    class fx_float_rect
    <<struct>> fx_float_rect
```

## Structs

<a id="fx_item"></a>

### `fx_item`

`struct` | [include/flex_layout.h:51](../../include/flex_layout.h#L51)

```c
typedef struct fx_item
```

One flex item, all sizes in px.

Negative fields are treated as 0.

---

<a id="fx_result"></a>

### `fx_result`

`struct` | [include/flex_layout.h:65](../../include/flex_layout.h#L65)

```c
typedef struct fx_result
```

One resolved item: main-axis offset from the container content start, and size.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`pos`](#fx_result-pos) | type_alias | One resolved item: main-axis offset from the container content start, and size. |

<a id="fx_result-pos"></a>

#### `fx_result.pos`

`type_alias` | [include/flex_layout.h:65](../../include/flex_layout.h#L65)

```c
typedef struct fx_result { double pos;
```

One resolved item: main-axis offset from the container content start, and size.

---

<a id="fx_area_map"></a>

### `fx_area_map`

`struct` | [include/flex_layout.h:183](../../include/flex_layout.h#L183)

```c
typedef struct fx_area_map
```

A parsed grid-template-areas: a rows x cols grid of NAME HASHES in row-major order.

0 is the null cell token (`.`), never a name. rows == 0 means "no valid template" -- the only state fx_grid_areas_parse leaves behind on failure.

---

<a id="fx_float_rect"></a>

### `fx_float_rect`

`struct` | [include/flex_layout.h:263](../../include/flex_layout.h#L263)

```c
typedef struct fx_float_rect
```

One float exclusion (v3, spec/float.md §6b.2): the vertical band a float occupies and the INNER content edge it steals.

`edge` is measured from the content start: for side 0 (left) it is the x just past the float's right margin; for side 1 (right) it is the x of the float's left margin.

---

## Enums

<a id="fx_justify"></a>

### `fx_justify`

`enum` | [include/flex_layout.h:40](../../include/flex_layout.h#L40)

```c
typedef enum fx_justify
```

---

<a id="fx_status"></a>

### `fx_status`

`enum` | [include/flex_layout.h:70](../../include/flex_layout.h#L70)

```c
typedef enum fx_status
```

---

## Type Aliases

<a id="basis"></a>

### `basis`

`type_alias` | [include/flex_layout.h:51](../../include/flex_layout.h#L51)

```c
typedef struct fx_item { double basis;
```

One flex item, all sizes in px.

Negative fields are treated as 0.

---

<a id="cols"></a>

### `cols`

`type_alias` | [include/flex_layout.h:183](../../include/flex_layout.h#L183)

```c
typedef struct fx_area_map { int rows, cols;
```

A parsed grid-template-areas: a rows x cols grid of NAME HASHES in row-major order.

0 is the null cell token (`.`), never a name. rows == 0 means "no valid template" -- the only state fx_grid_areas_parse leaves behind on failure.

---

<a id="bottom"></a>

### `bottom`

`type_alias` | [include/flex_layout.h:263](../../include/flex_layout.h#L263)

```c
typedef struct fx_float_rect { double top, bottom;
```

One float exclusion (v3, spec/float.md §6b.2): the vertical band a float occupies and the INNER content edge it steals.

`edge` is measured from the content start: for side 0 (left) it is the x just past the float's right margin; for side 1 (right) it is the x of the float's left margin.

---

## Functions

<a id="fx_abspos_static"></a>

### `fx_abspos_static`

`function` | [include/flex_layout.h:37](../../include/flex_layout.h#L37)

```c
void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy);
```

Flexbox 4.1: the static position of an absolutely positioned child of a flex container, as the offset (*dx, *dy) of its border box (w x h) inside the container's content box (cw x ch), placed as if it were the sole flex item: `justify` (fx_justify) on the main axis, `align` (css_align_kw: unset/auto/stretch/start/baseline = start, center, end) on the cross axis; `direction` is a css_flex_direction (column / column-reverse put the main axis down).

A lone item under space-between sits at the start, under space-around/evenly at the center. NULL outputs are ignored. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `justify` | `int` |  |  |
| `align` | `int` |  |  |
| `direction` | `int` |  |  |
| `cw` | `double` |  |  |
| `ch` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `dx` | `double *` |  |  |
| `dy` | `double *` |  |  |

---

<a id="fx_hypothetical"></a>

### `fx_hypothetical`

`function` | [include/flex_layout.h:62](../../include/flex_layout.h#L62)

```c
double fx_hypothetical(double basis, double min, double max);
```

Hypothetical main size (CSS Flexbox 9.2.3): basis held to its maximum, then to its minimum.

Sizes are OUTER ones: an empty item with a negative margin has a negative basis and no minimum, keeps it, and is never flexed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `basis` | `double` |  |  |
| `min` | `double` |  |  |
| `max` | `double` |  |  |

**Returns:** `double`

---

<a id="size"></a>

### `size`

`function` | [include/flex_layout.h:77](../../include/flex_layout.h#L77)

```c
* content size (px);
```

**Returns:** `* content`

---

<a id="out"></a>

### `out`

`function` | [include/flex_layout.h:79](../../include/flex_layout.h#L79)

```c
* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap, fx_justify justify, fx_result *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `owned` | `caller-` |  |  |

**Returns:** `* fx_result to`

---

<a id="fx_grid_cell"></a>

### `fx_grid_cell`

`function` | [include/flex_layout.h:91](../../include/flex_layout.h#L91)

```c
void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);
```

Row and column of the index-th item placed row-major into ncols columns. ncols == 0 yields row = col = 0 (defensive; no divide-by-zero).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `index` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `row` | `size_t *` |  |  |
| `col` | `size_t *` |  |  |

---

<a id="shrunk"></a>

### `shrunk`

`function` | [include/flex_layout.h:110](../../include/flex_layout.h#L110)

```c
* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap, const int *track, const int *minv, size_t ntrack
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `overflows` | `the grid` |  |  |

**Returns:** `*`

---

<a id="number"></a>

### `number`

`function` | [include/flex_layout.h:135](../../include/flex_layout.h#L135)

```c
* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define FX_GL_SPAN_MAX 1000 /* == CSS_GRID_SPAN_MAX (checked in css.c) */ #define FX_GL_LINE_MAX
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `end` | `negative counts from the` |  |  |

**Returns:** `* line`

---

<a id="fx_grid_line_parse"></a>

### `fx_grid_line_parse`

`function` | [include/flex_layout.h:146](../../include/flex_layout.h#L146)

```c
int fx_grid_line_parse(const char *v, int *start, int *end);
```

The shorthand `<side> [ / <side> ]` (no slash => end is auto).

1 or 0 (both outputs untouched on 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `start` | `int *` |  |  |
| `end` | `int *` |  |  |

**Returns:** `int`

---

<a id="fx_grid_line_resolve"></a>

### `fx_grid_line_resolve`

`function` | [include/flex_layout.h:151](../../include/flex_layout.h#L151)

```c
void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);
```

Resolves a start/end pair against ntracks explicit tracks: *pos0 = 0-based start track or -1 (auto-place), *span >= 1.

Never fails: anything unresolvable falls back to auto placement.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start` | `int` |  |  |
| `end` | `int` |  |  |
| `ntracks` | `int` |  |  |
| `pos0` | `int *` |  |  |
| `span` | `int *` |  |  |

---

<a id="fx_autofill_count"></a>

### `fx_autofill_count`

`function` | [include/flex_layout.h:158](../../include/flex_layout.h#L158)

```c
size_t fx_autofill_count(double avail, double gap, double minw);
```

repeat(auto-fill, minmax(min, max)): how many min-wide tracks fit in avail (CSS Grid 1 7.2.3.2; one gap between tracks).

Pure: floor((avail+gap)/(min+gap)) clamped to [1, FX_MAX_ITEMS]. Non-positive/NaN inputs fail safe to 1 (never 0: a grid with zero columns places nothing). The caller still caps to its own BT_MAX_CHILDREN. See spec/css.md (2026-10-09).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `avail` | `double` |  |  |
| `gap` | `double` |  |  |
| `minw` | `double` |  |  |

**Returns:** `size_t`

---

<a id="fx_grid_column_count"></a>

### `fx_grid_column_count`

`function` | [include/flex_layout.h:168](../../include/flex_layout.h#L168)

```c
int fx_grid_column_count(int flow, int cols, int rows, size_t items);
```

Column count of a grid container (CSS Grid 1 8.5).

With `grid-auto-flow: column` (flow == 2, css_grid_flow) and no explicit rows, items fill a single row and each one opens an implicit column, so the count is max(declared, items); every other case keeps [`cols`](#cols). Never below 1, never above FX_GRID_COLS_MAX: [`items`](gui.bui_container.c.md#items) comes from the confined worker. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flow` | `int` |  |  |
| `cols` | `int` |  |  |
| `rows` | `int` |  |  |
| `items` | `size_t` |  |  |

**Returns:** `int`

---

<a id="fx_grid_area_hash"></a>

### `fx_grid_area_hash`

`function` | [include/flex_layout.h:192](../../include/flex_layout.h#L192)

```c
unsigned fx_grid_area_hash(const char *name);
```

FNV-1a of a trimmed, case-sensitive CSS identifier; never returns 0 for a non-empty name (0 is reserved for "unnamed").

NULL/empty/blank -> 0. Comparing hashes rather than strings is what lets an item's area name cross the IPC codec as one int; see spec/grid_areas.md section 2 on collisions.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `unsigned`

---

<a id="offset"></a>

### `offset`

`function` | [include/flex_layout.h:210](../../include/flex_layout.h#L210)

```c
* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would overflow still gets a clamped position. Pure, no allocation. * n == 0 is a no-op (poin
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start` | `from the content` |  |  |
| `to` | `clamped >` | `0` |  |

**Returns:** `*`

---

<a id="required"></a>

### `required`

`function` | [include/flex_layout.h:223](../../include/flex_layout.h#L223)

```c
* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `FX_ERR_NULL_ARG` | `NULL with n > 0 yields` |  |  |

**Returns:** `* out_row is`

---

<a id="widths"></a>

### `widths`

`function` | [include/flex_layout.h:233](../../include/flex_layout.h#L233)

```c
* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens it) with the wrap cursor discipline, then * reports the BORDER x (packed outer posi
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mr` | `width + ml +` |  |  |
| `clamped` |  | `0` |  |
| `it` | `so a negative margin narrows * the slot and a positive one widens` |  |  |

**Returns:** `* the OUTER`

---

<a id="stored"></a>

### `stored`

`function` | [include/flex_layout.h:247](../../include/flex_layout.h#L247)

```c
* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the overshoot is within the SUM of the quanta of the * items on that row, itself included. qua
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `basis` | `a % width travels as per-mille: half a per-mille of its` |  |  |

**Returns:** `*`

---

<a id="fx_err_null_arg"></a>

### `FX_ERR_NULL_ARG`

`function` | [include/flex_layout.h:277](../../include/flex_layout.h#L277)

```c
* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `a required pointer NULL with > 0` |  |  |

**Returns:** `* Returns`

---

<a id="space"></a>

### `space`

`function` | [include/flex_layout.h:283](../../include/flex_layout.h#L283)

```c
* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin (auto_l[i]/auto_r[i] non-zero), which overrides justify-content. With no * auto margin or no positiv
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `gaps` | `avail - sizes -` |  |  |

**Returns:** `* line order: positive free`

---

<a id="fx_auto_min_size"></a>

### `fx_auto_min_size`

`function` | [include/flex_layout.h:314](../../include/flex_layout.h#L314)

```c
double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);
```

Automatic minimum size of a flex item along the main axis (CSS Flexbox 4.5), in px.

This is what `min-width: auto` -- the INITIAL value, so the case for almost every item on the web -- resolves to. It is the floor fx_flex_line must not shrink an item below, and getting it wrong is visible everywhere: with a floor of zero an overflowing line grinds every item down to a sliver and its text falls to one character per line.

min_content  the item's min-content size (its longest unbreakable word, or a
               replaced element's intrinsic size), in the same border-box+margin
               units as fx_item.basis. Negative is treated as 0.
  basis        the item's SPECIFIED size (its declared [`width`](include.chrome_layout.h.md#width), in the same units),
               the "specified size suggestion": the content-based minimum is clamped
               by it, so an item the author sized small is not inflated by one long
               word. Negative means no specified size and leaves the minimum at
               min-content; a flex-basis is NOT a specified size.
  author_min   the author's own `min-width` in px when they set one (min-width is
               then NOT `auto` and wins outright, larger OR smaller), or < 0 when
               unset.
  scroll_container  non-zero when the item's `overflow` is anything but `visible`.
               Such an item has an automatic minimum size of ZERO -- this is what
               makes the near-universal `overflow:hidden` truncation idiom work.

Pure, total, no allocation. The result is never negative.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `min_content` | `double` |  |  |
| `basis` | `double` |  |  |
| `author_min` | `double` |  |  |
| `scroll_container` | `int` |  |  |

**Returns:** `double`

---

<a id="fx_justify_name"></a>

### `fx_justify_name`

`function` `const` | [include/flex_layout.h:370](../../include/flex_layout.h#L370)

```c
const char *fx_justify_name(fx_justify j);
```

Stable, short English name of a justify mode for structured/agent output.

Never NULL; an unknown enum value yields "start".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `fx_justify` |  |  |

**Returns:** `char *`

---

<a id="height"></a>

### `height`

`function` | [include/flex_layout.h:376](../../include/flex_layout.h#L376)

```c
* used height (h_out);
```

**Returns:** `* used`

---

<a id="it"></a>

### `it`

`function` | [include/flex_layout.h:393](../../include/flex_layout.h#L393)

```c
* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else equally among the auto margins in * mauto[i] (FX_MAUTO_TOP -> before[i], FX_MAUTO_BOTT
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/flex_layout.` |  |  |
| `tanda` |  |  |  |

**Returns:** `proportionally to * grow[i] (x100) when any grows, else equally among the auto margins in * mauto[i] (FX_MAUTO_TOP -> before[i], FX_MAUTO_BOTT`

---

<a id="win"></a>

### `win`

`function` | [include/flex_layout.h:401](../../include/flex_layout.h#L401)

```c
* margins win (both = centre, left only = end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `only` | `left` | `end` |  |

**Returns:** `* margins`

---

<a id="fx_cross_offset"></a>

### `fx_cross_offset`

`function` | [include/flex_layout.h:403](../../include/flex_layout.h#L403)

```c
double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);
```

Cross-axis (horizontal) offset of a column item of width w in avail px. auto margins win (both = centre, left only = end); else align (BT-style 0 start, 1 center, 2 end, 3 stretch) places it.

Never negative.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `avail` | `double` |  |  |
| `w` | `double` |  |  |
| `align` | `int` |  |  |
| `mauto_l` | `int` |  |  |
| `mauto_r` | `int` |  |  |

**Returns:** `double`

---

## Macros

<a id="fx_max_items"></a>

### `FX_MAX_ITEMS`

`macro` | [include/flex_layout.h:28](../../include/flex_layout.h#L28)

```c
#define FX_MAX_ITEMS
```

Upper bound on items per flex line / grid columns.

Caps the O(n) shrink loop and keeps the fixed-size scratch buffers bounded (anti-DoS; no VLAs).

---

<a id="fx_gl_auto"></a>

### `FX_GL_AUTO`

`macro` | [include/flex_layout.h:136](../../include/flex_layout.h#L136)

```c
#define FX_GL_AUTO
```

--- grid-column / grid-row line placement (CSS Grid 1 8.3) --------------------
Full contract and resolution table: spec/grid_areas.md section 6. One SIDE of a
placement is one int: FX_GL_AUTO, FX_GL_SPAN_BASE + n for `span n`, or a non-zero
line number (negative counts from the end).

---

<a id="fx_gl_span_base"></a>

### `FX_GL_SPAN_BASE`

`macro` | [include/flex_layout.h:137](../../include/flex_layout.h#L137)

```c
#define FX_GL_SPAN_BASE
```

---

<a id="fx_gl_span_max"></a>

### `FX_GL_SPAN_MAX`

`macro` | [include/flex_layout.h:138](../../include/flex_layout.h#L138)

```c
#define FX_GL_SPAN_MAX
```

---

<a id="fx_gl_line_max"></a>

### `FX_GL_LINE_MAX`

`macro` | [include/flex_layout.h:139](../../include/flex_layout.h#L139)

```c
#define FX_GL_LINE_MAX
```

== CSS_GRID_SPAN_MAX (checked in css.c)

---

<a id="fx_grid_cols_max"></a>

### `FX_GRID_COLS_MAX`

`macro` | [include/flex_layout.h:161](../../include/flex_layout.h#L161)

```c
#define FX_GRID_COLS_MAX
```

Upper bound of grid columns the engine places (BT_MAX_CHILDREN, box_tree.h).

---

<a id="fx_area_max_rows"></a>

### `FX_AREA_MAX_ROWS`

`macro` | [include/flex_layout.h:175](../../include/flex_layout.h#L175)

```c
#define FX_AREA_MAX_ROWS
```

Bounds on a parsed area template.

The template is author CSS -- i.e. attacker chosen -- so every one of these is checked BEFORE anything is written.

---

<a id="fx_area_max_cols"></a>

### `FX_AREA_MAX_COLS`

`macro` | [include/flex_layout.h:176](../../include/flex_layout.h#L176)

```c
#define FX_AREA_MAX_COLS
```

---

<a id="fx_area_max_cells"></a>

### `FX_AREA_MAX_CELLS`

`macro` | [include/flex_layout.h:177](../../include/flex_layout.h#L177)

```c
#define FX_AREA_MAX_CELLS
```

---

<a id="fx_area_name_max"></a>

### `FX_AREA_NAME_MAX`

`macro` | [include/flex_layout.h:178](../../include/flex_layout.h#L178)

```c
#define FX_AREA_NAME_MAX
```

---

<a id="fx_float_min_line"></a>

### `FX_FLOAT_MIN_LINE`

`macro` | [include/flex_layout.h:257](../../include/flex_layout.h#L257)

```c
#define FX_FLOAT_MIN_LINE
```

Minimum room a line box keeps beside a float, in px.

A float wider than its container must still leave a usable line rather than a zero/negative one.

---

<a id="fx_max_columns"></a>

### `FX_MAX_COLUMNS`

`macro` | [include/flex_layout.h:319](../../include/flex_layout.h#L319)

```c
#define FX_MAX_COLUMNS
```

Maximum columns a multi-column container is laid out with (anti-DoS).

A larger `column-count` is clamped to it; real stylesheets ask for two to four.

---

<a id="fx_mauto_top"></a>

### `FX_MAUTO_TOP`

`macro` | [include/flex_layout.h:386](../../include/flex_layout.h#L386)

```c
#define FX_MAUTO_TOP
```

As fx_column_place, plus each item's main-axis auto margins (mauto[i]: bits FX_MAUTO_TOP / FX_MAUTO_BOTTOM, NULL = none): after grow, any free space is split equally among the auto margins and justify-content is moot (Flexbox 8.1).

---

<a id="fx_mauto_bottom"></a>

### `FX_MAUTO_BOTTOM`

`macro` | [include/flex_layout.h:387](../../include/flex_layout.h#L387)

```c
#define FX_MAUTO_BOTTOM
```

---
