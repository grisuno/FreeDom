# `gui/bui_hit.c`

> Source: [gui/bui_hit.c:1](../../gui/bui_hit.c#L1) | language `c` | coverage 39.4% | [API index](../index.md)

## Contents

- **Structs:** [`hit_spot`](#hit_spot), [`pic_guard`](#pic_guard), [`frame_rect`](#frame_rect)
- **Type Aliases:** [`h`](#h)
- **Functions:** [`scrolling`](#scrolling), [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`link_at_point`](#link_at_point), [`image_at_point`](#image_at_point), [`box`](#box), [`video_at_point`](#video_at_point), [`fragment`](#fragment), [`cursor_at_point`](#cursor_at_point), [`node_at_point`](#node_at_point), [`Firefox`](#firefox), [`event_node_at`](#event_node_at), [`frag_at_point`](#frag_at_point), [`box_at_point`](#box_at_point), [`doc_hit_at`](#doc_hit_at), [`frames_after_input`](#frames_after_input), [`frame_press`](#frame_press), [`frame_capture_move`](#frame_capture_move), [`frame_hover`](#frame_hover), [`frame_capture_release`](#frame_capture_release), [`SRQ_SMOOTH`](#srq_smooth), [`started`](#started), [`url_fragment`](#url_fragment), [`frag_hold_check`](#frag_hold_check), [`navigate_fragment_ex`](#navigate_fragment_ex), [`navigate_fragment`](#navigate_fragment)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hit_spot
    <<struct>> hit_spot
    class pic_guard
    <<struct>> pic_guard
    class h
    <<type_alias>> h
    class frame_rect
    <<struct>> frame_rect
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_hit_c__link_at_point(["link_at_point"])
    n_gui_bui_hit_c__hit_layout(["hit_layout"])
    n_gui_bui_hit_c__hit_layout_done(["hit_layout_done"])
    n_gui_bui_hit_c__hit_scroll(["hit_scroll"])
    n_gui_bui_hit_c__image_at_point(["image_at_point"])
    n_gui_bui_hit_c__video_at_point(["video_at_point"])
    n_gui_bui_hit_c__cursor_at_point(["cursor_at_point"])
    n_gui_bui_hit_c__node_at_point(["node_at_point"])
    n_gui_bui_hit_c__frag_at_point(["frag_at_point"])
    n_gui_bui_hit_c__event_node_at(["event_node_at"])
    n_gui_bui_hit_c__box_at_point(["box_at_point"])
    n_gui_bui_hit_c__frame_press(["frame_press"])
    n_gui_bui_hit_c__frames_after_input(["frames_after_input"])
    n_gui_bui_hit_c__frame_capture_move(["frame_capture_move"])
    n_gui_bui_hit_c__frame_hover(["frame_hover"])
    n_gui_bui_hit_c__frame_capture_release(["frame_capture_release"])
    n_gui_bui_hit_c__SRQ_SMOOTH(["SRQ_SMOOTH"])
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__link_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__image_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__image_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__image_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__video_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__cursor_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__node_at_point --> n_gui_bui_hit_c__frag_at_point
    n_gui_bui_hit_c__event_node_at --> n_gui_bui_hit_c__node_at_point
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_layout
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_layout_done
    n_gui_bui_hit_c__frag_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__box_at_point --> n_gui_bui_hit_c__hit_scroll
    n_gui_bui_hit_c__frame_press --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_press --> n_gui_bui_hit_c__video_at_point
    n_gui_bui_hit_c__frame_capture_move --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_hover --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__frame_capture_release --> n_gui_bui_hit_c__frames_after_input
    n_gui_bui_hit_c__SRQ_SMOOTH --> n_gui_bui_hit_c__hit_layout
```

## Structs

<a id="hit_spot"></a>

### `hit_spot`

`struct` | [gui/bui_hit.c:238](../../gui/bui_hit.c#L238)

```c
typedef struct
```

A point over a painted layout, in the window.

---

<a id="pic_guard"></a>

### `pic_guard`

`struct` | [gui/bui_hit.c:275](../../gui/bui_hit.c#L275)

```c
typedef struct
```

---

<a id="frame_rect"></a>

### `frame_rect`

`struct` | [gui/bui_hit.c:801](../../gui/bui_hit.c#L801)

```c
typedef struct frame_rect { double x, y, w, h; } frame_rect;
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [gui/bui_hit.c:800](../../gui/bui_hit.c#L800)

```c
typedef struct frame_rect { double x, y, w, h;
```

---

## Functions

<a id="scrolling"></a>

### `scrolling`

`function` | [gui/bui_hit.c:3](../../gui/bui_hit.c#L3)

```c
* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include <limits.h> #include "bui_shared.h" #include "hit_stack.h" static int box_pointer_events_none
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/anchor.` |  |  |

**Returns:** `* plus pointer routing into frames and fragment`

---

<a id="hit_layout"></a>

### `hit_layout`

`function` `const` | [gui/bui_hit.c:20](../../gui/bui_hit.c#L20)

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

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`image_at_point`](#image_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="hit_layout_done"></a>

### `hit_layout_done`

`function` | [gui/bui_hit.c:30](../../gui/bui_hit.c#L30)

```c
void hit_layout_done(rc_layout *own, int owned)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `own` | `rc_layout *` |  |  |
| `owned` | `int` |  |  |

*Calls:* [`rc_free`](gui.bui_shared.h.md#rc_free)

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`image_at_point`](#image_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="hit_scroll"></a>

### `hit_scroll`

`function` | [gui/bui_hit.c:36](../../gui/bui_hit.c#L36)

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

*Called by:* [`SRQ_SMOOTH`](#srq_smooth), [`box_at_point`](#box_at_point), [`cursor_at_point`](#cursor_at_point), [`frag_at_point`](#frag_at_point), [`image_at_point`](#image_at_point), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point)

---

<a id="link_at_point"></a>

### `link_at_point`

`function` `const` | [gui/bui_hit.c:319](../../gui/bui_hit.c#L319)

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

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="image_at_point"></a>

### `image_at_point`

`function` `const` | [gui/bui_hit.c:353](../../gui/bui_hit.c#L353)

```c
const rd_block *image_at_point(browser_window *w, double px, double py)
```

The picture painted at a point, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `rd_block *`

> **Inherited:** Documentation from [`image_at_point`](#image_at_point) (gui/bui_shared.h:1268).

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_hit.c:393](../../gui/bui_hit.c#L393)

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

`function` `const` | [gui/bui_hit.c:396](../../gui/bui_hit.c#L396)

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

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`is_frame_href`](gui.bui_shared.h.md#is_frame_href), [`live_frame_view`](gui.bui_shared.h.md#live_frame_view), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`row_align_offset`](gui.bui_shared.h.md#row_align_offset), [`video_row_rect`](gui.bui_shared.h.md#video_row_rect)

*Called by:* [`frame_press`](#frame_press)

---

<a id="fragment"></a>

### `fragment`

`function` | [gui/bui_hit.c:485](../../gui/bui_hit.c#L485)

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

`function` | [gui/bui_hit.c:494](../../gui/bui_hit.c#L494)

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

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="node_at_point"></a>

### `node_at_point`

`function` | [gui/bui_hit.c:531](../../gui/bui_hit.c#L531)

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

*Called by:* [`event_node_at`](#event_node_at), [`page_key_default`](gui.bui_keys.c.md#page_key_default), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="firefox"></a>

### `Firefox`

`function` | [gui/bui_hit.c:539](../../gui/bui_hit.c#L539)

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

<a id="event_node_at"></a>

### `event_node_at`

`function` | [gui/bui_hit.c:569](../../gui/bui_hit.c#L569)

```c
dom_node_id event_node_at(browser_window *w, double px, double py)
```

What a pointer event at (px, py) is about: an element, or the page itself where nothing is laid out -- the worker, which has the tree, names the element of that point (spec/box_hit.md «El punto vacío»).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`node_at_point`](#node_at_point), [`content_geometry`](gui.bui_shared.h.md#content_geometry)

*Called by:* [`inspect_motion`](gui.bui_inspect.c.md#inspect_motion), [`inspect_press`](gui.bui_inspect.c.md#inspect_press), [`media_bar_press`](gui.bui_mse.c.md#media_bar_press), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="frag_at_point"></a>

### `frag_at_point`

`function` | [gui/bui_hit.c:577](../../gui/bui_hit.c#L577)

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

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

*Called by:* [`node_at_point`](#node_at_point)

---

<a id="box_at_point"></a>

### `box_at_point`

`function` | [gui/bui_hit.c:730](../../gui/bui_hit.c#L730)

```c
int box_at_point(browser_window *w, double px, double py)
```

Reads the retained layout, the one on screen.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="doc_hit_at"></a>

### `doc_hit_at`

`function` | [gui/bui_hit.c:740](../../gui/bui_hit.c#L740)

```c
void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double left, double content_w, double scroll, doc_hit *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |
| `content_w` | `double` |  |  |
| `scroll` | `double` |  |  |
| `out` | `doc_hit *` |  |  |

*Calls:* [`doc_hit.node`](gui.bui_shared.h.md#doc_hit-node), [`input_in_layout`](gui.bui_shared.h.md#input_in_layout), [`input_is_editable`](gui.bui_shared.h.md#input_is_editable)

---

<a id="frames_after_input"></a>

### `frames_after_input`

`function` | [gui/bui_hit.c:931](../../gui/bui_hit.c#L931)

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

`function` | [gui/bui_hit.c:938](../../gui/bui_hit.c#L938)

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

*Calls:* [`frames_after_input`](#frames_after_input), [`video_at_point`](#video_at_point), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="frame_capture_move"></a>

### `frame_capture_move`

`function` | [gui/bui_hit.c:965](../../gui/bui_hit.c#L965)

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

`function` | [gui/bui_hit.c:979](../../gui/bui_hit.c#L979)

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

`function` | [gui/bui_hit.c:1007](../../gui/bui_hit.c#L1007)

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

*Calls:* [`frames_after_input`](#frames_after_input), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="srq_smooth"></a>

### `SRQ_SMOOTH`

`function` | [gui/bui_hit.c:1024](../../gui/bui_hit.c#L1024)

```c
* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when * the...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `smooth` | `or SRQ_AUTO under root scroll-behavior:` |  |  |

**Returns:** `* lets`

*Calls:* [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`geom_from_layout`](gui.bui_shared.h.md#geom_from_layout), [`iscroll_request`](gui.bui_shared.h.md#iscroll_request), [`iscroll_reveal`](gui.bui_shared.h.md#iscroll_reveal), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_animate_to_ms`](gui.bui_shared.h.md#scroll_animate_to_ms) and 1 more

---

<a id="started"></a>

### `started`

`function` | [gui/bui_hit.c:1076](../../gui/bui_hit.c#L1076)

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

`function` `const` | [gui/bui_hit.c:1115](../../gui/bui_hit.c#L1115)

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

`function` | [gui/bui_hit.c:1172](../../gui/bui_hit.c#L1172)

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

`function` | [gui/bui_hit.c:1196](../../gui/bui_hit.c#L1196)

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

*Calls:* [`set_page_url`](gui.bui_shared.h.md#set_page_url), [`browser_push_state`](src.browser.c.md#browser_push_state), [`browser_replace_state`](src.browser.c.md#browser_replace_state)

*Called by:* [`navigate_fragment`](#navigate_fragment)

---

<a id="navigate_fragment"></a>

### `navigate_fragment`

`function` | [gui/bui_hit.c:1222](../../gui/bui_hit.c#L1222)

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
