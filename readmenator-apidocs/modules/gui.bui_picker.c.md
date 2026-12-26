# `gui/bui_picker.c`

> Source: [gui/bui_picker.c:1](../../gui/bui_picker.c#L1) | language `c` | coverage 22.2% | [API index](../index.md)

## Contents

- **Structs:** [`pk_place`](#pk_place), [`picker_ui`](#picker_ui)
- **Type Aliases:** [`label`](#label)
- **Functions:** [`picker_free`](#picker_free), [`picker_shown`](#picker_shown), [`picker_cancel`](#picker_cancel), [`picker_open`](#picker_open), [`picker_press`](#picker_press), [`picker_hover`](#picker_hover), [`picker_wheel`](#picker_wheel), [`picker_key`](#picker_key), [`put`](#put), [`put`](#put), [`put`](#put), [`picker_paint`](#picker_paint), [`put`](#put), [`put`](#put), [`put`](#put), [`open_file_dialog`](#open_file_dialog)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PK_MAX_ENTRIES`](#pk_max_entries), [`PK_MAX_PICKED`](#pk_max_picked), [`PK_MAX_PLACES`](#pk_max_places), [`PK_FONT`](#pk_font), [`PK_TYPE_MS`](#pk_type_ms), [`PK_TWICE_MS`](#pk_twice_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class label
    <<type_alias>> label
    class pk_place
    <<struct>> pk_place
    class picker_ui
    <<struct>> picker_ui
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_picker_c__picker_open(["picker_open"])
    n_gui_bui_picker_c__picker_cancel(["picker_cancel"])
    n_gui_bui_picker_c__picker_press(["picker_press"])
    n_gui_bui_picker_c__picker_key(["picker_key"])
    n_gui_bui_picker_c__put_427(["put"])
    n_gui_bui_picker_c__put_408(["put"])
    n_gui_bui_picker_c__put_432(["put"])
    n_gui_bui_picker_c__picker_paint(["picker_paint"])
    n_gui_bui_picker_c__put_485(["put"])
    n_gui_bui_picker_c__put_494(["put"])
    n_gui_bui_picker_c__put_518(["put"])
    n_gui_bui_picker_c__open_file_dialog(["open_file_dialog"])
    n_src_shims_waapi_js__Animation_finish["waapi.Animation.finish"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__select_close["bui_shared.select_close"]
    n_src_shims_web_audio_js__go["web_audio.go"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_file_picker_c__fpk_hit["file_picker.fpk_hit"]
    n_gui_bui_picker_c__picker_hover(["picker_hover"])
    n_gui_bui_picker_c__picker_wheel(["picker_wheel"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_picker_c__picker_open --> n_gui_bui_picker_c__picker_cancel
    n_gui_bui_picker_c__picker_press --> n_gui_bui_picker_c__picker_cancel
    n_gui_bui_picker_c__picker_key --> n_gui_bui_picker_c__picker_cancel
    n_gui_bui_picker_c__put_427 --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__put_432 --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__picker_paint --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__put_485 --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__put_494 --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__put_518 --> n_gui_bui_picker_c__put_408
    n_gui_bui_picker_c__open_file_dialog --> n_gui_bui_picker_c__picker_open
    n_gui_bui_picker_c__picker_cancel -.-> n_src_shims_waapi_js__Animation_finish
    n_gui_bui_picker_c__picker_open -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_picker_c__picker_open -.-> n_gui_bui_shared_h__select_close
    n_gui_bui_picker_c__picker_open -.-> n_src_shims_web_audio_js__go
    n_gui_bui_picker_c__picker_press -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_picker_c__picker_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_picker_c__picker_press -.-> n_src_file_picker_c__fpk_hit
    n_gui_bui_picker_c__picker_press -.-> n_src_shims_web_audio_js__go
    n_gui_bui_picker_c__picker_hover -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_picker_c__picker_hover -.-> n_src_file_picker_c__fpk_hit
    n_gui_bui_picker_c__picker_wheel -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_picker_c__picker_key -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_picker_c__picker_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_picker_c__picker_key -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="pk_place"></a>

### `pk_place`

`struct` | [gui/bui_picker.c:19](../../gui/bui_picker.c#L19)

```c
typedef struct pk_place { char label[64]; char path[PATH_MAX]; } pk_place;
```

---

<a id="picker_ui"></a>

### `picker_ui`

`struct` | [gui/bui_picker.c:21](../../gui/bui_picker.c#L21)

```c
struct picker_ui
```

---

## Type Aliases

<a id="label"></a>

### `label`

`type_alias` | [gui/bui_picker.c:18](../../gui/bui_picker.c#L18)

```c
typedef struct pk_place { char label[64];
```

#define _GNU_SOURCE #include "bui_shared.h" #include <dirent.h> #include <errno.h> #define PK_MAX_ENTRIES 20000u     /* of one directory: more are not listed, and it is said define PK_MAX_PICKED  PICKER_MAX_FILES define PK_MAX_PLACES  8 define PK_FONT        13.0 define PK_TYPE_MS     1000u define PK_TWICE_MS    400u

---

## Functions

<a id="picker_free"></a>

### `picker_free`

`function` | [gui/bui_picker.c:148](../../gui/bui_picker.c#L148)

```c
void picker_free(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="picker_shown"></a>

### `picker_shown`

`function` | [gui/bui_picker.c:150](../../gui/bui_picker.c#L150)

```c
int picker_shown(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="picker_cancel"></a>

### `picker_cancel`

`function` | [gui/bui_picker.c:166](../../gui/bui_picker.c#L166)

```c
void picker_cancel(browser_window *w)
```

who NULL: the window itself

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`picker_cancel`](#picker_cancel) (gui/bui_shared.h:1225).

*Calls:* [`Animation.finish`](src.shims.waapi.js.md#animation-finish)

*Called by:* [`picker_key`](#picker_key), [`picker_open`](#picker_open), [`picker_press`](#picker_press)

---

<a id="picker_open"></a>

### `picker_open`

`function` | [gui/bui_picker.c:168](../../gui/bui_picker.c#L168)

```c
void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done done, const picker_for *who)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `title` | `char *` |  |  |
| `ok` | `char *` |  |  |
| `accept` | `char *` |  |  |
| `multi` | `int` |  |  |
| `done` | `picker_done` |  |  |
| `who` | `picker_for *` |  |  |

*Calls:* [`picker_cancel`](#picker_cancel), [`redraw`](gui.bui_shared.h.md#redraw), [`select_close`](gui.bui_shared.h.md#select_close), [`go`](src.shims.web_audio.js.md#go)

*Called by:* [`open_file_dialog`](#open_file_dialog)

---

<a id="picker_press"></a>

### `picker_press`

`function` | [gui/bui_picker.c:243](../../gui/bui_picker.c#L243)

```c
int picker_press(browser_window *w, double x, double y, int ctrl, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

*Calls:* [`picker_cancel`](#picker_cancel), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`fpk_hit`](src.file_picker.c.md#fpk_hit), [`go`](src.shims.web_audio.js.md#go)

---

<a id="picker_hover"></a>

### `picker_hover`

`function` | [gui/bui_picker.c:277](../../gui/bui_picker.c#L277)

```c
int picker_hover(browser_window *w, double x, double y)
```

1: the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`picker_hover`](#picker_hover) (gui/bui_shared.h:1229).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`fpk_hit`](src.file_picker.c.md#fpk_hit)

---

<a id="picker_wheel"></a>

### `picker_wheel`

`function` | [gui/bui_picker.c:295](../../gui/bui_picker.c#L295)

```c
int picker_wheel(browser_window *w, double delta)
```

css_cursor, -1 none open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`picker_wheel`](#picker_wheel) (gui/bui_shared.h:1230).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="picker_key"></a>

### `picker_key`

`function` | [gui/bui_picker.c:307](../../gui/bui_picker.c#L307)

```c
int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

*Calls:* [`picker_cancel`](#picker_cancel), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:408](../../gui/bui_picker.c#L408)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Called by:* [`picker_paint`](#picker_paint), [`put`](#put), [`put`](#put), [`put`](#put), [`put`](#put), [`put`](#put)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:427](../../gui/bui_picker.c#L427)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:432](../../gui/bui_picker.c#L432)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="picker_paint"></a>

### `picker_paint`

`function` | [gui/bui_picker.c:449](../../gui/bui_picker.c#L449)

```c
void picker_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`put`](#put), [`toolbar_top`](gui.bui_shared.h.md#toolbar_top)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:485](../../gui/bui_picker.c#L485)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:494](../../gui/bui_picker.c#L494)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="put"></a>

### `put`

`function` | [gui/bui_picker.c:518](../../gui/bui_picker.c#L518)

```c
put(cr, (chl_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chl_rect` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="open_file_dialog"></a>

### `open_file_dialog`

`function` | [gui/bui_picker.c:541](../../gui/bui_picker.c#L541)

```c
void open_file_dialog(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`picker_open`](#picker_open)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_picker.c:5](../../gui/bui_picker.c#L5)

```c
#define _GNU_SOURCE
```

bui_picker -- the window's file panel (spec/file_picker.md): reads the directory, paints it and routes the pointer and the keyboard.

The rules and the geometry live in file_picker (pure).

---

<a id="pk_max_entries"></a>

### `PK_MAX_ENTRIES`

`macro` | [gui/bui_picker.c:12](../../gui/bui_picker.c#L12)

```c
#define PK_MAX_ENTRIES
```

---

<a id="pk_max_picked"></a>

### `PK_MAX_PICKED`

`macro` | [gui/bui_picker.c:13](../../gui/bui_picker.c#L13)

```c
#define PK_MAX_PICKED
```

of one directory: more are not listed, and it is said

---

<a id="pk_max_places"></a>

### `PK_MAX_PLACES`

`macro` | [gui/bui_picker.c:14](../../gui/bui_picker.c#L14)

```c
#define PK_MAX_PLACES
```

---

<a id="pk_font"></a>

### `PK_FONT`

`macro` | [gui/bui_picker.c:15](../../gui/bui_picker.c#L15)

```c
#define PK_FONT
```

---

<a id="pk_type_ms"></a>

### `PK_TYPE_MS`

`macro` | [gui/bui_picker.c:16](../../gui/bui_picker.c#L16)

```c
#define PK_TYPE_MS
```

---

<a id="pk_twice_ms"></a>

### `PK_TWICE_MS`

`macro` | [gui/bui_picker.c:17](../../gui/bui_picker.c#L17)

```c
#define PK_TWICE_MS
```

---
