# `gui/bui_export.c`

> Source: [gui/bui_export.c:1](../../gui/bui_export.c#L1) | language `c` | coverage 30.0% | [API index](../index.md)

## Contents

- **Functions:** [`export_pdf`](#export_pdf), [`ui_persisted_prefs`](#ui_persisted_prefs), [`ui_render_viewport_w`](#ui_render_viewport_w), [`first`](#first), [`live_frame_view`](#live_frame_view), [`fill_frame_slot`](#fill_frame_slot), [`refresh_canvas_slots`](#refresh_canvas_slots), [`images_land`](#images_land), [`refresh_frame_images`](#refresh_frame_images), [`export_png`](#export_png), [`caller`](#caller), [`ui_render_png`](#ui_render_png), [`origin`](#origin), [`ui_render_png_images`](#ui_render_png_images), [`ui_render_png_frames`](#ui_render_png_frames), [`ui_render_pdf_images`](#ui_render_pdf_images), [`ui_dump_layout`](#ui_dump_layout), [`in`](#in)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_export_c__fill_frame_slot(["fill_frame_slot"])
    n_gui_bui_export_c__live_frame_view(["live_frame_view"])
    n_gui_bui_export_c__images_land(["images_land"])
    n_gui_bui_export_c__refresh_frame_images(["refresh_frame_images"])
    n_gui_bui_export_c__export_pdf(["export_pdf"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_src_pdf_export_c__pe_build_path["pdf_export.pe_build_path"]
    n_gui_bui_export_c__ui_persisted_prefs(["ui_persisted_prefs"])
    n_gui_bui_shared_h__freedom_write_dir["bui_shared.freedom_write_dir"]
    n_src_profile_c__profile_load["profile.profile_load"]
    n_src_profile_c__profile_open["profile.profile_open"]
    n_gui_bui_export_c__first(["first"])
    n_gui_bui_shared_h__box_forms_stacking_context["bui_shared.box_forms_stacking_context"]
    n_gui_bui_shared_h__defer_wants["bui_shared.defer_wants"]
    n_gui_bui_shared_h__ov_reconcile["bui_shared.ov_reconcile"]
    n_gui_bui_shared_h__paint_box_and_direct_rows["bui_shared.paint_box_and_direct_rows"]
    n_gui_bui_shared_h__paint_content_row_ex["bui_shared.paint_content_row_ex"]
    n_gui_bui_shared_h__paint_owned_negz["bui_shared.paint_owned_negz"]
    n_gui_bui_shared_h__row_owner_block_id["bui_shared.row_owner_block_id"]
    n_gui_bui_shared_h__is_frame_href["bui_shared.is_frame_href"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_url_c__url_resolve_https["url.url_resolve_https"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_export_c__refresh_canvas_slots(["refresh_canvas_slots"])
    n_gui_bui_shared_h__fill_canvas_slot["bui_shared.fill_canvas_slot"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_gui_bui_export_c__fill_frame_slot --> n_gui_bui_export_c__live_frame_view
    n_gui_bui_export_c__images_land --> n_gui_bui_export_c__refresh_frame_images
    n_gui_bui_export_c__refresh_frame_images --> n_gui_bui_export_c__fill_frame_slot
    n_gui_bui_export_c__export_pdf -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_export_c__export_pdf -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_export_c__export_pdf -.-> n_src_browser_c__browser_set_status
    n_gui_bui_export_c__export_pdf -.-> n_src_pdf_export_c__pe_build_path
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_gui_bui_shared_h__freedom_write_dir
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_src_profile_c__profile_load
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_src_profile_c__profile_open
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__box_forms_stacking_context
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__defer_wants
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__ov_reconcile
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_box_and_direct_rows
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_content_row_ex
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_owned_negz
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__row_owner_block_id
    n_gui_bui_export_c__live_frame_view -.-> n_gui_bui_shared_h__is_frame_href
    n_gui_bui_export_c__live_frame_view -.-> n_src_css_color_c__strncmp
    n_gui_bui_export_c__live_frame_view -.-> n_src_url_c__url_resolve_https
    n_gui_bui_export_c__live_frame_view -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_export_c__fill_frame_slot -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_export_c__refresh_canvas_slots -.-> n_gui_bui_shared_h__fill_canvas_slot
    n_gui_bui_export_c__refresh_canvas_slots -.-> n_gui_bui_shared_h__find_image
```

## Functions

<a id="export_pdf"></a>

### `export_pdf`

`function` | [gui/bui_export.c:136](../../gui/bui_export.c#L136)

```c
void export_pdf(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status), [`pe_build_path`](src.pdf_export.c.md#pe_build_path)

---

<a id="ui_persisted_prefs"></a>

### `ui_persisted_prefs`

`function` | [gui/bui_export.c:174](../../gui/bui_export.c#L174)

```c
int ui_persisted_prefs(prefs_state *out)
```

The GUI's persisted choices (JS mode, images/CSS toggles, reader) from the encrypted profile, so `--as-gui` shows what the window shows.

Fills safe defaults and returns -1 when the profile is absent or unreadable. Never writes prefs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `prefs_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ui_persisted_prefs`](#ui_persisted_prefs) (include/ui.h:161).

*Calls:* [`freedom_write_dir`](gui.bui_shared.h.md#freedom_write_dir), [`profile_load`](src.profile.c.md#profile_load), [`profile_open`](src.profile.c.md#profile_open)

---

<a id="ui_render_viewport_w"></a>

### `ui_render_viewport_w`

`function` | [gui/bui_export.c:185](../../gui/bui_export.c#L185)

```c
int ui_render_viewport_w(void)
```

The fixed canvas width (px) every headless render (ui_render_png/pdf, ui_dump_layout) lays out at.

The headless driver feeds it to tab_set_viewport_w so @media width queries match the width the page is actually painted at.

**Returns:** `int`

> **Inherited:** Documentation from [`ui_render_viewport_w`](#ui_render_viewport_w) (include/ui.h:156).

---

<a id="first"></a>

### `first`

`function` | [gui/bui_export.c:189](../../gui/bui_export.c#L189)

```c
* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `behind the` |  |  |

**Returns:** `* decoration`

*Calls:* [`box_forms_stacking_context`](gui.bui_shared.h.md#box_forms_stacking_context), [`defer_wants`](gui.bui_shared.h.md#defer_wants), [`ov_reconcile`](gui.bui_shared.h.md#ov_reconcile), [`paint_box_and_direct_rows`](gui.bui_shared.h.md#paint_box_and_direct_rows), [`paint_content_row_ex`](gui.bui_shared.h.md#paint_content_row_ex), [`paint_owned_negz`](gui.bui_shared.h.md#paint_owned_negz), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id)

---

<a id="live_frame_view"></a>

### `live_frame_view`

`function` `const` | [gui/bui_export.c:409](../../gui/bui_export.c#L409)

```c
const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1])
```

The live frame document a freedom-frame: block names (NULL when none is loaded): its src resolves against the top document like any subresource.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |
| `ft` | `tab **` |  |  |
| `URL_MAX_LEN` | `char abs[ + 1]` |  |  |

**Returns:** `pv_view *`

*Calls:* [`is_frame_href`](gui.bui_shared.h.md#is_frame_href), [`strncmp`](src.css_color.c.md#strncmp), [`url_resolve_https`](src.url.c.md#url_resolve_https), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`fill_frame_slot`](#fill_frame_slot)

---

<a id="fill_frame_slot"></a>

### `fill_frame_slot`

`function` | [gui/bui_export.c:423](../../gui/bui_export.c#L423)

```c
void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `slot` | `ui_image *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |

*Calls:* [`live_frame_view`](#live_frame_view), [`now_ms`](gui.bui_shared.h.md#now_ms)

*Called by:* [`refresh_frame_images`](#refresh_frame_images)

---

<a id="refresh_canvas_slots"></a>

### `refresh_canvas_slots`

`function` | [gui/bui_export.c:452](../../gui/bui_export.c#L452)

```c
void refresh_canvas_slots(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`fill_canvas_slot`](gui.bui_shared.h.md#fill_canvas_slot), [`find_image`](gui.bui_shared.h.md#find_image), [`is_canvas_href`](gui.bui_shared.h.md#is_canvas_href)

---

<a id="images_land"></a>

### `images_land`

`function` | [gui/bui_export.c:569](../../gui/bui_export.c#L569)

```c
void images_land(browser_window *w)
```

Images that arrived decoded: each belongs to the page whose loader asked, on screen or parked.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`refresh_frame_images`](#refresh_frame_images), [`redraw`](gui.bui_shared.h.md#redraw), [`surface_from_pixels`](gui.bui_shared.h.md#surface_from_pixels)

---

<a id="refresh_frame_images"></a>

### `refresh_frame_images`

`function` | [gui/bui_export.c:594](../../gui/bui_export.c#L594)

```c
void refresh_frame_images(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`fill_frame_slot`](#fill_frame_slot), [`find_image`](gui.bui_shared.h.md#find_image), [`freebug_redraw`](gui.bui_shared.h.md#freebug_redraw), [`is_frame_href`](gui.bui_shared.h.md#is_frame_href), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`images_land`](#images_land)

---

<a id="export_png"></a>

### `export_png`

`function` | [gui/bui_export.c:618](../../gui/bui_export.c#L618)

```c
void export_png(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status), [`pe_build_path_ext`](src.pdf_export.c.md#pe_build_path_ext)

---

<a id="caller"></a>

### `caller`

`function` | [gui/bui_export.c:652](../../gui/bui_export.c#L652)

```c
* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the * out_path ve...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pdf` | `freedom.c --download-` |  |  |

**Returns:** `*`

*Calls:* [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

<a id="ui_render_png"></a>

### `ui_render_png`

`function` | [gui/bui_export.c:675](../../gui/bui_export.c#L675)

```c
ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)
```

Headless PNG export (no Wayland; see include/ui.h).

One full-height bitmap of the whole page, the cheapest artifact for visual review (no PDF rasterise step). Same zeroed-window setup as ui_render_pdf.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

*Calls:* [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

<a id="origin"></a>

### `origin`

`function` | [gui/bui_export.c:731](../../gui/bui_export.c#L731)

```c
* top_url is the page origin (https or file://);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `file` | `https or ://` |  |  |

**Returns:** `* top_url is the page`

*Calls:* [`free_bg_images`](gui.bui_shared.h.md#free_bg_images), [`free_images`](gui.bui_shared.h.md#free_images), [`load_bg_images`](gui.bui_shared.h.md#load_bg_images), [`load_images`](gui.bui_shared.h.md#load_images), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

<a id="ui_render_png_images"></a>

### `ui_render_png_images`

`function` | [gui/bui_export.c:768](../../gui/bui_export.c#L768)

```c
ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, const char *out_path, long *out_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_render_png_frames"></a>

### `ui_render_png_frames`

`function` | [gui/bui_export.c:774](../../gui/bui_export.c#L774)

```c
ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, struct fh_host *frames, const char *out_path, long *out_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `frames` | `struct fh_host *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_render_pdf_images"></a>

### `ui_render_pdf_images`

`function` | [gui/bui_export.c:780](../../gui/bui_export.c#L780)

```c
ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, const char *out_path, long *out_pages)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `out_path` | `char *` |  |  |
| `out_pages` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_dump_layout"></a>

### `ui_dump_layout`

`function` | [gui/bui_export.c:795](../../gui/bui_export.c#L795)

```c
ui_status ui_dump_layout(const rd_doc *doc)
```

Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the resolved box geometry (in-flow boxes and out-of-flow positioned boxes) to stdout as agent-readable text.

This is the layout-side counterpart to --dump-dom (which prints the pre-layout render tree): it makes the EFFECT of the layout engine verifiable without a display or a rasterised image (CI, an AI agent) — the Stacking/positioning bugs that a PNG would reveal are inspectable as plain numbers. See `--dump-layout` in spec/freedom.md. Pure I/O on already-resolved, already-fuzzed data; no socket, no file, no mutation of the doc.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |

**Returns:** `ui_status`

*Calls:* [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`position_doc`](gui.bui_shared.h.md#position_doc), [`rc_free`](gui.bui_shared.h.md#rc_free), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

<a id="in"></a>

### `in`

`function` | [gui/bui_export.c:817](../../gui/bui_export.c#L817)

```c
* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Stage` |  |  |  |

**Returns:** `* a l`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_export.c:6](../../gui/bui_export.c#L6)

```c
#define _GNU_SOURCE
```

---
