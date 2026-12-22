# `gui/bui_events.c`

> Source: [gui/bui_events.c:1](../../gui/bui_events.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`save_current_page`](#save_current_page), [`preview_drop`](#preview_drop), [`preview_step`](#preview_step), [`deliver_fetch_result`](#deliver_fetch_result), [`it`](#it), [`drain_fetch_results`](#drain_fetch_results), [`toggle_choice`](#toggle_choice), [`submit_form_now`](#submit_form_now), [`toggle_reader`](#toggle_reader), [`reopen_closed_tab`](#reopen_closed_tab), [`open_site_panel`](#open_site_panel), [`menu_activate`](#menu_activate), [`site_panel_now`](#site_panel_now), [`site_panel_act`](#site_panel_act), [`chrome_view_fill`](#chrome_view_fill), [`redraw`](#redraw), [`resizes`](#resizes), [`wl_array_for_each`](#wl_array_for_each)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_events_c__save_current_page(["save_current_page"])
    n_gui_bui_events_c__redraw(["redraw"])
    n_gui_bui_events_c__preview_step(["preview_step"])
    n_gui_bui_events_c__preview_drop(["preview_drop"])
    n_gui_bui_events_c__deliver_fetch_result(["deliver_fetch_result"])
    n_gui_bui_events_c__drain_fetch_results(["drain_fetch_results"])
    n_gui_bui_events_c__menu_activate(["menu_activate"])
    n_gui_bui_events_c__open_site_panel(["open_site_panel"])
    n_gui_bui_events_c__reopen_closed_tab(["reopen_closed_tab"])
    n_gui_bui_events_c__toggle_reader(["toggle_reader"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_shared_h__fetch_job_free["bui_shared.fetch_job_free"]
    n_gui_bui_nav_c__gui_navigate["bui_nav.gui_navigate"]
    n_gui_bui_shared_h__do_load["bui_shared.do_load"]
    n_gui_bui_shared_h__do_load_as["bui_shared.do_load_as"]
    n_gui_bui_shared_h__fonts_drop["bui_shared.fonts_drop"]
    n_gui_bui_shared_h__load_launch["bui_shared.load_launch"]
    n_gui_bui_shared_h__render_apply["bui_shared.render_apply"]
    n_gui_bui_shared_h__settings_offer_extension["bui_shared.settings_offer_extension"]
    n_gui_bui_shared_h__show_fetch_error["bui_shared.show_fetch_error"]
    n_src_secure_fetch_c__sf_resolve_redirect["secure_fetch.sf_resolve_redirect"]
    n_gui_bui_events_c__save_current_page --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__preview_step --> n_gui_bui_events_c__preview_drop
    n_gui_bui_events_c__deliver_fetch_result --> n_gui_bui_events_c__preview_drop
    n_gui_bui_events_c__deliver_fetch_result --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__drain_fetch_results --> n_gui_bui_events_c__deliver_fetch_result
    n_gui_bui_events_c__drain_fetch_results --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__open_site_panel
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__reopen_closed_tab
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__toggle_reader
    n_gui_bui_events_c__save_current_page -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_events_c__save_current_page -.-> n_src_browser_c__browser_set_status
    n_gui_bui_events_c__preview_drop -.-> n_gui_bui_shared_h__fetch_job_free
    n_gui_bui_events_c__preview_step -.-> n_gui_bui_shared_h__fetch_job_free
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_nav_c__gui_navigate
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__do_load
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__do_load_as
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__fonts_drop
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__load_launch
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__render_apply
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__settings_offer_extension
    n_gui_bui_events_c__deliver_fetch_result -.-> n_gui_bui_shared_h__show_fetch_error
    n_gui_bui_events_c__deliver_fetch_result -.-> n_src_browser_c__browser_set_status
    n_gui_bui_events_c__deliver_fetch_result -.-> n_src_secure_fetch_c__sf_resolve_redirect
```

## Functions

<a id="save_current_page"></a>

### `save_current_page`

`function` | [gui/bui_events.c:89](../../gui/bui_events.c#L89)

```c
void save_current_page(browser_window *w)
```

Ctrl+S: save the current page's cached source to ~/Downloads/freedom.

No network round-trip -- the bytes already in the page cache are written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](#redraw), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="preview_drop"></a>

### `preview_drop`

`function` | [gui/bui_events.c:140](../../gui/bui_events.c#L140)

```c
void preview_drop(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`fetch_job_free`](gui.bui_shared.h.md#fetch_job_free)

*Called by:* [`deliver_fetch_result`](#deliver_fetch_result), [`preview_step`](#preview_step)

---

<a id="preview_step"></a>

### `preview_step`

`function` | [gui/bui_events.c:146](../../gui/bui_events.c#L146)

```c
int preview_step(browser_window *w, uint64_t now)
```

Shows a held first paint once the page had its chance to complete.

Returns the ms left, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Calls:* [`preview_drop`](#preview_drop), [`fetch_job_free`](gui.bui_shared.h.md#fetch_job_free)

---

<a id="deliver_fetch_result"></a>

### `deliver_fetch_result`

`function` | [gui/bui_events.c:214](../../gui/bui_events.c#L214)

```c
void deliver_fetch_result(browser_window *w, fetch_job *j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

*Calls:* [`preview_drop`](#preview_drop), [`redraw`](#redraw), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`do_load`](gui.bui_shared.h.md#do_load), [`do_load_as`](gui.bui_shared.h.md#do_load_as), [`fonts_drop`](gui.bui_shared.h.md#fonts_drop), [`load_launch`](gui.bui_shared.h.md#load_launch), [`now_ms`](gui.bui_shared.h.md#now_ms), [`render_apply`](gui.bui_shared.h.md#render_apply), [`settings_offer_extension`](gui.bui_shared.h.md#settings_offer_extension), [`show_fetch_error`](gui.bui_shared.h.md#show_fetch_error), [`browser_set_status`](src.browser.c.md#browser_set_status) and 1 more

*Called by:* [`drain_fetch_results`](#drain_fetch_results)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_events.c:310](../../gui/bui_events.c#L310)

```c
* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_load.` |  |  |

**Returns:** `* the one can replace`

---

<a id="drain_fetch_results"></a>

### `drain_fetch_results`

`function` | [gui/bui_events.c:332](../../gui/bui_events.c#L332)

```c
void drain_fetch_results(browser_window *w)
```

Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are atomic).

Called when the loop sees the fetch pipe readable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`deliver_fetch_result`](#deliver_fetch_result), [`redraw`](#redraw), [`ext_panel_deliver`](gui.bui_shared.h.md#ext_panel_deliver), [`fetch_job_free`](gui.bui_shared.h.md#fetch_job_free), [`nt_route`](src.nav_token.c.md#nt_route)

---

<a id="toggle_choice"></a>

### `toggle_choice`

`function` | [gui/bui_events.c:380](../../gui/bui_events.c#L380)

```c
void toggle_choice(browser_window *w, const rd_block *ctl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ctl` | `rd_block *` |  |  |

*Calls:* [`find_input_state`](gui.bui_shared.h.md#find_input_state)

---

<a id="submit_form_now"></a>

### `submit_form_now`

`function` | [gui/bui_events.c:413](../../gui/bui_events.c#L413)

```c
void submit_form_now(browser_window *w, const rd_block *rep)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |

*Calls:* [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`do_load_as`](gui.bui_shared.h.md#do_load_as), [`do_submit_post`](gui.bui_shared.h.md#do_submit_post), [`find_input_state`](gui.bui_shared.h.md#find_input_state), [`input_is_editable`](gui.bui_shared.h.md#input_is_editable), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status), [`fm_build`](src.form.c.md#fm_build)

---

<a id="toggle_reader"></a>

### `toggle_reader`

`function` | [gui/bui_events.c:480](../../gui/bui_events.c#L480)

```c
void toggle_reader(browser_window *w)
```

Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author styling/images are gated off, and the content is centered in a reading column.

Shared by the menu item and the Ctrl+D shortcut.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`apply_theme`](gui.bui_shared.h.md#apply_theme), [`now_ms`](gui.bui_shared.h.md#now_ms), [`profile_sync`](gui.bui_shared.h.md#profile_sync), [`render_current`](gui.bui_shared.h.md#render_current), [`browser_set_status`](src.browser.c.md#browser_set_status)

*Called by:* [`menu_activate`](#menu_activate)

---

<a id="reopen_closed_tab"></a>

### `reopen_closed_tab`

`function` | [gui/bui_events.c:491](../../gui/bui_events.c#L491)

```c
void reopen_closed_tab(browser_window *w)
```

Ctrl+Shift+T and the menu: reopens the most recently closed tab.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_new`](gui.bui_shared.h.md#tab_new), [`browser_set_status`](src.browser.c.md#browser_set_status)

*Called by:* [`menu_activate`](#menu_activate)

---

<a id="open_site_panel"></a>

### `open_site_panel`

`function` | [gui/bui_events.c:498](../../gui/bui_events.c#L498)

```c
void open_site_panel(browser_window *w)
```

The identity badge and the menu: opens the site information panel (spec/site_panel.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](#menu_activate)

---

<a id="menu_activate"></a>

### `menu_activate`

`function` | [gui/bui_events.c:518](../../gui/bui_events.c#L518)

```c
void menu_activate(browser_window *w, int row, am_part part)
```

Runs a row of the application menu (spec/app_menu.md).

The zoom buttons keep the menu open, showing the new level (Firefox); every other action closes it first.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `row` | `int` |  |  |
| `part` | `am_part` |  |  |

*Calls:* [`open_site_panel`](#open_site_panel), [`reopen_closed_tab`](#reopen_closed_tab), [`toggle_reader`](#toggle_reader), [`apply_zoom`](gui.bui_shared.h.md#apply_zoom), [`bookmark_toggle_current`](gui.bui_shared.h.md#bookmark_toggle_current), [`export_pdf`](gui.bui_shared.h.md#export_pdf), [`export_png`](gui.bui_shared.h.md#export_png), [`fip_open_bar`](gui.bui_shared.h.md#fip_open_bar), [`freebug_toggle`](gui.bui_shared.h.md#freebug_toggle), [`open_internal`](gui.bui_shared.h.md#open_internal), [`tab_new`](gui.bui_shared.h.md#tab_new)

---

<a id="site_panel_now"></a>

### `site_panel_now`

`function` | [gui/bui_events.c:610](../../gui/bui_events.c#L610)

```c
int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)
```

The site identity panel for the page on screen and where it sits (spec/site_panel.md).

Built from live state every time, so it never shows a stale page. 1 on success.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `sp_panel *` |  |  |
| `g` | `sp_geom *` |  |  |

**Returns:** `int`

*Calls:* [`page_host_allowlisted`](gui.bui_shared.h.md#page_host_allowlisted), [`page_js_host_allowlisted`](gui.bui_shared.h.md#page_js_host_allowlisted), [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`chrome_of`](gui.bui_tabs.c.md#chrome_of), [`he_make_line`](src.hostedit.c.md#he_make_line), [`nr_route_for`](src.net_realm.c.md#nr_route_for)

---

<a id="site_panel_act"></a>

### `site_panel_act`

`function` | [gui/bui_events.c:638](../../gui/bui_events.c#L638)

```c
void site_panel_act(browser_window *w, sp_action a)
```

A panel action: add the host to its list and reload so the permission applies now.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `a` | `sp_action` |  |  |

*Calls:* [`add_current_host_to_list`](gui.bui_shared.h.md#add_current_host_to_list), [`load_current`](gui.bui_shared.h.md#load_current)

---

<a id="chrome_view_fill"></a>

### `chrome_view_fill`

`function` | [gui/bui_events.c:645](../../gui/bui_events.c#L645)

```c
void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v)
```

Gathers what the chrome painter shows; titles/loading must hold UI_MAX_TABS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `l` | `chl_layout *` |  |  |
| `titles` | `char **` |  |  |
| `loading` | `int *` |  |  |
| `v` | `bui_chrome_view *` |  |  |

*Calls:* [`bookmark_star_state`](gui.bui_shared.h.md#bookmark_star_state), [`ext_action_fill`](gui.bui_shared.h.md#ext_action_fill), [`ext_panel_action`](gui.bui_shared.h.md#ext_panel_action), [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_title`](gui.bui_shared.h.md#tab_title), [`UI_HOT_PART`](gui.bui_window.h.md#ui_hot_part), [`UI_HOT_TAB`](gui.bui_window.h.md#ui_hot_tab)

---

<a id="redraw"></a>

### `redraw`

`function` | [gui/bui_events.c:852](../../gui/bui_events.c#L852)

```c
void redraw(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ensure_buffer`](gui.bui_shared.h.md#ensure_buffer), [`fonts_sync`](gui.bui_shared.h.md#fonts_sync), [`frag_hold_check`](gui.bui_shared.h.md#frag_hold_check), [`gui_prof_log`](gui.bui_shared.h.md#gui_prof_log), [`gui_prof_now_ms`](gui.bui_shared.h.md#gui_prof_now_ms), [`now_ms`](gui.bui_shared.h.md#now_ms), [`scroll_to_url_fragment`](gui.bui_shared.h.md#scroll_to_url_fragment), [`ss_committed`](include.shm_slots.h.md#ss_committed)

*Called by:* [`deliver_fetch_result`](#deliver_fetch_result), [`drain_fetch_results`](#drain_fetch_results), [`save_current_page`](#save_current_page)

---

<a id="resizes"></a>

### `resizes`

`function` | [gui/bui_events.c:928](../../gui/bui_events.c#L928)

```c
* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `modes` | `a no-op for the other` |  |  |

**Returns:** `* when the window`

---

<a id="wl_array_for_each"></a>

### `wl_array_for_each`

`function` | [gui/bui_events.c:936](../../gui/bui_events.c#L936)

```c
wl_array_for_each(st, states)
```

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_events.c:6](../../gui/bui_events.c#L6)

```c
#define _GNU_SOURCE
```

---
