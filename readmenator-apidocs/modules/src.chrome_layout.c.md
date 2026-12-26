# `src/chrome_layout.c`

> Source: [src/chrome_layout.c:1](../../src/chrome_layout.c#L1) | language `c` | coverage 76.2% | [API index](../index.md)

chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md

## Contents

- **Functions:** [`chl_rect_has`](#chl_rect_has), [`chl_compute`](#chl_compute), [`chl_set_actions`](#chl_set_actions), [`chl_set_offer`](#chl_set_offer), [`chl_tab_rect`](#chl_tab_rect), [`chl_tab_close_rect`](#chl_tab_close_rect), [`chl_hide`](#chl_hide), [`chl_hit`](#chl_hit), [`chl_tab_drop_index`](#chl_tab_drop_index), [`chl_move_index`](#chl_move_index), [`chl_tab_for_digit`](#chl_tab_for_digit), [`chl_identity_of`](#chl_identity_of), [`chl_identity_label`](#chl_identity_label), [`chl_findbar_compute`](#chl_findbar_compute), [`chl_findbar_hit`](#chl_findbar_hit), [`chl_tab_fallback_title`](#chl_tab_fallback_title)
- **Macros:** [`CHL_TAB_CLOSE_INSET`](#chl_tab_close_inset), [`CHL_URL_GAP`](#chl_url_gap), [`CHL_ID_INSET`](#chl_id_inset), [`CHL_WIDTH_MAX`](#chl_width_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_chrome_layout_c__chl_tab_close_rect(["chl_tab_close_rect"])
    n_src_chrome_layout_c__chl_tab_rect(["chl_tab_rect"])
    n_src_chrome_layout_c__chl_hit(["chl_hit"])
    n_src_chrome_layout_c__chl_rect_has(["chl_rect_has"])
    n_src_chrome_layout_c__chl_findbar_hit(["chl_findbar_hit"])
    n_src_chrome_layout_c__CHL_WIDTH_MAX(["CHL_WIDTH_MAX"])
    n_gui_bui_paint_c__rect["bui_paint.rect"]
    n_src_chrome_layout_c__chl_compute(["chl_compute"])
    n_src_chrome_layout_c__chl_set_actions(["chl_set_actions"])
    n_src_chrome_layout_c__chl_set_offer(["chl_set_offer"])
    n_src_chrome_layout_c__chl_identity_label(["chl_identity_label"])
    n_include_js_policy_h__allowlist["js_policy.allowlist"]
    n_src_chrome_layout_c__chl_findbar_compute(["chl_findbar_compute"])
    n_src_chrome_layout_c__chl_tab_fallback_title(["chl_tab_fallback_title"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_chrome_layout_c__chl_tab_close_rect --> n_src_chrome_layout_c__chl_tab_rect
    n_src_chrome_layout_c__chl_hit --> n_src_chrome_layout_c__chl_rect_has
    n_src_chrome_layout_c__chl_hit --> n_src_chrome_layout_c__chl_tab_close_rect
    n_src_chrome_layout_c__chl_hit --> n_src_chrome_layout_c__chl_tab_rect
    n_src_chrome_layout_c__chl_findbar_hit --> n_src_chrome_layout_c__chl_rect_has
    n_src_chrome_layout_c__CHL_WIDTH_MAX -.-> n_gui_bui_paint_c__rect
    n_src_chrome_layout_c__chl_compute -.-> n_gui_bui_paint_c__rect
    n_src_chrome_layout_c__chl_set_actions -.-> n_gui_bui_paint_c__rect
    n_src_chrome_layout_c__chl_set_offer -.-> n_gui_bui_paint_c__rect
    n_src_chrome_layout_c__chl_identity_label -.-> n_include_js_policy_h__allowlist
    n_src_chrome_layout_c__chl_findbar_compute -.-> n_gui_bui_paint_c__rect
    n_src_chrome_layout_c__chl_tab_fallback_title -.-> n_src_css_color_c__strncmp
    n_src_chrome_layout_c__chl_tab_fallback_title -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="chl_rect_has"></a>

### `chl_rect_has`

`function` | [src/chrome_layout.c:26](../../src/chrome_layout.c#L26)

```c
int chl_rect_has(chl_rect r, double x, double y)
```

1 if (x, y) lies inside r (half-open on the right and bottom).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `chl_rect` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`chl_rect_has`](#chl_rect_has) (include/chrome_layout.h:111).

*Called by:* [`chl_findbar_hit`](#chl_findbar_hit), [`chl_hit`](#chl_hit)

---

<a id="chl_compute"></a>

### `chl_compute`

`function` | [src/chrome_layout.c:38](../../src/chrome_layout.c#L38)

```c
chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `double` |  |  |
| `csd` | `int` |  |  |
| `tab_count` | `int` |  |  |
| `active` | `int` |  |  |
| `out` | `chl_layout *` |  |  |

**Returns:** `chl_status`

*Calls:* [`rect`](gui.bui_paint.c.md#rect)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput), [`chrome_of`](gui.bui_tabs.c.md#chrome_of)

---

<a id="chl_set_actions"></a>

### `chl_set_actions`

`function` | [src/chrome_layout.c:121](../../src/chrome_layout.c#L121)

```c
void chl_set_actions(chl_layout *l, int n)
```

Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.

None when the pill would drop below CHL_ACTIONS_MIN_URL. Calling it again with another n re-places them (0 gives the pill its width back).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `n` | `int` |  |  |

> **Inherited:** Documentation from [`chl_set_actions`](#chl_set_actions) (include/chrome_layout.h:98).

*Calls:* [`rect`](gui.bui_paint.c.md#rect)

---

<a id="chl_set_offer"></a>

### `chl_set_offer`

`function` | [src/chrome_layout.c:138](../../src/chrome_layout.c#L138)

```c
void chl_set_offer(chl_layout *l, int on)
```

The chip in the pill, left of its star (after chl_set_actions). on = 0 takes it away.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`chl_set_offer`](#chl_set_offer) (include/chrome_layout.h:101).

*Calls:* [`rect`](gui.bui_paint.c.md#rect)

---

<a id="chl_tab_rect"></a>

### `chl_tab_rect`

`function` | [src/chrome_layout.c:145](../../src/chrome_layout.c#L145)

```c
int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)
```

Tab i's rectangle / its close button.

1 if it exists (visible), else 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `i` | `int` |  |  |
| `r` | `chl_rect *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`chl_tab_rect`](#chl_tab_rect) (include/chrome_layout.h:107).

*Called by:* [`chl_hit`](#chl_hit), [`chl_tab_close_rect`](#chl_tab_close_rect)

---

<a id="chl_tab_close_rect"></a>

### `chl_tab_close_rect`

`function` | [src/chrome_layout.c:155](../../src/chrome_layout.c#L155)

```c
int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `i` | `int` |  |  |
| `r` | `chl_rect *` |  |  |

**Returns:** `int`

*Calls:* [`chl_tab_rect`](#chl_tab_rect)

*Called by:* [`chl_hit`](#chl_hit)

---

<a id="chl_hide"></a>

### `chl_hide`

`function` | [src/chrome_layout.c:165](../../src/chrome_layout.c#L165)

```c
void chl_hide(chl_layout *l)
```

No chrome at all (spec/fullscreen.md): every part is empty and every point is the page's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |

> **Inherited:** Documentation from [`chl_hide`](#chl_hide) (include/chrome_layout.h:104).

---

<a id="chl_hit"></a>

### `chl_hit`

`function` | [src/chrome_layout.c:172](../../src/chrome_layout.c#L172)

```c
chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `tab` | `int *` |  |  |

**Returns:** `chl_part`

*Calls:* [`chl_rect_has`](#chl_rect_has), [`chl_tab_close_rect`](#chl_tab_close_rect), [`chl_tab_rect`](#chl_tab_rect)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput), [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press), [`chrome_hot_at`](gui.bui_tabs.c.md#chrome_hot_at)

---

<a id="chl_tab_drop_index"></a>

### `chl_tab_drop_index`

`function` | [src/chrome_layout.c:212](../../src/chrome_layout.c#L212)

```c
int chl_tab_drop_index(const chl_layout *l, double x)
```

Absolute index of the visible tab slot under x (clamped to the visible tabs): where a dragged tab dropped at x lands. -1 if l is NULL or no tab is visible.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `chl_layout *` |  |  |
| `x` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`chl_tab_drop_index`](#chl_tab_drop_index) (include/chrome_layout.h:119).

---

<a id="chl_move_index"></a>

### `chl_move_index`

`function` | [src/chrome_layout.c:222](../../src/chrome_layout.c#L222)

```c
int chl_move_index(int i, int from, int to)
```

Where element i ends up after the element at [`from`](include.smooth_scroll.h.md#from) moves to `to` (the others shift to close the gap and open the slot).

The single remapping for every index the GUI keeps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` | `int` |  |  |
| `from` | `int` |  |  |
| `to` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`chl_move_index`](#chl_move_index) (include/chrome_layout.h:123).

---

<a id="chl_tab_for_digit"></a>

### `chl_tab_for_digit`

`function` | [src/chrome_layout.c:229](../../src/chrome_layout.c#L229)

```c
int chl_tab_for_digit(int digit, int tab_count)
```

Ctrl+<digit>: 1..8 select that tab, 9 the last one (Firefox). -1 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `digit` | `int` |  |  |
| `tab_count` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`chl_tab_for_digit`](#chl_tab_for_digit) (include/chrome_layout.h:126).

---

<a id="chl_identity_of"></a>

### `chl_identity_of`

`function` | [src/chrome_layout.c:275](../../src/chrome_layout.c#L275)

```c
chl_identity chl_identity_of(const char *url, int transport_known, int downgrade, int operator_insecure)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `transport_known` | `int` |  |  |
| `downgrade` | `int` |  |  |
| `operator_insecure` | `int` |  |  |

**Returns:** `chl_identity`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput)

---

<a id="chl_identity_label"></a>

### `chl_identity_label`

`function` `const` | [src/chrome_layout.c:299](../../src/chrome_layout.c#L299)

```c
const char *chl_identity_label(chl_identity id)
```

Short English label for the badge (static, never NULL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `chl_identity` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`chl_identity_label`](#chl_identity_label) (include/chrome_layout.h:182).

*Calls:* [`allowlist`](include.js_policy.h.md#allowlist)

---

<a id="chl_findbar_compute"></a>

### `chl_findbar_compute`

`function` | [src/chrome_layout.c:316](../../src/chrome_layout.c#L316)

```c
chl_status chl_findbar_compute(double width, double height, chl_findbar *out)
```

Find bar: the field at the left, prev/next right after it, the match count, and the close button at the right edge.

A narrow window shrinks the count, then the field.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `double` |  |  |
| `height` | `double` |  |  |
| `out` | `chl_findbar *` |  |  |

**Returns:** `chl_status`

*Calls:* [`rect`](gui.bui_paint.c.md#rect)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput), [`fip_click`](gui.bui_keys.c.md#fip_click), [`fip_hot_at`](gui.bui_keys.c.md#fip_hot_at)

---

<a id="chl_findbar_hit"></a>

### `chl_findbar_hit`

`function` | [src/chrome_layout.c:352](../../src/chrome_layout.c#L352)

```c
chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `chl_findbar *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `chl_find_part`

*Calls:* [`chl_rect_has`](#chl_rect_has)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_chrome_layout.c.md#llvmfuzzertestoneinput), [`fip_click`](gui.bui_keys.c.md#fip_click), [`fip_hot_at`](gui.bui_keys.c.md#fip_hot_at)

---

<a id="chl_tab_fallback_title"></a>

### `chl_tab_fallback_title`

`function` | [src/chrome_layout.c:364](../../src/chrome_layout.c#L364)

```c
void chl_tab_fallback_title(const char *url, char *out, size_t cap)
```

A tab label for a page without <title> (Firefox): a file's name for file: URLs and local paths, otherwise the URL without its "scheme://".

Writes "" for NULL/empty. Truncates on a UTF-8 boundary; out is always NUL-terminated when cap > 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

> **Inherited:** Documentation from [`chl_tab_fallback_title`](#chl_tab_fallback_title) (include/chrome_layout.h:131).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="chl_tab_close_inset"></a>

### `CHL_TAB_CLOSE_INSET`

`macro` | [src/chrome_layout.c:9](../../src/chrome_layout.c#L9)

```c
#define CHL_TAB_CLOSE_INSET
```

Inset of a tab's close button from the tab's right edge.

---

<a id="chl_url_gap"></a>

### `CHL_URL_GAP`

`macro` | [src/chrome_layout.c:11](../../src/chrome_layout.c#L11)

```c
#define CHL_URL_GAP
```

Space between the reload button / the menu button and the URL pill.

---

<a id="chl_id_inset"></a>

### `CHL_ID_INSET`

`macro` | [src/chrome_layout.c:13](../../src/chrome_layout.c#L13)

```c
#define CHL_ID_INSET
```

Inset of the identity badge inside the pill.

---

<a id="chl_width_max"></a>

### `CHL_WIDTH_MAX`

`macro` | [src/chrome_layout.c:15](../../src/chrome_layout.c#L15)

```c
#define CHL_WIDTH_MAX
```

Largest width the layout honours; anything above is clamped so every sum stays finite.

*Calls:* [`rect`](gui.bui_paint.c.md#rect)

---
