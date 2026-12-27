# `src/settings_page.c`

> Source: [src/settings_page.c:1](../../src/settings_page.c#L1) | language `c` | coverage 53.3% | [API index](../index.md)

## Contents

- **Structs:** [`cat_info`](#cat_info), [`builder`](#builder), [`flow`](#flow)
- **Functions:** [`stp_cat_name`](#stp_cat_name), [`stp_cat_title`](#stp_cat_title), [`stp_list_file`](#stp_list_file), [`stp_cat_from_query`](#stp_cat_from_query), [`stp_line_h`](#stp_line_h), [`stp_wrap`](#stp_wrap), [`stp_store_url`](#stp_store_url), [`stp_build`](#stp_build), [`stp_build_unlock`](#stp_build_unlock), [`stp_hit`](#stp_hit), [`stp_step`](#stp_step), [`stp_find`](#stp_find)
- **Macros:** [`PAD_PAGE`](#pad_page), [`PAD_CARD`](#pad_card), [`PAD_CARD_Y`](#pad_card_y), [`GAP_CARD`](#gap_card), [`ROW_PAD`](#row_pad), [`SWITCH_W`](#switch_w), [`RADIO_IND`](#radio_ind), [`CTL_GAP`](#ctl_gap), [`CTL_PAD`](#ctl_pad), [`NAV_PAD`](#nav_pad), [`SEARCH_TOP`](#search_top), [`UNLOCK_W`](#unlock_w), [`MAX_SIZE`](#max_size)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cat_info
    <<struct>> cat_info
    class builder
    <<struct>> builder
    class flow
    <<struct>> flow
    class flow_x
    <<type_alias>> flow_x
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_settings_page_c__stp_build(["stp_build"])
    n_src_settings_page_c__stp_line_h(["stp_line_h"])
    n_src_settings_page_c__stp_wrap(["stp_wrap"])
    n_include_utf8_step_h__u8_next["utf8_step.u8_next"]
    n_src_settings_page_c__stp_build_unlock(["stp_build_unlock"])
    n_include_js_named_h__field["js_named.field"]
    n_src_settings_page_c__stp_build --> n_src_settings_page_c__stp_line_h
    n_src_settings_page_c__stp_wrap -.-> n_include_utf8_step_h__u8_next
    n_src_settings_page_c__stp_build_unlock -.-> n_include_js_named_h__field
```

## Structs

<a id="cat_info"></a>

### `cat_info`

`struct` `const` | [src/settings_page.c:32](../../src/settings_page.c#L32)

```c
typedef struct cat_info { const char *name, *title; } cat_info;
```

---

<a id="builder"></a>

### `builder`

`struct` | [src/settings_page.c:99](../../src/settings_page.c#L99)

```c
typedef struct builder
```

---

<a id="flow"></a>

### `flow`

`struct` | [src/settings_page.c:229](../../src/settings_page.c#L229)

```c
typedef struct flow { double x; } flow;
```

Controls of one line, left to right, wrapping when the line is full.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`x`](#flow-x) | type_alias | Controls of one line, left to right, wrapping when the line is full. |

<a id="flow-x"></a>

#### `flow.x`

`type_alias` | [src/settings_page.c:229](../../src/settings_page.c#L229)

```c
typedef struct flow { double x;
```

Controls of one line, left to right, wrapping when the line is full.

---

## Functions

<a id="stp_cat_name"></a>

### `stp_cat_name`

`function` `const` | [src/settings_page.c:46](../../src/settings_page.c#L46)

```c
const char *stp_cat_name(stp_cat c)
```

The name of a category ("general"), never NULL, and its title.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`stp_cat_name`](#stp_cat_name) (include/settings_page.h:238).

---

<a id="stp_cat_title"></a>

### `stp_cat_title`

`function` `const` | [src/settings_page.c:50](../../src/settings_page.c#L50)

```c
const char *stp_cat_title(stp_cat c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

---

<a id="stp_list_file"></a>

### `stp_list_file`

`function` `const` | [src/settings_page.c:54](../../src/settings_page.c#L54)

```c
const char *stp_list_file(stp_list l)
```

The file behind a list ("allow.conf"), never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_list` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`stp_list_file`](#stp_list_file) (include/settings_page.h:242).

---

<a id="stp_cat_from_query"></a>

### `stp_cat_from_query`

`function` | [src/settings_page.c:58](../../src/settings_page.c#L58)

```c
stp_cat stp_cat_from_query(const char *query)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `query` | `char *` |  |  |

**Returns:** `stp_cat`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput), [`settings_open`](gui.bui_settings.c.md#settings_open)

---

<a id="stp_line_h"></a>

### `stp_line_h`

`function` | [src/settings_page.c:70](../../src/settings_page.c#L70)

```c
double stp_line_h(stp_font f)
```

Line height of a font, px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `stp_font` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`stp_line_h`](#stp_line_h) (include/settings_page.h:232).

*Called by:* [`stp_build`](#stp_build)

---

<a id="stp_wrap"></a>

### `stp_wrap`

`function` | [src/settings_page.c:79](../../src/settings_page.c#L79)

```c
size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)
```

First line of s at width w: returns where the next line starts, *len is what this line shows.

Breaks at spaces; a word wider than w is cut at a character. 0 only for "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `w` | `double` |  |  |
| `f` | `stp_font` |  |  |
| `m` | `stp_measure` |  |  |
| `ctx` | `void *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`stp_wrap`](#stp_wrap) (include/settings_page.h:229).

*Calls:* [`u8_next`](include.utf8_step.h.md#u8_next)

---

<a id="stp_store_url"></a>

### `stp_store_url`

`function` `const` | [src/settings_page.c:498](../../src/settings_page.c#L498)

```c
const char *stp_store_url(int store)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `store` | `int` |  |  |

**Returns:** `char *`

---

<a id="stp_build"></a>

### `stp_build`

`function` | [src/settings_page.c:593](../../src/settings_page.c#L593)

```c
void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out)
```

Lays the panel out for an area w wide, scrolled by scroll.

NULL s, m or out: out is empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `stp_state *` |  |  |
| `w` | `double` |  |  |
| `scroll` | `double` |  |  |
| `m` | `stp_measure` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`stp_build`](#stp_build) (include/settings_page.h:210).

*Calls:* [`stp_line_h`](#stp_line_h)

---

<a id="stp_build_unlock"></a>

### `stp_build_unlock`

`function` | [src/settings_page.c:641](../../src/settings_page.c#L641)

```c
void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx, stp_layout *out)
```

The screen that asks for the master password before anything loads, centred in w x h. note: why the last try did not open the profile, or NULL.

The sidebar is empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `note` | `char *` |  |  |
| `midway` | `int` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `m` | `stp_measure` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`stp_build_unlock`](#stp_build_unlock) (include/settings_page.h:215).

*Calls:* [`field`](include.js_named.h.md#field)

---

<a id="stp_hit"></a>

### `stp_hit`

`function` `const` | [src/settings_page.c:672](../../src/settings_page.c#L672)

```c
const stp_item *stp_hit(const stp_layout *l, double x, double y)
```

The interactive item under (x, y), or NULL.

The sidebar covers what scrolls under it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `stp_item *`

> **Inherited:** Documentation from [`stp_hit`](#stp_hit) (include/settings_page.h:218).

---

<a id="stp_step"></a>

### `stp_step`

`function` | [src/settings_page.c:683](../../src/settings_page.c#L683)

```c
int stp_step(const stp_layout *l, int from, int dir)
```

Keyboard focus: the next interactive item after index from in direction dir, wrapping. from = -1 starts at the edge. -1 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_layout *` |  |  |
| `from` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`stp_step`](#stp_step) (include/settings_page.h:222).

---

<a id="stp_find"></a>

### `stp_find`

`function` | [src/settings_page.c:694](../../src/settings_page.c#L694)

```c
int stp_find(const stp_layout *l, int act, int arg)
```

The item that does (act, arg), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_layout *` |  |  |
| `act` | `int` |  |  |
| `arg` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`stp_find`](#stp_find) (include/settings_page.h:225).

---

## Macros

<a id="pad_page"></a>

### `PAD_PAGE`

`macro` | [src/settings_page.c:15](../../src/settings_page.c#L15)

```c
#define PAD_PAGE
```

---

<a id="pad_card"></a>

### `PAD_CARD`

`macro` | [src/settings_page.c:16](../../src/settings_page.c#L16)

```c
#define PAD_CARD
```

around the content column

---

<a id="pad_card_y"></a>

### `PAD_CARD_Y`

`macro` | [src/settings_page.c:17](../../src/settings_page.c#L17)

```c
#define PAD_CARD_Y
```

---

<a id="gap_card"></a>

### `GAP_CARD`

`macro` | [src/settings_page.c:18](../../src/settings_page.c#L18)

```c
#define GAP_CARD
```

---

<a id="row_pad"></a>

### `ROW_PAD`

`macro` | [src/settings_page.c:19](../../src/settings_page.c#L19)

```c
#define ROW_PAD
```

---

<a id="switch_w"></a>

### `SWITCH_W`

`macro` | [src/settings_page.c:20](../../src/settings_page.c#L20)

```c
#define SWITCH_W
```

above and below a row

---

<a id="radio_ind"></a>

### `RADIO_IND`

`macro` | [src/settings_page.c:21](../../src/settings_page.c#L21)

```c
#define RADIO_IND
```

the switch at the right of its row, with its gap

---

<a id="ctl_gap"></a>

### `CTL_GAP`

`macro` | [src/settings_page.c:23](../../src/settings_page.c#L23)

```c
#define CTL_GAP
```

fields, buttons and segments

---

<a id="ctl_pad"></a>

### `CTL_PAD`

`macro` | [src/settings_page.c:24](../../src/settings_page.c#L24)

```c
#define CTL_PAD
```

---

<a id="nav_pad"></a>

### `NAV_PAD`

`macro` | [src/settings_page.c:27](../../src/settings_page.c#L27)

```c
#define NAV_PAD
```

---

<a id="search_top"></a>

### `SEARCH_TOP`

`macro` | [src/settings_page.c:28](../../src/settings_page.c#L28)

```c
#define SEARCH_TOP
```

---

<a id="unlock_w"></a>

### `UNLOCK_W`

`macro` | [src/settings_page.c:29](../../src/settings_page.c#L29)

```c
#define UNLOCK_W
```

---

<a id="max_size"></a>

### `MAX_SIZE`

`macro` | [src/settings_page.c:30](../../src/settings_page.c#L30)

```c
#define MAX_SIZE
```

the card of the unlock screen

---
