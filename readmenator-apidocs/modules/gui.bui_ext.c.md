# `gui/bui_ext.c`

> Source: [gui/bui_ext.c:1](../../gui/bui_ext.c#L1) | language `c` | coverage 16.7% | [API index](../index.md)

## Contents

- **Functions:** [`ext_bg_start`](#ext_bg_start), [`ext_bg_stop`](#ext_bg_stop), [`ext_route_page`](#ext_route_page), [`ext_from_bg`](#ext_from_bg), [`ext_window_gone`](#ext_window_gone)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_ext_c__ext_window_gone(["ext_window_gone"])
    n_src_ext_msg_c__xm_gone["ext_msg.xm_gone"]
    n_gui_bui_ext_c__ext_window_gone -.-> n_src_ext_msg_c__xm_gone
```

## Functions

<a id="ext_bg_start"></a>

### `ext_bg_start`

`function` | [gui/bui_ext.c:12](../../gui/bui_ext.c#L12)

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

`function` | [gui/bui_ext.c:26](../../gui/bui_ext.c#L26)

```c
void ext_bg_stop(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="ext_route_page"></a>

### `ext_route_page`

`function` | [gui/bui_ext.c:119](../../gui/bui_ext.c#L119)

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

`function` | [gui/bui_ext.c:134](../../gui/bui_ext.c#L134)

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

`function` | [gui/bui_ext.c:154](../../gui/bui_ext.c#L154)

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
