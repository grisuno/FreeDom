# `gui/bui_nav.c`

> Source: [gui/bui_nav.c:1](../../gui/bui_nav.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`reference`](#reference), [`do_load_as`](#do_load_as), [`nav_by`](#nav_by), [`load`](#load), [`open_link_background`](#open_link_background), [`set_page_url`](#set_page_url), [`gui_ws_emit`](#gui_ws_emit), [`frames_drain`](#frames_drain), [`ws_apply_ops`](#ws_apply_ops), [`sf_ws_url_check`](#sf_ws_url_check), [`apply_history_ops`](#apply_history_ops), [`history_step`](#history_step), [`gui_navigate`](#gui_navigate), [`tab_index_of_uid`](#tab_index_of_uid), [`win_enqueue`](#win_enqueue), [`coop_keeps`](#coop_keeps), [`coop_adopt`](#coop_adopt), [`gesture`](#gesture), [`win_background_ticks`](#win_background_ticks), [`more`](#more), [`win_drain`](#win_drain), [`focus_follow_page`](#focus_follow_page), [`apply_click_result`](#apply_click_result), [`input_pump`](#input_pump), [`input_post`](#input_post), [`key_wait_step`](#key_wait_step), [`on_tab_async`](#on_tab_async), [`settle_page`](#settle_page), [`vcl_layout`](#vcl_layout), [`input_at_point`](#input_at_point), [`GET`](#get)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`WIN_WAIT_MS`](#win_wait_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_nav_c__reference(["reference"])
    n_gui_bui_nav_c__gui_navigate(["gui_navigate"])
    n_gui_bui_nav_c__gui_ws_emit(["gui_ws_emit"])
    n_gui_bui_nav_c__apply_click_result(["apply_click_result"])
    n_gui_bui_nav_c__input_pump(["input_pump"])
    n_gui_bui_nav_c__settle_page(["settle_page"])
    n_gui_bui_nav_c__frames_drain(["frames_drain"])
    n_gui_bui_nav_c__ws_apply_ops(["ws_apply_ops"])
    n_gui_bui_nav_c__apply_history_ops(["apply_history_ops"])
    n_gui_bui_nav_c__set_page_url(["set_page_url"])
    n_gui_bui_nav_c__history_step(["history_step"])
    n_gui_bui_nav_c__coop_adopt(["coop_adopt"])
    n_gui_bui_nav_c__coop_keeps(["coop_keeps"])
    n_gui_bui_nav_c__win_enqueue(["win_enqueue"])
    n_gui_bui_nav_c__win_background_ticks(["win_background_ticks"])
    n_gui_bui_nav_c__win_drain(["win_drain"])
    n_gui_bui_nav_c__tab_index_of_uid(["tab_index_of_uid"])
    n_gui_bui_nav_c__do_load_as(["do_load_as"])
    n_gui_bui_nav_c__focus_follow_page(["focus_follow_page"])
    n_gui_bui_nav_c__input_post(["input_post"])
    n_gui_bui_nav_c__on_tab_async(["on_tab_async"])
    n_gui_bui_nav_c__reference --> n_gui_bui_nav_c__gui_navigate
    n_gui_bui_nav_c__gui_ws_emit --> n_gui_bui_nav_c__apply_click_result
    n_gui_bui_nav_c__gui_ws_emit --> n_gui_bui_nav_c__input_pump
    n_gui_bui_nav_c__gui_ws_emit --> n_gui_bui_nav_c__settle_page
    n_gui_bui_nav_c__frames_drain --> n_gui_bui_nav_c__gui_ws_emit
    n_gui_bui_nav_c__ws_apply_ops --> n_gui_bui_nav_c__gui_ws_emit
    n_gui_bui_nav_c__apply_history_ops --> n_gui_bui_nav_c__set_page_url
    n_gui_bui_nav_c__history_step --> n_gui_bui_nav_c__apply_click_result
    n_gui_bui_nav_c__history_step --> n_gui_bui_nav_c__set_page_url
    n_gui_bui_nav_c__history_step --> n_gui_bui_nav_c__settle_page
    n_gui_bui_nav_c__coop_adopt --> n_gui_bui_nav_c__coop_keeps
    n_gui_bui_nav_c__coop_adopt --> n_gui_bui_nav_c__win_enqueue
    n_gui_bui_nav_c__win_background_ticks --> n_gui_bui_nav_c__win_enqueue
    n_gui_bui_nav_c__win_drain --> n_gui_bui_nav_c__tab_index_of_uid
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__apply_history_ops
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__do_load_as
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__focus_follow_page
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__gui_navigate
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__history_step
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__win_enqueue
    n_gui_bui_nav_c__apply_click_result --> n_gui_bui_nav_c__ws_apply_ops
    n_gui_bui_nav_c__input_post --> n_gui_bui_nav_c__input_pump
    n_gui_bui_nav_c__on_tab_async --> n_gui_bui_nav_c__apply_click_result
    n_gui_bui_nav_c__on_tab_async --> n_gui_bui_nav_c__input_pump
```

## Functions

<a id="reference"></a>

### `reference`

`function` | [gui/bui_nav.c:23](../../gui/bui_nav.c#L23)

```c
* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere: * hostile content...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scheme` | `foreign` |  |  |
| `base` | `no resolvable` |  |  |

**Returns:** `*`

*Calls:* [`gui_navigate`](#gui_navigate), [`do_load`](gui.bui_shared.h.md#do_load), [`open_internal`](gui.bui_shared.h.md#open_internal)

---

<a id="do_load_as"></a>

### `do_load_as`

`function` | [gui/bui_nav.c:31](../../gui/bui_nav.c#L31)

```c
void do_load_as(browser_window *w, const char *url, nav_cause why)
```

do_load for a navigation the page started: its request says which document it leaves.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `why` | `nav_cause` |  |  |

*Calls:* [`do_load`](gui.bui_shared.h.md#do_load)

*Called by:* [`apply_click_result`](#apply_click_result)

---

<a id="nav_by"></a>

### `nav_by`

`function` | [gui/bui_nav.c:42](../../gui/bui_nav.c#L42)

```c
void nav_by(browser_window *w, const char *from, int trusted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `from` | `char *` |  |  |
| `trusted` | `int` |  |  |

---

<a id="load"></a>

### `load`

`function` | [gui/bui_nav.c:71](../../gui/bui_nav.c#L71)

```c
* without a load (spec/anchor.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/anchor.` |  |  |

**Returns:** `* without a`

---

<a id="open_link_background"></a>

### `open_link_background`

`function` | [gui/bui_nav.c:110](../../gui/bui_nav.c#L110)

```c
void open_link_background(browser_window *w, const char *href)
```

Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the background (spec/nav_token.md) while this tab stays in front.

The target passes the same ln_resolve policy as a plain click; a blocked or same-document reference opens nothing. href must not alias w->doc (tab_new drops it).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_move`](gui.bui_shared.h.md#tab_move), [`tab_switch`](gui.bui_shared.h.md#tab_switch), [`browser_set_status`](src.browser.c.md#browser_set_status), [`ln_resolve`](src.link_nav.c.md#ln_resolve)

---

<a id="set_page_url"></a>

### `set_page_url`

`function` | [gui/bui_nav.c:135](../../gui/bui_nav.c#L135)

```c
void set_page_url(browser_window *w, const char *url)
```

Makes url the page's base (link/image resolution) without touching the cached source: after pushState the document's URL changes in place, like Firefox.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`apply_history_ops`](#apply_history_ops), [`history_step`](#history_step)

---

<a id="gui_ws_emit"></a>

### `gui_ws_emit`

`function` | [gui/bui_nav.c:142](../../gui/bui_nav.c#L142)

```c
void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `id` | `int` |  |  |
| `kind` | `int` |  |  |
| `code` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Calls:* [`apply_click_result`](#apply_click_result), [`input_pump`](#input_pump), [`settle_page`](#settle_page), [`redraw`](gui.bui_shared.h.md#redraw), [`tab_ws_event`](src.tab_parent.c.md#tab_ws_event), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`frames_drain`](#frames_drain), [`ws_apply_ops`](#ws_apply_ops)

---

<a id="frames_drain"></a>

### `frames_drain`

`function` | [gui/bui_nav.c:186](../../gui/bui_nav.c#L186)

```c
void frames_drain(browser_window *w)
```

Delivers the queued frame messages to the top document, one at a time.

A delivery can queue more (and can navigate: then the queue is gone and the loop ends).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`gui_ws_emit`](#gui_ws_emit)

---

<a id="ws_apply_ops"></a>

### `ws_apply_ops`

`function` | [gui/bui_nav.c:227](../../gui/bui_nav.c#L227)

```c
void ws_apply_ops(browser_window *w, const tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

*Calls:* [`gui_ws_emit`](#gui_ws_emit), [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`hb_check_subresource`](src.hostblock.c.md#hb_check_subresource), [`sf_config_default`](src.secure_fetch.c.md#sf_config_default), [`wxs_net_decide`](src.webext_store.c.md#wxs_net_decide)

*Called by:* [`apply_click_result`](#apply_click_result)

---

<a id="sf_ws_url_check"></a>

### `sf_ws_url_check`

`function` | [gui/bui_nav.c:238](../../gui/bui_nav.c#L238)

```c
&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 && hb_check_subresource(w->hosts, host, 1) != HB_BLOCK && wxs_net_decide(w->webext, op->data, w->cur_top, RQM_WEBS
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `op->` |  |  |

**Returns:** `&&`

---

<a id="apply_history_ops"></a>

### `apply_history_ops`

`function` | [gui/bui_nav.c:268](../../gui/bui_nav.c#L268)

```c
void apply_history_ops(browser_window *w, const tab_page *page)
```

Mirrors the page's history.pushState/replaceState into the session history (spec/js_dom.md 7e): same-document entries, no load.

The URLs were re-validated as same-origin by the parent's tab reader.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

*Calls:* [`set_page_url`](#set_page_url), [`browser_push_state`](src.browser.c.md#browser_push_state), [`browser_replace_state`](src.browser.c.md#browser_replace_state)

*Called by:* [`apply_click_result`](#apply_click_result)

---

<a id="history_step"></a>

### `history_step`

`function` | [gui/bui_nav.c:280](../../gui/bui_nav.c#L280)

```c
void history_step(browser_window *w, int steps)
```

Moves steps entries through the session history (negative = back).

Within the SAME document (pushState entries) nothing is reloaded: the worker moves its own history and dispatches popstate; across documents the entry is reloaded.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `steps` | `int` |  |  |

*Calls:* [`apply_click_result`](#apply_click_result), [`set_page_url`](#set_page_url), [`settle_page`](#settle_page), [`load_current`](gui.bui_shared.h.md#load_current), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_back`](src.browser.c.md#browser_back), [`browser_forward`](src.browser.c.md#browser_forward), [`tab_popstate`](src.tab_parent.c.md#tab_popstate)

*Called by:* [`apply_click_result`](#apply_click_result)

---

<a id="gui_navigate"></a>

### `gui_navigate`

`function` | [gui/bui_nav.c:339](../../gui/bui_nav.c#L339)

```c
browser_status gui_navigate(browser_window *w, const char *url)
```

Every new navigation from this window: the entry being left keeps its scroll (Back to it restores it, spec/anchor.md 3d), and a restoration still pending is dropped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_navigate`](src.browser.c.md#browser_navigate)

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`submit_form_now`](gui.bui_events.c.md#submit_form_now), [`apply_click_result`](#apply_click_result), [`reference`](#reference), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as)

---

<a id="tab_index_of_uid"></a>

### `tab_index_of_uid`

`function` | [gui/bui_nav.c:353](../../gui/bui_nav.c#L353)

```c
int tab_index_of_uid(const browser_window *w, uint32_t uid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

*Called by:* [`win_drain`](#win_drain)

---

<a id="win_enqueue"></a>

### `win_enqueue`

`function` | [gui/bui_nav.c:387](../../gui/bui_nav.c#L387)

```c
void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `act` | `int` |  |  |
| `dest` | `uint32_t` |  |  |
| `kind` | `int` |  |  |
| `id` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Called by:* [`apply_click_result`](#apply_click_result), [`coop_adopt`](#coop_adopt), [`win_background_ticks`](#win_background_ticks)

---

<a id="coop_keeps"></a>

### `coop_keeps`

`function` | [gui/bui_nav.c:400](../../gui/bui_nav.c#L400)

```c
int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url)
```

Cross-Origin-Opener-Policy (spec/resource_gate.md): whether the tab on screen stays linked to the other windows when the document at url, with this policy, replaces its own; and the document taking its place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `via` | `rsg_coop_hops *` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`coop_keeps`](#coop_keeps) (gui/bui_shared.h:1009).

*Called by:* [`coop_adopt`](#coop_adopt)

---

<a id="coop_adopt"></a>

### `coop_adopt`

`function` | [gui/bui_nav.c:406](../../gui/bui_nav.c#L406)

```c
void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `via` | `rsg_coop_hops *` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `url` | `char *` |  |  |

*Calls:* [`coop_keeps`](#coop_keeps), [`win_enqueue`](#win_enqueue)

---

<a id="gesture"></a>

### `gesture`

`function` | [gui/bui_nav.c:607](../../gui/bui_nav.c#L607)

```c
* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `HTML` |  |  |  |

**Returns:** `*`

---

<a id="win_background_ticks"></a>

### `win_background_ticks`

`function` | [gui/bui_nav.c:742](../../gui/bui_nav.c#L742)

```c
int win_background_ticks(browser_window *w, uint64_t now)
```

A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls popup.closed): due ticks of such tabs become queued actions.

Every other parked tab stays frozen. Returns the ms until the next such tick, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Calls:* [`win_enqueue`](#win_enqueue)

---

<a id="more"></a>

### `more`

`function` | [gui/bui_nav.c:772](../../gui/bui_nav.c#L772)

```c
* more (a reply, a close);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reply` | `a` |  |  |
| `close` | `a` |  |  |

**Returns:** `*`

---

<a id="win_drain"></a>

### `win_drain`

`function` | [gui/bui_nav.c:773](../../gui/bui_nav.c#L773)

```c
int win_drain(browser_window *w)
```

Runs the queued cross-window actions from the event loop, oldest first.

An action may queue more (a reply, a close); the loop is bounded by the queue cap per call.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`tab_index_of_uid`](#tab_index_of_uid), [`ext_inject_drop`](gui.bui_shared.h.md#ext_inject_drop), [`ext_panel_close`](gui.bui_shared.h.md#ext_panel_close), [`ext_panel_event`](gui.bui_shared.h.md#ext_panel_event), [`ext_panel_owns`](gui.bui_shared.h.md#ext_panel_owns), [`ext_window_gone`](gui.bui_shared.h.md#ext_window_gone), [`redraw`](gui.bui_shared.h.md#redraw), [`tab_new_as`](gui.bui_shared.h.md#tab_new_as), [`tab_switch`](gui.bui_shared.h.md#tab_switch), [`uitab_close`](gui.bui_shared.h.md#uitab_close)

---

<a id="focus_follow_page"></a>

### `focus_follow_page`

`function` | [gui/bui_nav.c:821](../../gui/bui_nav.c#L821)

```c
void focus_follow_page(browser_window *w, dom_node_id node)
```

The page's focus moved (a script's focus(), a label): the control painted for it takes the keyboard, natively.

Only a CHANGE counts, and never over input still on its way to the page: the user's newer click wins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |

*Calls:* [`input_is_editable`](gui.bui_shared.h.md#input_is_editable)

*Called by:* [`apply_click_result`](#apply_click_result)

---

<a id="apply_click_result"></a>

### `apply_click_result`

`function` | [gui/bui_nav.c:837](../../gui/bui_nav.c#L837)

```c
int apply_click_result(browser_window *w, tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

**Returns:** `int`

*Calls:* [`apply_history_ops`](#apply_history_ops), [`do_load_as`](#do_load_as), [`focus_follow_page`](#focus_follow_page), [`gui_navigate`](#gui_navigate), [`history_step`](#history_step), [`win_enqueue`](#win_enqueue), [`ws_apply_ops`](#ws_apply_ops), [`collect_page_storage`](gui.bui_shared.h.md#collect_page_storage), [`js_same_doc_fragment`](gui.bui_shared.h.md#js_same_doc_fragment), [`navigate_fragment_ex`](gui.bui_shared.h.md#navigate_fragment_ex), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw) and 8 more

*Called by:* [`gui_ws_emit`](#gui_ws_emit), [`history_step`](#history_step), [`on_tab_async`](#on_tab_async)

---

<a id="input_pump"></a>

### `input_pump`

`function` | [gui/bui_nav.c:938](../../gui/bui_nav.c#L938)

```c
void input_pump(browser_window *w)
```

Starts the next queued event on the page's worker, unless it is busy.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`tab_input_async`](src.tab_parent.c.md#tab_input_async)

*Called by:* [`gui_ws_emit`](#gui_ws_emit), [`input_post`](#input_post), [`on_tab_async`](#on_tab_async)

---

<a id="input_post"></a>

### `input_post`

`function` | [gui/bui_nav.c:948](../../gui/bui_nav.c#L948)

```c
void input_post(browser_window *w, iq_item *it)
```

Queues one event for the page; its default action waits for the page's verdict.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `it` | `iq_item *` |  |  |

*Calls:* [`input_pump`](#input_pump), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="key_wait_step"></a>

### `key_wait_step`

`function` | [gui/bui_nav.c:1001](../../gui/bui_nav.c#L1001)

```c
int key_wait_step(browser_window *w, uint64_t now)
```

Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).

Returns the ms until that happens, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Calls:* [`page_key_default`](gui.bui_shared.h.md#page_key_default)

---

<a id="on_tab_async"></a>

### `on_tab_async`

`function` | [gui/bui_nav.c:1017](../../gui/bui_nav.c#L1017)

```c
void on_tab_async(browser_window *w)
```

Completion of the tab's background job (a tick, geometry or an input event).

The refreshed view is applied exactly like a synchronous one; a geometry job has nothing to apply. A result another worker call already discarded as stale is simply not there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`apply_click_result`](#apply_click_result), [`input_pump`](#input_pump), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status), [`tab_async_finish`](src.tab_parent.c.md#tab_async_finish)

*Called by:* [`settle_page`](#settle_page)

---

<a id="settle_page"></a>

### `settle_page`

`function` | [gui/bui_nav.c:1057](../../gui/bui_nav.c#L1057)

```c
void settle_page(browser_window *w)
```

Collects a finished (or running) job before a call that would discard it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`on_tab_async`](#on_tab_async)

*Called by:* [`gui_ws_emit`](#gui_ws_emit), [`history_step`](#history_step)

---

<a id="vcl_layout"></a>

### `vcl_layout`

`function` | [gui/bui_nav.c:1075](../../gui/bui_nav.c#L1075)

```c
&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);
```

Lays out the bar inside the video rect (x,y,w,h).

Returns 1 and fills *g, or 0 (and zeroes *g) when the rect is too small or not finite: then there is no bar.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `w->video_rect.` |  |  |
| `y` | `w->video_rect.` |  |  |
| `w` | `w->video_rect.` |  |  |
| `h` | `w->video_rect.` |  |  |
| `g` |  |  |  |

**Returns:** `&&`

> **Inherited:** Documentation from [`vcl_layout`](#vcl_layout) (include/video_controls.h:58).

---

<a id="input_at_point"></a>

### `input_at_point`

`function` `const` | [gui/bui_nav.c:1160](../../gui/bui_nav.c#L1160)

```c
const rd_block *input_at_point(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `rd_block *`

*Calls:* [`node_at_point`](gui.bui_hit.c.md#node_at_point), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`hit_layout`](gui.bui_shared.h.md#hit_layout), [`hit_layout_done`](gui.bui_shared.h.md#hit_layout_done), [`hit_scroll`](gui.bui_shared.h.md#hit_scroll), [`input_in_layout`](gui.bui_shared.h.md#input_in_layout), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="get"></a>

### `GET`

`function` | [gui/bui_nav.c:1189](../../gui/bui_nav.c#L1189)

```c
* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Trust` | `Zero` |  |  |

**Returns:** `* the network under weaker rules than a`

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`do_submit_post`](gui.bui_shared.h.md#do_submit_post), [`fetch_launch`](gui.bui_shared.h.md#fetch_launch), [`nav_supersede`](gui.bui_shared.h.md#nav_supersede), [`prepare_fetch`](gui.bui_shared.h.md#prepare_fetch), [`set_cache`](gui.bui_shared.h.md#set_cache), [`show_busy`](gui.bui_shared.h.md#show_busy)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_nav.c:6](../../gui/bui_nav.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="win_wait_ms"></a>

### `WIN_WAIT_MS`

`macro` | [gui/bui_nav.c:759](../../gui/bui_nav.c#L759)

```c
#define WIN_WAIT_MS
```

---
