# `gui/bui_addons.c`

> Source: [gui/bui_addons.c:1](../../gui/bui_addons.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Structs:** [`addons_ui`](#addons_ui)
- **Functions:** [`addons_list`](#addons_list), [`addons_enable`](#addons_enable), [`addons_remove`](#addons_remove), [`addons_free`](#addons_free), [`addons_offer`](#addons_offer), [`addons_press`](#addons_press), [`addons_hover`](#addons_hover), [`addons_escape`](#addons_escape), [`addons_deliver`](#addons_deliver), [`addons_store_state`](#addons_store_state), [`addons_store_click`](#addons_store_click), [`addons_from_page`](#addons_from_page), [`addons_step`](#addons_step), [`addons_paint`](#addons_paint), [`addons_arm_wait`](#addons_arm_wait)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PKG_MAX`](#pkg_max), [`ADDON_STEP_MS`](#addon_step_ms), [`ADDON_MSG_MAX`](#addon_msg_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_addons_c__addons_store_click(["addons_store_click"])
    n_gui_bui_addons_c__addons_remove(["addons_remove"])
    n_gui_bui_addons_c__addons_store_state(["addons_store_state"])
    n_gui_bui_addons_c__addons_from_page(["addons_from_page"])
    n_gui_bui_addons_c__addons_enable(["addons_enable"])
    n_gui_bui_shared_h__ext_reload["bui_shared.ext_reload"]
    n_gui_bui_addons_c__addons_press(["addons_press"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_include_ext_prompt_h__act["ext_prompt.act"]
    n_include_ext_prompt_h__xpr_hit["ext_prompt.xpr_hit"]
    n_gui_bui_addons_c__addons_hover(["addons_hover"])
    n_gui_bui_addons_c__addons_escape(["addons_escape"])
    n_include_web_store_h__cws_item_id["web_store.cws_item_id"]
    n_gui_bui_shared_h__addon_launch["bui_shared.addon_launch"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__settings_exts_changed["bui_shared.settings_exts_changed"]
    n_include_web_store_h__cws_crx_url["web_store.cws_crx_url"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_addon_api_h__aap_origin_ok["addon_api.aap_origin_ok"]
    n_include_addon_api_h__aap_parse["addon_api.aap_parse"]
    n_gui_bui_addons_c__addons_store_click --> n_gui_bui_addons_c__addons_remove
    n_gui_bui_addons_c__addons_store_click --> n_gui_bui_addons_c__addons_store_state
    n_gui_bui_addons_c__addons_from_page --> n_gui_bui_addons_c__addons_enable
    n_gui_bui_addons_c__addons_from_page --> n_gui_bui_addons_c__addons_remove
    n_gui_bui_addons_c__addons_enable -.-> n_gui_bui_shared_h__ext_reload
    n_gui_bui_addons_c__addons_remove -.-> n_gui_bui_shared_h__ext_reload
    n_gui_bui_addons_c__addons_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_press -.-> n_include_ext_prompt_h__act
    n_gui_bui_addons_c__addons_press -.-> n_include_ext_prompt_h__xpr_hit
    n_gui_bui_addons_c__addons_hover -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_hover -.-> n_include_ext_prompt_h__xpr_hit
    n_gui_bui_addons_c__addons_escape -.-> n_include_ext_prompt_h__act
    n_gui_bui_addons_c__addons_store_state -.-> n_include_web_store_h__cws_item_id
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__addon_launch
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__settings_exts_changed
    n_gui_bui_addons_c__addons_store_click -.-> n_include_web_store_h__cws_crx_url
    n_gui_bui_addons_c__addons_store_click -.-> n_include_web_store_h__cws_item_id
    n_gui_bui_addons_c__addons_store_click -.-> n_src_browser_c__browser_set_status
    n_gui_bui_addons_c__addons_store_click -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_addons_c__addons_from_page -.-> n_gui_bui_shared_h__settings_exts_changed
    n_gui_bui_addons_c__addons_from_page -.-> n_include_addon_api_h__aap_origin_ok
    n_gui_bui_addons_c__addons_from_page -.-> n_include_addon_api_h__aap_parse
```

## Structs

<a id="addons_ui"></a>

### `addons_ui`

`struct` | [gui/bui_addons.c:24](../../gui/bui_addons.c#L24)

```c
struct addons_ui
```

---

## Functions

<a id="addons_list"></a>

### `addons_list`

`function` | [gui/bui_addons.c:56](../../gui/bui_addons.c#L56)

```c
size_t addons_list(browser_window *w, ext_entry *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `out` | `ext_entry *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="addons_enable"></a>

### `addons_enable`

`function` | [gui/bui_addons.c:176](../../gui/bui_addons.c#L176)

```c
int addons_enable(browser_window *w, const ext_entry *e, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `e` | `ext_entry *` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

*Calls:* [`ext_reload`](gui.bui_shared.h.md#ext_reload)

*Called by:* [`addons_from_page`](#addons_from_page)

---

<a id="addons_remove"></a>

### `addons_remove`

`function` | [gui/bui_addons.c:189](../../gui/bui_addons.c#L189)

```c
addons_removed addons_remove(browser_window *w, const ext_entry *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `e` | `ext_entry *` |  |  |

*Calls:* [`ext_reload`](gui.bui_shared.h.md#ext_reload)

*Called by:* [`addons_from_page`](#addons_from_page), [`addons_store_click`](#addons_store_click)

---

<a id="addons_free"></a>

### `addons_free`

`function` | [gui/bui_addons.c:255](../../gui/bui_addons.c#L255)

```c
void addons_free(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="addons_offer"></a>

### `addons_offer`

`function` | [gui/bui_addons.c:294](../../gui/bui_addons.c#L294)

```c
int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)
```

Takes bytes (malloc'd) and asks the user about the package: 1.

Not one: 0, bytes stay the caller's and *why is a fixed sentence.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `bytes` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_offer`](#addons_offer) (gui/bui_shared.h:55).

---

<a id="addons_press"></a>

### `addons_press`

`function` | [gui/bui_addons.c:352](../../gui/bui_addons.c#L352)

```c
int addons_press(browser_window *w, double x, double y)
```

1: j was a package it asked for

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_press`](#addons_press) (gui/bui_shared.h:58).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`act`](include.ext_prompt.h.md#act), [`xpr_hit`](include.ext_prompt.h.md#xpr_hit)

---

<a id="addons_hover"></a>

### `addons_hover`

`function` | [gui/bui_addons.c:364](../../gui/bui_addons.c#L364)

```c
int addons_hover(browser_window *w, double x, double y)
```

1: the press was the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_hover`](#addons_hover) (gui/bui_shared.h:59).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`xpr_hit`](include.ext_prompt.h.md#xpr_hit)

---

<a id="addons_escape"></a>

### `addons_escape`

`function` | [gui/bui_addons.c:372](../../gui/bui_addons.c#L372)

```c
int addons_escape(browser_window *w)
```

css_cursor, -1 not over the panel

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_escape`](#addons_escape) (gui/bui_shared.h:60).

*Calls:* [`act`](include.ext_prompt.h.md#act)

---

<a id="addons_deliver"></a>

### `addons_deliver`

`function` | [gui/bui_addons.c:390](../../gui/bui_addons.c#L390)

```c
int addons_deliver(browser_window *w, fetch_job *j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

---

<a id="addons_store_state"></a>

### `addons_store_state`

`function` | [gui/bui_addons.c:437](../../gui/bui_addons.c#L437)

```c
int addons_store_state(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`cws_item_id`](include.web_store.h.md#cws_item_id)

*Called by:* [`addons_store_click`](#addons_store_click)

---

<a id="addons_store_click"></a>

### `addons_store_click`

`function` | [gui/bui_addons.c:443](../../gui/bui_addons.c#L443)

```c
void addons_store_click(browser_window *w)
```

store chip: 0 none, 1 add, 2 remove

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`addons_store_click`](#addons_store_click) (gui/bui_shared.h:66).

*Calls:* [`addons_remove`](#addons_remove), [`addons_store_state`](#addons_store_state), [`addon_launch`](gui.bui_shared.h.md#addon_launch), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`settings_exts_changed`](gui.bui_shared.h.md#settings_exts_changed), [`cws_crx_url`](include.web_store.h.md#cws_crx_url), [`cws_item_id`](include.web_store.h.md#cws_item_id), [`browser_set_status`](src.browser.c.md#browser_set_status), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="addons_from_page"></a>

### `addons_from_page`

`function` | [gui/bui_addons.c:464](../../gui/bui_addons.c#L464)

```c
void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `page` | `tab_page *` |  |  |

*Calls:* [`addons_enable`](#addons_enable), [`addons_remove`](#addons_remove), [`settings_exts_changed`](gui.bui_shared.h.md#settings_exts_changed), [`aap_origin_ok`](include.addon_api.h.md#aap_origin_ok), [`aap_parse`](include.addon_api.h.md#aap_parse)

---

<a id="addons_step"></a>

### `addons_step`

`function` | [gui/bui_addons.c:496](../../gui/bui_addons.c#L496)

```c
int addons_step(browser_window *w, uint64_t now)
```

1: a panel was open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_step`](#addons_step) (gui/bui_shared.h:61).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="addons_paint"></a>

### `addons_paint`

`function` | [gui/bui_addons.c:547](../../gui/bui_addons.c#L547)

```c
void addons_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`xpr_armed`](include.ext_prompt.h.md#xpr_armed)

---

<a id="addons_arm_wait"></a>

### `addons_arm_wait`

`function` | [gui/bui_addons.c:583](../../gui/bui_addons.c#L583)

```c
int addons_arm_wait(const browser_window *w, uint64_t now)
```

Ms until Add starts to answer (one repaint shows it), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Calls:* [`xpr_armed`](include.ext_prompt.h.md#xpr_armed)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_addons.c:6](../../gui/bui_addons.c#L6)

```c
#define _GNU_SOURCE
```

bui_addons -- installing and managing extensions from the window (spec/ext_prompt.md): the packages on disk, the panel that asks, and the requests of addons.mozilla.org.

What is asked, shown and accepted is decided by ext_install, ext_prompt and addon_api (pure); this file does the I/O.

---

<a id="pkg_max"></a>

### `PKG_MAX`

`macro` | [gui/bui_addons.c:20](../../gui/bui_addons.c#L20)

```c
#define PKG_MAX
```

---

<a id="addon_step_ms"></a>

### `ADDON_STEP_MS`

`macro` | [gui/bui_addons.c:21](../../gui/bui_addons.c#L21)

```c
#define ADDON_STEP_MS
```

---

<a id="addon_msg_max"></a>

### `ADDON_MSG_MAX`

`macro` | [gui/bui_addons.c:22](../../gui/bui_addons.c#L22)

```c
#define ADDON_MSG_MAX
```

how often a download tells the page and the panel its progress

---
