# `gui/bui_ext.c`

> Source: [gui/bui_ext.c:1](../../gui/bui_ext.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

## Contents

- **Functions:** [`ext_storage_flush`](#ext_storage_flush), [`ext_bg_start`](#ext_bg_start), [`ext_bg_stop`](#ext_bg_stop), [`ext_route_page`](#ext_route_page), [`ext_from_bg`](#ext_from_bg), [`ext_window_gone`](#ext_window_gone)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_ext_c__ext_bg_stop(["ext_bg_stop"])
    n_gui_bui_ext_c__ext_storage_flush(["ext_storage_flush"])
    n_src_ext_api_c__xa_storage_dump["ext_api.xa_storage_dump"]
    n_src_ext_persist_c__xp_save["ext_persist.xp_save"]
    n_gui_bui_ext_c__ext_window_gone(["ext_window_gone"])
    n_src_ext_msg_c__xm_gone["ext_msg.xm_gone"]
    n_gui_bui_ext_c__ext_bg_stop --> n_gui_bui_ext_c__ext_storage_flush
    n_gui_bui_ext_c__ext_storage_flush -.-> n_src_ext_api_c__xa_storage_dump
    n_gui_bui_ext_c__ext_storage_flush -.-> n_src_ext_persist_c__xp_save
    n_gui_bui_ext_c__ext_window_gone -.-> n_src_ext_msg_c__xm_gone
```

## Functions

<a id="ext_storage_flush"></a>

### `ext_storage_flush`

`function` | [gui/bui_ext.c:29](../../gui/bui_ext.c#L29)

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

> **Inherited:** Documentation from [`ext_storage_flush`](#ext_storage_flush) (gui/bui_shared.h:546).

*Calls:* [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump), [`xp_save`](src.ext_persist.c.md#xp_save)

*Called by:* [`ext_bg_stop`](#ext_bg_stop)

---

<a id="ext_bg_start"></a>

### `ext_bg_start`

`function` | [gui/bui_ext.c:47](../../gui/bui_ext.c#L47)

```c
void ext_bg_start(browser_window *w)
```

WebExtension backgrounds and runtime messaging (gui/bui_ext.c, spec/ext_background.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`ext_bg_start`](#ext_bg_start) (gui/bui_shared.h:542).

---

<a id="ext_bg_stop"></a>

### `ext_bg_stop`

`function` | [gui/bui_ext.c:61](../../gui/bui_ext.c#L61)

```c
void ext_bg_stop(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ext_storage_flush`](#ext_storage_flush)

---

<a id="ext_route_page"></a>

### `ext_route_page`

`function` | [gui/bui_ext.c:185](../../gui/bui_ext.c#L185)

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

`function` | [gui/bui_ext.c:200](../../gui/bui_ext.c#L200)

```c
void ext_from_bg(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="ext_window_gone"></a>

### `ext_window_gone`

`function` | [gui/bui_ext.c:220](../../gui/bui_ext.c#L220)

```c
void ext_window_gone(browser_window *w, uint32_t uid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

*Calls:* [`xm_gone`](src.ext_msg.c.md#xm_gone)

---
