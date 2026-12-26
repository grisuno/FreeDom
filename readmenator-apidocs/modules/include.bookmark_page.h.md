# `include/bookmark_page.h`

> Source: [include/bookmark_page.h:1](../../include/bookmark_page.h#L1) | language `h` | coverage 54.5% | [API index](../index.md)

## Contents

- **Structs:** [`bkp_state`](#bkp_state), [`bkp_star`](#bkp_star)
- **Enums:** [`bkp_view`](#bkp_view), [`bkp_field`](#bkp_field), [`bkp_act`](#bkp_act)
- **Functions:** [`bkp_build`](#bkp_build), [`bkp_star_build`](#bkp_star_build)
- **Macros:** [`BKP_STAR_W`](#bkp_star_w), [`BKP_STAR_FOLDERS`](#bkp_star_folders), [`BKP_SIDE_FOLDERS`](#bkp_side_folders)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bkp_view
    <<enum>> bkp_view
    class bkp_field
    <<enum>> bkp_field
    class bkp_act
    <<enum>> bkp_act
    class bkp_state
    <<struct>> bkp_state
    class bkp_star
    <<struct>> bkp_star
```

## Structs

<a id="bkp_state"></a>

### `bkp_state`

`struct` | [include/bookmark_page.h:55](../../include/bookmark_page.h#L55)

```c
typedef struct bkp_state
```

Strings are borrowed for as long as the layout is used.

---

<a id="bkp_star"></a>

### `bkp_star`

`struct` | [include/bookmark_page.h:77](../../include/bookmark_page.h#L77)

```c
typedef struct bkp_star
```

---

## Enums

<a id="bkp_view"></a>

### `bkp_view`

`enum` | [include/bookmark_page.h:24](../../include/bookmark_page.h#L24)

```c
typedef enum bkp_view { BKP_VIEW_MARKS = 0, BKP_VIEW_HISTORY } bkp_view;
```

---

<a id="bkp_field"></a>

### `bkp_field`

`enum` | [include/bookmark_page.h:27](../../include/bookmark_page.h#L27)

```c
typedef enum bkp_field { BKP_F_SEARCH = 0, BKP_F_TITLE, BKP_F_URL, BKP_F_STAR, BKP_F_COUNT } bkp_field;
```

Editable lines; their text lives in the window.

---

<a id="bkp_act"></a>

### `bkp_act`

`enum` | [include/bookmark_page.h:30](../../include/bookmark_page.h#L30)

```c
typedef enum bkp_act
```

What activating an item does; stp_item.arg is the operand (a bm_id unless it says otherwise).

---

## Functions

<a id="bkp_build"></a>

### `bkp_build`

`function` | [include/bookmark_page.h:75](../../include/bookmark_page.h#L75)

```c
void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out);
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

---

<a id="bkp_star_build"></a>

### `bkp_star_build`

`function` | [include/bookmark_page.h:87](../../include/bookmark_page.h#L87)

```c
void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h, stp_measure m, void *ctx, stp_rect *box, stp_layout *out);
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

---

## Macros

<a id="bkp_star_w"></a>

### `BKP_STAR_W`

`macro` | [include/bookmark_page.h:20](../../include/bookmark_page.h#L20)

```c
#define BKP_STAR_W
```

---

<a id="bkp_star_folders"></a>

### `BKP_STAR_FOLDERS`

`macro` | [include/bookmark_page.h:21](../../include/bookmark_page.h#L21)

```c
#define BKP_STAR_FOLDERS
```

---

<a id="bkp_side_folders"></a>

### `BKP_SIDE_FOLDERS`

`macro` | [include/bookmark_page.h:22](../../include/bookmark_page.h#L22)

```c
#define BKP_SIDE_FOLDERS
```

folders the star panel offers at a time

---
