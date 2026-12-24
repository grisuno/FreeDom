# `gui/bui_field.c`

> Source: [gui/bui_field.c:1](../../gui/bui_field.c#L1) | language `c` | coverage 38.1% | [API index](../index.md)

## Contents

- **Functions:** [`field_state_free`](#field_state_free), [`field_states_free`](#field_states_free), [`field_focused`](#field_focused), [`field_paint`](#field_paint), [`field_paste`](#field_paste), [`field_selected`](#field_selected), [`field_cut`](#field_cut), [`field_select_all`](#field_select_all), [`field_key`](#field_key), [`field_press`](#field_press), [`field_motion`](#field_motion), [`field_release`](#field_release), [`field_wheel`](#field_wheel)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FLD_CARET_W`](#fld_caret_w), [`FLD_SLOP`](#fld_slop), [`FLD_GUESS`](#fld_guess), [`FLD_MASK`](#fld_mask), [`FLD_MASK_LEN`](#fld_mask_len), [`FLD_SEL_ALPHA`](#fld_sel_alpha)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_field_c__field_states_free(["field_states_free"])
    n_gui_bui_field_c__field_state_free(["field_state_free"])
    n_gui_bui_field_c__field_paint(["field_paint"])
    n_gui_bui_field_c__field_paste(["field_paste"])
    n_gui_bui_field_c__field_focused(["field_focused"])
    n_gui_bui_field_c__field_selected(["field_selected"])
    n_gui_bui_field_c__field_cut(["field_cut"])
    n_gui_bui_field_c__field_select_all(["field_select_all"])
    n_gui_bui_field_c__field_key(["field_key"])
    n_gui_bui_field_c__field_press(["field_press"])
    n_gui_bui_field_c__field_motion(["field_motion"])
    n_gui_bui_field_c__field_release(["field_release"])
    n_gui_bui_shared_h__files_forget["bui_shared.files_forget"]
    n_gui_bui_shared_h__input_is_editable["bui_shared.input_is_editable"]
    n_gui_bui_shared_h__find_input_state["bui_shared.find_input_state"]
    n_src_textfield_c__tf_set["textfield.tf_set"]
    n_src_textfield_c__tf_insert_text["textfield.tf_insert_text"]
    n_gui_bui_shared_h__clipboard_set["bui_shared.clipboard_set"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__ext_panel_action["bui_shared.ext_panel_action"]
    n_gui_bui_shared_h__key_sym_to_js_key["bui_shared.key_sym_to_js_key"]
    n_gui_bui_shared_h__key_sym_to_keycode["bui_shared.key_sym_to_keycode"]
    n_gui_bui_shared_h__settings_field["bui_shared.settings_field"]
    n_gui_bui_field_c__field_states_free --> n_gui_bui_field_c__field_state_free
    n_gui_bui_field_c__field_paint --> n_gui_bui_field_c__field_state_free
    n_gui_bui_field_c__field_paste --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_selected --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_cut --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_cut --> n_gui_bui_field_c__field_selected
    n_gui_bui_field_c__field_select_all --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_key --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_key --> n_gui_bui_field_c__field_select_all
    n_gui_bui_field_c__field_press --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_motion --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_release --> n_gui_bui_field_c__field_focused
    n_gui_bui_field_c__field_state_free -.-> n_gui_bui_shared_h__files_forget
    n_gui_bui_field_c__field_focused -.-> n_gui_bui_shared_h__input_is_editable
    n_gui_bui_field_c__field_paint -.-> n_gui_bui_shared_h__find_input_state
    n_gui_bui_field_c__field_paint -.-> n_src_textfield_c__tf_set
    n_gui_bui_field_c__field_paste -.-> n_src_textfield_c__tf_insert_text
    n_gui_bui_field_c__field_cut -.-> n_gui_bui_shared_h__clipboard_set
    n_gui_bui_field_c__field_select_all -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_field_c__field_key -.-> n_gui_bui_shared_h__ext_panel_action
    n_gui_bui_field_c__field_key -.-> n_gui_bui_shared_h__key_sym_to_js_key
    n_gui_bui_field_c__field_key -.-> n_gui_bui_shared_h__key_sym_to_keycode
    n_gui_bui_field_c__field_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_field_c__field_key -.-> n_gui_bui_shared_h__settings_field
```

## Functions

<a id="field_state_free"></a>

### `field_state_free`

`function` | [gui/bui_field.c:23](../../gui/bui_field.c#L23)

```c
void field_state_free(ui_input_state *st)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |

*Calls:* [`files_forget`](gui.bui_shared.h.md#files_forget)

*Called by:* [`field_paint`](#field_paint), [`field_states_free`](#field_states_free)

---

<a id="field_states_free"></a>

### `field_states_free`

`function` | [gui/bui_field.c:31](../../gui/bui_field.c#L31)

```c
void field_states_free(ui_input_state *st, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |
| `n` | `size_t` |  |  |

*Calls:* [`field_state_free`](#field_state_free)

---

<a id="field_focused"></a>

### `field_focused`

`function` | [gui/bui_field.c:36](../../gui/bui_field.c#L36)

```c
ui_input_state *field_focused(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `ui_input_state *`

*Calls:* [`input_is_editable`](gui.bui_shared.h.md#input_is_editable)

*Called by:* [`field_cut`](#field_cut), [`field_key`](#field_key), [`field_motion`](#field_motion), [`field_paste`](#field_paste), [`field_press`](#field_press), [`field_release`](#field_release), [`field_select_all`](#field_select_all), [`field_selected`](#field_selected)

---

<a id="field_paint"></a>

### `field_paint`

`function` | [gui/bui_field.c:297](../../gui/bui_field.c#L297)

```c
void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f)
```

cr carries the control's font; f is its text area, one line high for a one-line field.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `focused` | `int` |  |  |
| `author_face` | `int` |  |  |
| `f` | `field_box` |  |  |

*Calls:* [`field_state_free`](#field_state_free), [`find_input_state`](gui.bui_shared.h.md#find_input_state), [`tf_set`](src.textfield.c.md#tf_set)

---

<a id="field_paste"></a>

### `field_paste`

`function` | [gui/bui_field.c:374](../../gui/bui_field.c#L374)

```c
int field_paste(browser_window *w, const char *text, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`field_focused`](#field_focused), [`tf_insert_text`](src.textfield.c.md#tf_insert_text)

---

<a id="field_selected"></a>

### `field_selected`

`function` | [gui/bui_field.c:383](../../gui/bui_field.c#L383)

```c
char *field_selected(const browser_window *w)
```

1: a field took it

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`field_selected`](#field_selected) (gui/bui_shared.h:127).

*Calls:* [`field_focused`](#field_focused)

*Called by:* [`field_cut`](#field_cut)

---

<a id="field_cut"></a>

### `field_cut`

`function` | [gui/bui_field.c:390](../../gui/bui_field.c#L390)

```c
void field_cut(browser_window *w)
```

malloc'd, NULL without a selection

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`field_cut`](#field_cut) (gui/bui_shared.h:128).

*Calls:* [`field_focused`](#field_focused), [`field_selected`](#field_selected), [`clipboard_set`](gui.bui_shared.h.md#clipboard_set)

---

<a id="field_select_all"></a>

### `field_select_all`

`function` | [gui/bui_field.c:401](../../gui/bui_field.c#L401)

```c
void field_select_all(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`field_focused`](#field_focused), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`field_key`](#field_key)

---

<a id="field_key"></a>

### `field_key`

`function` | [gui/bui_field.c:440](../../gui/bui_field.c#L440)

```c
int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

*Calls:* [`field_focused`](#field_focused), [`field_select_all`](#field_select_all), [`ext_panel_action`](gui.bui_shared.h.md#ext_panel_action), [`key_sym_to_js_key`](gui.bui_shared.h.md#key_sym_to_js_key), [`key_sym_to_keycode`](gui.bui_shared.h.md#key_sym_to_keycode), [`redraw`](gui.bui_shared.h.md#redraw), [`settings_field`](gui.bui_shared.h.md#settings_field), [`tf_insert`](src.textfield.c.md#tf_insert), [`tf_insert_text`](src.textfield.c.md#tf_insert_text)

---

<a id="field_press"></a>

### `field_press`

`function` | [gui/bui_field.c:519](../../gui/bui_field.c#L519)

```c
void field_press(browser_window *w, double x, double y, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `shift` | `int` |  |  |

*Calls:* [`field_focused`](#field_focused), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="field_motion"></a>

### `field_motion`

`function` | [gui/bui_field.c:547](../../gui/bui_field.c#L547)

```c
int field_motion(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`field_focused`](#field_focused), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="field_release"></a>

### `field_release`

`function` | [gui/bui_field.c:557](../../gui/bui_field.c#L557)

```c
void field_release(browser_window *w)
```

1 while a press selects

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`field_release`](#field_release) (gui/bui_shared.h:133).

*Calls:* [`field_focused`](#field_focused)

---

<a id="field_wheel"></a>

### `field_wheel`

`function` | [gui/bui_field.c:563](../../gui/bui_field.c#L563)

```c
int field_wheel(browser_window *w, double x, double y, double dy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `dy` | `double` |  |  |

**Returns:** `int`

*Calls:* [`find_input_state`](gui.bui_shared.h.md#find_input_state), [`input_at_point`](gui.bui_shared.h.md#input_at_point), [`redraw`](gui.bui_shared.h.md#redraw)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_field.c:6](../../gui/bui_field.c#L6)

```c
#define _GNU_SOURCE
```

bui_field -- the text fields of the page: painting, the pointer and the keys (spec/textfield.md 4).

The text, its caret, selection and history live in textfield; here what needs a font: visual lines, the scroll that keeps the caret in sight, and which character is under the pointer.

---

<a id="fld_caret_w"></a>

### `FLD_CARET_W`

`macro` | [gui/bui_field.c:16](../../gui/bui_field.c#L16)

```c
#define FLD_CARET_W
```

---

<a id="fld_slop"></a>

### `FLD_SLOP`

`macro` | [gui/bui_field.c:17](../../gui/bui_field.c#L17)

```c
#define FLD_SLOP
```

---

<a id="fld_guess"></a>

### `FLD_GUESS`

`macro` | [gui/bui_field.c:18](../../gui/bui_field.c#L18)

```c
#define FLD_GUESS
```

px between two presses of one double click

---

<a id="fld_mask"></a>

### `FLD_MASK`

`macro` | [gui/bui_field.c:19](../../gui/bui_field.c#L19)

```c
#define FLD_MASK
```

first bytes tried for one line

---

<a id="fld_mask_len"></a>

### `FLD_MASK_LEN`

`macro` | [gui/bui_field.c:20](../../gui/bui_field.c#L20)

```c
#define FLD_MASK_LEN
```

the bullet Firefox shows for a password's character

---

<a id="fld_sel_alpha"></a>

### `FLD_SEL_ALPHA`

`macro` | [gui/bui_field.c:21](../../gui/bui_field.c#L21)

```c
#define FLD_SEL_ALPHA
```

---
