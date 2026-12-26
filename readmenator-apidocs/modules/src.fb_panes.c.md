# `src/fb_panes.c`

> Source: [src/fb_panes.c:1](../../src/fb_panes.c#L1) | language `c` | coverage 81.2% | [API index](../index.md)

## Contents

- **Functions:** [`fbp_tab_label`](#fbp_tab_label), [`fbp_tab_from_name`](#fbp_tab_from_name), [`fbp_tab_wrap`](#fbp_tab_wrap), [`fbp_tab_span`](#fbp_tab_span), [`fbp_tab_at`](#fbp_tab_at), [`fbp_is_pane`](#fbp_is_pane), [`fbp_js_quote`](#fbp_js_quote), [`fbp_css_line`](#fbp_css_line), [`fbp_css_edit_expr`](#fbp_css_edit_expr), [`fbp_expr`](#fbp_expr), [`fbp_pick_expr`](#fbp_pick_expr), [`fbp_pick_reply`](#fbp_pick_reply), [`fbp_src_line`](#fbp_src_line), [`fbp_src_code`](#fbp_src_code), [`fbp_src_pick`](#fbp_src_pick)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_fb_panes_c__fbp_tab_at(["fbp_tab_at"])
    n_src_fb_panes_c__fbp_tab_span(["fbp_tab_span"])
    n_src_fb_panes_c__fbp_expr(["fbp_expr"])
    n_src_fb_panes_c__fbp_is_pane(["fbp_is_pane"])
    n_src_fb_panes_c__fbp_js_quote(["fbp_js_quote"])
    n_src_fb_panes_c__fbp_src_code(["fbp_src_code"])
    n_src_fb_panes_c__fbp_src_line(["fbp_src_line"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_fb_panes_c__fbp_tab_at --> n_src_fb_panes_c__fbp_tab_span
    n_src_fb_panes_c__fbp_expr --> n_src_fb_panes_c__fbp_is_pane
    n_src_fb_panes_c__fbp_expr --> n_src_fb_panes_c__fbp_js_quote
    n_src_fb_panes_c__fbp_src_code --> n_src_fb_panes_c__fbp_src_line
    n_src_fb_panes_c__fbp_expr -.-> n_src_css_expand_fx_c__function
    n_src_fb_panes_c__fbp_expr -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="fbp_tab_label"></a>

### `fbp_tab_label`

`function` `const` | [src/fb_panes.c:126](../../src/fb_panes.c#L126)

```c
const char *fbp_tab_label(int tab)
```

Label of a tab; an out-of-range id is the console.

Never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fbp_tab_label`](#fbp_tab_label) (include/fb_panes.h:34).

---

<a id="fbp_tab_from_name"></a>

### `fbp_tab_from_name`

`function` | [src/fb_panes.c:137](../../src/fb_panes.c#L137)

```c
int fbp_tab_from_name(const char *name)
```

Tab named `name` (case-insensitive), or -1 when unknown / NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_tab_from_name`](#fbp_tab_from_name) (include/fb_panes.h:37).

---

<a id="fbp_tab_wrap"></a>

### `fbp_tab_wrap`

`function` | [src/fb_panes.c:144](../../src/fb_panes.c#L144)

```c
int fbp_tab_wrap(int tab, int dir)
```

The tab `dir` steps away (cyclic); an invalid `tab` counts as the console.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_tab_wrap`](#fbp_tab_wrap) (include/fb_panes.h:40).

---

<a id="fbp_tab_span"></a>

### `fbp_tab_span`

`function` | [src/fb_panes.c:150](../../src/fb_panes.c#L150)

```c
void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)
```

x-extent of a tab in the bar: each is (letters + 2 * pad_cells) cells wide, contiguous.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |
| `cell_w` | `double` |  |  |
| `pad_cells` | `double` |  |  |
| `x` | `double *` |  |  |
| `w` | `double *` |  |  |

> **Inherited:** Documentation from [`fbp_tab_span`](#fbp_tab_span) (include/fb_panes.h:43).

*Called by:* [`fbp_tab_at`](#fbp_tab_at)

---

<a id="fbp_tab_at"></a>

### `fbp_tab_at`

`function` | [src/fb_panes.c:159](../../src/fb_panes.c#L159)

```c
int fbp_tab_at(double px, double cell_w, double pad_cells)
```

The tab under pointer x, or -1 outside the bar.

Exact inverse of fbp_tab_span.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` | `double` |  |  |
| `cell_w` | `double` |  |  |
| `pad_cells` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_tab_at`](#fbp_tab_at) (include/fb_panes.h:46).

*Calls:* [`fbp_tab_span`](#fbp_tab_span)

---

<a id="fbp_is_pane"></a>

### `fbp_is_pane`

`function` | [src/fb_panes.c:169](../../src/fb_panes.c#L169)

```c
int fbp_is_pane(int tab)
```

Whether the tab's editor argument is meaningful (console: JS; others: selector/index/filter).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_is_pane`](#fbp_is_pane) (include/fb_panes.h:49).

*Called by:* [`fbp_expr`](#fbp_expr)

---

<a id="fbp_js_quote"></a>

### `fbp_js_quote`

`function` | [src/fb_panes.c:200](../../src/fb_panes.c#L200)

```c
size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)
```

JS string literal for s[0,n) (double-quoted).

Returns its length, or 0 on failure (n too long, embedded NUL, cap too small).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fbp_js_quote`](#fbp_js_quote) (include/fb_panes.h:53).

*Called by:* [`fbp_expr`](#fbp_expr)

---

<a id="fbp_css_line"></a>

### `fbp_css_line`

`function` | [src/fb_panes.c:204](../../src/fb_panes.c#L204)

```c
fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |
| `at` | `size_t *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `fbp_css_kind`

---

<a id="fbp_css_edit_expr"></a>

### `fbp_css_edit_expr`

`function` | [src/fb_panes.c:223](../../src/fb_panes.c#L223)

```c
size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap)
```

The expression that replaces what line `line` stands for with text[0,n) (empty removes it), or turns it on or off.

It answers "" or why not. Returns its length, 0 on a bad argument or a small cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `long` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `toggle` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fbp_css_edit_expr`](#fbp_css_edit_expr) (include/fb_panes.h:70).

---

<a id="fbp_expr"></a>

### `fbp_expr`

`function` | [src/fb_panes.c:234](../../src/fb_panes.c#L234)

```c
size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)
```

The expression that fills `tab`'s panel for argument sel[0,n); NUL-terminated in out.

Returns its length, or 0 for the console, a hostile/oversized argument or a small cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |
| `sel` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fbp_expr`](#fbp_expr) (include/fb_panes.h:57).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`fbp_is_pane`](#fbp_is_pane), [`fbp_js_quote`](#fbp_js_quote), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="fbp_pick_expr"></a>

### `fbp_pick_expr`

`function` | [src/fb_panes.c:255](../../src/fb_panes.c#L255)

```c
size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap)
```

The expression of a pick for n >= 0.

Returns its length, 0 on a bad argument or a small cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `fbp_pick` |  |  |
| `n` | `long` |  |  |
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fbp_pick_expr`](#fbp_pick_expr) (include/fb_panes.h:91).

---

<a id="fbp_pick_reply"></a>

### `fbp_pick_reply`

`function` | [src/fb_panes.c:285](../../src/fb_panes.c#L285)

```c
int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `node` | `long *` |  |  |
| `box` | `int [4]` |  |  |
| `label` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="fbp_src_line"></a>

### `fbp_src_line`

`function` | [src/fb_panes.c:326](../../src/fb_panes.c#L326)

```c
int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len)
```

Scripts (spec/debugger.md).

What line `line` of a panel shows: the number of the source line, with where in the panel its script's name is, or 0 when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |
| `name_at` | `size_t *` |  |  |
| `name_len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_src_line`](#fbp_src_line) (include/fb_panes.h:74).

*Called by:* [`fbp_src_code`](#fbp_src_code)

---

<a id="fbp_src_code"></a>

### `fbp_src_code`

`function` | [src/fb_panes.c:352](../../src/fb_panes.c#L352)

```c
long fbp_src_code(const char *pane, long line)
```

The line at or after `line`, in the same script, where one can stop (its number ends in '|'); -1 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`fbp_src_code`](#fbp_src_code) (include/fb_panes.h:76).

*Calls:* [`fbp_src_line`](#fbp_src_line)

---

<a id="fbp_src_pick"></a>

### `fbp_src_pick`

`function` | [src/fb_panes.c:361](../../src/fb_panes.c#L361)

```c
int fbp_src_pick(const char *pane, long line)
```

The script a line of the Script panel's list names, from 1; 0 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fbp_src_pick`](#fbp_src_pick) (include/fb_panes.h:78).

---
