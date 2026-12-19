# `gui/bui_hit.c`

> Source: [gui/bui_hit.c:1](../../gui/bui_hit.c#L1) | language `c` | coverage 34.6% | [API index](../index.md)

## Contents

- **Functions:** [`scrolling`](#scrolling), [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`link_at_point`](#link_at_point), [`box`](#box), [`video_at_point`](#video_at_point), [`fragment`](#fragment), [`cursor_at_point`](#cursor_at_point), [`node_at_point`](#node_at_point), [`Firefox`](#firefox), [`frag_at_point`](#frag_at_point), [`frame_node_at`](#frame_node_at), [`frames_after_input`](#frames_after_input), [`frame_press`](#frame_press), [`frame_capture_move`](#frame_capture_move), [`frame_hover`](#frame_hover), [`frame_capture_release`](#frame_capture_release), [`SRQ_SMOOTH`](#srq_smooth), [`started`](#started), [`url_fragment`](#url_fragment), [`frag_hold_check`](#frag_hold_check), [`navigate_fragment_ex`](#navigate_fragment_ex), [`navigate_fragment`](#navigate_fragment)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_hit_c__link_at_point(["link_at_point"])
    n_gui_bui_hit_c__hit_layout(["hit_layout"])
    n_gui_bui_hit_c__hit_layout_done(["hit_layout_done"])
    n_gui_bui_hit_c__hit_scroll(["hit_scroll"])
    n_gui_bui_hit_c__video_at_point(["video_at_point"])
    n_gui_bui_hit_c__cursor_at_point(["cursor_at_point"])
    n_gui_bui_hit_c__node_at_point(["node_at_point"])
    n_gui_bui_hit_c__frag_at_point(["frag_at_point"])
    n_gui_bui_hit_c__frame_press(["frame_press"])
    n_gui_bui_hit_c__frames_after_input(["frames_after_input"])
    n_gui_bui_hit_c__frame_capture_move(["frame_capture_move"])
    n_gui_bui_hit_c__frame_hover(["frame_hover"])
    n_gui_bui_hit_c__frame_capture_release(["frame_capture_release"])
    n_gui_bui_hit_c__SRQ_SMOOTH(["SRQ_SMOOTH"])
    n_gui_bui_hit_c__navigate_fragment(["navigate_fragment"])
    n_gui_bui_hit_c__navigate_fragment_ex(["navigate_fragment_ex"])
    n_gui_bui_shared_h__layout_doc["bui_shared.layout_doc"]
    n_gui_bui_shared_h__layout_for_frame["bui_shared.layout_for_frame"]
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__node_at_point --> n_gui_bui_hit_c__frag_at_point
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__frame_press --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_press --> n_gui_bui_hit_c__video_at_point
    n_gui_bui_hit_c__frame_capture_move --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_hover --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_capture_release --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__SRQ_SMOOTH --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__SRQ_SMOOTH --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__SRQ_SMOOTH --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__navigate_fragment --> n_gui_bui_hit_c__navigate_fragment_ex
    n_gui_bui_hit_c__hit_layout -.-> n_gui_bui_shared_h__layout_doc
    n_gui_bui_hit_c__hit_layout -.-> n_gui_bui_shared_h__layout_for_frame
```

## Functions

<a id="scrolling"></a>

### `scrolling`

`function` | [gui/bui_hit.c:3](../../gui/bui_hit.c#L3)

```c
* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int box_pointer_events_none(const rd_doc *doc, int block_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/anchor.` |  |  |

**Returns:** `* plus pointer routing into frames and fragment`

---

<a id="hit_layout"></a>

### `hit_layout`

`function` `const` | [gui/bui_hit.c:16](../../gui/bui_hit.c#L16)

```c
const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int *owned)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `content_h` | `double` |  |  |
| `own` | `rc_layout *` |  |  |
| `owned` | `int *` |  |  |

**Returns:** `rc_layout *`

*Calls:* [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`layout_for_frame`](gui.bui_shared.h.md#layout_for_frame), [`position_doc`](gui.bui_shared.h.md#position_doc)

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="hit_layout_done"></a>

### `hit_layout_done`

`function` | [gui/bui_hit.c:26](../../gui/bui_hit.c#L26)

```c
void hit_layout_done(rc_layout *own, int owned)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `own` | `rc_layout *` |  |  |
| `owned` | `int` |  |  |

*Calls:* [`rc_free`](gui.bui_shared.h.md#rc_free)

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="hit_scroll"></a>

### `hit_scroll`

`function` | [gui/bui_hit.c:32](../../gui/bui_hit.c#L32)

```c
double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)
```

The scroll the last frame was painted at: w->scroll clamped to the page, exactly as paint_structured clamps it, so a hit lands where the pixels are.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `content_h` | `double` |  |  |

**Returns:** `double`

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="link_at_point"></a>

### `link_at_point`

`function` `const` | [gui/bui_hit.c:169](../../gui/bui_hit.c#L169)

```c
const char *link_at_point(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `char *`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_margin_x`](gui.bui_shared.h.md#content_margin_x), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_hit.c:214](../../gui/bui_hit.c#L214)

```c
* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame block's href the playback paints in (NULL for a <video> row);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `player` | `an embedded` |  |  |

**Returns:** `* frame`

---

<a id="video_at_point"></a>

### `video_at_point`

`function` `const` | [gui/bui_hit.c:217](../../gui/bui_hit.c#L217)

```c
const char *video_at_point(browser_window *w, double px, double py, const char **host_out)
```

The video a click at (px,py) plays, or NULL: a <video> row under the cursor, or a live frame box (an embedded player) whose frame -- else the top document -- carries a video. *host_out is the frame block's href the playback paints in (NULL for a <video> row); both alias w->doc / the frame host and stay valid until the next rebuild or frame tick.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `host_out` | `char **` |  |  |

**Returns:** `char *`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_margin_x`](gui.bui_shared.h.md#content_margin_x), [`content_width`](gui.bui_shared.h.md#content_width), [`is_frame_href`](gui.bui_shared.h.md#is_frame_href), [`live_frame_view`](gui.bui_shared.h.md#live_frame_view), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`vpk_playable`](include.video_pick.h.md#vpk_playable)

*Called by:* [`frame_press`](#frame_press)

---

<a id="fragment"></a>

### `fragment`

`function` | [gui/bui_hit.c:292](../../gui/bui_hit.c#L292)

```c
* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven button/div). A separate layout+hit-test walk from * link_at_point/node_at_point (matching
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ones` | `not just linked` |  |  |

**Returns:** `cursor:pointer commonly styles a non-link * clickable element (a JS-driven button/div). A separate layout+hit-test walk from * link_at_point/node_at_point (matching`

---

<a id="cursor_at_point"></a>

### `cursor_at_point`

`function` | [gui/bui_hit.c:301](../../gui/bui_hit.c#L301)

```c
int cursor_at_point(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_margin_x`](gui.bui_shared.h.md#content_margin_x), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="node_at_point"></a>

### `node_at_point`

`function` | [gui/bui_hit.c:338](../../gui/bui_hit.c#L338)

```c
dom_node_id node_at_point(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`frag_at_point`](#frag_at_point)

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="firefox"></a>

### `Firefox`

`function` | [gui/bui_hit.c:346](../../gui/bui_hit.c#L346)

```c
* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_view.` |  |  |
| `tanda` |  |  |  |

**Returns:** `* on its face does in`

*Calls:* [`submit_proxy_for_box`](gui.bui_shared.h.md#submit_proxy_for_box)

---

<a id="frag_at_point"></a>

### `frag_at_point`

`function` | [gui/bui_hit.c:374](../../gui/bui_hit.c#L374)

```c
dom_node_id frag_at_point(browser_window *w, double px, double py, int *out_block_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `out_block_id` | `int *` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_margin_x`](gui.bui_shared.h.md#content_margin_x), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

*Called by:* [`node_at_point`](#node_at_point)

---

<a id="frame_node_at"></a>

### `frame_node_at`

`function` | [gui/bui_hit.c:454](../../gui/bui_hit.c#L454)

```c
dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh, double lx, double ly)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `pv_view *` |  |  |
| `url` | `char *` |  |  |
| `bw` | `int` |  |  |
| `bh` | `int` |  |  |
| `lx` | `double` |  |  |
| `ly` | `double` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`input_in_layout`](gui.bui_shared.h.md#input_in_layout), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`png_content_box`](gui.bui_shared.h.md#png_content_box), [`position_doc`](gui.bui_shared.h.md#position_doc), [`rc_free`](gui.bui_shared.h.md#rc_free), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for), [`rdp_caps_safe`](src.render_policy.c.md#rdp_caps_safe)

*Called by:* [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press)

---

<a id="frames_after_input"></a>

### `frames_after_input`

`function` | [gui/bui_hit.c:576](../../gui/bui_hit.c#L576)

```c
void frames_after_input(browser_window *w)
```

After a worker call into a frame: its timers may be armed (hCaptcha: setTimeout(send, 1)), its posts are queued, its view changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`frames_drain`](gui.bui_shared.h.md#frames_drain), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`refresh_frame_images`](gui.bui_shared.h.md#refresh_frame_images)

*Called by:* [`frame_capture_move`](#frame_capture_move), [`frame_capture_release`](#frame_capture_release), [`frame_hover`](#frame_hover), [`frame_press`](#frame_press)

---

<a id="frame_press"></a>

### `frame_press`

`function` | [gui/bui_hit.c:583](../../gui/bui_hit.c#L583)

```c
int frame_press(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`frames_after_input`](#frames_after_input), [`video_at_point`](#video_at_point)

---

<a id="frame_capture_move"></a>

### `frame_capture_move`

`function` | [gui/bui_hit.c:609](../../gui/bui_hit.c#L609)

```c
int frame_capture_move(browser_window *w, double px, double py)
```

A move while a frame holds the pointer: frame-local, to the pressed node (it bubbles to the document and window listeners a drag uses), also when the pointer has left the box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`frames_after_input`](#frames_after_input)

---

<a id="frame_hover"></a>

### `frame_hover`

`function` | [gui/bui_hit.c:623](../../gui/bui_hit.c#L623)

```c
void frame_hover(browser_window *w, double px, double py)
```

The pointer over a frame without a press (spec/frame_broker.md 9): pointerover/mouseover and pointerout/mouseout when the node under it changes, pointermove/mousemove while it moves, all frame-local -- the same events the top document gets.

Throttled to one worker call per 30 ms: each one re-lays out the frame for its hit-test.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

*Calls:* [`frames_after_input`](#frames_after_input), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="frame_capture_release"></a>

### `frame_capture_release`

`function` | [gui/bui_hit.c:651](../../gui/bui_hit.c#L651)

```c
int frame_capture_release(browser_window *w, double px, double py)
```

The release ends the capture: pointerup/mouseup, then a click when the pointer did not travel (a drag is not a click).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`frames_after_input`](#frames_after_input)

---

<a id="srq_smooth"></a>

### `SRQ_SMOOTH`

`function` | [gui/bui_hit.c:667](../../gui/bui_hit.c#L667)

```c
* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when * the...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `smooth` | `or SRQ_AUTO under root scroll-behavior:` |  |  |

**Returns:** `* lets`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_margin_x`](gui.bui_shared.h.md#content_margin_x), [`content_width`](gui.bui_shared.h.md#content_width), [`geom_from_layout`](gui.bui_shared.h.md#geom_from_layout), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_animate_to_ms`](gui.bui_shared.h.md#scroll_animate_to_ms), [`scroll_apply_request`](gui.bui_shared.h.md#scroll_apply_request)

---

<a id="started"></a>

### `started`

`function` | [gui/bui_hit.c:717](../../gui/bui_hit.c#L717)

```c
* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `again` | `the hash set` |  |  |

**Returns:** `* fragment navigation they`

*Calls:* [`apply_click_result`](gui.bui_shared.h.md#apply_click_result), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_apply_request`](gui.bui_shared.h.md#scroll_apply_request), [`settle_page`](gui.bui_shared.h.md#settle_page), [`tab_anchor_query_ex`](src.tab_parent.c.md#tab_anchor_query_ex)

---

<a id="url_fragment"></a>

### `url_fragment`

`function` `const` | [gui/bui_hit.c:756](../../gui/bui_hit.c#L756)

```c
const char *url_fragment(const char *url)
```

The fragment of url (after the first '#', bounded), or NULL when it has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `char *`

---

<a id="frag_hold_check"></a>

### `frag_hold_check`

`function` | [gui/bui_hit.c:813](../../gui/bui_hit.c#L813)

```c
void frag_hold_check(browser_window *w)
```

Called after every frame: re-applies a held fragment when the document height moved under it, drops the hold once the user scrolled or the window expired.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_max`](gui.bui_shared.h.md#scroll_max)

---

<a id="navigate_fragment_ex"></a>

### `navigate_fragment_ex`

`function` | [gui/bui_hit.c:837](../../gui/bui_hit.c#L837)

```c
void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)
```

Same-document fragment navigation (spec/anchor.md 3): the entry being left keeps its scroll, a new entry is pushed unless the URL is the current one, and the page scrolls.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `fragment` | `char *` |  |  |
| `replace` | `int` |  |  |

*Calls:* [`set_page_url`](gui.bui_shared.h.md#set_page_url), [`strcmp`](gui.bui_tabs.c.md#strcmp), [`browser_push_state`](src.browser.c.md#browser_push_state), [`browser_replace_state`](src.browser.c.md#browser_replace_state)

*Called by:* [`navigate_fragment`](#navigate_fragment)

---

<a id="navigate_fragment"></a>

### `navigate_fragment`

`function` | [gui/bui_hit.c:863](../../gui/bui_hit.c#L863)

```c
void navigate_fragment(browser_window *w, const char *fragment)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `fragment` | `char *` |  |  |

*Calls:* [`navigate_fragment_ex`](#navigate_fragment_ex)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_hit.c:6](../../gui/bui_hit.c#L6)

```c
#define _GNU_SOURCE
```

---
