# `include/app_menu.h`

> Source: [include/app_menu.h:1](../../include/app_menu.h#L1) | language `h` | coverage 47.6% | [API index](../index.md)

## Contents

- **Structs:** [`am_item`](#am_item), [`am_rect`](#am_rect), [`am_layout`](#am_layout)
- **Enums:** [`am_action`](#am_action), [`am_part`](#am_part)
- **Type Aliases:** [`action`](#action), [`h`](#h), [`panel`](#panel)
- **Functions:** [`am_count`](#am_count), [`am_item_at`](#am_item_at), [`am_row_of`](#am_row_of), [`height`](#height), [`am_hit`](#am_hit), [`am_step`](#am_step)
- **Macros:** [`AM_PANEL_W`](#am_panel_w), [`AM_PAD`](#am_pad), [`AM_GAP_Y`](#am_gap_y), [`AM_ZOOM_BTN_W`](#am_zoom_btn_w), [`AM_ZOOM_LABEL_W`](#am_zoom_label_w), [`AM_MAX_ROWS`](#am_max_rows)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class am_action
    <<enum>> am_action
    class am_part
    <<enum>> am_part
    class action
    <<type_alias>> action
    class am_item
    <<struct>> am_item
    class h
    <<type_alias>> h
    class am_rect
    <<struct>> am_rect
    class panel
    <<type_alias>> panel
    class am_layout
    <<struct>> am_layout
```

## Structs

<a id="am_item"></a>

### `am_item`

`struct` | [include/app_menu.h:51](../../include/app_menu.h#L51)

```c
typedef struct am_item
```

---

<a id="am_rect"></a>

### `am_rect`

`struct` | [include/app_menu.h:58](../../include/app_menu.h#L58)

```c
typedef struct am_rect { double x, y, w, h; } am_rect;
```

---

<a id="am_layout"></a>

### `am_layout`

`struct` | [include/app_menu.h:60](../../include/app_menu.h#L60)

```c
typedef struct am_layout
```

---

## Enums

<a id="am_action"></a>

### `am_action`

`enum` | [include/app_menu.h:26](../../include/app_menu.h#L26)

```c
typedef enum am_action
```

---

<a id="am_part"></a>

### `am_part`

`enum` | [include/app_menu.h:43](../../include/app_menu.h#L43)

```c
typedef enum am_part
```

---

## Type Aliases

<a id="action"></a>

### `action`

`type_alias` | [include/app_menu.h:50](../../include/app_menu.h#L50)

```c
typedef struct am_item { am_action action;
```

---

<a id="h"></a>

### `h`

`type_alias` | [include/app_menu.h:57](../../include/app_menu.h#L57)

```c
typedef struct am_rect { double x, y, w, h;
```

---

<a id="panel"></a>

### `panel`

`type_alias` | [include/app_menu.h:59](../../include/app_menu.h#L59)

```c
typedef struct am_layout { am_rect panel;
```

---

## Functions

<a id="am_count"></a>

### `am_count`

`function` | [include/app_menu.h:68](../../include/app_menu.h#L68)

```c
int am_count(void);
```

Number of rows (separators included).

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_app_menu.c.md#llvmfuzzertestoneinput)

---

<a id="am_item_at"></a>

### `am_item_at`

`function` `const` | [include/app_menu.h:71](../../include/app_menu.h#L71)

```c
const am_item *am_item_at(int row);
```

Row i, or NULL when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `row` | `int` |  |  |

**Returns:** `am_item *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_app_menu.c.md#llvmfuzzertestoneinput)

---

<a id="am_row_of"></a>

### `am_row_of`

`function` | [include/app_menu.h:74](../../include/app_menu.h#L74)

```c
int am_row_of(am_action a);
```

The row of an action (its first occurrence), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `am_action` |  |  |

**Returns:** `int`

---

<a id="height"></a>

### `height`

`function` | [include/app_menu.h:77](../../include/app_menu.h#L77)

```c
* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are treated as 0. out == NULL is a no-op. */ void am_compute(double right, double top, doubl
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `AM_ROW_MIN_H` | `rows compress down to` |  |  |
| `panel` | `never beyond the *` |  |  |

**Returns:** `* bounds the panel`

---

<a id="am_hit"></a>

### `am_hit`

`function` | [include/app_menu.h:84](../../include/app_menu.h#L84)

```c
int am_hit(const am_layout *l, double x, double y, am_part *part);
```

The row under (x, y), or -1 outside the panel. *part (may be NULL) receives which part: AM_PART_ROW for an action row, a zoom part on the zoom row, AM_PART_NONE on a separator, the zoom row's gaps or the panel padding.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `am_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `part` | `am_part *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_app_menu.c.md#llvmfuzzertestoneinput)

---

<a id="am_step"></a>

### `am_step`

`function` | [include/app_menu.h:88](../../include/app_menu.h#L88)

```c
int am_step(int row, int dir);
```

Keyboard focus: the next row in direction dir (+1 / -1) after [`row`](gui.browser_ui.c.md#row) that is not a separator, wrapping around. row = -1 starts from the edge (dir +1 => first).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `row` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_app_menu.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="am_panel_w"></a>

### `AM_PANEL_W`

`macro` | [include/app_menu.h:15](../../include/app_menu.h#L15)

```c
#define AM_PANEL_W
```

---

<a id="am_pad"></a>

### `AM_PAD`

`macro` | [include/app_menu.h:20](../../include/app_menu.h#L20)

```c
#define AM_PAD
```

a separator: 1 px line with its margins

---

<a id="am_gap_y"></a>

### `AM_GAP_Y`

`macro` | [include/app_menu.h:21](../../include/app_menu.h#L21)

```c
#define AM_GAP_Y
```

panel inner padding (top/bottom/sides)

---

<a id="am_zoom_btn_w"></a>

### `AM_ZOOM_BTN_W`

`macro` | [include/app_menu.h:22](../../include/app_menu.h#L22)

```c
#define AM_ZOOM_BTN_W
```

gap between the menu button and the panel

---

<a id="am_zoom_label_w"></a>

### `AM_ZOOM_LABEL_W`

`macro` | [include/app_menu.h:23](../../include/app_menu.h#L23)

```c
#define AM_ZOOM_LABEL_W
```

each zoom button

---

<a id="am_max_rows"></a>

### `AM_MAX_ROWS`

`macro` | [include/app_menu.h:24](../../include/app_menu.h#L24)

```c
#define AM_MAX_ROWS
```

the percentage (reset) button

---
