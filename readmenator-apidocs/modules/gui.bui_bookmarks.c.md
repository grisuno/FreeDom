# `gui/bui_bookmarks.c`

> Source: [gui/bui_bookmarks.c:1](../../gui/bui_bookmarks.c#L1) | language `c` | coverage 39.3% | [API index](../index.md)

## Contents

- **Structs:** [`marks_source`](#marks_source), [`marks_panel`](#marks_panel)
- **Functions:** [`bookmarks_load`](#bookmarks_load), [`bookmarks_free`](#bookmarks_free), [`bookmarks_open`](#bookmarks_open), [`bookmarks_paint`](#bookmarks_paint), [`bookmarks_press`](#bookmarks_press), [`bookmarks_open_background`](#bookmarks_open_background), [`bookmarks_hover`](#bookmarks_hover), [`bookmarks_field`](#bookmarks_field), [`bookmarks_field_changed`](#bookmarks_field_changed), [`bookmarks_focus_search`](#bookmarks_focus_search), [`bookmarks_key`](#bookmarks_key), [`star_shown`](#star_shown), [`star_close`](#star_close), [`star_open`](#star_open), [`bkp_star_build`](#bkp_star_build), [`star_press`](#star_press), [`star_hover`](#star_hover), [`star_field`](#star_field), [`star_field_changed`](#star_field_changed), [`star_key`](#star_key), [`star_paint`](#star_paint), [`bui_paint_popup_box`](#bui_paint_popup_box)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`MARKS_FILE`](#marks_file), [`MARKS_SOURCES`](#marks_sources)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class marks_source
    <<struct>> marks_source
    class marks_panel
    <<struct>> marks_panel
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_bookmarks_c__bookmarks_free(["bookmarks_free"])
    n_gui_bui_bookmarks_c__star_close(["star_close"])
    n_gui_bui_bookmarks_c__bookmarks_key(["bookmarks_key"])
    n_gui_bui_bookmarks_c__bookmarks_field(["bookmarks_field"])
    n_gui_bui_bookmarks_c__bookmarks_field_changed(["bookmarks_field_changed"])
    n_gui_bui_bookmarks_c__star_open(["star_open"])
    n_gui_bui_bookmarks_c__star_press(["star_press"])
    n_gui_bui_bookmarks_c__star_shown(["star_shown"])
    n_gui_bui_bookmarks_c__star_hover(["star_hover"])
    n_gui_bui_bookmarks_c__star_key(["star_key"])
    n_gui_bui_bookmarks_c__star_field(["star_field"])
    n_gui_bui_bookmarks_c__star_paint(["star_paint"])
    n_gui_bui_bookmarks_c__bookmarks_load(["bookmarks_load"])
    n_src_bookmarks_c__bm_add["bookmarks.bm_add"]
    n_src_bookmarks_c__bm_find_url["bookmarks.bm_find_url"]
    n_src_profile_c__profile_read["profile.profile_read"]
    n_src_profile_c__profile_save["profile.profile_save"]
    n_gui_bui_bookmarks_c__bookmarks_paint(["bookmarks_paint"])
    n_gui_bui_shared_h__panel_page["bui_shared.panel_page"]
    n_gui_bui_bookmarks_c__bookmarks_press(["bookmarks_press"])
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_shared_h__panel_caret["bui_shared.panel_caret"]
    n_gui_bui_shared_h__panel_focus["bui_shared.panel_focus"]
    n_gui_bui_bookmarks_c__bookmarks_open_background(["bookmarks_open_background"])
    n_gui_bui_shared_h__open_link_background["bui_shared.open_link_background"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_bookmarks_c__bookmarks_hover(["bookmarks_hover"])
    n_gui_bui_shared_h__panel_point["bui_shared.panel_point"]
    n_gui_bui_bookmarks_c__bookmarks_free --> n_gui_bui_bookmarks_c__star_close
    n_gui_bui_bookmarks_c__bookmarks_key --> n_gui_bui_bookmarks_c__bookmarks_field
    n_gui_bui_bookmarks_c__bookmarks_key --> n_gui_bui_bookmarks_c__bookmarks_field_changed
    n_gui_bui_bookmarks_c__star_open --> n_gui_bui_bookmarks_c__star_close
    n_gui_bui_bookmarks_c__star_press --> n_gui_bui_bookmarks_c__star_close
    n_gui_bui_bookmarks_c__star_press --> n_gui_bui_bookmarks_c__star_shown
    n_gui_bui_bookmarks_c__star_hover --> n_gui_bui_bookmarks_c__star_shown
    n_gui_bui_bookmarks_c__star_key --> n_gui_bui_bookmarks_c__star_close
    n_gui_bui_bookmarks_c__star_key --> n_gui_bui_bookmarks_c__star_field
    n_gui_bui_bookmarks_c__star_key --> n_gui_bui_bookmarks_c__star_shown
    n_gui_bui_bookmarks_c__star_paint --> n_gui_bui_bookmarks_c__star_shown
    n_gui_bui_bookmarks_c__bookmarks_load -.-> n_src_bookmarks_c__bm_add
    n_gui_bui_bookmarks_c__bookmarks_load -.-> n_src_bookmarks_c__bm_find_url
    n_gui_bui_bookmarks_c__bookmarks_load -.-> n_src_profile_c__profile_read
    n_gui_bui_bookmarks_c__bookmarks_load -.-> n_src_profile_c__profile_save
    n_gui_bui_bookmarks_c__bookmarks_paint -.-> n_gui_bui_shared_h__panel_page
    n_gui_bui_bookmarks_c__bookmarks_press -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_bookmarks_c__bookmarks_press -.-> n_gui_bui_shared_h__panel_caret
    n_gui_bui_bookmarks_c__bookmarks_press -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_bookmarks_c__bookmarks_open_background -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_bookmarks_c__bookmarks_open_background -.-> n_gui_bui_shared_h__open_link_background
    n_gui_bui_bookmarks_c__bookmarks_open_background -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_bookmarks_c__bookmarks_hover -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_bookmarks_c__bookmarks_hover -.-> n_gui_bui_shared_h__panel_point
```

## Structs

<a id="marks_source"></a>

### `marks_source`

`struct` `const` | [gui/bui_bookmarks.c:16](../../gui/bui_bookmarks.c#L16)

```c
typedef struct marks_source { const char *name; char path[PATH_MAX]; } marks_source;
```

---

<a id="marks_panel"></a>

### `marks_panel`

`struct` | [gui/bui_bookmarks.c:18](../../gui/bui_bookmarks.c#L18)

```c
struct marks_panel
```

---

## Functions

<a id="bookmarks_load"></a>

### `bookmarks_load`

`function` | [gui/bui_bookmarks.c:62](../../gui/bui_bookmarks.c#L62)

```c
void bookmarks_load(browser_window *w)
```

bui_bookmarks.c: the bookmarks of the profile, their manager and the panel under the star (spec/bookmarks.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`bookmarks_load`](#bookmarks_load) (gui/bui_shared.h:90).

*Calls:* [`bm_add`](src.bookmarks.c.md#bm_add), [`bm_find_url`](src.bookmarks.c.md#bm_find_url), [`profile_read`](src.profile.c.md#profile_read), [`profile_save`](src.profile.c.md#profile_save)

---

<a id="bookmarks_free"></a>

### `bookmarks_free`

`function` | [gui/bui_bookmarks.c:80](../../gui/bui_bookmarks.c#L80)

```c
void bookmarks_free(browser_window *w)
```

once, after the profile

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`bookmarks_free`](#bookmarks_free) (gui/bui_shared.h:91).

*Calls:* [`star_close`](#star_close)

---

<a id="bookmarks_open"></a>

### `bookmarks_open`

`function` | [gui/bui_bookmarks.c:399](../../gui/bui_bookmarks.c#L399)

```c
int bookmarks_open(browser_window *w, int history)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `history` | `int` |  |  |

**Returns:** `int`

---

<a id="bookmarks_paint"></a>

### `bookmarks_paint`

`function` | [gui/bui_bookmarks.c:413](../../gui/bui_bookmarks.c#L413)

```c
void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h)
```

0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

> **Inherited:** Documentation from [`bookmarks_paint`](#bookmarks_paint) (gui/bui_shared.h:93).

*Calls:* [`panel_page`](gui.bui_shared.h.md#panel_page)

---

<a id="bookmarks_press"></a>

### `bookmarks_press`

`function` | [gui/bui_bookmarks.c:423](../../gui/bui_bookmarks.c#L423)

```c
void bookmarks_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`panel_caret`](gui.bui_shared.h.md#panel_caret), [`panel_focus`](gui.bui_shared.h.md#panel_focus)

---

<a id="bookmarks_open_background"></a>

### `bookmarks_open_background`

`function` | [gui/bui_bookmarks.c:435](../../gui/bui_bookmarks.c#L435)

```c
int bookmarks_open_background(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`open_link_background`](gui.bui_shared.h.md#open_link_background), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="bookmarks_hover"></a>

### `bookmarks_hover`

`function` | [gui/bui_bookmarks.c:451](../../gui/bui_bookmarks.c#L451)

```c
int bookmarks_hover(browser_window *w, double x, double y)
```

1: a link was there

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bookmarks_hover`](#bookmarks_hover) (gui/bui_shared.h:96).

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`panel_point`](gui.bui_shared.h.md#panel_point)

---

<a id="bookmarks_field"></a>

### `bookmarks_field`

`function` | [gui/bui_bookmarks.c:457](../../gui/bui_bookmarks.c#L457)

```c
tf_field *bookmarks_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`bookmarks_key`](#bookmarks_key)

---

<a id="bookmarks_field_changed"></a>

### `bookmarks_field_changed`

`function` | [gui/bui_bookmarks.c:462](../../gui/bui_bookmarks.c#L462)

```c
void bookmarks_field_changed(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`bookmarks_key`](#bookmarks_key)

---

<a id="bookmarks_focus_search"></a>

### `bookmarks_focus_search`

`function` | [gui/bui_bookmarks.c:466](../../gui/bui_bookmarks.c#L466)

```c
void bookmarks_focus_search(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="bookmarks_key"></a>

### `bookmarks_key`

`function` | [gui/bui_bookmarks.c:481](../../gui/bui_bookmarks.c#L481)

```c
int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

*Calls:* [`bookmarks_field`](#bookmarks_field), [`bookmarks_field_changed`](#bookmarks_field_changed), [`panel_edit`](gui.bui_shared.h.md#panel_edit), [`panel_reveal`](gui.bui_shared.h.md#panel_reveal)

---

<a id="star_shown"></a>

### `star_shown`

`function` | [gui/bui_bookmarks.c:519](../../gui/bui_bookmarks.c#L519)

```c
int star_shown(const browser_window *w)
```

Open, and still over the page it was opened on: a page that navigated is not the one the user is looking at the details of, and must not receive its trust.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`star_hover`](#star_hover), [`star_key`](#star_key), [`star_paint`](#star_paint), [`star_press`](#star_press)

---

<a id="star_close"></a>

### `star_close`

`function` | [gui/bui_bookmarks.c:526](../../gui/bui_bookmarks.c#L526)

```c
void star_close(browser_window *w)
```

keeps the page and offers its details

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`star_close`](#star_close) (gui/bui_shared.h:103).

*Calls:* [`bm_set`](src.bookmarks.c.md#bm_set)

*Called by:* [`bookmarks_free`](#bookmarks_free), [`star_key`](#star_key), [`star_open`](#star_open), [`star_press`](#star_press)

---

<a id="star_open"></a>

### `star_open`

`function` | [gui/bui_bookmarks.c:538](../../gui/bui_bookmarks.c#L538)

```c
void star_open(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`star_close`](#star_close), [`ext_panel_close`](gui.bui_shared.h.md#ext_panel_close), [`fip_close_bar`](gui.bui_shared.h.md#fip_close_bar), [`now_ms`](gui.bui_shared.h.md#now_ms), [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`redraw`](gui.bui_shared.h.md#redraw), [`bm_add`](src.bookmarks.c.md#bm_add), [`bm_find_url`](src.bookmarks.c.md#bm_find_url), [`browser_set_status`](src.browser.c.md#browser_set_status), [`tf_set`](src.textfield.c.md#tf_set)

---

<a id="bkp_star_build"></a>

### `bkp_star_build`

`function` | [gui/bui_bookmarks.c:579](../../gui/bui_bookmarks.c#L579)

```c
bkp_star_build(&s, (stp_rect)
```

Lays the star panel out under anchor (x, y, w, h), inside a win_w x win_h window.

Items are in window coordinates; *box is the panel. id not a link of t: both empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `stp_rect` |  |  |  |

> **Inherited:** Documentation from [`bkp_star_build`](#bkp_star_build) (include/bookmark_page.h:87).

---

<a id="star_press"></a>

### `star_press`

`function` | [gui/bui_bookmarks.c:611](../../gui/bui_bookmarks.c#L611)

```c
int star_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`star_close`](#star_close), [`star_shown`](#star_shown), [`panel_caret`](gui.bui_shared.h.md#panel_caret), [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="star_hover"></a>

### `star_hover`

`function` | [gui/bui_bookmarks.c:630](../../gui/bui_bookmarks.c#L630)

```c
int star_hover(browser_window *w, double x, double y)
```

1: the press was the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`star_hover`](#star_hover) (gui/bui_shared.h:105).

*Calls:* [`star_shown`](#star_shown), [`panel_point`](gui.bui_shared.h.md#panel_point)

---

<a id="star_field"></a>

### `star_field`

`function` | [gui/bui_bookmarks.c:638](../../gui/bui_bookmarks.c#L638)

```c
tf_field *star_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`star_key`](#star_key)

---

<a id="star_field_changed"></a>

### `star_field_changed`

`function` | [gui/bui_bookmarks.c:642](../../gui/bui_bookmarks.c#L642)

```c
void star_field_changed(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="star_key"></a>

### `star_key`

`function` | [gui/bui_bookmarks.c:644](../../gui/bui_bookmarks.c#L644)

```c
int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
```

css_cursor, -1 not over the panel

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`star_key`](#star_key) (gui/bui_shared.h:106).

*Calls:* [`star_close`](#star_close), [`star_field`](#star_field), [`star_shown`](#star_shown), [`panel_edit`](gui.bui_shared.h.md#panel_edit), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="star_paint"></a>

### `star_paint`

`function` | [gui/bui_bookmarks.c:660](../../gui/bui_bookmarks.c#L660)

```c
void star_paint(cairo_t *cr, browser_window *w)
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`star_paint`](#star_paint) (gui/bui_shared.h:107).

*Calls:* [`star_shown`](#star_shown), [`panel_items`](gui.bui_shared.h.md#panel_items)

---

<a id="bui_paint_popup_box"></a>

### `bui_paint_popup_box`

`function` | [gui/bui_bookmarks.c:665](../../gui/bui_bookmarks.c#L665)

```c
bui_paint_popup_box(cr, &w->theme, (chl_rect)
```

Shadow, background and border of a panel under the toolbar; clips to its inside.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `theme` | `&w->` |  |  |
| `chl_rect` |  |  |  |

> **Inherited:** Documentation from [`bui_paint_popup_box`](#bui_paint_popup_box) (gui/browser_ui_internal.h:194).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_bookmarks.c:7](../../gui/bui_bookmarks.c#L7)

```c
#define _GNU_SOURCE
```

---

<a id="marks_file"></a>

### `MARKS_FILE`

`macro` | [gui/bui_bookmarks.c:13](../../gui/bui_bookmarks.c#L13)

```c
#define MARKS_FILE
```

---

<a id="marks_sources"></a>

### `MARKS_SOURCES`

`macro` | [gui/bui_bookmarks.c:14](../../gui/bui_bookmarks.c#L14)

```c
#define MARKS_SOURCES
```

---
