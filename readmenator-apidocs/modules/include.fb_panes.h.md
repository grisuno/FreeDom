# `include/fb_panes.h`

> Source: [include/fb_panes.h:1](../../include/fb_panes.h#L1) | language `h` | coverage 76.0% | [API index](../index.md)

## Contents

- **Enums:** [`fbp_tab`](#fbp_tab), [`fbp_css_kind`](#fbp_css_kind), [`fbp_pick`](#fbp_pick)
- **Functions:** [`fbp_tab_label`](#fbp_tab_label), [`fbp_tab_from_name`](#fbp_tab_from_name), [`fbp_tab_wrap`](#fbp_tab_wrap), [`fbp_tab_span`](#fbp_tab_span), [`fbp_tab_at`](#fbp_tab_at), [`fbp_is_pane`](#fbp_is_pane), [`fbp_js_quote`](#fbp_js_quote), [`fbp_expr`](#fbp_expr), [`fbp_css_edit_expr`](#fbp_css_edit_expr), [`fbp_src_line`](#fbp_src_line), [`fbp_src_code`](#fbp_src_code), [`fbp_src_pick`](#fbp_src_pick), [`fbp_pick_expr`](#fbp_pick_expr), [`document`](#document)
- **Macros:** [`FBP_SELECTOR_MAX`](#fbp_selector_max), [`FBP_EXPR_MAX`](#fbp_expr_max), [`FBP_CSS_MARK_COLS`](#fbp_css_mark_cols), [`FBP_EDIT_MAX`](#fbp_edit_max), [`FBP_EDIT_EXPR_MAX`](#fbp_edit_expr_max), [`FBP_PICKED`](#fbp_picked), [`FBP_COORD_MAX`](#fbp_coord_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fbp_tab
    <<enum>> fbp_tab
    class fbp_css_kind
    <<enum>> fbp_css_kind
    class fbp_pick
    <<enum>> fbp_pick
```

## Enums

<a id="fbp_tab"></a>

### `fbp_tab`

`enum` | [include/fb_panes.h:17](../../include/fb_panes.h#L17)

```c
typedef enum fbp_tab
```

---

<a id="fbp_css_kind"></a>

### `fbp_css_kind`

`enum` | [include/fb_panes.h:61](../../include/fb_panes.h#L61)

```c
typedef enum fbp_css_kind { FBP_CSS_NONE = 0, FBP_CSS_RULE, FBP_CSS_DECL } fbp_css_kind;
```

Live CSS editing: what line `line` of the CSS panel's text stands for.

For a declaration, off marks one turned off and pane[*at, *at + *len) is its text; for a rule, that span is empty.

---

<a id="fbp_pick"></a>

### `fbp_pick`

`enum` | [include/fb_panes.h:83](../../include/fb_panes.h#L83)

```c
typedef enum fbp_pick
```

---

## Functions

<a id="fbp_tab_label"></a>

### `fbp_tab_label`

`function` `const` | [include/fb_panes.h:34](../../include/fb_panes.h#L34)

```c
const char *fbp_tab_label(int tab);
```

Label of a tab; an out-of-range id is the console.

Never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |

**Returns:** `char *`

---

<a id="fbp_tab_from_name"></a>

### `fbp_tab_from_name`

`function` | [include/fb_panes.h:37](../../include/fb_panes.h#L37)

```c
int fbp_tab_from_name(const char *name);
```

Tab named `name` (case-insensitive), or -1 when unknown / NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="fbp_tab_wrap"></a>

### `fbp_tab_wrap`

`function` | [include/fb_panes.h:40](../../include/fb_panes.h#L40)

```c
int fbp_tab_wrap(int tab, int dir);
```

The tab `dir` steps away (cyclic); an invalid `tab` counts as the console.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

---

<a id="fbp_tab_span"></a>

### `fbp_tab_span`

`function` | [include/fb_panes.h:43](../../include/fb_panes.h#L43)

```c
void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);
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

---

<a id="fbp_tab_at"></a>

### `fbp_tab_at`

`function` | [include/fb_panes.h:46](../../include/fb_panes.h#L46)

```c
int fbp_tab_at(double x, double cell_w, double pad_cells);
```

The tab under pointer x, or -1 outside the bar.

Exact inverse of fbp_tab_span.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |
| `cell_w` | `double` |  |  |
| `pad_cells` | `double` |  |  |

**Returns:** `int`

---

<a id="fbp_is_pane"></a>

### `fbp_is_pane`

`function` | [include/fb_panes.h:49](../../include/fb_panes.h#L49)

```c
int fbp_is_pane(int tab);
```

Whether the tab's editor argument is meaningful (console: JS; others: selector/index/filter).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `int` |  |  |

**Returns:** `int`

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="fbp_js_quote"></a>

### `fbp_js_quote`

`function` | [include/fb_panes.h:53](../../include/fb_panes.h#L53)

```c
size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);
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

*Called by:* [`fbc_names_expr`](src.fb_cmdline.c.md#fbc_names_expr)

---

<a id="fbp_expr"></a>

### `fbp_expr`

`function` | [include/fb_panes.h:57](../../include/fb_panes.h#L57)

```c
size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);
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

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="fbp_css_edit_expr"></a>

### `fbp_css_edit_expr`

`function` | [include/fb_panes.h:70](../../include/fb_panes.h#L70)

```c
size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap);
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

---

<a id="fbp_src_line"></a>

### `fbp_src_line`

`function` | [include/fb_panes.h:74](../../include/fb_panes.h#L74)

```c
int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

<a id="fbp_src_code"></a>

### `fbp_src_code`

`function` | [include/fb_panes.h:76](../../include/fb_panes.h#L76)

```c
long fbp_src_code(const char *pane, long line);
```

The line at or after `line`, in the same script, where one can stop (its number ends in '|'); -1 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |

**Returns:** `long`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

<a id="fbp_src_pick"></a>

### `fbp_src_pick`

`function` | [include/fb_panes.h:78](../../include/fb_panes.h#L78)

```c
int fbp_src_pick(const char *pane, long line);
```

The script a line of the Script panel's list names, from 1; 0 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pane` | `char *` |  |  |
| `line` | `long` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

<a id="fbp_pick_expr"></a>

### `fbp_pick_expr`

`function` | [include/fb_panes.h:91](../../include/fb_panes.h#L91)

```c
size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap);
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

---

<a id="document"></a>

### `document`

`function` | [include/fb_panes.h:94](../../include/fb_panes.h#L94)

```c
* document (px, each within +-FBP_COORD_MAX) and its label without brackets or controls, cut to cap at a * character. 0, or -1 for anything else (outputs unspecified). */ #define FBP_COORD_MAX (1L <<
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `FBP_COORD_MAX` | `each within +-` |  |  |

**Returns:** `*`

---

## Macros

<a id="fbp_selector_max"></a>

### `FBP_SELECTOR_MAX`

`macro` | [include/fb_panes.h:30](../../include/fb_panes.h#L30)

```c
#define FBP_SELECTOR_MAX
```

---

<a id="fbp_expr_max"></a>

### `FBP_EXPR_MAX`

`macro` | [include/fb_panes.h:31](../../include/fb_panes.h#L31)

```c
#define FBP_EXPR_MAX
```

bytes of the user's argument (selector / index / filter)

---

<a id="fbp_css_mark_cols"></a>

### `FBP_CSS_MARK_COLS`

`macro` | [include/fb_panes.h:64](../../include/fb_panes.h#L64)

```c
#define FBP_CSS_MARK_COLS
```

---

<a id="fbp_edit_max"></a>

### `FBP_EDIT_MAX`

`macro` | [include/fb_panes.h:65](../../include/fb_panes.h#L65)

```c
#define FBP_EDIT_MAX
```

columns of a declaration's line that toggle it

---

<a id="fbp_edit_expr_max"></a>

### `FBP_EDIT_EXPR_MAX`

`macro` | [include/fb_panes.h:66](../../include/fb_panes.h#L66)

```c
#define FBP_EDIT_EXPR_MAX
```

bytes of an edited declaration

---

<a id="fbp_picked"></a>

### `FBP_PICKED`

`macro` | [include/fb_panes.h:81](../../include/fb_panes.h#L81)

```c
#define FBP_PICKED
```

The picked element ($0 in the REPL, and as the argument of HTML, CSS and DOM).

---

<a id="fbp_coord_max"></a>

### `FBP_COORD_MAX`

`macro` | [include/fb_panes.h:96](../../include/fb_panes.h#L96)

```c
#define FBP_COORD_MAX
```

Reads the worker's reply "<handle>\t<x> <y> <w> <h>\t<label>": the handle, where the element is in the document (px, each within +-FBP_COORD_MAX) and its label without brackets or controls, cut to cap at a character.

0, or -1 for anything else (outputs unspecified).

---
