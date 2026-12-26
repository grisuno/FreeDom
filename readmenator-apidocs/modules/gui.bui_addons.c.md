# `gui/bui_addons.c`

> Source: [gui/bui_addons.c:1](../../gui/bui_addons.c#L1) | language `c` | coverage 43.5% | [API index](../index.md)

## Contents

- **Structs:** [`addons_ui`](#addons_ui)
- **Functions:** [`addons_list`](#addons_list), [`addons_enable`](#addons_enable), [`addons_remove`](#addons_remove), [`addons_free`](#addons_free), [`addons_offer`](#addons_offer), [`addons_offer_file`](#addons_offer_file), [`addons_press`](#addons_press), [`addons_hover`](#addons_hover), [`addons_escape`](#addons_escape), [`addons_deliver`](#addons_deliver), [`addons_store_state`](#addons_store_state), [`addons_store_click`](#addons_store_click), [`addons_from_page`](#addons_from_page), [`addons_step`](#addons_step), [`addons_paint`](#addons_paint), [`addons_arm_wait`](#addons_arm_wait)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PKG_MAX`](#pkg_max), [`ADDON_STEP_MS`](#addon_step_ms), [`ADDON_MSG_MAX`](#addon_msg_max), [`PINS_ID`](#pins_id)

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
    n_include_ext_pin_h__xpn_drop["ext_pin.xpn_drop"]
    n_gui_bui_addons_c__addons_free(["addons_free"])
    n_src_shims_storage_js__drop["storage.drop"]
    n_gui_bui_addons_c__addons_offer_file(["addons_offer_file"])
    n_gui_bui_shared_h__read_file_bounded["bui_shared.read_file_bounded"]
    n_gui_bui_addons_c__addons_press(["addons_press"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_include_ext_prompt_h__act["ext_prompt.act"]
    n_include_ext_prompt_h__xpr_hit["ext_prompt.xpr_hit"]
    n_gui_bui_addons_c__addons_hover(["addons_hover"])
    n_gui_bui_addons_c__addons_escape(["addons_escape"])
    n_gui_bui_addons_c__addons_deliver(["addons_deliver"])
    n_src_shims_clone_js__fail["clone.fail"]
    n_src_shims_platform_js__ask["platform.ask"]
    n_include_web_store_h__cws_item_id["web_store.cws_item_id"]
    n_gui_bui_shared_h__addon_launch["bui_shared.addon_launch"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__settings_exts_changed["bui_shared.settings_exts_changed"]
    n_include_web_store_h__cws_crx_url["web_store.cws_crx_url"]
    n_gui_bui_addons_c__addons_store_click --> n_gui_bui_addons_c__addons_remove
    n_gui_bui_addons_c__addons_store_click --> n_gui_bui_addons_c__addons_store_state
    n_gui_bui_addons_c__addons_from_page --> n_gui_bui_addons_c__addons_enable
    n_gui_bui_addons_c__addons_from_page --> n_gui_bui_addons_c__addons_remove
    n_gui_bui_addons_c__addons_enable -.-> n_gui_bui_shared_h__ext_reload
    n_gui_bui_addons_c__addons_remove -.-> n_gui_bui_shared_h__ext_reload
    n_gui_bui_addons_c__addons_remove -.-> n_include_ext_pin_h__xpn_drop
    n_gui_bui_addons_c__addons_free -.-> n_src_shims_storage_js__drop
    n_gui_bui_addons_c__addons_offer_file -.-> n_gui_bui_shared_h__read_file_bounded
    n_gui_bui_addons_c__addons_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_press -.-> n_include_ext_prompt_h__act
    n_gui_bui_addons_c__addons_press -.-> n_include_ext_prompt_h__xpr_hit
    n_gui_bui_addons_c__addons_press -.-> n_src_shims_storage_js__drop
    n_gui_bui_addons_c__addons_hover -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_hover -.-> n_include_ext_prompt_h__xpr_hit
    n_gui_bui_addons_c__addons_escape -.-> n_include_ext_prompt_h__act
    n_gui_bui_addons_c__addons_deliver -.-> n_src_shims_clone_js__fail
    n_gui_bui_addons_c__addons_deliver -.-> n_src_shims_platform_js__ask
    n_gui_bui_addons_c__addons_store_state -.-> n_include_web_store_h__cws_item_id
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__addon_launch
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_addons_c__addons_store_click -.-> n_gui_bui_shared_h__settings_exts_changed
    n_gui_bui_addons_c__addons_store_click -.-> n_include_web_store_h__cws_crx_url
```

## Structs

<a id="addons_ui"></a>

### `addons_ui`

`struct` | [gui/bui_addons.c:26](../../gui/bui_addons.c#L26)

```c
struct addons_ui
```

---

## Functions

<a id="addons_list"></a>

### `addons_list`

`function` | [gui/bui_addons.c:60](../../gui/bui_addons.c#L60)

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

`function` | [gui/bui_addons.c:235](../../gui/bui_addons.c#L235)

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

`function` | [gui/bui_addons.c:248](../../gui/bui_addons.c#L248)

```c
addons_removed addons_remove(browser_window *w, const ext_entry *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `e` | `ext_entry *` |  |  |

*Calls:* [`ext_reload`](gui.bui_shared.h.md#ext_reload), [`xpn_drop`](include.ext_pin.h.md#xpn_drop)

*Called by:* [`addons_from_page`](#addons_from_page), [`addons_store_click`](#addons_store_click)

---

<a id="addons_free"></a>

### `addons_free`

`function` | [gui/bui_addons.c:318](../../gui/bui_addons.c#L318)

```c
void addons_free(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`drop`](src.shims.storage.js.md#drop)

---

<a id="addons_offer"></a>

### `addons_offer`

`function` | [gui/bui_addons.c:382](../../gui/bui_addons.c#L382)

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

> **Inherited:** Documentation from [`addons_offer`](#addons_offer) (gui/bui_shared.h:61).

---

<a id="addons_offer_file"></a>

### `addons_offer_file`

`function` | [gui/bui_addons.c:386](../../gui/bui_addons.c#L386)

```c
int addons_offer_file(browser_window *w, const char *path, const char **why)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `path` | `char *` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`read_file_bounded`](gui.bui_shared.h.md#read_file_bounded)

---

<a id="addons_press"></a>

### `addons_press`

`function` | [gui/bui_addons.c:445](../../gui/bui_addons.c#L445)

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

> **Inherited:** Documentation from [`addons_press`](#addons_press) (gui/bui_shared.h:65).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`act`](include.ext_prompt.h.md#act), [`xpr_hit`](include.ext_prompt.h.md#xpr_hit), [`drop`](src.shims.storage.js.md#drop)

---

<a id="addons_hover"></a>

### `addons_hover`

`function` | [gui/bui_addons.c:457](../../gui/bui_addons.c#L457)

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

> **Inherited:** Documentation from [`addons_hover`](#addons_hover) (gui/bui_shared.h:66).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`xpr_hit`](include.ext_prompt.h.md#xpr_hit)

---

<a id="addons_escape"></a>

### `addons_escape`

`function` | [gui/bui_addons.c:465](../../gui/bui_addons.c#L465)

```c
int addons_escape(browser_window *w)
```

css_cursor, -1 not over the panel

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`addons_escape`](#addons_escape) (gui/bui_shared.h:67).

*Calls:* [`act`](include.ext_prompt.h.md#act)

---

<a id="addons_deliver"></a>

### `addons_deliver`

`function` | [gui/bui_addons.c:478](../../gui/bui_addons.c#L478)

```c
int addons_deliver(browser_window *w, fetch_job *j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Calls:* [`fail`](src.shims.clone.js.md#fail), [`ask`](src.shims.platform.js.md#ask)

---

<a id="addons_store_state"></a>

### `addons_store_state`

`function` | [gui/bui_addons.c:525](../../gui/bui_addons.c#L525)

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

`function` | [gui/bui_addons.c:531](../../gui/bui_addons.c#L531)

```c
void addons_store_click(browser_window *w)
```

store chip: 0 none, 1 add, 2 remove

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`addons_store_click`](#addons_store_click) (gui/bui_shared.h:73).

*Calls:* [`addons_remove`](#addons_remove), [`addons_store_state`](#addons_store_state), [`addon_launch`](gui.bui_shared.h.md#addon_launch), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`settings_exts_changed`](gui.bui_shared.h.md#settings_exts_changed), [`cws_crx_url`](include.web_store.h.md#cws_crx_url), [`cws_item_id`](include.web_store.h.md#cws_item_id), [`browser_set_status`](src.browser.c.md#browser_set_status), [`fail`](src.shims.clone.js.md#fail), [`drop`](src.shims.storage.js.md#drop), [`show`](src.shims.top_layer.js.md#show) and 1 more

---

<a id="addons_from_page"></a>

### `addons_from_page`

`function` | [gui/bui_addons.c:552](../../gui/bui_addons.c#L552)

```c
void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)
```

the same, from the disk

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `page` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`addons_from_page`](#addons_from_page) (gui/bui_shared.h:63).

*Calls:* [`addons_enable`](#addons_enable), [`addons_remove`](#addons_remove), [`settings_exts_changed`](gui.bui_shared.h.md#settings_exts_changed), [`aap_origin_ok`](include.addon_api.h.md#aap_origin_ok), [`aap_parse`](include.addon_api.h.md#aap_parse)

---

<a id="addons_step"></a>

### `addons_step`

`function` | [gui/bui_addons.c:584](../../gui/bui_addons.c#L584)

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

> **Inherited:** Documentation from [`addons_step`](#addons_step) (gui/bui_shared.h:68).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="addons_paint"></a>

### `addons_paint`

`function` | [gui/bui_addons.c:635](../../gui/bui_addons.c#L635)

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

`function` | [gui/bui_addons.c:675](../../gui/bui_addons.c#L675)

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

`macro` | [gui/bui_addons.c:22](../../gui/bui_addons.c#L22)

```c
#define PKG_MAX
```

---

<a id="addon_step_ms"></a>

### `ADDON_STEP_MS`

`macro` | [gui/bui_addons.c:23](../../gui/bui_addons.c#L23)

```c
#define ADDON_STEP_MS
```

---

<a id="addon_msg_max"></a>

### `ADDON_MSG_MAX`

`macro` | [gui/bui_addons.c:24](../../gui/bui_addons.c#L24)

```c
#define ADDON_MSG_MAX
```

how often a download tells the page and the panel its progress

---

<a id="pins_id"></a>

### `PINS_ID`

`macro` | [gui/bui_addons.c:147](../../gui/bui_addons.c#L147)

```c
#define PINS_ID
```

---
