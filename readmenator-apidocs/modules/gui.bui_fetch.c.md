# `gui/bui_fetch.c`

> Source: [gui/bui_fetch.c:1](../../gui/bui_fetch.c#L1) | language `c` | coverage 56.1% | [API index](../index.md)

## Contents

- **Functions:** [`records`](#records), [`fetch_job_free`](#fetch_job_free), [`nav_supersede`](#nav_supersede), [`fetch_launch`](#fetch_launch), [`save_url_as`](#save_url_as), [`addon_launch`](#addon_launch), [`memo_surface_free`](#memo_surface_free), [`is_frame_href`](#is_frame_href), [`is_canvas_href`](#is_canvas_href), [`fill_canvas_slot`](#fill_canvas_slot), [`image_ask`](#image_ask), [`load_images`](#load_images), [`string`](#string), [`toggle`](#toggle), [`page_js_host_allowlisted`](#page_js_host_allowlisted), [`compute_page_js`](#compute_page_js), [`page_wc`](#page_wc), [`wc_derive`](#wc_derive), [`ext_page_index`](#ext_page_index), [`gui_seed_extensions`](#gui_seed_extensions), [`seed_local_storage`](#seed_local_storage), [`collect_local_storage`](#collect_local_storage), [`live_release`](#live_release), [`close_page_worker`](#close_page_worker), [`drop_repl_worker`](#drop_repl_worker), [`gui_viewport_w`](#gui_viewport_w), [`schedule_js_tick`](#schedule_js_tick), [`gui_load_free`](#gui_load_free), [`window`](#window), [`panel_launch`](#panel_launch), [`fonts_drop`](#fonts_drop), [`fonts_sync`](#fonts_sync), [`show_images`](#show_images), [`ALIVE`](#alive), [`render_current_ex`](#render_current_ex), [`render_current`](#render_current), [`show_busy`](#show_busy), [`show_fetch_error`](#show_fetch_error), [`identity_load`](#identity_load)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_fetch_c__fetch_job_free(["fetch_job_free"])
    n_gui_bui_fetch_c__gui_load_free(["gui_load_free"])
    n_gui_bui_fetch_c__load_images(["load_images"])
    n_gui_bui_fetch_c__fill_canvas_slot(["fill_canvas_slot"])
    n_gui_bui_fetch_c__image_ask(["image_ask"])
    n_gui_bui_fetch_c__is_canvas_href(["is_canvas_href"])
    n_gui_bui_fetch_c__is_frame_href(["is_frame_href"])
    n_gui_bui_fetch_c__compute_page_js(["compute_page_js"])
    n_gui_bui_fetch_c__page_js_host_allowlisted(["page_js_host_allowlisted"])
    n_gui_bui_fetch_c__wc_derive(["wc_derive"])
    n_gui_bui_fetch_c__ext_page_index(["ext_page_index"])
    n_gui_bui_fetch_c__gui_seed_extensions(["gui_seed_extensions"])
    n_gui_bui_fetch_c__drop_repl_worker(["drop_repl_worker"])
    n_gui_bui_fetch_c__close_page_worker(["close_page_worker"])
    n_gui_bui_fetch_c__panel_launch(["panel_launch"])
    n_gui_bui_fetch_c__show_images(["show_images"])
    n_gui_bui_fetch_c__render_current(["render_current"])
    n_gui_bui_fetch_c__render_current_ex(["render_current_ex"])
    n_gui_bui_shared_h__gui_net_ctx_free["bui_shared.gui_net_ctx_free"]
    n_gui_bui_fetch_c__save_url_as(["save_url_as"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__prepare_fetch["bui_shared.prepare_fetch"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_fetch_c__addon_launch(["addon_launch"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_shared_h__fill_frame_slot["bui_shared.fill_frame_slot"]
    n_src_prefetch_c__pf_pool_start["prefetch.pf_pool_start"]
    n_gui_bui_fetch_c__fetch_job_free --> n_gui_bui_fetch_c__gui_load_free
    n_gui_bui_fetch_c__load_images --> n_gui_bui_fetch_c__fill_canvas_slot
    n_gui_bui_fetch_c__load_images --> n_gui_bui_fetch_c__image_ask
    n_gui_bui_fetch_c__load_images --> n_gui_bui_fetch_c__is_canvas_href
    n_gui_bui_fetch_c__load_images --> n_gui_bui_fetch_c__is_frame_href
    n_gui_bui_fetch_c__compute_page_js --> n_gui_bui_fetch_c__page_js_host_allowlisted
    n_gui_bui_fetch_c__wc_derive --> n_gui_bui_fetch_c__ext_page_index
    n_gui_bui_fetch_c__wc_derive --> n_gui_bui_fetch_c__page_js_host_allowlisted
    n_gui_bui_fetch_c__gui_seed_extensions --> n_gui_bui_fetch_c__ext_page_index
    n_gui_bui_fetch_c__drop_repl_worker --> n_gui_bui_fetch_c__close_page_worker
    n_gui_bui_fetch_c__panel_launch --> n_gui_bui_fetch_c__fetch_job_free
    n_gui_bui_fetch_c__panel_launch --> n_gui_bui_fetch_c__gui_seed_extensions
    n_gui_bui_fetch_c__show_images --> n_gui_bui_fetch_c__load_images
    n_gui_bui_fetch_c__render_current --> n_gui_bui_fetch_c__render_current_ex
    n_gui_bui_fetch_c__fetch_job_free -.-> n_gui_bui_shared_h__gui_net_ctx_free
    n_gui_bui_fetch_c__save_url_as -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_fetch_c__save_url_as -.-> n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_fetch_c__save_url_as -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_fetch_c__save_url_as -.-> n_src_browser_c__browser_set_status
    n_gui_bui_fetch_c__addon_launch -.-> n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_fetch_c__is_frame_href -.-> n_src_css_color_c__strncmp
    n_gui_bui_fetch_c__fill_canvas_slot -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_fetch_c__load_images -.-> n_gui_bui_shared_h__fill_frame_slot
    n_gui_bui_fetch_c__load_images -.-> n_src_prefetch_c__pf_pool_start
```

## Functions

<a id="records"></a>

### `records`

`function` | [gui/bui_fetch.c:3](../../gui/bui_fetch.c#L3)

```c
* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h" static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_load.` |  |  |
| `md` | `spec/image_loader.` |  |  |

**Returns:** `* completion`

---

<a id="fetch_job_free"></a>

### `fetch_job_free`

`function` | [gui/bui_fetch.c:19](../../gui/bui_fetch.c#L19)

```c
void fetch_job_free(fetch_job *j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `fetch_job *` |  |  |

*Calls:* [`gui_load_free`](#gui_load_free), [`gui_net_ctx_free`](gui.bui_shared.h.md#gui_net_ctx_free)

*Called by:* [`panel_launch`](#panel_launch)

---

<a id="nav_supersede"></a>

### `nav_supersede`

`function` | [gui/bui_fetch.c:188](../../gui/bui_fetch.c#L188)

```c
void nav_supersede(browser_window *w)
```

Cancels the active tab's network navigation (its transfer stops at the next libcurl poll, its result is dropped) and lets go of it.

Idempotent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="fetch_launch"></a>

### `fetch_launch`

`function` | [gui/bui_fetch.c:267](../../gui/bui_fetch.c#L267)

```c
int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void *body, size_t body_len, const char *content_type)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `allowlisted` | `int` |  |  |
| `is_post` | `int` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |

**Returns:** `int`

---

<a id="save_url_as"></a>

### `save_url_as`

`function` | [gui/bui_fetch.c:273](../../gui/bui_fetch.c#L273)

```c
void save_url_as(browser_window *w, const char *url)
```

Downloads url for the user, from this page: its own request, the load in flight is not touched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

> **Inherited:** Documentation from [`save_url_as`](#save_url_as) (gui/bui_shared.h:1100).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`prepare_fetch`](gui.bui_shared.h.md#prepare_fetch), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="addon_launch"></a>

### `addon_launch`

`function` | [gui/bui_fetch.c:284](../../gui/bui_fetch.c#L284)

```c
nt_token *addon_launch(browser_window *w, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `nt_token *`

*Calls:* [`prepare_fetch`](gui.bui_shared.h.md#prepare_fetch)

---

<a id="memo_surface_free"></a>

### `memo_surface_free`

`function` | [gui/bui_fetch.c:295](../../gui/bui_fetch.c#L295)

```c
void memo_surface_free(void *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `void *` |  |  |

---

<a id="is_frame_href"></a>

### `is_frame_href`

`function` | [gui/bui_fetch.c:392](../../gui/bui_fetch.c#L392)

```c
int is_frame_href(const char *href)
```

A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): its "image" is a surface rendered here, never bytes fetched from the network.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`load_images`](#load_images)

---

<a id="is_canvas_href"></a>

### `is_canvas_href`

`function` | [gui/bui_fetch.c:395](../../gui/bui_fetch.c#L395)

```c
int is_canvas_href(const char *href)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`load_images`](#load_images)

---

<a id="fill_canvas_slot"></a>

### `fill_canvas_slot`

`function` | [gui/bui_fetch.c:399](../../gui/bui_fetch.c#L399)

```c
void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)
```

A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no fetch, no decode.

A canvas without pixels keeps no surface and paints nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `slot` | `ui_image *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`load_images`](#load_images)

---

<a id="image_ask"></a>

### `image_ask`

`function` | [gui/bui_fetch.c:437](../../gui/bui_fetch.c#L437)

```c
void image_ask(browser_window *w, const char *href, int *state)
```

Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land.

A URL already on its way is not asked for twice: images_land fills every slot that names it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |
| `state` | `int *` |  |  |

*Called by:* [`load_images`](#load_images)

---

<a id="load_images"></a>

### `load_images`

`function` | [gui/bui_fetch.c:451](../../gui/bui_fetch.c#L451)

```c
void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `defer` | `int` |  |  |

*Calls:* [`fill_canvas_slot`](#fill_canvas_slot), [`image_ask`](#image_ask), [`is_canvas_href`](#is_canvas_href), [`is_frame_href`](#is_frame_href), [`fill_frame_slot`](gui.bui_shared.h.md#fill_frame_slot), [`pf_pool_start`](src.prefetch.c.md#pf_pool_start), [`url_is_file`](src.url.c.md#url_is_file)

*Called by:* [`show_images`](#show_images)

---

<a id="string"></a>

### `string`

`function` | [gui/bui_fetch.c:539](../../gui/bui_fetch.c#L539)

```c
* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike load_images which still reads b->img_decision (a * box def carries no decision field, only t
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `images` | `or off by caps.` |  |  |

**Returns:** `* or an empty`

*Calls:* [`load_bg_images`](gui.bui_shared.h.md#load_bg_images)

---

<a id="toggle"></a>

### `toggle`

`function` | [gui/bui_fetch.c:602](../../gui/bui_fetch.c#L602)

```c
* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source (start/error pages stay in plain-text mode). * * allow_js_nav: on a FRESH load (not
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` | `images/` |  |  |

**Returns:** `* No network: a capability`

---

<a id="page_js_host_allowlisted"></a>

### `page_js_host_allowlisted`

`function` | [gui/bui_fetch.c:613](../../gui/bui_fetch.c#L613)

```c
int page_js_host_allowlisted(const browser_window *w)
```

Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is ON or the host is on the js.conf allowlist).

Pure read of the window state; reused by render_current_ex and the Freebug REPL's lazy worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`page_policy_host`](gui.bui_shared.h.md#page_policy_host)

*Called by:* [`compute_page_js`](#compute_page_js), [`wc_derive`](#wc_derive)

---

<a id="compute_page_js"></a>

### `compute_page_js`

`function` | [gui/bui_fetch.c:619](../../gui/bui_fetch.c#L619)

```c
int compute_page_js(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`page_js_host_allowlisted`](#page_js_host_allowlisted), [`jsp_enabled`](src.js_policy.c.md#jsp_enabled)

---

<a id="page_wc"></a>

### `page_wc`

`function` | [gui/bui_fetch.c:633](../../gui/bui_fetch.c#L633)

```c
wc_caps page_wc(const browser_window *w)
```

The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust, or an extension's own page.

One derivation for the load, every re-render and the Freebug REPL worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `wc_caps`

---

<a id="wc_derive"></a>

### `wc_derive`

`function` | [gui/bui_fetch.c:634](../../gui/bui_fetch.c#L634)

```c
return wc_derive((wc_input)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wc_input` |  |  |  |

**Returns:** `return`

*Calls:* [`ext_page_index`](#ext_page_index), [`page_js_host_allowlisted`](#page_js_host_allowlisted), [`page_host_allowlisted`](gui.bui_shared.h.md#page_host_allowlisted)

---

<a id="ext_page_index"></a>

### `ext_page_index`

`function` | [gui/bui_fetch.c:646](../../gui/bui_fetch.c#L646)

```c
size_t ext_page_index(const browser_window *w, const char *url)
```

The installed extension whose own page url is (spec/ext_pages.md), or (size_t)-1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ext_page_index`](#ext_page_index) (gui/bui_shared.h:948).

*Called by:* [`gui_seed_extensions`](#gui_seed_extensions), [`wc_derive`](#wc_derive)

---

<a id="gui_seed_extensions"></a>

### `gui_seed_extensions`

`function` | [gui/bui_fetch.c:652](../../gui/bui_fetch.c#L652)

```c
void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)
```

The user's WebExtension content scripts for a top document at url (spec/webext.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `url` | `char *` |  |  |
| `popup` | `int` |  |  |

> **Inherited:** Documentation from [`gui_seed_extensions`](#gui_seed_extensions) (gui/bui_shared.h:247).

*Calls:* [`ext_page_index`](#ext_page_index)

*Called by:* [`panel_launch`](#panel_launch)

---

<a id="seed_local_storage"></a>

### `seed_local_storage`

`function` | [gui/bui_fetch.c:674](../../gui/bui_fetch.c#L674)

```c
void seed_local_storage(browser_window *w, tab *t, int trusted)
```

Seeds the next load's localStorage from the window's in-memory store (trusted host only; cleared otherwise so a reused worker never carries another page's store).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `trusted` | `int` |  |  |

---

<a id="collect_local_storage"></a>

### `collect_local_storage`

`function` | [gui/bui_fetch.c:689](../../gui/bui_fetch.c#L689)

```c
void collect_local_storage(browser_window *w, const tab_page *page)
```

Takes the page's changed localStorage (already validated by the tab reader) into the window's store.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="live_release"></a>

### `live_release`

`function` | [gui/bui_fetch.c:730](../../gui/bui_fetch.c#L730)

```c
void live_release(page_live *l)
```

The tab itself goes away: its worker, sockets, frames and console with it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `page_live *` |  |  |

---

<a id="close_page_worker"></a>

### `close_page_worker`

`function` | [gui/bui_fetch.c:737](../../gui/bui_fetch.c#L737)

```c
void close_page_worker(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ext_window_gone`](gui.bui_shared.h.md#ext_window_gone)

*Called by:* [`drop_repl_worker`](#drop_repl_worker)

---

<a id="drop_repl_worker"></a>

### `drop_repl_worker`

`function` | [gui/bui_fetch.c:743](../../gui/bui_fetch.c#L743)

```c
void drop_repl_worker(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`close_page_worker`](#close_page_worker), [`freebug_panes_invalidate`](gui.bui_shared.h.md#freebug_panes_invalidate), [`freebug_redraw`](gui.bui_shared.h.md#freebug_redraw)

---

<a id="gui_viewport_w"></a>

### `gui_viewport_w`

`function` | [gui/bui_fetch.c:755](../../gui/bui_fetch.c#L755)

```c
int gui_viewport_w(const browser_window *w)
```

The viewport width @media and the viewport units see: the WINDOW width, scrollbar gutter included (Media Queries 4 §4.1 "including the size of a rendered scroll bar"; CSS Values 4 §6.1.2: scrollbars are assumed not to exist).

Firefox at a 1012 px window matches min-width:1012px and never max-width:1000px; subtracting our gutter put jkanime and GitHub on their narrow breakpoint. The paint width is still content_width().

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="schedule_js_tick"></a>

### `schedule_js_tick`

`function` | [gui/bui_fetch.c:769](../../gui/bui_fetch.c#L769)

```c
void schedule_js_tick(browser_window *w, int next_ms)
```

Schedules the next JS timer tick from the worker's reported smallest pending delay (tab_page.next_timer_ms; < 0 = nothing pending).

The event loop fires it through the poll timeout; a 16 ms floor keeps a 0 ms chain from busy-spinning.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `next_ms` | `int` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="gui_load_free"></a>

### `gui_load_free`

`function` | [gui/bui_fetch.c:780](../../gui/bui_fetch.c#L780)

```c
void gui_load_free(gui_load *g)
```

Lets go of a load that was not applied; never waits for its worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gui_load *` |  |  |

*Calls:* [`gui_net_ctx_retire`](gui.bui_shared.h.md#gui_net_ctx_retire)

*Called by:* [`fetch_job_free`](#fetch_job_free)

---

<a id="window"></a>

### `window`

`function` | [gui/bui_fetch.c:807](../../gui/bui_fetch.c#L807)

```c
* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx = gui_net_ctx_new(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/subreq_async.` |  |  |

**Returns:** `* after the first paint and no fetch thread ever reads the`

---

<a id="panel_launch"></a>

### `panel_launch`

`function` | [gui/bui_fetch.c:870](../../gui/bui_fetch.c#L870)

```c
int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh)
```

Loads an extension page beside the page on screen (bui_fetch.c); takes html.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `nav` | `nt_token *` |  |  |
| `url` | `char *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `vw` | `int` |  |  |
| `vh` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`panel_launch`](#panel_launch) (gui/bui_shared.h:918).

*Calls:* [`fetch_job_free`](#fetch_job_free), [`gui_seed_extensions`](#gui_seed_extensions), [`gui_net_ctx_new`](gui.bui_shared.h.md#gui_net_ctx_new)

---

<a id="fonts_drop"></a>

### `fonts_drop`

`function` | [gui/bui_fetch.c:898](../../gui/bui_fetch.c#L898)

```c
void fonts_drop(pgl_fonts *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

---

<a id="fonts_sync"></a>

### `fonts_sync`

`function` | [gui/bui_fetch.c:907](../../gui/bui_fetch.c#L907)

```c
void fonts_sync(browser_window *w)
```

Before a frame: the shaper holds the faces of the page on screen.

Never opens the network.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="show_images"></a>

### `show_images`

`function` | [gui/bui_fetch.c:952](../../gui/bui_fetch.c#L952)

```c
void show_images(browser_window *w)
```

Asks for the page's images; they land as they arrive, backgrounds near the viewport.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`load_images`](#load_images), [`load_bg_images`](gui.bui_shared.h.md#load_bg_images)

---

<a id="alive"></a>

### `ALIVE`

`function` | [gui/bui_fetch.c:1043](../../gui/bui_fetch.c#L1043)

```c
* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */ fb_buffer_free(&w->live.console);
```

**Returns:** `its handlers, timers and the console REPL run in it. */ fb_buffer_free(&w->live.console)`

---

<a id="render_current_ex"></a>

### `render_current_ex`

`function` | [gui/bui_fetch.c:1073](../../gui/bui_fetch.c#L1073)

```c
void render_current_ex(browser_window *w, int allow_js_nav)
```

Renders the cached source here and now.

For a page without network (about:, a local file): it lands before the call returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `allow_js_nav` | `int` |  |  |

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`render_apply`](gui.bui_shared.h.md#render_apply)

*Called by:* [`render_current`](#render_current)

---

<a id="render_current"></a>

### `render_current`

`function` | [gui/bui_fetch.c:1137](../../gui/bui_fetch.c#L1137)

```c
void render_current(browser_window *w)
```

Re-renders the page on screen from its cached source (a toggle changed what it may show).

A network page re-runs off this thread and swaps in when ready, keeping its scroll.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`render_current_ex`](#render_current_ex), [`load_launch`](gui.bui_shared.h.md#load_launch), [`url_is_file`](src.url.c.md#url_is_file), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="show_busy"></a>

### `show_busy`

`function` | [gui/bui_fetch.c:1170](../../gui/bui_fetch.c#L1170)

```c
void show_busy(browser_window *w)
```

Marks a request in flight and paints a frame so the spinner appears at once.

The fetch now runs on a worker thread, so the event loop keeps animating the spinner and stays responsive until deliver_fetch_result lands the page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="show_fetch_error"></a>

### `show_fetch_error`

`function` | [gui/bui_fetch.c:1179](../../gui/bui_fetch.c#L1179)

```c
void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted)
```

Replaces the page with the standard "Failed to load" diagnostic for status ss on url. allowlisted tailors the hint (already retried vs. how to override).

Shared by the GET and POST async-result handlers so the message stays in one place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `ss` | `sf_status` |  |  |
| `allowlisted` | `int` |  |  |

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`host_from_url`](gui.bui_shared.h.md#host_from_url), [`set_cache`](gui.bui_shared.h.md#set_cache), [`failed`](src.shims.worker.js.md#failed)

---

<a id="identity_load"></a>

### `identity_load`

`function` | [gui/bui_fetch.c:1246](../../gui/bui_fetch.c#L1246)

```c
void identity_load(browser_window *w)
```

Loads the persisted identity into the window (startup).

An unreadable line is the default.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_fetch.c:6](../../gui/bui_fetch.c#L6)

```c
#define _GNU_SOURCE
```

---
