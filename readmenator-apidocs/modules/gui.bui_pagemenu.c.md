# `gui/bui_pagemenu.c`

> Source: [gui/bui_pagemenu.c:1](../../gui/bui_pagemenu.c#L1) | language `c` | coverage 38.1% | [API index](../index.md)

## Contents

- **Structs:** [`page_menu`](#page_menu)
- **Functions:** [`pagemenu_close`](#pagemenu_close), [`field_focus`](#field_focus), [`pagemenu_open`](#pagemenu_open), [`pagemenu_release`](#pagemenu_release), [`pagemenu_allowed`](#pagemenu_allowed), [`pagemenu_step`](#pagemenu_step), [`pagemenu_shown`](#pagemenu_shown), [`pagemenu_press`](#pagemenu_press), [`pagemenu_motion`](#pagemenu_motion), [`pagemenu_key`](#pagemenu_key), [`pagemenu_paint`](#pagemenu_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PMU_FONT`](#pmu_font), [`PMU_PAD`](#pmu_pad), [`PMU_CHECK_W`](#pmu_check_w), [`PMU_INDENT`](#pmu_indent), [`PMU_MIN_W`](#pmu_min_w), [`PMU_MAX_W`](#pmu_max_w), [`PMU_EXT_ROWS`](#pmu_ext_rows)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_pagemenu_c__pagemenu_open(["pagemenu_open"])
    n_gui_bui_pagemenu_c__field_focus(["field_focus"])
    n_gui_bui_pagemenu_c__pagemenu_close(["pagemenu_close"])
    n_gui_bui_pagemenu_c__pagemenu_allowed(["pagemenu_allowed"])
    n_gui_bui_pagemenu_c__pagemenu_step(["pagemenu_step"])
    n_gui_bui_pagemenu_c__pagemenu_press(["pagemenu_press"])
    n_gui_bui_pagemenu_c__pagemenu_key(["pagemenu_key"])
    n_gui_bui_shared_h__dispatch_js_event["bui_shared.dispatch_js_event"]
    n_gui_bui_hit_c__node_at_point["bui_hit.node_at_point"]
    n_gui_bui_keys_c__fip_hot_at["bui_keys.fip_hot_at"]
    n_gui_bui_shared_h__bookmark_star_state["bui_shared.bookmark_star_state"]
    n_gui_bui_shared_h__ext_panel_action["bui_shared.ext_panel_action"]
    n_gui_bui_shared_h__field_selected["bui_shared.field_selected"]
    n_gui_bui_shared_h__image_at_point["bui_shared.image_at_point"]
    n_gui_bui_shared_h__input_at_point["bui_shared.input_at_point"]
    n_gui_bui_shared_h__input_is_editable["bui_shared.input_is_editable"]
    n_gui_bui_shared_h__link_at_point["bui_shared.link_at_point"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__select_close["bui_shared.select_close"]
    n_gui_bui_shared_h__settings_shown["bui_shared.settings_shown"]
    n_gui_bui_shared_h__textsel_text["bui_shared.textsel_text"]
    n_gui_bui_shared_h__toolbar_top["bui_shared.toolbar_top"]
    n_gui_bui_stack_c__fill["bui_stack.fill"]
    n_gui_bui_pagemenu_c__pagemenu_release(["pagemenu_release"])
    n_gui_bui_pagemenu_c__pagemenu_open --> n_gui_bui_pagemenu_c__field_focus
    n_gui_bui_pagemenu_c__pagemenu_open --> n_gui_bui_pagemenu_c__pagemenu_close
    n_gui_bui_pagemenu_c__pagemenu_allowed --> n_gui_bui_pagemenu_c__pagemenu_close
    n_gui_bui_pagemenu_c__pagemenu_step --> n_gui_bui_pagemenu_c__pagemenu_allowed
    n_gui_bui_pagemenu_c__pagemenu_press --> n_gui_bui_pagemenu_c__pagemenu_close
    n_gui_bui_pagemenu_c__pagemenu_key --> n_gui_bui_pagemenu_c__pagemenu_close
    n_gui_bui_pagemenu_c__field_focus -.-> n_gui_bui_shared_h__dispatch_js_event
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_hit_c__node_at_point
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_keys_c__fip_hot_at
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__bookmark_star_state
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__ext_panel_action
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__field_selected
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__image_at_point
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__input_at_point
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__input_is_editable
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__link_at_point
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__select_close
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__settings_shown
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__textsel_text
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_shared_h__toolbar_top
    n_gui_bui_pagemenu_c__pagemenu_open -.-> n_gui_bui_stack_c__fill
    n_gui_bui_pagemenu_c__pagemenu_release -.-> n_gui_bui_shared_h__toolbar_top
```

## Structs

<a id="page_menu"></a>

### `page_menu`

`struct` | [gui/bui_pagemenu.c:22](../../gui/bui_pagemenu.c#L22)

```c
struct page_menu
```

---

## Functions

<a id="pagemenu_close"></a>

### `pagemenu_close`

`function` | [gui/bui_pagemenu.c:34](../../gui/bui_pagemenu.c#L34)

```c
void pagemenu_close(browser_window *w)
```

ms until an unanswered one opens, or -1

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`pagemenu_close`](#pagemenu_close) (gui/bui_shared.h:1034).

*Called by:* [`pagemenu_allowed`](#pagemenu_allowed), [`pagemenu_key`](#pagemenu_key), [`pagemenu_open`](#pagemenu_open), [`pagemenu_press`](#pagemenu_press)

---

<a id="field_focus"></a>

### `field_focus`

`function` | [gui/bui_pagemenu.c:104](../../gui/bui_pagemenu.c#L104)

```c
void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)
```

Puts the keyboard in a text control of the page; was: the node that had it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ctl` | `rd_block *` |  |  |
| `was` | `dom_node_id` |  |  |

> **Inherited:** Documentation from [`field_focus`](#field_focus) (gui/bui_shared.h:1044).

*Calls:* [`dispatch_js_event`](gui.bui_shared.h.md#dispatch_js_event)

*Called by:* [`pagemenu_open`](#pagemenu_open)

---

<a id="pagemenu_open"></a>

### `pagemenu_open`

`function` | [gui/bui_pagemenu.c:156](../../gui/bui_pagemenu.c#L156)

```c
void pagemenu_open(browser_window *w, double x, double y, int force)
```

--- The right-click menu (bui_pagemenu.c, spec/page_menu.md) ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `force` | `int` |  |  |

> **Inherited:** Documentation from [`pagemenu_open`](#pagemenu_open) (gui/bui_shared.h:1030).

*Calls:* [`node_at_point`](gui.bui_hit.c.md#node_at_point), [`fip_hot_at`](gui.bui_keys.c.md#fip_hot_at), [`field_focus`](#field_focus), [`pagemenu_close`](#pagemenu_close), [`bookmark_star_state`](gui.bui_shared.h.md#bookmark_star_state), [`ext_panel_action`](gui.bui_shared.h.md#ext_panel_action), [`field_selected`](gui.bui_shared.h.md#field_selected), [`image_at_point`](gui.bui_shared.h.md#image_at_point), [`input_at_point`](gui.bui_shared.h.md#input_at_point), [`input_is_editable`](gui.bui_shared.h.md#input_is_editable), [`link_at_point`](gui.bui_shared.h.md#link_at_point), [`now_ms`](gui.bui_shared.h.md#now_ms) and 6 more

---

<a id="pagemenu_release"></a>

### `pagemenu_release`

`function` | [gui/bui_pagemenu.c:216](../../gui/bui_pagemenu.c#L216)

```c
void pagemenu_release(browser_window *w, double x, double y)
```

the right button went down

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

> **Inherited:** Documentation from [`pagemenu_release`](#pagemenu_release) (gui/bui_shared.h:1031).

*Calls:* [`toolbar_top`](gui.bui_shared.h.md#toolbar_top)

---

<a id="pagemenu_allowed"></a>

### `pagemenu_allowed`

`function` | [gui/bui_pagemenu.c:223](../../gui/bui_pagemenu.c#L223)

```c
void pagemenu_allowed(browser_window *w, int prevented)
```

...and up

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `prevented` | `int` |  |  |

> **Inherited:** Documentation from [`pagemenu_allowed`](#pagemenu_allowed) (gui/bui_shared.h:1032).

*Calls:* [`pagemenu_close`](#pagemenu_close), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`pagemenu_step`](#pagemenu_step)

---

<a id="pagemenu_step"></a>

### `pagemenu_step`

`function` | [gui/bui_pagemenu.c:230](../../gui/bui_pagemenu.c#L230)

```c
int pagemenu_step(browser_window *w, uint64_t now)
```

the page answered its contextmenu

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pagemenu_step`](#pagemenu_step) (gui/bui_shared.h:1033).

*Calls:* [`pagemenu_allowed`](#pagemenu_allowed)

---

<a id="pagemenu_shown"></a>

### `pagemenu_shown`

`function` | [gui/bui_pagemenu.c:285](../../gui/bui_pagemenu.c#L285)

```c
int pagemenu_shown(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="pagemenu_press"></a>

### `pagemenu_press`

`function` | [gui/bui_pagemenu.c:287](../../gui/bui_pagemenu.c#L287)

```c
int pagemenu_press(browser_window *w, double x, double y)
```

Each returns 1 when the open menu took the event.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pagemenu_press`](#pagemenu_press) (gui/bui_shared.h:1037).

*Calls:* [`pagemenu_close`](#pagemenu_close), [`redraw`](gui.bui_shared.h.md#redraw), [`pm_row_at`](include.page_menu.h.md#pm_row_at), [`take`](src.box_style.c.md#take)

---

<a id="pagemenu_motion"></a>

### `pagemenu_motion`

`function` | [gui/bui_pagemenu.c:300](../../gui/bui_pagemenu.c#L300)

```c
int pagemenu_motion(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`pm_row_at`](include.page_menu.h.md#pm_row_at)

---

<a id="pagemenu_key"></a>

### `pagemenu_key`

`function` | [gui/bui_pagemenu.c:310](../../gui/bui_pagemenu.c#L310)

```c
int pagemenu_key(browser_window *w, xkb_keysym_t sym)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

*Calls:* [`pagemenu_close`](#pagemenu_close), [`redraw`](gui.bui_shared.h.md#redraw), [`pm_step`](include.page_menu.h.md#pm_step), [`take`](src.box_style.c.md#take)

---

<a id="pagemenu_paint"></a>

### `pagemenu_paint`

`function` | [gui/bui_pagemenu.c:328](../../gui/bui_pagemenu.c#L328)

```c
void pagemenu_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`content_font`](gui.bui_shared.h.md#content_font), [`draw_slice`](gui.bui_shared.h.md#draw_slice), [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`pm_row_y`](include.page_menu.h.md#pm_row_y), [`pm_takes`](include.page_menu.h.md#pm_takes)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_pagemenu.c:5](../../gui/bui_pagemenu.c#L5)

```c
#define _GNU_SOURCE
```

bui_pagemenu -- the right-click menu: what is under the pointer, the page's say in it, its paint and what each row does (spec/page_menu.md).

The rows and their geometry live in page_menu.

---

<a id="pmu_font"></a>

### `PMU_FONT`

`macro` | [gui/bui_pagemenu.c:14](../../gui/bui_pagemenu.c#L14)

```c
#define PMU_FONT
```

---

<a id="pmu_pad"></a>

### `PMU_PAD`

`macro` | [gui/bui_pagemenu.c:15](../../gui/bui_pagemenu.c#L15)

```c
#define PMU_PAD
```

---

<a id="pmu_check_w"></a>

### `PMU_CHECK_W`

`macro` | [gui/bui_pagemenu.c:16](../../gui/bui_pagemenu.c#L16)

```c
#define PMU_CHECK_W
```

---

<a id="pmu_indent"></a>

### `PMU_INDENT`

`macro` | [gui/bui_pagemenu.c:17](../../gui/bui_pagemenu.c#L17)

```c
#define PMU_INDENT
```

---

<a id="pmu_min_w"></a>

### `PMU_MIN_W`

`macro` | [gui/bui_pagemenu.c:18](../../gui/bui_pagemenu.c#L18)

```c
#define PMU_MIN_W
```

---

<a id="pmu_max_w"></a>

### `PMU_MAX_W`

`macro` | [gui/bui_pagemenu.c:19](../../gui/bui_pagemenu.c#L19)

```c
#define PMU_MAX_W
```

---

<a id="pmu_ext_rows"></a>

### `PMU_EXT_ROWS`

`macro` | [gui/bui_pagemenu.c:20](../../gui/bui_pagemenu.c#L20)

```c
#define PMU_EXT_ROWS
```

---
