# `gui/bui_export.c`

> Source: [gui/bui_export.c:1](../../gui/bui_export.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Functions:** [`export_pdf`](#export_pdf), [`ui_persisted_prefs`](#ui_persisted_prefs), [`ui_render_viewport_w`](#ui_render_viewport_w), [`first`](#first), [`ext_view_surface`](#ext_view_surface), [`live_frame_view`](#live_frame_view), [`frame_view_size`](#frame_view_size), [`blit_frame_box`](#blit_frame_box), [`fill_frame_slot`](#fill_frame_slot), [`refresh_canvas_slots`](#refresh_canvas_slots), [`images_land`](#images_land), [`repaint_frames_of`](#repaint_frames_of), [`refresh_frame_images`](#refresh_frame_images), [`export_png`](#export_png), [`caller`](#caller), [`ui_render_png`](#ui_render_png), [`origin`](#origin), [`ui_render_png_images`](#ui_render_png_images), [`ui_render_png_frames`](#ui_render_png_frames), [`ui_render_pdf_images`](#ui_render_pdf_images), [`print_layout`](#print_layout), [`in`](#in), [`ui_dump_layout`](#ui_dump_layout)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_export_c__fill_frame_slot(["fill_frame_slot"])
    n_gui_bui_export_c__frame_view_size(["frame_view_size"])
    n_gui_bui_export_c__live_frame_view(["live_frame_view"])
    n_gui_bui_export_c__images_land(["images_land"])
    n_gui_bui_export_c__refresh_frame_images(["refresh_frame_images"])
    n_gui_bui_export_c__repaint_frames_of(["repaint_frames_of"])
    n_gui_bui_export_c__ui_dump_layout(["ui_dump_layout"])
    n_gui_bui_export_c__print_layout(["print_layout"])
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
    n_gui_bui_shared_h__flow_group_close["bui_shared.flow_group_close"]
    n_gui_bui_shared_h__flow_group_open["bui_shared.flow_group_open"]
    n_gui_bui_shared_h__flow_group_open_self["bui_shared.flow_group_open_self"]
    n_gui_bui_shared_h__flow_row_transparent["bui_shared.flow_row_transparent"]
    n_gui_bui_shared_h__ov_reconcile["bui_shared.ov_reconcile"]
    n_gui_bui_shared_h__paint_box_and_direct_rows["bui_shared.paint_box_and_direct_rows"]
    n_gui_bui_shared_h__paint_content_row_ex["bui_shared.paint_content_row_ex"]
    n_gui_bui_shared_h__paint_owned_negz["bui_shared.paint_owned_negz"]
    n_gui_bui_export_c__fill_frame_slot --> n_gui_bui_export_c__frame_view_size
    n_gui_bui_export_c__fill_frame_slot --> n_gui_bui_export_c__live_frame_view
    n_gui_bui_export_c__images_land --> n_gui_bui_export_c__refresh_frame_images
    n_gui_bui_export_c__repaint_frames_of --> n_gui_bui_export_c__fill_frame_slot
    n_gui_bui_export_c__repaint_frames_of --> n_gui_bui_export_c__live_frame_view
    n_gui_bui_export_c__refresh_frame_images --> n_gui_bui_export_c__repaint_frames_of
    n_gui_bui_export_c__ui_dump_layout --> n_gui_bui_export_c__print_layout
    n_gui_bui_export_c__export_pdf -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_export_c__export_pdf -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_export_c__export_pdf -.-> n_src_browser_c__browser_set_status
    n_gui_bui_export_c__export_pdf -.-> n_src_pdf_export_c__pe_build_path
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_gui_bui_shared_h__freedom_write_dir
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_src_profile_c__profile_load
    n_gui_bui_export_c__ui_persisted_prefs -.-> n_src_profile_c__profile_open
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__box_forms_stacking_context
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__defer_wants
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__flow_group_close
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__flow_group_open
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__flow_group_open_self
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__flow_row_transparent
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__ov_reconcile
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_box_and_direct_rows
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_content_row_ex
    n_gui_bui_export_c__first -.-> n_gui_bui_shared_h__paint_owned_negz
```

## Functions

<a id="export_pdf"></a>

### `export_pdf`

`function` | [gui/bui_export.c:140](../../gui/bui_export.c#L140)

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

`function` | [gui/bui_export.c:178](../../gui/bui_export.c#L178)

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

`function` | [gui/bui_export.c:189](../../gui/bui_export.c#L189)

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

`function` | [gui/bui_export.c:193](../../gui/bui_export.c#L193)

```c
* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `behind the` |  |  |

**Returns:** `* decoration`

*Calls:* [`box_forms_stacking_context`](gui.bui_shared.h.md#box_forms_stacking_context), [`defer_wants`](gui.bui_shared.h.md#defer_wants), [`flow_group_close`](gui.bui_shared.h.md#flow_group_close), [`flow_group_open`](gui.bui_shared.h.md#flow_group_open), [`flow_group_open_self`](gui.bui_shared.h.md#flow_group_open_self), [`flow_row_transparent`](gui.bui_shared.h.md#flow_row_transparent), [`ov_reconcile`](gui.bui_shared.h.md#ov_reconcile), [`paint_box_and_direct_rows`](gui.bui_shared.h.md#paint_box_and_direct_rows), [`paint_content_row_ex`](gui.bui_shared.h.md#paint_content_row_ex), [`paint_owned_negz`](gui.bui_shared.h.md#paint_owned_negz), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id)

---

<a id="ext_view_surface"></a>

### `ext_view_surface`

`function` | [gui/bui_export.c:368](../../gui/bui_export.c#L368)

```c
cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetch, void *ctx, int bw, int max_h, long *out_h)
```

A view painted at bw wide (height = content, at most max_h); images via fetch.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `pv_view *` |  |  |
| `t` | `tab *` |  |  |
| `url` | `char *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |
| `bw` | `int` |  |  |
| `max_h` | `int` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `cairo_surface_t *`

> **Inherited:** Documentation from [`ext_view_surface`](#ext_view_surface) (gui/bui_shared.h:654).

*Calls:* [`free_bg_images`](gui.bui_shared.h.md#free_bg_images), [`free_images`](gui.bui_shared.h.md#free_images), [`load_bg_images`](gui.bui_shared.h.md#load_bg_images), [`load_images`](gui.bui_shared.h.md#load_images), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for), [`rdp_caps_safe`](src.render_policy.c.md#rdp_caps_safe)

---

<a id="live_frame_view"></a>

### `live_frame_view`

`function` `const` | [gui/bui_export.c:449](../../gui/bui_export.c#L449)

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

*Called by:* [`fill_frame_slot`](#fill_frame_slot), [`repaint_frames_of`](#repaint_frames_of)

---

<a id="frame_view_size"></a>

### `frame_view_size`

`function` | [gui/bui_export.c:465](../../gui/bui_export.c#L465)

```c
void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)
```

The viewport of the live frame in block b: the box it was last painted in, or the size it declares before that.

One answer for the picture, the frame's JS and the pointer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `bw` | `int *` |  |  |
| `bh` | `int *` |  |  |

*Calls:* [`find_image`](gui.bui_shared.h.md#find_image)

*Called by:* [`fill_frame_slot`](#fill_frame_slot)

---

<a id="blit_frame_box"></a>

### `blit_frame_box`

`function` | [gui/bui_export.c:476](../../gui/bui_export.c#L476)

```c
void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)
```

Blits a live frame over its box dw x dh; a box of another size than its picture asks for a new one at that size on the next loop pass.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `im` | `ui_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="fill_frame_slot"></a>

### `fill_frame_slot`

`function` | [gui/bui_export.c:493](../../gui/bui_export.c#L493)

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

*Calls:* [`frame_view_size`](#frame_view_size), [`live_frame_view`](#live_frame_view), [`now_ms`](gui.bui_shared.h.md#now_ms)

*Called by:* [`repaint_frames_of`](#repaint_frames_of)

---

<a id="refresh_canvas_slots"></a>

### `refresh_canvas_slots`

`function` | [gui/bui_export.c:521](../../gui/bui_export.c#L521)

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

`function` | [gui/bui_export.c:638](../../gui/bui_export.c#L638)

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

<a id="repaint_frames_of"></a>

### `repaint_frames_of`

`function` | [gui/bui_export.c:664](../../gui/bui_export.c#L664)

```c
void repaint_frames_of(browser_window *w, const void *engine)
```

Paints the <iframe> boxes of the frame [`engine`](src.pv_live.c.md#engine) belongs to again (NULL = every frame's).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `engine` | `void *` |  |  |

*Calls:* [`fill_frame_slot`](#fill_frame_slot), [`live_frame_view`](#live_frame_view), [`find_image`](gui.bui_shared.h.md#find_image), [`is_frame_href`](gui.bui_shared.h.md#is_frame_href)

*Called by:* [`refresh_frame_images`](#refresh_frame_images)

---

<a id="refresh_frame_images"></a>

### `refresh_frame_images`

`function` | [gui/bui_export.c:677](../../gui/bui_export.c#L677)

```c
void refresh_frame_images(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`repaint_frames_of`](#repaint_frames_of), [`freebug_redraw`](gui.bui_shared.h.md#freebug_redraw), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`images_land`](#images_land)

---

<a id="export_png"></a>

### `export_png`

`function` | [gui/bui_export.c:694](../../gui/bui_export.c#L694)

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

`function` | [gui/bui_export.c:728](../../gui/bui_export.c#L728)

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

`function` | [gui/bui_export.c:751](../../gui/bui_export.c#L751)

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

`function` | [gui/bui_export.c:807](../../gui/bui_export.c#L807)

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

`function` | [gui/bui_export.c:844](../../gui/bui_export.c#L844)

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

`function` | [gui/bui_export.c:850](../../gui/bui_export.c#L850)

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

`function` | [gui/bui_export.c:856](../../gui/bui_export.c#L856)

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

<a id="print_layout"></a>

### `print_layout`

`function` | [gui/bui_export.c:872](../../gui/bui_export.c#L872)

```c
void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)
```

The resolved geometry of one layout, one line per row, box, positioned box and container.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fp` | `FILE *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `Lp` | `rc_layout *` |  |  |
| `content_w` | `double` |  |  |

*Called by:* [`ui_dump_layout`](#ui_dump_layout)

---

<a id="in"></a>

### `in`

`function` | [gui/bui_export.c:877](../../gui/bui_export.c#L877)

```c
* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Stage` |  |  |  |

**Returns:** `* a l`

---

<a id="ui_dump_layout"></a>

### `ui_dump_layout`

`function` | [gui/bui_export.c:917](../../gui/bui_export.c#L917)

```c
ui_status ui_dump_layout(const rd_doc *doc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |

**Returns:** `ui_status`

*Calls:* [`print_layout`](#print_layout), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`position_doc`](gui.bui_shared.h.md#position_doc), [`rc_free`](gui.bui_shared.h.md#rc_free), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_export.c:6](../../gui/bui_export.c#L6)

```c
#define _GNU_SOURCE
```

---
