# `gui/bui_tabs.c`

> Source: [gui/bui_tabs.c:1](../../gui/bui_tabs.c#L1) | language `c` | coverage 63.3% | [API index](../index.md)

## Contents

- **Functions:** [`arrives`](#arrives), [`strcmp`](#strcmp), [`resolve`](#resolve), [`tab_save`](#tab_save), [`tab_restore`](#tab_restore), [`tabs_sleep`](#tabs_sleep), [`tab_wake`](#tab_wake), [`tab_ctx_release`](#tab_ctx_release), [`tab_switch`](#tab_switch), [`tab_new_as`](#tab_new_as), [`uitab_close`](#uitab_close), [`chrome_of`](#chrome_of), [`tab_move`](#tab_move), [`tab_title`](#tab_title), [`toolbar_top`](#toolbar_top), [`content_geometry`](#content_geometry), [`content_margin_x`](#content_margin_x), [`root_cap`](#root_cap), [`content_width`](#content_width), [`html_center_offset`](#html_center_offset), [`content_left`](#content_left), [`scrollbar_metrics`](#scrollbar_metrics), [`scrollbar_drag_to`](#scrollbar_drag_to), [`scrollbar_hot`](#scrollbar_hot), [`draw_scrollbar`](#draw_scrollbar), [`chrome_hot_at`](#chrome_hot_at), [`hot_actionable`](#hot_actionable), [`menu_layout_of`](#menu_layout_of)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_tabs_c__tabs_sleep(["tabs_sleep"])
    n_gui_bui_tabs_c__tab_restore(["tab_restore"])
    n_gui_bui_tabs_c__tab_save(["tab_save"])
    n_gui_bui_tabs_c__tab_switch(["tab_switch"])
    n_gui_bui_tabs_c__tab_wake(["tab_wake"])
    n_gui_bui_tabs_c__tab_new_as(["tab_new_as"])
    n_gui_bui_tabs_c__uitab_close(["uitab_close"])
    n_gui_bui_tabs_c__tab_ctx_release(["tab_ctx_release"])
    n_gui_bui_tabs_c__content_geometry(["content_geometry"])
    n_gui_bui_tabs_c__toolbar_top(["toolbar_top"])
    n_gui_bui_tabs_c__content_width(["content_width"])
    n_gui_bui_tabs_c__root_cap(["root_cap"])
    n_gui_bui_tabs_c__html_center_offset(["html_center_offset"])
    n_gui_bui_tabs_c__content_left(["content_left"])
    n_gui_bui_tabs_c__content_margin_x(["content_margin_x"])
    n_gui_bui_tabs_c__scrollbar_metrics(["scrollbar_metrics"])
    n_gui_bui_tabs_c__scrollbar_drag_to(["scrollbar_drag_to"])
    n_gui_bui_tabs_c__scrollbar_hot(["scrollbar_hot"])
    n_gui_bui_tabs_c__draw_scrollbar(["draw_scrollbar"])
    n_gui_bui_tabs_c__chrome_hot_at(["chrome_hot_at"])
    n_gui_bui_tabs_c__chrome_of(["chrome_of"])
    n_gui_bui_tabs_c__menu_layout_of(["menu_layout_of"])
    n_gui_bui_tabs_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_gui_bui_shared_h__clear_doc["bui_shared.clear_doc"]
    n_gui_bui_tabs_c__tabs_sleep --> n_gui_bui_tabs_c__tab_restore
    n_gui_bui_tabs_c__tabs_sleep --> n_gui_bui_tabs_c__tab_save
    n_gui_bui_tabs_c__tab_switch --> n_gui_bui_tabs_c__tab_restore
    n_gui_bui_tabs_c__tab_switch --> n_gui_bui_tabs_c__tab_save
    n_gui_bui_tabs_c__tab_switch --> n_gui_bui_tabs_c__tab_wake
    n_gui_bui_tabs_c__tab_new_as --> n_gui_bui_tabs_c__tab_save
    n_gui_bui_tabs_c__uitab_close --> n_gui_bui_tabs_c__tab_ctx_release
    n_gui_bui_tabs_c__uitab_close --> n_gui_bui_tabs_c__tab_restore
    n_gui_bui_tabs_c__uitab_close --> n_gui_bui_tabs_c__tab_switch
    n_gui_bui_tabs_c__uitab_close --> n_gui_bui_tabs_c__tab_wake
    n_gui_bui_tabs_c__content_geometry --> n_gui_bui_tabs_c__toolbar_top
    n_gui_bui_tabs_c__content_width --> n_gui_bui_tabs_c__root_cap
    n_gui_bui_tabs_c__html_center_offset --> n_gui_bui_tabs_c__root_cap
    n_gui_bui_tabs_c__content_left --> n_gui_bui_tabs_c__content_margin_x
    n_gui_bui_tabs_c__content_left --> n_gui_bui_tabs_c__html_center_offset
    n_gui_bui_tabs_c__scrollbar_metrics --> n_gui_bui_tabs_c__content_geometry
    n_gui_bui_tabs_c__scrollbar_drag_to --> n_gui_bui_tabs_c__content_geometry
    n_gui_bui_tabs_c__scrollbar_drag_to --> n_gui_bui_tabs_c__scrollbar_metrics
    n_gui_bui_tabs_c__scrollbar_hot --> n_gui_bui_tabs_c__scrollbar_metrics
    n_gui_bui_tabs_c__draw_scrollbar --> n_gui_bui_tabs_c__scrollbar_hot
    n_gui_bui_tabs_c__draw_scrollbar --> n_gui_bui_tabs_c__scrollbar_metrics
    n_gui_bui_tabs_c__chrome_hot_at --> n_gui_bui_tabs_c__chrome_of
    n_gui_bui_tabs_c__menu_layout_of --> n_gui_bui_tabs_c__chrome_of
    n_gui_bui_tabs_c___GNU_SOURCE -.-> n_gui_bui_shared_h__clear_doc
```

## Functions

<a id="arrives"></a>

### `arrives`

`function` | [gui/bui_tabs.c:44](../../gui/bui_tabs.c#L44)

```c
* on screen until the result arrives (deliver_fetch_result renders it). about:blank * and local ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `deliver_fetch_result renders` |  |  |

**Returns:** `* on screen until the result`

*Calls:* [`addons_offer_file`](gui.bui_shared.h.md#addons_offer_file), [`build_file_origin`](gui.bui_shared.h.md#build_file_origin), [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`do_load`](gui.bui_shared.h.md#do_load), [`fetch_launch`](gui.bui_shared.h.md#fetch_launch), [`is_https_url`](gui.bui_shared.h.md#is_https_url), [`is_overlay_http_url`](gui.bui_shared.h.md#is_overlay_http_url), [`nav_supersede`](gui.bui_shared.h.md#nav_supersede), [`now_ms`](gui.bui_shared.h.md#now_ms), [`prepare_fetch`](gui.bui_shared.h.md#prepare_fetch), [`read_file`](gui.bui_shared.h.md#read_file), [`remember_visit`](gui.bui_shared.h.md#remember_visit) and 11 more

---

<a id="strcmp"></a>

### `strcmp`

`function` | [gui/bui_tabs.c:112](../../gui/bui_tabs.c#L112)

```c
&& strcmp(auth_host_buf, w->auth_host) != 0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `auth_host` | `w->` |  |  |

**Returns:** `&&`

---

<a id="resolve"></a>

### `resolve`

`function` | [gui/bui_tabs.c:193](../../gui/bui_tabs.c#L193)

```c
* origin so its relative references and local images resolve (confined to the * document's directory) -- a local page "acts like https" for resolution. */ clear_doc(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `directory` | `confined to the * document's` |  |  |

**Returns:** `* origin so its relative references and images`

---

<a id="tab_save"></a>

### `tab_save`

`function` | [gui/bui_tabs.c:242](../../gui/bui_tabs.c#L242)

```c
void tab_save(browser_window *w)
```

Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same allocations; the live fields are overwritten by tab_restore before anything is freed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`debug_on_screen`](gui.bui_shared.h.md#debug_on_screen), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`tab_new_as`](#tab_new_as), [`tab_switch`](#tab_switch), [`tabs_sleep`](#tabs_sleep)

---

<a id="tab_restore"></a>

### `tab_restore`

`function` | [gui/bui_tabs.c:276](../../gui/bui_tabs.c#L276)

```c
void tab_restore(browser_window *w)
```

Loads the active tab's slot into the live fields (the inverse move).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`debug_on_screen`](gui.bui_shared.h.md#debug_on_screen), [`set_doc`](gui.bui_shared.h.md#set_doc), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`tab_switch`](#tab_switch), [`tabs_sleep`](#tabs_sleep), [`uitab_close`](#uitab_close)

---

<a id="tabs_sleep"></a>

### `tabs_sleep`

`function` | [gui/bui_tabs.c:330](../../gui/bui_tabs.c#L330)

```c
void tabs_sleep(browser_window *w)
```

Every page, for a window that is being locked (spec/profile.md 7).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`tab_restore`](#tab_restore), [`tab_save`](#tab_save)

---

<a id="tab_wake"></a>

### `tab_wake`

`function` | [gui/bui_tabs.c:348](../../gui/bui_tabs.c#L348)

```c
void tab_wake(browser_window *w)
```

The tab in front loads again the page the lock closed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`do_load`](gui.bui_shared.h.md#do_load)

*Called by:* [`tab_switch`](#tab_switch), [`uitab_close`](#uitab_close)

---

<a id="tab_ctx_release"></a>

### `tab_ctx_release`

`function` | [gui/bui_tabs.c:369](../../gui/bui_tabs.c#L369)

```c
void tab_ctx_release(tab_ctx *c)
```

Frees a parked (inactive) tab's owned state.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `tab_ctx *` |  |  |

*Calls:* [`fetch_job_free`](gui.bui_shared.h.md#fetch_job_free), [`field_states_free`](gui.bui_shared.h.md#field_states_free), [`live_release`](gui.bui_shared.h.md#live_release)

*Called by:* [`uitab_close`](#uitab_close)

---

<a id="tab_switch"></a>

### `tab_switch`

`function` | [gui/bui_tabs.c:408](../../gui/bui_tabs.c#L408)

```c
void tab_switch(browser_window *w, int idx)
```

Brings tab idx to the foreground (no network: the cached doc is restored).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `idx` | `int` |  |  |

*Calls:* [`ext_panel_close`](gui.bui_shared.h.md#ext_panel_close), [`fip_close_bar`](gui.bui_shared.h.md#fip_close_bar), [`freebug_panes_invalidate`](gui.bui_shared.h.md#freebug_panes_invalidate), [`freebug_redraw`](gui.bui_shared.h.md#freebug_redraw), [`picker_cancel`](gui.bui_shared.h.md#picker_cancel), [`redraw`](gui.bui_shared.h.md#redraw), [`star_close`](gui.bui_shared.h.md#star_close), [`tab_restore`](#tab_restore), [`tab_save`](#tab_save), [`tab_wake`](#tab_wake), [`browser_set_url_bar`](src.browser.c.md#browser_set_url_bar)

*Called by:* [`uitab_close`](#uitab_close)

---

<a id="tab_new_as"></a>

### `tab_new_as`

`function` | [gui/bui_tabs.c:437](../../gui/bui_tabs.c#L437)

```c
void tab_new_as(browser_window *w, const char *url, uint32_t uid)
```

tab_new with the window id promised for it (0: the next one).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `uid` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`tab_new_as`](#tab_new_as) (gui/bui_shared.h:367).

*Calls:* [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`do_load`](gui.bui_shared.h.md#do_load), [`drop_repl_worker`](gui.bui_shared.h.md#drop_repl_worker), [`fip_close_bar`](gui.bui_shared.h.md#fip_close_bar), [`now_ms`](gui.bui_shared.h.md#now_ms), [`picker_cancel`](gui.bui_shared.h.md#picker_cancel), [`redraw`](gui.bui_shared.h.md#redraw), [`set_doc`](gui.bui_shared.h.md#set_doc), [`star_close`](gui.bui_shared.h.md#star_close), [`tab_save`](#tab_save), [`browser_init`](src.browser.c.md#browser_init), [`browser_set_status`](src.browser.c.md#browser_set_status) and 2 more

---

<a id="uitab_close"></a>

### `uitab_close`

`function` | [gui/bui_tabs.c:484](../../gui/bui_tabs.c#L484)

```c
void uitab_close(browser_window *w, int idx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `idx` | `int` |  |  |

*Calls:* [`drop_repl_worker`](gui.bui_shared.h.md#drop_repl_worker), [`ext_window_gone`](gui.bui_shared.h.md#ext_window_gone), [`fip_close_bar`](gui.bui_shared.h.md#fip_close_bar), [`live_release`](gui.bui_shared.h.md#live_release), [`redraw`](gui.bui_shared.h.md#redraw), [`tab_index_of_uid`](gui.bui_shared.h.md#tab_index_of_uid), [`win_enqueue`](gui.bui_shared.h.md#win_enqueue), [`tab_ctx_release`](#tab_ctx_release), [`tab_restore`](#tab_restore), [`tab_switch`](#tab_switch), [`tab_wake`](#tab_wake), [`browser_closed_push`](src.browser.c.md#browser_closed_push) and 1 more

---

<a id="chrome_of"></a>

### `chrome_of`

`function` | [gui/bui_tabs.c:543](../../gui/bui_tabs.c#L543)

```c
chl_layout chrome_of(const browser_window *w)
```

The chrome geometry for the window as it is now (spec/chrome_layout.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `chl_layout`

*Calls:* [`addons_store_state`](gui.bui_shared.h.md#addons_store_state), [`chrome_hidden`](gui.bui_shared.h.md#chrome_hidden), [`ext_action_count`](gui.bui_shared.h.md#ext_action_count), [`chl_compute`](src.chrome_layout.c.md#chl_compute)

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now), [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press), [`chrome_hot_at`](#chrome_hot_at), [`menu_layout_of`](#menu_layout_of)

---

<a id="tab_move"></a>

### `tab_move`

`function` | [gui/bui_tabs.c:557](../../gui/bui_tabs.c#L557)

```c
void tab_move(browser_window *w, int from, int to)
```

Moves tab [`from`](include.smooth_scroll.h.md#from) to slot `to`; the others shift (chl_move_index is the one remapping).

The live tab's fields stay in the window: only the parked slots and the active index move.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `from` | `int` |  |  |
| `to` | `int` |  |  |

---

<a id="tab_title"></a>

### `tab_title`

`function` `const` | [gui/bui_tabs.c:584](../../gui/bui_tabs.c#L584)

```c
const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)
```

Title shown on a tab: the page title, else the URL, else a placeholder.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `i` | `int` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="toolbar_top"></a>

### `toolbar_top`

`function` | [gui/bui_tabs.c:611](../../gui/bui_tabs.c#L611)

```c
double toolbar_top(const browser_window *w)
```

Top of the toolbar: under the tab strip, which is always reserved.

The whole content area derives from this, so adding the strip reflows everything below it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Calls:* [`chrome_hidden`](gui.bui_shared.h.md#chrome_hidden)

*Called by:* [`content_geometry`](#content_geometry)

---

<a id="content_geometry"></a>

### `content_geometry`

`function` | [gui/bui_tabs.c:616](../../gui/bui_tabs.c#L616)

```c
void content_geometry(const browser_window *w, double *top, double *height)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `top` | `double *` |  |  |
| `height` | `double *` |  |  |

*Calls:* [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`toolbar_top`](#toolbar_top)

*Called by:* [`scrollbar_drag_to`](#scrollbar_drag_to), [`scrollbar_metrics`](#scrollbar_metrics)

---

<a id="content_margin_x"></a>

### `content_margin_x`

`function` | [gui/bui_tabs.c:650](../../gui/bui_tabs.c#L650)

```c
double content_margin_x(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`content_left`](#content_left)

---

<a id="root_cap"></a>

### `root_cap`

`function` | [gui/bui_tabs.c:666](../../gui/bui_tabs.c#L666)

```c
double root_cap(const rd_doc *doc)
```

The content width html{max-width} leaves its body: the cap is the root box's, the body's margins are inside it.

Only meaningful with doc->html_max_width > 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`root_cap`](#root_cap) (gui/bui_shared.h:404).

*Called by:* [`content_width`](#content_width), [`html_center_offset`](#html_center_offset)

---

<a id="content_width"></a>

### `content_width`

`function` | [gui/bui_tabs.c:671](../../gui/bui_tabs.c#L671)

```c
double content_width(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Calls:* [`root_cap`](#root_cap)

---

<a id="html_center_offset"></a>

### `html_center_offset`

`function` | [gui/bui_tabs.c:681](../../gui/bui_tabs.c#L681)

```c
double html_center_offset(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Calls:* [`root_cap`](#root_cap)

*Called by:* [`content_left`](#content_left)

---

<a id="content_left"></a>

### `content_left`

`function` | [gui/bui_tabs.c:691](../../gui/bui_tabs.c#L691)

```c
double content_left(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Calls:* [`content_margin_x`](#content_margin_x), [`html_center_offset`](#html_center_offset)

---

<a id="scrollbar_metrics"></a>

### `scrollbar_metrics`

`function` | [gui/bui_tabs.c:699](../../gui/bui_tabs.c#L699)

```c
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y, double *thumb_h)
```

Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.

Returns 0 (and leaves outputs untouched) when the content fits and no scrollbar is needed. content_total_h is the height cached by the last paint; the track spans the content area down to the bottom edge.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `track_x` | `double *` |  |  |
| `track_y` | `double *` |  |  |
| `track_h` | `double *` |  |  |
| `thumb_y` | `double *` |  |  |
| `thumb_h` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`content_geometry`](#content_geometry)

*Called by:* [`draw_scrollbar`](#draw_scrollbar), [`scrollbar_drag_to`](#scrollbar_drag_to), [`scrollbar_hot`](#scrollbar_hot)

---

<a id="scrollbar_drag_to"></a>

### `scrollbar_drag_to`

`function` | [gui/bui_tabs.c:727](../../gui/bui_tabs.c#L727)

```c
void scrollbar_drag_to(browser_window *w)
```

Maps the current pointer Y (less the grab offset) to a scroll offset while the thumb is being dragged, then repaints.

No-op when there is no scrollbar.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`content_geometry`](#content_geometry), [`scrollbar_metrics`](#scrollbar_metrics)

---

<a id="scrollbar_hot"></a>

### `scrollbar_hot`

`function` | [gui/bui_tabs.c:743](../../gui/bui_tabs.c#L743)

```c
int scrollbar_hot(const browser_window *w)
```

The pointer is on the strip the scrollbar takes when it opens.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`scrollbar_metrics`](#scrollbar_metrics)

*Called by:* [`draw_scrollbar`](#draw_scrollbar)

---

<a id="draw_scrollbar"></a>

### `draw_scrollbar`

`function` | [gui/bui_tabs.c:751](../../gui/bui_tabs.c#L751)

```c
void draw_scrollbar(cairo_t *cr, browser_window *w)
```

Over the page, taking no width from it (as Firefox does here): a thin mark of where one is, which opens into a track and a thumb under the pointer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`scrollbar_hot`](#scrollbar_hot), [`scrollbar_metrics`](#scrollbar_metrics)

---

<a id="chrome_hot_at"></a>

### `chrome_hot_at`

`function` | [gui/bui_tabs.c:794](../../gui/bui_tabs.c#L794)

```c
ui_hot chrome_hot_at(const browser_window *w, double px, double py)
```

The chrome part under (px, py), packed with its tab (ui_hot).

Shared by the hover highlight and the cursor shape so they cannot drift from the click hit-test.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `ui_hot`

*Calls:* [`bookmark_star_state`](gui.bui_shared.h.md#bookmark_star_state), [`chrome_of`](#chrome_of), [`chl_hit`](src.chrome_layout.c.md#chl_hit)

---

<a id="hot_actionable"></a>

### `hot_actionable`

`function` | [gui/bui_tabs.c:806](../../gui/bui_tabs.c#L806)

```c
int hot_actionable(const browser_window *w, ui_hot hot)
```

A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would do something: Back/Forward only when there is history.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `hot` | `ui_hot` |  |  |

**Returns:** `int`

*Calls:* [`UI_HOT_PART`](gui.bui_window.h.md#ui_hot_part)

---

<a id="menu_layout_of"></a>

### `menu_layout_of`

`function` | [gui/bui_tabs.c:818](../../gui/bui_tabs.c#L818)

```c
am_layout menu_layout_of(const browser_window *w)
```

The application menu's geometry (spec/app_menu.md): one am_layout for the painter, the pointer and the keyboard, right-aligned under the menu button.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `am_layout`

*Calls:* [`chrome_of`](#chrome_of), [`am_compute`](src.app_menu.c.md#am_compute)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_tabs.c:6](../../gui/bui_tabs.c#L6)

```c
#define _GNU_SOURCE
```

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`set_cache`](gui.bui_shared.h.md#set_cache), [`settings_open`](gui.bui_shared.h.md#settings_open), [`browser_set_url_bar`](src.browser.c.md#browser_set_url_bar)

---
