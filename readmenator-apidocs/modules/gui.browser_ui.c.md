# `gui/browser_ui.c`

> Source: [gui/browser_ui.c:1](../../gui/browser_ui.c#L1) | language `c` | coverage 44.0% | [API index](../index.md)

## Contents

- **Functions:** [`now_ms`](#now_ms), [`apply_theme`](#apply_theme), [`apply_zoom`](#apply_zoom), [`ensure_buffer`](#ensure_buffer), [`element`](#element), [`update_hover`](#update_hover), [`stop_loading`](#stop_loading), [`load_current`](#load_current), [`go_omnibox`](#go_omnibox), [`scroll_line_px`](#scroll_line_px), [`scroll_max`](#scroll_max), [`scroll_goal`](#scroll_goal), [`scroll_animate_to_ms`](#scroll_animate_to_ms), [`scroll_animate_to`](#scroll_animate_to), [`http_cache_enable`](#http_cache_enable), [`ui_run_browser`](#ui_run_browser), [`saving`](#saving), [`redraws`](#redraws), [`moves`](#moves), [`flow`](#flow), [`cost`](#cost)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`CURSOR_STEP_MS`](#cursor_step_ms), [`LOAD_FADE_STEP_MS`](#load_fade_step_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_browser_ui_c__apply_zoom(["apply_zoom"])
    n_gui_browser_ui_c__apply_theme(["apply_theme"])
    n_gui_browser_ui_c__now_ms(["now_ms"])
    n_gui_browser_ui_c__go_omnibox(["go_omnibox"])
    n_gui_browser_ui_c__load_current(["load_current"])
    n_gui_browser_ui_c__scroll_animate_to_ms(["scroll_animate_to_ms"])
    n_gui_browser_ui_c__scroll_max(["scroll_max"])
    n_gui_browser_ui_c__scroll_animate_to(["scroll_animate_to"])
    n_gui_browser_ui_c__ui_run_browser(["ui_run_browser"])
    n_gui_browser_ui_c__http_cache_enable(["http_cache_enable"])
    n_gui_browser_ui_c__cost(["cost"])
    n_gui_bui_theme_c__ui_theme_for["bui_theme.ui_theme_for"]
    n_gui_bui_shared_h__profile_sync["bui_shared.profile_sync"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_browser_ui_c__element(["element"])
    n_gui_bui_shared_h__hot_actionable["bui_shared.hot_actionable"]
    n_gui_bui_window_h__UI_HOT_PART["bui_window.UI_HOT_PART"]
    n_gui_browser_ui_c__update_hover(["update_hover"])
    n_gui_bui_shared_h__gui_prof_log["bui_shared.gui_prof_log"]
    n_gui_bui_shared_h__gui_prof_now_ms["bui_shared.gui_prof_now_ms"]
    n_gui_browser_ui_c__stop_loading(["stop_loading"])
    n_gui_bui_shared_h__nav_supersede["bui_shared.nav_supersede"]
    n_gui_bui_shared_h__do_load["bui_shared.do_load"]
    n_src_browser_c__browser_set_url_bar["browser.browser_set_url_bar"]
    n_gui_bui_nav_c__gui_navigate["bui_nav.gui_navigate"]
    n_gui_browser_ui_c__apply_zoom --> n_gui_browser_ui_c__apply_theme
    n_gui_browser_ui_c__apply_zoom --> n_gui_browser_ui_c__now_ms
    n_gui_browser_ui_c__go_omnibox --> n_gui_browser_ui_c__load_current
    n_gui_browser_ui_c__scroll_animate_to_ms --> n_gui_browser_ui_c__now_ms
    n_gui_browser_ui_c__scroll_animate_to_ms --> n_gui_browser_ui_c__scroll_max
    n_gui_browser_ui_c__scroll_animate_to --> n_gui_browser_ui_c__scroll_animate_to_ms
    n_gui_browser_ui_c__ui_run_browser --> n_gui_browser_ui_c__apply_theme
    n_gui_browser_ui_c__ui_run_browser --> n_gui_browser_ui_c__http_cache_enable
    n_gui_browser_ui_c__ui_run_browser --> n_gui_browser_ui_c__load_current
    n_gui_browser_ui_c__ui_run_browser --> n_gui_browser_ui_c__now_ms
    n_gui_browser_ui_c__cost --> n_gui_browser_ui_c__now_ms
    n_gui_browser_ui_c__apply_theme -.-> n_gui_bui_theme_c__ui_theme_for
    n_gui_browser_ui_c__apply_zoom -.-> n_gui_bui_shared_h__profile_sync
    n_gui_browser_ui_c__apply_zoom -.-> n_gui_bui_shared_h__redraw
    n_gui_browser_ui_c__apply_zoom -.-> n_src_browser_c__browser_set_status
    n_gui_browser_ui_c__element -.-> n_gui_bui_shared_h__hot_actionable
    n_gui_browser_ui_c__element -.-> n_gui_bui_window_h__UI_HOT_PART
    n_gui_browser_ui_c__update_hover -.-> n_gui_bui_shared_h__gui_prof_log
    n_gui_browser_ui_c__update_hover -.-> n_gui_bui_shared_h__gui_prof_now_ms
    n_gui_browser_ui_c__stop_loading -.-> n_gui_bui_shared_h__nav_supersede
    n_gui_browser_ui_c__stop_loading -.-> n_gui_bui_shared_h__redraw
    n_gui_browser_ui_c__load_current -.-> n_gui_bui_shared_h__do_load
    n_gui_browser_ui_c__load_current -.-> n_src_browser_c__browser_set_url_bar
    n_gui_browser_ui_c__go_omnibox -.-> n_gui_bui_nav_c__gui_navigate
```

## Functions

<a id="now_ms"></a>

### `now_ms`

`function` | [gui/browser_ui.c:19](../../gui/browser_ui.c#L19)

```c
uint64_t now_ms(void)
```

Monotonic millisecond clock for toast timing (caller of the pure browser API).

**Returns:** `uint64_t`

*Called by:* [`apply_zoom`](#apply_zoom), [`cost`](#cost), [`scroll_animate_to_ms`](#scroll_animate_to_ms), [`ui_run_browser`](#ui_run_browser)

---

<a id="apply_theme"></a>

### `apply_theme`

`function` | [gui/browser_ui.c:25](../../gui/browser_ui.c#L25)

```c
void apply_theme(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

*Called by:* [`apply_zoom`](#apply_zoom), [`ui_run_browser`](#ui_run_browser)

---

<a id="apply_zoom"></a>

### `apply_zoom`

`function` | [gui/browser_ui.c:39](../../gui/browser_ui.c#L39)

```c
void apply_zoom(browser_window *w)
```

Applies a new zoom level: rebuild the theme and repaint.

The page is laid out fresh from w->theme on every paint, so no re-fetch and no worker round-trip are needed -- the text simply reflows at the new size.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`apply_theme`](#apply_theme), [`now_ms`](#now_ms), [`profile_sync`](gui.bui_shared.h.md#profile_sync), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="ensure_buffer"></a>

### `ensure_buffer`

`function` | [gui/browser_ui.c:99](../../gui/browser_ui.c#L99)

```c
int ensure_buffer(browser_window *w)
```

Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface) at it.

Returns -1 when the buffers could not be made, -2 when the compositor holds both.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="element"></a>

### `element`

`function` | [gui/browser_ui.c:163](../../gui/browser_ui.c#L163)

```c
* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand * even without...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `div` | `a JS-driven button/` |  |  |
| `a` | `not just an < >` |  |  |

**Returns:** `* cursor:pointer`

*Calls:* [`hot_actionable`](gui.bui_shared.h.md#hot_actionable), [`UI_HOT_PART`](gui.bui_window.h.md#ui_hot_part)

---

<a id="update_hover"></a>

### `update_hover`

`function` | [gui/browser_ui.c:187](../../gui/browser_ui.c#L187)

```c
void update_hover(browser_window *w)
```

Pointer moved: hit-test what is under it (link, cursor, chrome) and repaint on change.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`gui_prof_log`](gui.bui_shared.h.md#gui_prof_log), [`gui_prof_now_ms`](gui.bui_shared.h.md#gui_prof_now_ms)

---

<a id="stop_loading"></a>

### `stop_loading`

`function` | [gui/browser_ui.c:323](../../gui/browser_ui.c#L323)

```c
int stop_loading(browser_window *w)
```

Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer aborts at the next libcurl poll and its result is dropped by the generation check -- and the history returns to the page on screen.

Returns 1 if a load was stopped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`nav_supersede`](gui.bui_shared.h.md#nav_supersede), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="load_current"></a>

### `load_current`

`function` | [gui/browser_ui.c:335](../../gui/browser_ui.c#L335)

```c
void load_current(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`do_load`](gui.bui_shared.h.md#do_load), [`browser_set_url_bar`](src.browser.c.md#browser_set_url_bar)

*Called by:* [`go_omnibox`](#go_omnibox), [`ui_run_browser`](#ui_run_browser)

---

<a id="go_omnibox"></a>

### `go_omnibox`

`function` | [gui/browser_ui.c:348](../../gui/browser_ui.c#L348)

```c
void go_omnibox(browser_window *w)
```

Commits the URL bar like a real omnibox: an existing local file is opened as before; otherwise url_omnibox_engine (pure) decides between navigating to a site and running a search on the engine chosen in the settings, building the absolute https URL either way.

So "example.com" becomes https://example.com and "best linux distro" becomes a search, instead of the old "cannot read file" dead end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`load_current`](#load_current), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`do_load`](gui.bui_shared.h.md#do_load), [`is_https_url`](gui.bui_shared.h.md#is_https_url), [`is_overlay_http_url`](gui.bui_shared.h.md#is_overlay_http_url), [`open_internal`](gui.bui_shared.h.md#open_internal), [`ab_classify`](src.about_page.c.md#ab_classify), [`browser_commit_url_bar`](src.browser.c.md#browser_commit_url_bar), [`url_is_file`](src.url.c.md#url_is_file), [`url_omnibox_engine`](src.url.c.md#url_omnibox_engine)

---

<a id="scroll_line_px"></a>

### `scroll_line_px`

`function` | [gui/browser_ui.c:726](../../gui/browser_ui.c#L726)

```c
double scroll_line_px(const browser_window *w)
```

One body line of scroll, in pixels (the common step unit).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="scroll_max"></a>

### `scroll_max`

`function` | [gui/browser_ui.c:731](../../gui/browser_ui.c#L731)

```c
double scroll_max(const browser_window *w)
```

Largest scroll offset of the current document (0 when it fits).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry)

*Called by:* [`scroll_animate_to_ms`](#scroll_animate_to_ms)

---

<a id="scroll_goal"></a>

### `scroll_goal`

`function` | [gui/browser_ui.c:758](../../gui/browser_ui.c#L758)

```c
double scroll_goal(browser_window *w)
```

Where the page is heading: a running animation's target, else where it is.

Steps accumulate on it, so three presses of Down are three lines.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="scroll_animate_to_ms"></a>

### `scroll_animate_to_ms`

`function` | [gui/browser_ui.c:765](../../gui/browser_ui.c#L765)

```c
void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)
```

Scrolls the page to target (clamped to the document) over dur_ms, animated unless disabled.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `target` | `double` |  |  |
| `dur_ms` | `double` |  |  |

*Calls:* [`now_ms`](#now_ms), [`scroll_max`](#scroll_max), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`scroll_animate_to`](#scroll_animate_to)

---

<a id="scroll_animate_to"></a>

### `scroll_animate_to`

`function` | [gui/browser_ui.c:783](../../gui/browser_ui.c#L783)

```c
void scroll_animate_to(browser_window *w, double target)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `target` | `double` |  |  |

*Calls:* [`scroll_animate_to_ms`](#scroll_animate_to_ms)

---

<a id="http_cache_enable"></a>

### `http_cache_enable`

`function` | [gui/browser_ui.c:1002](../../gui/browser_ui.c#L1002)

```c
void http_cache_enable(browser_window *w, int on)
```

The sealed HTTP cache on or off (the setting, and the start).

Off empties it and detaches it; the store itself is closed at exit, when no fetch thread can be reading it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `on` | `int` |  |  |

*Calls:* [`freedom_write_dir`](gui.bui_shared.h.md#freedom_write_dir), [`hc_open`](src.http_cache.c.md#hc_open)

*Called by:* [`ui_run_browser`](#ui_run_browser)

---

<a id="ui_run_browser"></a>

### `ui_run_browser`

`function` | [gui/browser_ui.c:1045](../../gui/browser_ui.c#L1045)

```c
ui_status ui_run_browser(const char *start_url_arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start_url_arg` | `char *` |  |  |

**Returns:** `ui_status`

*Calls:* [`apply_theme`](#apply_theme), [`http_cache_enable`](#http_cache_enable), [`load_current`](#load_current), [`now_ms`](#now_ms), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`aa_commit`](gui.bui_shared.h.md#aa_commit), [`addons_arm_wait`](gui.bui_shared.h.md#addons_arm_wait), [`addons_free`](gui.bui_shared.h.md#addons_free), [`addons_step`](gui.bui_shared.h.md#addons_step), [`build_host_filter`](gui.bui_shared.h.md#build_host_filter), [`build_impersonate_optin`](gui.bui_shared.h.md#build_impersonate_optin), [`build_js_filter`](gui.bui_shared.h.md#build_js_filter) and 64 more

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="saving"></a>

### `saving`

`function` | [gui/browser_ui.c:1071](../../gui/browser_ui.c#L1071)

```c
* disables saving (never clobber);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `clobber` | `never` |  |  |

**Returns:** `* disables`

---

<a id="redraws"></a>

### `redraws`

`function` | [gui/browser_ui.c:1166](../../gui/browser_ui.c#L1166)

```c
* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A 4 KiB buffer overflows when * accumulated messages exceed that, since manual flushes
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ticks` | `JS` |  |  |
| `frames` | `video` |  |  |

**Returns:** `* so a large page with frequent`

---

<a id="moves"></a>

### `moves`

`function` | [gui/browser_ui.c:1179](../../gui/browser_ui.c#L1179)

```c
* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if (getenv("FREEDOM_NO_WL_GUARD") == NULL) w.wl_guard = wlg_start(w.display);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/wl_guard.` |  |  |

**Returns:** `* client that stops reading its socket while the pointer`

---

<a id="flow"></a>

### `flow`

`function` | [gui/browser_ui.c:1557](../../gui/browser_ui.c#L1557)

```c
* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player frame drop);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `aplay` | `counting them starved` |  |  |

**Returns:** `*`

---

<a id="cost"></a>

### `cost`

`function` | [gui/browser_ui.c:1579](../../gui/browser_ui.c#L1579)

```c
* measured cost (floor 33 ms = the existing ~30 fps ceiling): * cheap pages paint at...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ms` | `floor 33` | `the existing ~30 fps ceiling` |  |

**Returns:** `* cheap pages paint at...`

*Calls:* [`now_ms`](#now_ms), [`redraw`](gui.bui_shared.h.md#redraw)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/browser_ui.c:10](../../gui/browser_ui.c#L10)

```c
#define _GNU_SOURCE
```

---

<a id="cursor_step_ms"></a>

### `CURSOR_STEP_MS`

`macro` | [gui/browser_ui.c:118](../../gui/browser_ui.c#L118)

```c
#define CURSOR_STEP_MS
```

---

<a id="load_fade_step_ms"></a>

### `LOAD_FADE_STEP_MS`

`macro` | [gui/browser_ui.c:119](../../gui/browser_ui.c#L119)

```c
#define LOAD_FADE_STEP_MS
```

---
