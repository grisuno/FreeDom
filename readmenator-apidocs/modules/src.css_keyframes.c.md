# `src/css_keyframes.c`

> Source: [src/css_keyframes.c:1](../../src/css_keyframes.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`css_motion_list`](#css_motion_list), [`expand_motion`](#expand_motion), [`css_motion_vals`](#css_motion_vals), [`css_motion_x`](#css_motion_x), [`css_parse_keyframes`](#css_parse_keyframes), [`css_keyframes`](#css_keyframes)
- **Macros:** [`PX`](#px), [`PC`](#pc)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_keyframes_c__css_motion_vals(["css_motion_vals"])
    n_src_css_keyframes_c__PC(["PC"])
    n_src_css_keyframes_c__PX(["PX"])
    n_src_css_keyframes_c__css_parse_keyframes(["css_parse_keyframes"])
    n_src_css_keyframes_c__expand_motion(["expand_motion"])
    n_src_css_internal_h__emit["css_internal.emit"]
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_cascade_c__css_style_of_decls["css_cascade.css_style_of_decls"]
    n_src_css_internal_h__interpret_decls["css_internal.interpret_decls"]
    n_src_css_internal_h__parse_num["css_internal.parse_num"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_keyframes_c__css_motion_vals --> n_src_css_keyframes_c__PC
    n_src_css_keyframes_c__css_motion_vals --> n_src_css_keyframes_c__PX
    n_src_css_keyframes_c__css_parse_keyframes --> n_src_css_keyframes_c__css_motion_vals
    n_src_css_keyframes_c__expand_motion -.-> n_src_css_internal_h__emit
    n_src_css_keyframes_c__css_parse_keyframes -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_keyframes_c__css_parse_keyframes -.-> n_src_css_cascade_c__css_style_of_decls
    n_src_css_keyframes_c__css_parse_keyframes -.-> n_src_css_internal_h__interpret_decls
    n_src_css_keyframes_c__css_parse_keyframes -.-> n_src_css_internal_h__parse_num
    n_src_css_keyframes_c__css_parse_keyframes -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="css_motion_list"></a>

### `css_motion_list`

`function` | [src/css_keyframes.c:14](../../src/css_keyframes.c#L14)

```c
int css_motion_list(int slot)
```

src/css_keyframes.c (spec/motion.md)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `slot` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`css_motion_list`](#css_motion_list) (src/css_internal.h:476).

---

<a id="expand_motion"></a>

### `expand_motion`

`function` | [src/css_keyframes.c:32](../../src/css_keyframes.c#L32)

```c
int expand_motion(const char *prop, const char *val, css_decl *dst, int cap, char (*tab)[CSS_URL_MAX], size_t *n, size_t tabcap)
```

the CMO_* list of a P_ANIM_ or P_TRANSITION_ slot, -1 for another

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*tab)[ ]` |  |  |
| `n` | `size_t *` |  |  |
| `tabcap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`expand_motion`](#expand_motion) (src/css_internal.h:477).

*Calls:* [`emit`](src.css_internal.h.md#emit)

---

<a id="css_motion_vals"></a>

### `css_motion_vals`

`function` | [src/css_keyframes.c:50](../../src/css_keyframes.c#L50)

```c
void css_motion_vals(const css_style *s, cmo_vals *o)
```

What the painter can move of a computed style, every group set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_style *` |  |  |
| `o` | `cmo_vals *` |  |  |

> **Inherited:** Documentation from [`css_motion_vals`](#css_motion_vals) (include/css.h:1395).

*Calls:* [`PC`](#pc), [`PX`](#px)

*Called by:* [`css_parse_keyframes`](#css_parse_keyframes)

---

<a id="css_motion_x"></a>

### `css_motion_x`

`function` | [src/css_keyframes.c:92](../../src/css_keyframes.c#L92)

```c
void css_motion_x(const css_style *s, int32_t o[CMO_NX])
```

The CMO_X_* properties of s as numbers to compare.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_style *` |  |  |
| `CMO_NX` | `int32_t o[ ]` |  |  |

> **Inherited:** Documentation from [`css_motion_x`](#css_motion_x) (include/css.h:1397).

---

<a id="css_parse_keyframes"></a>

### `css_parse_keyframes`

`function` | [src/css_keyframes.c:154](../../src/css_keyframes.c#L154)

```c
void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log)
```

@keyframes whose prelude starts at name and whose block is (open, end).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sh` | `css_sheet *` |  |  |
| `s` | `char *` |  |  |
| `name` | `size_t` |  |  |
| `open` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `log` | `css_drop_log *` |  |  |

> **Inherited:** Documentation from [`css_parse_keyframes`](#css_parse_keyframes) (src/css_internal.h:480).

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`css_style_of_decls`](src.css_cascade.c.md#css_style_of_decls), [`interpret_decls`](src.css_internal.h.md#interpret_decls), [`parse_num`](src.css_internal.h.md#parse_num), [`css_motion_vals`](#css_motion_vals), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="css_keyframes"></a>

### `css_keyframes`

`function` `const` | [src/css_keyframes.c:200](../../src/css_keyframes.c#L200)

```c
const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n)
```

The sheet's @keyframes in order (the last of a name wins), *n of them; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `n` | `size_t *` |  |  |

**Returns:** `cmo_kf *`

> **Inherited:** Documentation from [`css_keyframes`](#css_keyframes) (include/css.h:1393).

---

## Macros

<a id="px"></a>

### `PX`

`macro` | [src/css_keyframes.c:51](../../src/css_keyframes.c#L51)

```c
#define PX(f)
```

*Called by:* [`css_motion_vals`](#css_motion_vals)

---

<a id="pc"></a>

### `PC`

`macro` | [src/css_keyframes.c:52](../../src/css_keyframes.c#L52)

```c
#define PC(f)
```

*Called by:* [`css_motion_vals`](#css_motion_vals)

---
