# `gui/bui_fade.c`

> Source: [gui/bui_fade.c:1](../../gui/bui_fade.c#L1) | language `c` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`box_alpha_now`](#box_alpha_now), [`bui_group_begin`](#bui_group_begin), [`bui_group_end`](#bui_group_end), [`flow_group_open`](#flow_group_open), [`flow_group_open_self`](#flow_group_open_self), [`flow_root_open`](#flow_root_open), [`flow_row_open`](#flow_row_open), [`flow_group_close`](#flow_group_close), [`flow_row_close`](#flow_row_close)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_fade_c__bui_group_begin(["bui_group_begin"])
    n_gui_bui_fade_c__box_alpha_now(["box_alpha_now"])
    n_gui_bui_fade_c__flow_root_open(["flow_root_open"])
    n_gui_bui_fade_c__flow_group_open_self(["flow_group_open_self"])
    n_gui_bui_fade_c__flow_row_close(["flow_row_close"])
    n_gui_bui_fade_c__flow_group_close(["flow_group_close"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_fade_c__bui_group_end(["bui_group_end"])
    n_gui_bui_shared_h__bui_pop_group_composite["bui_shared.bui_pop_group_composite"]
    n_gui_bui_fade_c__bui_group_begin --> n_gui_bui_fade_c__box_alpha_now
    n_gui_bui_fade_c__flow_root_open --> n_gui_bui_fade_c__flow_group_open_self
    n_gui_bui_fade_c__flow_row_close --> n_gui_bui_fade_c__flow_group_close
    n_gui_bui_fade_c__bui_group_begin -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_fade_c__bui_group_end -.-> n_gui_bui_shared_h__bui_pop_group_composite
    n_gui_bui_fade_c__bui_group_end -.-> n_gui_bui_shared_h__now_ms
```

## Functions

<a id="box_alpha_now"></a>

### `box_alpha_now`

`function` | [gui/bui_fade.c:11](../../gui/bui_fade.c#L11)

```c
double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)
```

The box's opacity at elapsed_ms (its animation included), 0..1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |
| `elapsed_ms` | `uint64_t` |  |  |

**Returns:** `double`

*Called by:* [`bui_group_begin`](#bui_group_begin)

---

<a id="bui_group_begin"></a>

### `bui_group_begin`

`function` | [gui/bui_fade.c:78](../../gui/bui_fade.c#L78)

```c
int bui_group_begin(cairo_t *cr, browser_window *w, int bid)
```

Opens the group the stacking context `def` composes in, only if composing it as a unit can change a pixel: painted back opaque, unblended, unfiltered and unmasked it is what painting straight onto the page gives.

Each group is a surface the size of the window, cleared and copied back, so the needless ones were a third of every frame on GitHub. Returns what bui_group_end needs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Calls:* [`box_alpha_now`](#box_alpha_now), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="bui_group_end"></a>

### `bui_group_end`

`function` | [gui/bui_fade.c:89](../../gui/bui_fade.c#L89)

```c
void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const bui_mask_ctx *mc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `open` | `int` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Calls:* [`bui_pop_group_composite`](gui.bui_shared.h.md#bui_pop_group_composite), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="flow_group_open"></a>

### `flow_group_open`

`function` | [gui/bui_fade.c:127](../../gui/bui_fade.c#L127)

```c
int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)
```

Opens one group for the opacities around [`box`](src.fmp4.c.md#box) that no open group applies; 0 = nothing shows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

---

<a id="flow_group_open_self"></a>

### `flow_group_open_self`

`function` | [gui/bui_fade.c:133](../../gui/bui_fade.c#L133)

```c
int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)
```

The same with the opacity of [`box`](src.fmp4.c.md#box) itself, for what paints apart from it (its negative-z children).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

*Called by:* [`flow_root_open`](#flow_root_open)

---

<a id="flow_root_open"></a>

### `flow_root_open`

`function` | [gui/bui_fade.c:140](../../gui/bui_fade.c#L140)

```c
int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)
```

The group of a whole deferred subtree (bt_defer_roots; root < 0: none).

A root whose own filter, mask or blend makes its group is left to bui_group_begin. Closed with flow_group_close; 0 = nothing shows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `root` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

*Calls:* [`flow_group_open_self`](#flow_group_open_self)

---

<a id="flow_row_open"></a>

### `flow_row_open`

`function` | [gui/bui_fade.c:150](../../gui/bui_fade.c#L150)

```c
int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f)
```

For a row at ry of [`box`](src.fmp4.c.md#box): its own box counts, unless it is the picture's, whose effects are repl_fx_begin's.

The group is only as tall as the row and what its glyphs may overhang.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `r` | `rc_row *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |
| `ry` | `double` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

---

<a id="flow_group_close"></a>

### `flow_group_close`

`function` | [gui/bui_fade.c:165](../../gui/bui_fade.c#L165)

```c
void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `flow_fade *` |  |  |

*Called by:* [`flow_row_close`](#flow_row_close)

---

<a id="flow_row_close"></a>

### `flow_row_close`

`function` | [gui/bui_fade.c:172](../../gui/bui_fade.c#L172)

```c
void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `flow_fade *` |  |  |

*Calls:* [`flow_group_close`](#flow_group_close)

---
