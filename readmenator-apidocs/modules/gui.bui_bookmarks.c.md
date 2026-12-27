# `gui/bui_bookmarks.c`

> Source: [gui/bui_bookmarks.c:1](../../gui/bui_bookmarks.c#L1) | language `c` | coverage 43.3% | [API index](../index.md)

## Contents

- **Structs:** [`marks_source`](#marks_source), [`marks_panel`](#marks_panel)
- **Functions:** [`bookmarks_load`](#bookmarks_load), [`bookmarks_free`](#bookmarks_free), [`bookmarks_forget`](#bookmarks_forget), [`marks_refresh`](#marks_refresh), [`bookmarks_open`](#bookmarks_open), [`bookmarks_paint`](#bookmarks_paint), [`bookmarks_press`](#bookmarks_press), [`bookmarks_open_background`](#bookmarks_open_background), [`bookmarks_hover`](#bookmarks_hover), [`bookmarks_field`](#bookmarks_field), [`bookmarks_field_changed`](#bookmarks_field_changed), [`bookmarks_focus_search`](#bookmarks_focus_search), [`bookmarks_key`](#bookmarks_key), [`star_shown`](#star_shown), [`star_close`](#star_close), [`star_open`](#star_open), [`bkp_star_build`](#bkp_star_build), [`star_press`](#star_press), [`star_hover`](#star_hover), [`star_field`](#star_field), [`star_field_changed`](#star_field_changed), [`star_key`](#star_key), [`star_paint`](#star_paint), [`bui_paint_popup_box`](#bui_paint_popup_box)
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
    n_gui_bui_bookmarks_c__bookmarks_forget(["bookmarks_forget"])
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
    n_gui_bui_bookmarks_c__bookmarks_free --> n_gui_bui_bookmarks_c__star_close
    n_gui_bui_bookmarks_c__bookmarks_forget --> n_gui_bui_bookmarks_c__star_close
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

1: they are only on disk now

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`bookmarks_load`](#bookmarks_load) (gui/bui_shared.h:93).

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

> **Inherited:** Documentation from [`bookmarks_free`](#bookmarks_free) (gui/bui_shared.h:94).

*Calls:* [`star_close`](#star_close)

---

<a id="bookmarks_forget"></a>

### `bookmarks_forget`

`function` | [gui/bui_bookmarks.c:128](../../gui/bui_bookmarks.c#L128)

```c
int bookmarks_forget(browser_window *w)
```

The window locks: the tree leaves memory, once the disk has it. bookmarks_load brings it back.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`star_close`](#star_close)

---

<a id="marks_refresh"></a>

### `marks_refresh`

`function` | [gui/bui_bookmarks.c:328](../../gui/bui_bookmarks.c#L328)

```c
void marks_refresh(browser_window *w)
```

The visits it lists went away, or came back (gui/bui_unlock.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="bookmarks_open"></a>

### `bookmarks_open`

`function` | [gui/bui_bookmarks.c:422](../../gui/bui_bookmarks.c#L422)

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

`function` | [gui/bui_bookmarks.c:436](../../gui/bui_bookmarks.c#L436)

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

> **Inherited:** Documentation from [`bookmarks_paint`](#bookmarks_paint) (gui/bui_shared.h:96).

*Calls:* [`panel_page`](gui.bui_shared.h.md#panel_page)

---

<a id="bookmarks_press"></a>

### `bookmarks_press`

`function` | [gui/bui_bookmarks.c:446](../../gui/bui_bookmarks.c#L446)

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

`function` | [gui/bui_bookmarks.c:458](../../gui/bui_bookmarks.c#L458)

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

`function` | [gui/bui_bookmarks.c:474](../../gui/bui_bookmarks.c#L474)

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

> **Inherited:** Documentation from [`bookmarks_hover`](#bookmarks_hover) (gui/bui_shared.h:99).

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`panel_point`](gui.bui_shared.h.md#panel_point)

---

<a id="bookmarks_field"></a>

### `bookmarks_field`

`function` | [gui/bui_bookmarks.c:480](../../gui/bui_bookmarks.c#L480)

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

`function` | [gui/bui_bookmarks.c:485](../../gui/bui_bookmarks.c#L485)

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

`function` | [gui/bui_bookmarks.c:489](../../gui/bui_bookmarks.c#L489)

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

`function` | [gui/bui_bookmarks.c:504](../../gui/bui_bookmarks.c#L504)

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

`function` | [gui/bui_bookmarks.c:542](../../gui/bui_bookmarks.c#L542)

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

`function` | [gui/bui_bookmarks.c:549](../../gui/bui_bookmarks.c#L549)

```c
void star_close(browser_window *w)
```

keeps the page and offers its details

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`star_close`](#star_close) (gui/bui_shared.h:106).

*Calls:* [`bm_set`](src.bookmarks.c.md#bm_set)

*Called by:* [`bookmarks_forget`](#bookmarks_forget), [`bookmarks_free`](#bookmarks_free), [`star_key`](#star_key), [`star_open`](#star_open), [`star_press`](#star_press)

---

<a id="star_open"></a>

### `star_open`

`function` | [gui/bui_bookmarks.c:561](../../gui/bui_bookmarks.c#L561)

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

`function` | [gui/bui_bookmarks.c:602](../../gui/bui_bookmarks.c#L602)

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

`function` | [gui/bui_bookmarks.c:634](../../gui/bui_bookmarks.c#L634)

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

`function` | [gui/bui_bookmarks.c:653](../../gui/bui_bookmarks.c#L653)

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

> **Inherited:** Documentation from [`star_hover`](#star_hover) (gui/bui_shared.h:108).

*Calls:* [`star_shown`](#star_shown), [`panel_point`](gui.bui_shared.h.md#panel_point)

---

<a id="star_field"></a>

### `star_field`

`function` | [gui/bui_bookmarks.c:661](../../gui/bui_bookmarks.c#L661)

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

`function` | [gui/bui_bookmarks.c:665](../../gui/bui_bookmarks.c#L665)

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

`function` | [gui/bui_bookmarks.c:667](../../gui/bui_bookmarks.c#L667)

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

> **Inherited:** Documentation from [`star_key`](#star_key) (gui/bui_shared.h:109).

*Calls:* [`star_close`](#star_close), [`star_field`](#star_field), [`star_shown`](#star_shown), [`panel_edit`](gui.bui_shared.h.md#panel_edit), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="star_paint"></a>

### `star_paint`

`function` | [gui/bui_bookmarks.c:683](../../gui/bui_bookmarks.c#L683)

```c
void star_paint(cairo_t *cr, browser_window *w)
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`star_paint`](#star_paint) (gui/bui_shared.h:110).

*Calls:* [`star_shown`](#star_shown), [`panel_items`](gui.bui_shared.h.md#panel_items)

---

<a id="bui_paint_popup_box"></a>

### `bui_paint_popup_box`

`function` | [gui/bui_bookmarks.c:688](../../gui/bui_bookmarks.c#L688)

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
