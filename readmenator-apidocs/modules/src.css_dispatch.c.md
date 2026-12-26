# `src/css_dispatch.c`

> Source: [src/css_dispatch.c:1](../../src/css_dispatch.c#L1) | language `c` | coverage 22.2% | [API index](../index.md)

## Contents

- **Functions:** [`written`](#written), [`slots`](#slots), [`sentinel`](#sentinel), [`here`](#here), [`drop_record`](#drop_record), [`raw_add`](#raw_add), [`url`](#url), [`interpret_prop`](#interpret_prop)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_dispatch_c__written(["written"])
    n_src_css_internal_h__next_ws_token["css_internal.next_ws_token"]
    n_src_css_dispatch_c__sentinel(["sentinel"])
    n_src_css_internal_h__css_wide_keyword["css_internal.css_wide_keyword"]
    n_src_css_dispatch_c__raw_add(["raw_add"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_dispatch_c__interpret_prop(["interpret_prop"])
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_dispatch_c__written -.-> n_src_css_internal_h__next_ws_token
    n_src_css_dispatch_c__sentinel -.-> n_src_css_internal_h__css_wide_keyword
    n_src_css_dispatch_c__raw_add -.-> n_src_wamr_glue_c__memcpy
    n_src_css_dispatch_c__interpret_prop -.-> n_include_css_select_h__csel_ci_eq
```

## Functions

<a id="written"></a>

### `written`

`function` | [src/css_dispatch.c:49](../../src/css_dispatch.c#L49)

```c
* sides must parse or nothing is written (a shorthand is atomic). */ static int expand_scroll_box...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `atomic` | `a shorthand is` |  |  |

**Returns:** `* sides must parse or nothing is`

*Calls:* [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="slots"></a>

### `slots`

`function` | [src/css_dispatch.c:306](../../src/css_dispatch.c#L306)

```c
* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return emit_len(dst, cap, P_INSET_TOP, val, 1, 1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flex` | `border / box-shadow / outline /` |  |  |

**Returns:** `* expand to several`

---

<a id="sentinel"></a>

### `sentinel`

`function` | [src/css_dispatch.c:449](../../src/css_dispatch.c#L449)

```c
* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `thing` | `` `color` the two are the * same `` |  |  |

**Returns:** `* cascade carries as the currentColor`

*Calls:* [`css_wide_keyword`](src.css_internal.h.md#css_wide_keyword)

---

<a id="here"></a>

### `here`

`function` | [src/css_dispatch.c:662](../../src/css_dispatch.c#L662)

```c
* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* servers have no form`

---

<a id="drop_record"></a>

### `drop_record`

`function` | [src/css_dispatch.c:963](../../src/css_dispatch.c#L963)

```c
void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)
```

Records one dropped declaration, coalescing by (property, cause).

`total` counts every drop seen even once the listing is full, so a report can state the real magnitude instead of understating it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `log` | `css_drop_log *` |  |  |
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `cause` | `int` |  |  |

---

<a id="raw_add"></a>

### `raw_add`

`function` | [src/css_dispatch.c:989](../../src/css_dispatch.c#L989)

```c
int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)
```

Stores "a\0b" in the sheet's raw pool; returns its index, or -1 (bound/OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sh` | `css_sheet *` |  |  |
| `a` | `char *` |  |  |
| `al` | `size_t` |  |  |
| `b` | `char *` |  |  |
| `bl` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="url"></a>

### `url`

`function` | [src/css_dispatch.c:1012](../../src/css_dispatch.c#L1012)

```c
* Strings and unquoted url()s are copied as they are. */ static size_t space_tokens(const char *v...
```

**Returns:** `* Strings and unquoted`

---

<a id="interpret_prop"></a>

### `interpret_prop`

`function` | [src/css_dispatch.c:1054](../../src/css_dispatch.c#L1054)

```c
int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap, int *known)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |
| `known` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---
