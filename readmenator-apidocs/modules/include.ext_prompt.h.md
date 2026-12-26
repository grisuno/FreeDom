# `include/ext_prompt.h`

> Source: [include/ext_prompt.h:1](../../include/ext_prompt.h#L1) | language `h` | coverage 23.8% | [API index](../index.md)

## Contents

- **Structs:** [`xpr_in`](#xpr_in), [`xpr_row`](#xpr_row), [`xpr_button`](#xpr_button), [`xpr_panel`](#xpr_panel)
- **Enums:** [`xpr_stage`](#xpr_stage), [`xpr_act`](#xpr_act), [`xpr_font`](#xpr_font)
- **Type Aliases:** [`stage`](#stage), [`text`](#text), [`act`](#act), [`panel`](#panel)
- **Functions:** [`xpr_build`](#xpr_build), [`xpr_hit`](#xpr_hit), [`xpr_armed`](#xpr_armed), [`xpr_permission_text`](#xpr_permission_text)
- **Macros:** [`XPR_MAX_ROWS`](#xpr_max_rows), [`XPR_ROW_MAX`](#xpr_row_max), [`XPR_NAME_MAX`](#xpr_name_max), [`XPR_WIDTH`](#xpr_width), [`XPR_ARM_MS`](#xpr_arm_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xpr_stage
    <<enum>> xpr_stage
    class xpr_act
    <<enum>> xpr_act
    class xpr_font
    <<enum>> xpr_font
    class stage
    <<type_alias>> stage
    class xpr_in
    <<struct>> xpr_in
    class text
    <<type_alias>> text
    class xpr_row
    <<struct>> xpr_row
    class act
    <<type_alias>> act
    class xpr_button
    <<struct>> xpr_button
    class panel
    <<type_alias>> panel
    class xpr_panel
    <<struct>> xpr_panel
```

## Structs

<a id="xpr_in"></a>

### `xpr_in`

`struct` | [include/ext_prompt.h:31](../../include/ext_prompt.h#L31)

```c
typedef struct xpr_in
```

---

<a id="xpr_row"></a>

### `xpr_row`

`struct` | [include/ext_prompt.h:44](../../include/ext_prompt.h#L44)

```c
typedef struct xpr_row
```

---

<a id="xpr_button"></a>

### `xpr_button`

`struct` `const` | [include/ext_prompt.h:51](../../include/ext_prompt.h#L51)

```c
typedef struct xpr_button { xpr_act act; const char *label; int primary; chl_rect r; } xpr_button;
```

---

<a id="xpr_panel"></a>

### `xpr_panel`

`struct` | [include/ext_prompt.h:53](../../include/ext_prompt.h#L53)

```c
typedef struct xpr_panel
```

---

## Enums

<a id="xpr_stage"></a>

### `xpr_stage`

`enum` | [include/ext_prompt.h:25](../../include/ext_prompt.h#L25)

```c
typedef enum xpr_stage { XPR_NONE = 0, XPR_DOWNLOADING, XPR_ASK, XPR_DONE, XPR_FAILED } xpr_stage;
```

---

<a id="xpr_act"></a>

### `xpr_act`

`enum` | [include/ext_prompt.h:27](../../include/ext_prompt.h#L27)

```c
typedef enum xpr_act { XPR_ACT_NONE = 0, XPR_ACT_ADD, XPR_ACT_CANCEL, XPR_ACT_OK } xpr_act;
```

---

<a id="xpr_font"></a>

### `xpr_font`

`enum` | [include/ext_prompt.h:29](../../include/ext_prompt.h#L29)

```c
typedef enum xpr_font { XPR_FONT_TITLE = 0, XPR_FONT_BODY, XPR_FONT_DIM, XPR_FONT_WARN, XPR_FONT_COUNT } xpr_font;
```

---

## Type Aliases

<a id="stage"></a>

### `stage`

`type_alias` | [include/ext_prompt.h:30](../../include/ext_prompt.h#L30)

```c
typedef struct xpr_in { xpr_stage stage;
```

---

<a id="text"></a>

### `text`

`type_alias` | [include/ext_prompt.h:43](../../include/ext_prompt.h#L43)

```c
typedef struct xpr_row { char text[XPR_ROW_MAX];
```

---

<a id="act"></a>

### `act`

`type_alias` | [include/ext_prompt.h:50](../../include/ext_prompt.h#L50)

```c
typedef struct xpr_button { xpr_act act;
```

---

<a id="panel"></a>

### `panel`

`type_alias` | [include/ext_prompt.h:52](../../include/ext_prompt.h#L52)

```c
typedef struct xpr_panel { chl_rect panel;
```

---

## Functions

<a id="xpr_build"></a>

### `xpr_build`

`function` | [include/ext_prompt.h:70](../../include/ext_prompt.h#L70)

```c
int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void *ctx, xpr_panel *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput)

---

<a id="xpr_hit"></a>

### `xpr_hit`

`function` | [include/ext_prompt.h:73](../../include/ext_prompt.h#L73)

```c
int xpr_hit(const xpr_panel *p, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `xpr_panel *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput), [`addons_hover`](gui.bui_addons.c.md#addons_hover), [`addons_press`](gui.bui_addons.c.md#addons_press)

---

<a id="xpr_armed"></a>

### `xpr_armed`

`function` | [include/ext_prompt.h:76](../../include/ext_prompt.h#L76)

```c
int xpr_armed(uint64_t shown_ms, uint64_t now_ms);
```

1 once the panel shown at shown_ms has been on screen long enough for Add to answer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `shown_ms` | `uint64_t` |  |  |
| `now_ms` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`addons_arm_wait`](gui.bui_addons.c.md#addons_arm_wait), [`addons_paint`](gui.bui_addons.c.md#addons_paint)

---

<a id="xpr_permission_text"></a>

### `xpr_permission_text`

`function` | [include/ext_prompt.h:80](../../include/ext_prompt.h#L80)

```c
size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);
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

---

## Macros

<a id="xpr_max_rows"></a>

### `XPR_MAX_ROWS`

`macro` | [include/ext_prompt.h:19](../../include/ext_prompt.h#L19)

```c
#define XPR_MAX_ROWS
```

---

<a id="xpr_row_max"></a>

### `XPR_ROW_MAX`

`macro` | [include/ext_prompt.h:20](../../include/ext_prompt.h#L20)

```c
#define XPR_ROW_MAX
```

---

<a id="xpr_name_max"></a>

### `XPR_NAME_MAX`

`macro` | [include/ext_prompt.h:21](../../include/ext_prompt.h#L21)

```c
#define XPR_NAME_MAX
```

bytes of a row, NUL included

---

<a id="xpr_width"></a>

### `XPR_WIDTH`

`macro` | [include/ext_prompt.h:22](../../include/ext_prompt.h#L22)

```c
#define XPR_WIDTH
```

bytes of the name shown

---

<a id="xpr_arm_ms"></a>

### `XPR_ARM_MS`

`macro` | [include/ext_prompt.h:23](../../include/ext_prompt.h#L23)

```c
#define XPR_ARM_MS
```

---
