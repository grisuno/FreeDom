# `gui/bui_ext.c`

> Source: [gui/bui_ext.c:1](../../gui/bui_ext.c#L1) | language `c` | coverage 61.5% | [API index](../index.md)

## Contents

- **Functions:** [`ext_storage_flush`](#ext_storage_flush), [`ext_bg_start`](#ext_bg_start), [`ext_bg_stop`](#ext_bg_stop), [`ext_inject_drop`](#ext_inject_drop), [`ext_inject_lost`](#ext_inject_lost), [`ext_tabs_sync`](#ext_tabs_sync), [`ext_action_clicked`](#ext_action_clicked), [`ext_menu_clicked`](#ext_menu_clicked), [`ext_route_page`](#ext_route_page), [`ext_from_bg`](#ext_from_bg), [`ext_grant_active`](#ext_grant_active), [`ext_window_gone`](#ext_window_gone)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_ext_c__ext_bg_stop(["ext_bg_stop"])
    n_gui_bui_ext_c__ext_storage_flush(["ext_storage_flush"])
    n_gui_bui_ext_c__ext_inject_drop(["ext_inject_drop"])
    n_gui_bui_ext_c__ext_inject_lost(["ext_inject_lost"])
    n_gui_bui_ext_c__ext_tabs_sync(["ext_tabs_sync"])
    n_gui_bui_ext_c__ext_action_clicked(["ext_action_clicked"])
    n_gui_bui_ext_c__ext_grant_active(["ext_grant_active"])
    n_gui_bui_ext_c__ext_menu_clicked(["ext_menu_clicked"])
    n_src_ext_api_c__xa_storage_dump["ext_api.xa_storage_dump"]
    n_src_ext_persist_c__xp_save["ext_persist.xp_save"]
    n_gui_bui_ext_c__ext_bg_start(["ext_bg_start"])
    n_gui_bui_shared_h__ext_gate_set["bui_shared.ext_gate_set"]
    n_gui_bui_shared_h__ext_icons_free["bui_shared.ext_icons_free"]
    n_src_ext_api_c__xa_menu_clicked["ext_api.xa_menu_clicked"]
    n_gui_bui_ext_c__ext_window_gone(["ext_window_gone"])
    n_src_ext_msg_c__xm_gone["ext_msg.xm_gone"]
    n_gui_bui_ext_c__ext_bg_stop --> n_gui_bui_ext_c__ext_storage_flush
    n_gui_bui_ext_c__ext_inject_drop --> n_gui_bui_ext_c__ext_inject_lost
    n_gui_bui_ext_c__ext_inject_drop --> n_gui_bui_ext_c__ext_tabs_sync
    n_gui_bui_ext_c__ext_action_clicked --> n_gui_bui_ext_c__ext_grant_active
    n_gui_bui_ext_c__ext_menu_clicked --> n_gui_bui_ext_c__ext_grant_active
    n_gui_bui_ext_c__ext_menu_clicked --> n_gui_bui_ext_c__ext_tabs_sync
    n_gui_bui_ext_c__ext_grant_active --> n_gui_bui_ext_c__ext_tabs_sync
    n_gui_bui_ext_c__ext_storage_flush -.-> n_src_ext_api_c__xa_storage_dump
    n_gui_bui_ext_c__ext_storage_flush -.-> n_src_ext_persist_c__xp_save
    n_gui_bui_ext_c__ext_bg_start -.-> n_gui_bui_shared_h__ext_gate_set
    n_gui_bui_ext_c__ext_bg_stop -.-> n_gui_bui_shared_h__ext_gate_set
    n_gui_bui_ext_c__ext_bg_stop -.-> n_gui_bui_shared_h__ext_icons_free
    n_gui_bui_ext_c__ext_menu_clicked -.-> n_src_ext_api_c__xa_menu_clicked
    n_gui_bui_ext_c__ext_window_gone -.-> n_src_ext_msg_c__xm_gone
```

## Functions

<a id="ext_storage_flush"></a>

### `ext_storage_flush`

`function` | [gui/bui_ext.c:30](../../gui/bui_ext.c#L30)

```c
int ext_storage_flush(browser_window *w, uint64_t now, int force)
```

Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once per FC_EXT_STORAGE_SAVE_MS unless force.

Returns ms until the next save is due, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |
| `force` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_storage_flush`](#ext_storage_flush) (gui/bui_shared.h:1009).

*Calls:* [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump), [`xp_save`](src.ext_persist.c.md#xp_save)

*Called by:* [`ext_bg_stop`](#ext_bg_stop)

---

<a id="ext_bg_start"></a>

### `ext_bg_start`

`function` | [gui/bui_ext.c:48](../../gui/bui_ext.c#L48)

```c
void ext_bg_start(browser_window *w)
```

WebExtension backgrounds and runtime messaging (gui/bui_ext.c, spec/ext_background.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`ext_bg_start`](#ext_bg_start) (gui/bui_shared.h:1003).

*Calls:* [`ext_gate_set`](gui.bui_shared.h.md#ext_gate_set)

---

<a id="ext_bg_stop"></a>

### `ext_bg_stop`

`function` | [gui/bui_ext.c:84](../../gui/bui_ext.c#L84)

```c
void ext_bg_stop(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ext_storage_flush`](#ext_storage_flush), [`ext_gate_set`](gui.bui_shared.h.md#ext_gate_set), [`ext_icons_free`](gui.bui_shared.h.md#ext_icons_free)

---

<a id="ext_inject_drop"></a>

### `ext_inject_drop`

`function` | [gui/bui_ext.c:162](../../gui/bui_ext.c#L162)

```c
int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)
```

Delivery (win_drain): the tab may have navigated since the call was checked.

1: the message is an injection that may not reach this document any more, and its caller has been told.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `ext` | `int` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ext_inject_lost`](#ext_inject_lost), [`ext_tabs_sync`](#ext_tabs_sync)

---

<a id="ext_inject_lost"></a>

### `ext_inject_lost`

`function` | [gui/bui_ext.c:171](../../gui/bui_ext.c#L171)

```c
void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)
```

The window could not take injection message d: nobody will answer it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Called by:* [`ext_inject_drop`](#ext_inject_drop)

---

<a id="ext_tabs_sync"></a>

### `ext_tabs_sync`

`function` | [gui/bui_ext.c:200](../../gui/bui_ext.c#L200)

```c
void ext_tabs_sync(browser_window *w)
```

The window's tabs as the extensions see them, and what changed since the last look as events (spec/ext_background.md 4b, 4c).

Runs every turn of the loop and before a call that reads tabs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ext_grant_active`](#ext_grant_active), [`ext_inject_drop`](#ext_inject_drop), [`ext_menu_clicked`](#ext_menu_clicked)

---

<a id="ext_action_clicked"></a>

### `ext_action_clicked`

`function` | [gui/bui_ext.c:234](../../gui/bui_ext.c#L234)

```c
void ext_action_clicked(browser_window *w, size_t ext)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

*Calls:* [`ext_grant_active`](#ext_grant_active)

---

<a id="ext_menu_clicked"></a>

### `ext_menu_clicked`

`function` | [gui/bui_ext.c:243](../../gui/bui_ext.c#L243)

```c
void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)
```

The user chose an item an extension put in the menu.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |
| `id` | `char *` |  |  |
| `c` | `xu_ctx *` |  |  |

> **Inherited:** Documentation from [`ext_menu_clicked`](#ext_menu_clicked) (gui/bui_shared.h:1279).

*Calls:* [`ext_grant_active`](#ext_grant_active), [`ext_tabs_sync`](#ext_tabs_sync), [`xa_menu_clicked`](src.ext_api.c.md#xa_menu_clicked)

---

<a id="ext_route_page"></a>

### `ext_route_page`

`function` | [gui/bui_ext.c:396](../../gui/bui_ext.c#L396)

```c
void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int frame_id, const tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `tab_uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `tab_url` | `char *` |  |  |
| `frame_id` | `int` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="ext_from_bg"></a>

### `ext_from_bg`

`function` | [gui/bui_ext.c:423](../../gui/bui_ext.c#L423)

```c
void ext_from_bg(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="ext_grant_active"></a>

### `ext_grant_active`

`function` | [gui/bui_ext.c:445](../../gui/bui_ext.c#L445)

```c
void ext_grant_active(browser_window *w, size_t ext)
```

The user invoked ext's action on the page in front: activeTab for that tab (bui_ext.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

> **Inherited:** Documentation from [`ext_grant_active`](#ext_grant_active) (gui/bui_shared.h:1020).

*Calls:* [`ext_tabs_sync`](#ext_tabs_sync)

*Called by:* [`ext_action_clicked`](#ext_action_clicked), [`ext_menu_clicked`](#ext_menu_clicked)

---

<a id="ext_window_gone"></a>

### `ext_window_gone`

`function` | [gui/bui_ext.c:452](../../gui/bui_ext.c#L452)

```c
void ext_window_gone(browser_window *w, uint32_t uid)
```

The node under (lx, ly) of a view laid out at bw x bh (the frame/panel hit-test).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`ext_window_gone`](#ext_window_gone) (gui/bui_shared.h:1075).

*Calls:* [`xm_gone`](src.ext_msg.c.md#xm_gone)

---
