# `src/bookmark_page.c`

> Source: [src/bookmark_page.c:1](../../src/bookmark_page.c#L1) | language `c` | coverage 17.6% | [API index](../index.md)

## Contents

- **Structs:** [`builder`](#builder)
- **Type Aliases:** [`m`](#m)
- **Functions:** [`bkp_build`](#bkp_build), [`bkp_star_build`](#bkp_star_build)
- **Macros:** [`PAD_PAGE`](#pad_page), [`CTL_GAP`](#ctl_gap), [`CTL_PAD`](#ctl_pad), [`ICON_W`](#icon_w), [`SIDE_PAD`](#side_pad), [`SEARCH_Y`](#search_y), [`COLUMN_W`](#column_w), [`CARD_PAD`](#card_pad), [`STAR_PAD`](#star_pad), [`STAR_GAP`](#star_gap), [`MARGIN`](#margin), [`MAX_SIZE`](#max_size)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class m
    <<type_alias>> m
    class builder
    <<struct>> builder
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_bookmark_page_c__bkp_build(["bkp_build"])
    n_include_load_status_h__lds_state_nav["load_status.lds_state.nav"]
    n_src_bookmarks_c__bm_first["bookmarks.bm_first"]
    n_src_bookmarks_c__bm_next["bookmarks.bm_next"]
    n_src_bookmark_page_c__bkp_star_build(["bkp_star_build"])
    n_gui_bui_action_c__icon["bui_action.icon"]
    n_src_shims_xpath_js__primary["xpath.primary"]
    n_src_bookmark_page_c__bkp_build -.-> n_include_load_status_h__lds_state_nav
    n_src_bookmark_page_c__bkp_build -.-> n_src_bookmarks_c__bm_first
    n_src_bookmark_page_c__bkp_build -.-> n_src_bookmarks_c__bm_next
    n_src_bookmark_page_c__bkp_star_build -.-> n_gui_bui_action_c__icon
    n_src_bookmark_page_c__bkp_star_build -.-> n_src_shims_xpath_js__primary
```

## Structs

<a id="builder"></a>

### `builder`

`struct` | [src/bookmark_page.c:25](../../src/bookmark_page.c#L25)

```c
typedef struct builder
```

---

## Type Aliases

<a id="m"></a>

### `m`

`type_alias` | [src/bookmark_page.c:24](../../src/bookmark_page.c#L24)

```c
typedef struct builder { stp_measure m;
```

define PAD_PAGE  32.0 define CTL_H     34.0 define CTL_GAP   8.0 define CTL_PAD   14.0 define ICON_W    32.0 define SIDE_PAD  10.0 define SEARCH_Y  20.0 define COLUMN_W  860.0 define CARD_PAD  14.0 define STAR_PAD  16.0 define STAR_GAP  6.0 define MARGIN    8.0 define MAX_SIZE  1.0e7

---

## Functions

<a id="bkp_build"></a>

### `bkp_build`

`function` | [src/bookmark_page.c:225](../../src/bookmark_page.c#L225)

```c
void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out)
```

Lays the manager out for an area w x h scrolled by scroll.

Rows off screen are counted, not emitted. NULL s, s->t, m or out: out is empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `bkp_state *` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `scroll` | `double` |  |  |
| `m` | `stp_measure` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`bkp_build`](#bkp_build) (include/bookmark_page.h:75).

*Calls:* [`lds_state.nav`](include.load_status.h.md#lds_state-nav), [`bm_first`](src.bookmarks.c.md#bm_first), [`bm_next`](src.bookmarks.c.md#bm_next)

---

<a id="bkp_star_build"></a>

### `bkp_star_build`

`function` | [src/bookmark_page.c:286](../../src/bookmark_page.c#L286)

```c
void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h, stp_measure m, void *ctx, stp_rect *box, stp_layout *out)
```

Lays the star panel out under anchor (x, y, w, h), inside a win_w x win_h window.

Items are in window coordinates; *box is the panel. id not a link of t: both empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `bkp_star *` |  |  |
| `anchor` | `stp_rect` |  |  |
| `win_w` | `double` |  |  |
| `win_h` | `double` |  |  |
| `m` | `stp_measure` |  |  |
| `ctx` | `void *` |  |  |
| `box` | `stp_rect *` |  |  |
| `out` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`bkp_star_build`](#bkp_star_build) (include/bookmark_page.h:87).

*Calls:* [`icon`](gui.bui_action.c.md#icon), [`primary`](src.shims.xpath.js.md#primary)

---

## Macros

<a id="pad_page"></a>

### `PAD_PAGE`

`macro` | [src/bookmark_page.c:11](../../src/bookmark_page.c#L11)

```c
#define PAD_PAGE
```

---

<a id="ctl_gap"></a>

### `CTL_GAP`

`macro` | [src/bookmark_page.c:13](../../src/bookmark_page.c#L13)

```c
#define CTL_GAP
```

---

<a id="ctl_pad"></a>

### `CTL_PAD`

`macro` | [src/bookmark_page.c:14](../../src/bookmark_page.c#L14)

```c
#define CTL_PAD
```

---

<a id="icon_w"></a>

### `ICON_W`

`macro` | [src/bookmark_page.c:15](../../src/bookmark_page.c#L15)

```c
#define ICON_W
```

---

<a id="side_pad"></a>

### `SIDE_PAD`

`macro` | [src/bookmark_page.c:16](../../src/bookmark_page.c#L16)

```c
#define SIDE_PAD
```

---

<a id="search_y"></a>

### `SEARCH_Y`

`macro` | [src/bookmark_page.c:17](../../src/bookmark_page.c#L17)

```c
#define SEARCH_Y
```

---

<a id="column_w"></a>

### `COLUMN_W`

`macro` | [src/bookmark_page.c:18](../../src/bookmark_page.c#L18)

```c
#define COLUMN_W
```

---

<a id="card_pad"></a>

### `CARD_PAD`

`macro` | [src/bookmark_page.c:19](../../src/bookmark_page.c#L19)

```c
#define CARD_PAD
```

---

<a id="star_pad"></a>

### `STAR_PAD`

`macro` | [src/bookmark_page.c:20](../../src/bookmark_page.c#L20)

```c
#define STAR_PAD
```

---

<a id="star_gap"></a>

### `STAR_GAP`

`macro` | [src/bookmark_page.c:21](../../src/bookmark_page.c#L21)

```c
#define STAR_GAP
```

---

<a id="margin"></a>

### `MARGIN`

`macro` | [src/bookmark_page.c:22](../../src/bookmark_page.c#L22)

```c
#define MARGIN
```

---

<a id="max_size"></a>

### `MAX_SIZE`

`macro` | [src/bookmark_page.c:23](../../src/bookmark_page.c#L23)

```c
#define MAX_SIZE
```

---
