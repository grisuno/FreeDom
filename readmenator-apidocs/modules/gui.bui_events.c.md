# `gui/bui_events.c`

> Source: [gui/bui_events.c:1](../../gui/bui_events.c#L1) | language `c` | coverage 46.4% | [API index](../index.md)

## Contents

- **Structs:** [`png_buf`](#png_buf)
- **Functions:** [`save_download`](#save_download), [`image_save_png`](#image_save_png), [`save_current_page`](#save_current_page), [`preview_drop`](#preview_drop), [`preview_step`](#preview_step), [`over`](#over), [`deliver_fetch_result`](#deliver_fetch_result), [`it`](#it), [`drain_fetch_results`](#drain_fetch_results), [`toggle_choice`](#toggle_choice), [`form_fields`](#form_fields), [`submit_form_now`](#submit_form_now), [`toggle_reader`](#toggle_reader), [`reopen_closed_tab`](#reopen_closed_tab), [`open_site_panel`](#open_site_panel), [`menu_activate`](#menu_activate), [`site_panel_now`](#site_panel_now), [`site_panel_act`](#site_panel_act), [`chrome_view_fill`](#chrome_view_fill), [`redraw`](#redraw), [`resizes`](#resizes), [`wl_array_for_each`](#wl_array_for_each)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`LOAD_SHIMMER_W`](#load_shimmer_w), [`LOAD_SHIMMER_MS`](#load_shimmer_ms), [`LOAD_TEXT_AFTER_MS`](#load_text_after_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_events_c__save_download(["save_download"])
    n_gui_bui_events_c__redraw(["redraw"])
    n_gui_bui_events_c__image_save_png(["image_save_png"])
    n_gui_bui_events_c__save_current_page(["save_current_page"])
    n_gui_bui_events_c__preview_step(["preview_step"])
    n_gui_bui_events_c__preview_drop(["preview_drop"])
    n_gui_bui_events_c__deliver_fetch_result(["deliver_fetch_result"])
    n_gui_bui_events_c__drain_fetch_results(["drain_fetch_results"])
    n_gui_bui_events_c__submit_form_now(["submit_form_now"])
    n_gui_bui_events_c__form_fields(["form_fields"])
    n_gui_bui_events_c__menu_activate(["menu_activate"])
    n_gui_bui_events_c__open_site_panel(["open_site_panel"])
    n_gui_bui_events_c__reopen_closed_tab(["reopen_closed_tab"])
    n_gui_bui_events_c__toggle_reader(["toggle_reader"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_src_download_c__dl_build_path["download.dl_build_path"]
    n_src_download_c__dl_check_size["download.dl_check_size"]
    n_src_download_c__dl_pick_name["download.dl_pick_name"]
    n_gui_bui_shared_h__png_encode["bui_shared.png_encode"]
    n_gui_bui_events_c__save_download --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__image_save_png --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__image_save_png --> n_gui_bui_events_c__save_download
    n_gui_bui_events_c__save_current_page --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__save_current_page --> n_gui_bui_events_c__save_download
    n_gui_bui_events_c__preview_step --> n_gui_bui_events_c__preview_drop
    n_gui_bui_events_c__deliver_fetch_result --> n_gui_bui_events_c__preview_drop
    n_gui_bui_events_c__deliver_fetch_result --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__deliver_fetch_result --> n_gui_bui_events_c__save_download
    n_gui_bui_events_c__drain_fetch_results --> n_gui_bui_events_c__deliver_fetch_result
    n_gui_bui_events_c__drain_fetch_results --> n_gui_bui_events_c__redraw
    n_gui_bui_events_c__submit_form_now --> n_gui_bui_events_c__form_fields
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__open_site_panel
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__reopen_closed_tab
    n_gui_bui_events_c__menu_activate --> n_gui_bui_events_c__toggle_reader
    n_gui_bui_events_c__save_download -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_events_c__save_download -.-> n_src_browser_c__browser_set_status
    n_gui_bui_events_c__save_download -.-> n_src_download_c__dl_build_path
    n_gui_bui_events_c__save_download -.-> n_src_download_c__dl_check_size
    n_gui_bui_events_c__save_download -.-> n_src_download_c__dl_pick_name
    n_gui_bui_events_c__image_save_png -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_events_c__image_save_png -.-> n_gui_bui_shared_h__png_encode
    n_gui_bui_events_c__image_save_png -.-> n_src_browser_c__browser_set_status
    n_gui_bui_events_c__save_current_page -.-> n_gui_bui_shared_h__now_ms
```

## Structs

<a id="png_buf"></a>

### `png_buf`

`struct` | [gui/bui_events.c:92](../../gui/bui_events.c#L92)

```c
typedef struct png_buf { char *b; size_t n, cap; } png_buf;
```

---

## Functions

<a id="save_download"></a>

### `save_download`

`function` | [gui/bui_events.c:61](../../gui/bui_events.c#L61)

```c
void save_download(browser_window *w, const char *url, const char *bytes, size_t len, const char *ctype, const char *disp)
```

Saves a fetched resource to ~/Downloads/freedom instead of rendering it.

The filename is derived fail-closed from the hostile Content-Disposition / URL (download module); the body is size-capped. The current page stays on screen.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `bytes` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `ctype` | `char *` |  |  |
| `disp` | `char *` |  |  |

*Calls:* [`redraw`](#redraw), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status), [`dl_build_path`](src.download.c.md#dl_build_path), [`dl_check_size`](src.download.c.md#dl_check_size), [`dl_pick_name`](src.download.c.md#dl_pick_name)

*Called by:* [`deliver_fetch_result`](#deliver_fetch_result), [`image_save_png`](#image_save_png), [`save_current_page`](#save_current_page)

---

<a id="image_save_png"></a>

### `image_save_png`

`function` | [gui/bui_events.c:124](../../gui/bui_events.c#L124)

```c
void image_save_png(browser_window *w, cairo_surface_t *s)
```

Saves a picture that has no address to ask again: a data: URL, a local file, a canvas.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `s` | `cairo_surface_t *` |  |  |

*Calls:* [`redraw`](#redraw), [`save_download`](#save_download), [`now_ms`](gui.bui_shared.h.md#now_ms), [`png_encode`](gui.bui_shared.h.md#png_encode), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="save_current_page"></a>

### `save_current_page`

`function` | [gui/bui_events.c:134](../../gui/bui_events.c#L134)

```c
void save_current_page(browser_window *w)
```

Ctrl+S: save the current page's cached source to ~/Downloads/freedom.

No network round-trip -- the bytes already in the page cache are written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](#redraw), [`save_download`](#save_download), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="preview_drop"></a>

### `preview_drop`

`function` | [gui/bui_events.c:189](../../gui/bui_events.c#L189)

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

`function` | [gui/bui_events.c:195](../../gui/bui_events.c#L195)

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

<a id="over"></a>

### `over`

`function` | [gui/bui_events.c:257](../../gui/bui_events.c#L257)

```c
* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block != NULL) ext = wxs_ext_index(w->webext, j->ext_block);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` | `a script manager opening its install` |  |  |

**Returns:** `* extension that took it`

*Called by:* [`hs_pick`](src.hit_stack.c.md#hs_pick), [`Animation.currentTime`](src.shims.waapi.js.md#animation-currenttime), [`Animation.playState`](src.shims.waapi.js.md#animation-playstate)

---

<a id="deliver_fetch_result"></a>

### `deliver_fetch_result`

`function` | [gui/bui_events.c:268](../../gui/bui_events.c#L268)

```c
void deliver_fetch_result(browser_window *w, fetch_job *j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

*Calls:* [`preview_drop`](#preview_drop), [`redraw`](#redraw), [`save_download`](#save_download), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`addons_offer`](gui.bui_shared.h.md#addons_offer), [`do_load_as`](gui.bui_shared.h.md#do_load_as), [`fonts_drop`](gui.bui_shared.h.md#fonts_drop), [`fonts_grow`](gui.bui_shared.h.md#fonts_grow), [`load_launch`](gui.bui_shared.h.md#load_launch), [`nav_by`](gui.bui_shared.h.md#nav_by), [`now_ms`](gui.bui_shared.h.md#now_ms), [`render_apply`](gui.bui_shared.h.md#render_apply) and 3 more

*Called by:* [`drain_fetch_results`](#drain_fetch_results)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_events.c:364](../../gui/bui_events.c#L364)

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

`function` | [gui/bui_events.c:386](../../gui/bui_events.c#L386)

```c
void drain_fetch_results(browser_window *w)
```

Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are atomic).

Called when the loop sees the fetch pipe readable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`deliver_fetch_result`](#deliver_fetch_result), [`redraw`](#redraw), [`addons_deliver`](gui.bui_shared.h.md#addons_deliver), [`ext_panel_deliver`](gui.bui_shared.h.md#ext_panel_deliver), [`fetch_job_free`](gui.bui_shared.h.md#fetch_job_free), [`measure_answer`](gui.bui_shared.h.md#measure_answer), [`measure_wanted`](gui.bui_shared.h.md#measure_wanted), [`nt_route`](src.nav_token.c.md#nt_route), [`read`](src.shims.dom_more.js.md#read)

---

<a id="toggle_choice"></a>

### `toggle_choice`

`function` | [gui/bui_events.c:439](../../gui/bui_events.c#L439)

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

<a id="form_fields"></a>

### `form_fields`

`function` | [gui/bui_events.c:473](../../gui/bui_events.c#L473)

```c
size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from)
```

See bui_shared.h.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |
| `fields` | `fm_field *` |  |  |
| `picked` | `char **` |  |  |
| `from` | `rd_block **` |  |  |

**Returns:** `size_t`

*Calls:* [`find_input_state`](gui.bui_shared.h.md#find_input_state), [`input_is_editable`](gui.bui_shared.h.md#input_is_editable)

*Called by:* [`submit_form_now`](#submit_form_now)

---

<a id="submit_form_now"></a>

### `submit_form_now`

`function` | [gui/bui_events.c:510](../../gui/bui_events.c#L510)

```c
void submit_form_now(browser_window *w, const rd_block *rep)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |

*Calls:* [`form_fields`](#form_fields), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`do_load_as`](gui.bui_shared.h.md#do_load_as), [`do_submit_post`](gui.bui_shared.h.md#do_submit_post), [`files_form_multipart`](gui.bui_shared.h.md#files_form_multipart), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status), [`fm_build`](src.form.c.md#fm_build), [`fm_multipart_type`](src.form.c.md#fm_multipart_type)

---

<a id="toggle_reader"></a>

### `toggle_reader`

`function` | [gui/bui_events.c:560](../../gui/bui_events.c#L560)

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

`function` | [gui/bui_events.c:571](../../gui/bui_events.c#L571)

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

`function` | [gui/bui_events.c:578](../../gui/bui_events.c#L578)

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

`function` | [gui/bui_events.c:598](../../gui/bui_events.c#L598)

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

*Calls:* [`open_site_panel`](#open_site_panel), [`reopen_closed_tab`](#reopen_closed_tab), [`toggle_reader`](#toggle_reader), [`apply_zoom`](gui.bui_shared.h.md#apply_zoom), [`export_pdf`](gui.bui_shared.h.md#export_pdf), [`export_png`](gui.bui_shared.h.md#export_png), [`fip_open_bar`](gui.bui_shared.h.md#fip_open_bar), [`freebug_toggle`](gui.bui_shared.h.md#freebug_toggle), [`open_file_dialog`](gui.bui_shared.h.md#open_file_dialog), [`open_internal`](gui.bui_shared.h.md#open_internal), [`star_open`](gui.bui_shared.h.md#star_open), [`tab_new`](gui.bui_shared.h.md#tab_new)

---

<a id="site_panel_now"></a>

### `site_panel_now`

`function` | [gui/bui_events.c:724](../../gui/bui_events.c#L724)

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

*Calls:* [`page_js_host_allowlisted`](gui.bui_shared.h.md#page_js_host_allowlisted), [`page_listable_host`](gui.bui_shared.h.md#page_listable_host), [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`site_trusted`](gui.bui_shared.h.md#site_trusted), [`chrome_of`](gui.bui_tabs.c.md#chrome_of), [`nr_route_for`](src.net_realm.c.md#nr_route_for)

---

<a id="site_panel_act"></a>

### `site_panel_act`

`function` | [gui/bui_events.c:751](../../gui/bui_events.c#L751)

```c
void site_panel_act(browser_window *w, sp_action a)
```

The panel's action: the site goes on both lists or off both, and the page reloads under that.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `a` | `sp_action` |  |  |

*Calls:* [`load_current`](gui.bui_shared.h.md#load_current), [`page_listable_host`](gui.bui_shared.h.md#page_listable_host), [`site_trust`](gui.bui_shared.h.md#site_trust)

---

<a id="chrome_view_fill"></a>

### `chrome_view_fill`

`function` | [gui/bui_events.c:758](../../gui/bui_events.c#L758)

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

*Calls:* [`addons_store_state`](gui.bui_shared.h.md#addons_store_state), [`bookmark_star_state`](gui.bui_shared.h.md#bookmark_star_state), [`ext_action_fill`](gui.bui_shared.h.md#ext_action_fill), [`ext_panel_action`](gui.bui_shared.h.md#ext_panel_action), [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_title`](gui.bui_shared.h.md#tab_title), [`UI_HOT_PART`](gui.bui_window.h.md#ui_hot_part), [`UI_HOT_TAB`](gui.bui_window.h.md#ui_hot_tab)

---

<a id="redraw"></a>

### `redraw`

`function` | [gui/bui_events.c:974](../../gui/bui_events.c#L974)

```c
void redraw(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ensure_buffer`](gui.bui_shared.h.md#ensure_buffer), [`fonts_sync`](gui.bui_shared.h.md#fonts_sync), [`frag_hold_check`](gui.bui_shared.h.md#frag_hold_check), [`gui_prof_log`](gui.bui_shared.h.md#gui_prof_log), [`gui_prof_now_ms`](gui.bui_shared.h.md#gui_prof_now_ms), [`motion_frame`](gui.bui_shared.h.md#motion_frame), [`now_ms`](gui.bui_shared.h.md#now_ms), [`scroll_to_url_fragment`](gui.bui_shared.h.md#scroll_to_url_fragment), [`ss_committed`](include.shm_slots.h.md#ss_committed), [`paint`](src.shims.waapi.js.md#paint)

*Called by:* [`deliver_fetch_result`](#deliver_fetch_result), [`drain_fetch_results`](#drain_fetch_results), [`image_save_png`](#image_save_png), [`save_current_page`](#save_current_page), [`save_download`](#save_download)

---

<a id="resizes"></a>

### `resizes`

`function` | [gui/bui_events.c:1051](../../gui/bui_events.c#L1051)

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

`function` | [gui/bui_events.c:1059](../../gui/bui_events.c#L1059)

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

<a id="load_shimmer_w"></a>

### `LOAD_SHIMMER_W`

`macro` | [gui/bui_events.c:11](../../gui/bui_events.c#L11)

```c
#define LOAD_SHIMMER_W
```

---

<a id="load_shimmer_ms"></a>

### `LOAD_SHIMMER_MS`

`macro` | [gui/bui_events.c:12](../../gui/bui_events.c#L12)

```c
#define LOAD_SHIMMER_MS
```

---

<a id="load_text_after_ms"></a>

### `LOAD_TEXT_AFTER_MS`

`macro` | [gui/bui_events.c:13](../../gui/bui_events.c#L13)

```c
#define LOAD_TEXT_AFTER_MS
```

---
