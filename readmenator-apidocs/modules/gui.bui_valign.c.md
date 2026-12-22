# `gui/bui_valign.c`

> Source: [gui/bui_valign.c:1](../../gui/bui_valign.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).

## Contents

- **Functions:** [`valign_note_frag`](#valign_note_frag), [`valign_extend_line`](#valign_extend_line), [`valign_place_line`](#valign_place_line), [`valign_half_ex`](#valign_half_ex), [`valign_raise_atom`](#valign_raise_atom), [`valign_ibox_raise`](#valign_ibox_raise), [`valign_ibox_offset`](#valign_ibox_offset), [`valign_offset_line`](#valign_offset_line), [`valign_in_atom`](#valign_in_atom)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_valign_c__valign_raise_atom(["valign_raise_atom"])
    n_gui_bui_valign_c__valign_half_ex(["valign_half_ex"])
    n_include_page_view_h__PV_VALIGN_IS_LEN["page_view.PV_VALIGN_IS_LEN"]
    n_include_page_view_h__PV_VALIGN_PX["page_view.PV_VALIGN_PX"]
    n_gui_bui_valign_c__valign_raise_atom --> n_gui_bui_valign_c__valign_half_ex
    n_gui_bui_valign_c__valign_raise_atom -.-> n_include_page_view_h__PV_VALIGN_IS_LEN
    n_gui_bui_valign_c__valign_raise_atom -.-> n_include_page_view_h__PV_VALIGN_PX
```

## Functions

<a id="valign_note_frag"></a>

### `valign_note_frag`

`function` | [gui/bui_valign.c:11](../../gui/bui_valign.c#L11)

```c
void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const rc_ext *x)
```

A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts where it ends up, and a hanging one only by its height (10.8, step 3).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `f` | `rc_frag *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `half_gap` | `double` |  |  |
| `size` | `double` |  |  |
| `x` | `rc_ext *` |  |  |

---

<a id="valign_extend_line"></a>

### `valign_extend_line`

`function` | [gui/bui_valign.c:28](../../gui/bui_valign.c#L28)

```c
void valign_extend_line(const rc_state *s, double *h, double *baseline_off)
```

Grows the line box (height, baseline offset from its top) over the shifted fragments.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `h` | `double *` |  |  |
| `baseline_off` | `double *` |  |  |

---

<a id="valign_place_line"></a>

### `valign_place_line`

`function` | [gui/bui_valign.c:44](../../gui/bui_valign.c#L44)

```c
void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)
```

The line box is final: the fragments that hang from its edges get their shift, and the ones inside a raised atom rise with it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `h` | `double` |  |  |
| `baseline_off` | `double` |  |  |

---

<a id="valign_half_ex"></a>

### `valign_half_ex`

`function` | [gui/bui_valign.c:61](../../gui/bui_valign.c#L61)

```c
double valign_half_ex(const rc_state *s)
```

Half the x-height `middle` centres on.

A line whose text is all shifted has no ascent of its own: the initial font's stands for the parent's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `double`

*Called by:* [`valign_raise_atom`](#valign_raise_atom)

---

<a id="valign_raise_atom"></a>

### `valign_raise_atom`

`function` | [gui/bui_valign.c:67](../../gui/bui_valign.c#L67)

```c
void valign_raise_atom(const rc_state *s, rc_ibox *ib)
```

An atom with text stands with its first baseline on the line's unless vertical-align says otherwise. up/down are its border box around that baseline, and come back moved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |

*Calls:* [`valign_half_ex`](#valign_half_ex), [`PV_VALIGN_IS_LEN`](include.page_view.h.md#pv_valign_is_len), [`PV_VALIGN_PX`](include.page_view.h.md#pv_valign_px)

---

<a id="valign_ibox_raise"></a>

### `valign_ibox_raise`

`function` | [gui/bui_valign.c:80](../../gui/bui_valign.c#L80)

```c
double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)
```

How far the atoms an inline-level box sits in (and itself) are raised.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |

**Returns:** `double`

---

<a id="valign_ibox_offset"></a>

### `valign_ibox_offset`

`function` | [gui/bui_valign.c:92](../../gui/bui_valign.c#L92)

```c
void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)
```

position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is painted off its place, which the line keeps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |

---

<a id="valign_offset_line"></a>

### `valign_offset_line`

`function` | [gui/bui_valign.c:104](../../gui/bui_valign.c#L104)

```c
void valign_offset_line(rc_layout *L, const rc_state *s)
```

The same for the line's text, once every width was measured where the text was laid out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |

---

<a id="valign_in_atom"></a>

### `valign_in_atom`

`function` | [gui/bui_valign.c:125](../../gui/bui_valign.c#L125)

```c
int valign_in_atom(const rc_state *s)
```

True while the text being flowed belongs to an open inline-block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `int`

---
