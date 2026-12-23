# `src/ext_prompt.c`

> Source: [src/ext_prompt.c:1](../../src/ext_prompt.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

ext_prompt -- see include/ext_prompt.h and spec/ext_prompt.md.

## Contents

- **Structs:** [`build`](#build)
- **Functions:** [`xpr_permission_text`](#xpr_permission_text), [`xpr_build`](#xpr_build), [`xpr_hit`](#xpr_hit), [`xpr_armed`](#xpr_armed)
- **Macros:** [`PAD`](#pad), [`MARGIN`](#margin), [`GAP`](#gap), [`ROW_GAP`](#row_gap), [`BULLET_W`](#bullet_w), [`BTN_W`](#btn_w), [`BTN_GAP`](#btn_gap), [`MAX_SIZE`](#max_size), [`MAX_PERMS`](#max_perms), [`SITE_DATA`](#site_data)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_prompt_c__xpr_permission_text(["xpr_permission_text"])
    n_src_css_nest_c__put_358["css_nest.put"]
    n_src_ext_prompt_c__xpr_build(["xpr_build"])
    n_include_ext_prompt_h__text["ext_prompt.text"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_prompt_c__xpr_permission_text -.-> n_src_css_nest_c__put_358
    n_src_ext_prompt_c__xpr_build -.-> n_include_ext_prompt_h__text
    n_src_ext_prompt_c__xpr_build -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="build"></a>

### `build`

`struct` | [src/ext_prompt.c:144](../../src/ext_prompt.c#L144)

```c
typedef struct build
```

---

## Functions

<a id="xpr_permission_text"></a>

### `xpr_permission_text`

`function` | [src/ext_prompt.c:131](../../src/ext_prompt.c#L131)

```c
size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)
```

What permission p lets an extension do, in Firefox's words, into out.

0 when Firefox does not announce it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`xpr_permission_text`](#xpr_permission_text) (include/ext_prompt.h:77).

*Calls:* [`put`](src.css_nest.c.md#put)

---

<a id="xpr_build"></a>

### `xpr_build`

`function` | [src/ext_prompt.c:284](../../src/ext_prompt.c#L284)

```c
int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void *ctx, xpr_panel *out)
```

Lays the panel out under y = top, at anchor_x when it fits.

0, or -1 (*out zeroed) when there is nothing to show or an argument is NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `xpr_in *` |  |  |
| `win_w` | `double` |  |  |
| `win_h` | `double` |  |  |
| `anchor_x` | `double` |  |  |
| `top` | `double` |  |  |
| `measure` | `xpr_measure` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `xpr_panel *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xpr_build`](#xpr_build) (include/ext_prompt.h:67).

*Calls:* [`text`](include.ext_prompt.h.md#text), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xpr_hit"></a>

### `xpr_hit`

`function` | [src/ext_prompt.c:356](../../src/ext_prompt.c#L356)

```c
int xpr_hit(const xpr_panel *p, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `xpr_panel *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="xpr_armed"></a>

### `xpr_armed`

`function` | [src/ext_prompt.c:363](../../src/ext_prompt.c#L363)

```c
int xpr_armed(uint64_t shown_ms, uint64_t now_ms)
```

1 once the panel shown at shown_ms has been on screen long enough for Add to answer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `shown_ms` | `uint64_t` |  |  |
| `now_ms` | `uint64_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xpr_armed`](#xpr_armed) (include/ext_prompt.h:73).

---

## Macros

<a id="pad"></a>

### `PAD`

`macro` | [src/ext_prompt.c:10](../../src/ext_prompt.c#L10)

```c
#define PAD
```

---

<a id="margin"></a>

### `MARGIN`

`macro` | [src/ext_prompt.c:11](../../src/ext_prompt.c#L11)

```c
#define MARGIN
```

---

<a id="gap"></a>

### `GAP`

`macro` | [src/ext_prompt.c:12](../../src/ext_prompt.c#L12)

```c
#define GAP
```

---

<a id="row_gap"></a>

### `ROW_GAP`

`macro` | [src/ext_prompt.c:15](../../src/ext_prompt.c#L15)

```c
#define ROW_GAP
```

---

<a id="bullet_w"></a>

### `BULLET_W`

`macro` | [src/ext_prompt.c:16](../../src/ext_prompt.c#L16)

```c
#define BULLET_W
```

---

<a id="btn_w"></a>

### `BTN_W`

`macro` | [src/ext_prompt.c:18](../../src/ext_prompt.c#L18)

```c
#define BTN_W
```

---

<a id="btn_gap"></a>

### `BTN_GAP`

`macro` | [src/ext_prompt.c:19](../../src/ext_prompt.c#L19)

```c
#define BTN_GAP
```

---

<a id="max_size"></a>

### `MAX_SIZE`

`macro` | [src/ext_prompt.c:21](../../src/ext_prompt.c#L21)

```c
#define MAX_SIZE
```

---

<a id="max_perms"></a>

### `MAX_PERMS`

`macro` | [src/ext_prompt.c:22](../../src/ext_prompt.c#L22)

```c
#define MAX_PERMS
```

---

<a id="site_data"></a>

### `SITE_DATA`

`macro` | [src/ext_prompt.c:52](../../src/ext_prompt.c#L52)

```c
#define SITE_DATA
```

---
