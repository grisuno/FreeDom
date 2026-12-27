# `include/settings_page.h`

> Source: [include/settings_page.h:1](../../include/settings_page.h#L1) | language `h` | coverage 65.9% | [API index](../index.md)

## Contents

- **Structs:** [`stp_rect`](#stp_rect), [`stp_item`](#stp_item), [`stp_state`](#stp_state), [`stp_layout`](#stp_layout)
- **Enums:** [`stp_cat`](#stp_cat), [`stp_theme`](#stp_theme), [`stp_js`](#stp_js), [`stp_lists`](#stp_lists), [`stp_lock`](#stp_lock), [`stp_list`](#stp_list), [`stp_opt`](#stp_opt), [`stp_field`](#stp_field), [`stp_act`](#stp_act), [`stp_store`](#stp_store), [`stp_kind`](#stp_kind), [`stp_icon`](#stp_icon), [`stp_font`](#stp_font)
- **Type Aliases:** [`h`](#h), [`kind`](#kind), [`cat`](#cat), [`it`](#it)
- **Functions:** [`stp_store_url`](#stp_store_url), [`stp_build`](#stp_build), [`stp_build_unlock`](#stp_build_unlock), [`stp_hit`](#stp_hit), [`stp_step`](#stp_step), [`stp_find`](#stp_find), [`stp_wrap`](#stp_wrap), [`stp_line_h`](#stp_line_h), [`stp_cat_name`](#stp_cat_name), [`stp_cat_title`](#stp_cat_title), [`stp_list_file`](#stp_list_file)
- **Macros:** [`STP_MAX_ITEMS`](#stp_max_items), [`STP_MAX_HOSTS`](#stp_max_hosts), [`STP_MAX_EXTS`](#stp_max_exts), [`STP_MAX_ENGINES`](#stp_max_engines), [`STP_SIDE_W`](#stp_side_w), [`STP_SIDE_NARROW`](#stp_side_narrow), [`STP_COMPACT_W`](#stp_compact_w), [`STP_COLUMN_W`](#stp_column_w)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class stp_cat
    <<enum>> stp_cat
    class stp_theme
    <<enum>> stp_theme
    class stp_js
    <<enum>> stp_js
    class stp_lists
    <<enum>> stp_lists
    class stp_lock
    <<enum>> stp_lock
    class stp_list
    <<enum>> stp_list
    class stp_opt
    <<enum>> stp_opt
    class stp_field
    <<enum>> stp_field
    class stp_act
    <<enum>> stp_act
    class stp_store
    <<enum>> stp_store
    class stp_kind
    <<enum>> stp_kind
    class stp_icon
    <<enum>> stp_icon
    class stp_font
    <<enum>> stp_font
    class h
    <<type_alias>> h
    class stp_rect
    <<struct>> stp_rect
    class kind
    <<type_alias>> kind
    class stp_item
    <<struct>> stp_item
    class cat
    <<type_alias>> cat
    class stp_state
    <<struct>> stp_state
    class it
    <<type_alias>> it
    class stp_layout
    <<struct>> stp_layout
```

## Structs

<a id="stp_rect"></a>

### `stp_rect`

`struct` | [include/settings_page.h:147](../../include/settings_page.h#L147)

```c
typedef struct stp_rect { double x, y, w, h; } stp_rect;
```

---

<a id="stp_item"></a>

### `stp_item`

`struct` | [include/settings_page.h:150](../../include/settings_page.h#L150)

```c
typedef struct stp_item
```

Strings are borrowed: literals of the module or the caller's state.

---

<a id="stp_state"></a>

### `stp_state`

`struct` | [include/settings_page.h:165](../../include/settings_page.h#L165)

```c
typedef struct stp_state
```

What the panel shows.

Plain values: the window copies its state in.

---

<a id="stp_layout"></a>

### `stp_layout`

`struct` | [include/settings_page.h:202](../../include/settings_page.h#L202)

```c
typedef struct stp_layout
```

---

## Enums

<a id="stp_cat"></a>

### `stp_cat`

`enum` | [include/settings_page.h:26](../../include/settings_page.h#L26)

```c
typedef enum stp_cat
```

---

<a id="stp_theme"></a>

### `stp_theme`

`enum` | [include/settings_page.h:37](../../include/settings_page.h#L37)

```c
typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA } stp_theme;
```

---

<a id="stp_js"></a>

### `stp_js`

`enum` | [include/settings_page.h:38](../../include/settings_page.h#L38)

```c
typedef enum stp_js { STP_JS_OFF = 0, STP_JS_ALLOWLIST, STP_JS_ON } stp_js;
```

---

<a id="stp_lists"></a>

### `stp_lists`

`enum` | [include/settings_page.h:42](../../include/settings_page.h#L42)

```c
typedef enum stp_lists { STP_LISTS_FILES = 0, STP_LISTS_SEALED, STP_LISTS_SESSION } stp_lists;
```

Where the user's site lists are kept.

SESSION: nowhere, nothing can be saved.

---

<a id="stp_lock"></a>

### `stp_lock`

`enum` | [include/settings_page.h:44](../../include/settings_page.h#L44)

```c
typedef enum stp_lock { STP_LOCK_NONE = 0, STP_LOCK_SET, STP_LOCK_NA } stp_lock;
```

---

<a id="stp_list"></a>

### `stp_list`

`enum` | [include/settings_page.h:47](../../include/settings_page.h#L47)

```c
typedef enum stp_list { STP_LIST_ALLOW = 0, STP_LIST_JS, STP_LIST_BLOCK, STP_LIST_COUNT } stp_list;
```

The host lists (allow.conf, js.conf, block.conf).

---

<a id="stp_opt"></a>

### `stp_opt`

`enum` | [include/settings_page.h:50](../../include/settings_page.h#L50)

```c
typedef enum stp_opt
```

On/off settings: bit (1u << opt) of stp_state.on.

---

<a id="stp_field"></a>

### `stp_field`

`enum` | [include/settings_page.h:71](../../include/settings_page.h#L71)

```c
typedef enum stp_field
```

Editable lines; their text lives in the window.

---

<a id="stp_act"></a>

### `stp_act`

`enum` | [include/settings_page.h:86](../../include/settings_page.h#L86)

```c
typedef enum stp_act
```

What activating an item does; stp_item.arg is the operand.

---

<a id="stp_store"></a>

### `stp_store`

`enum` | [include/settings_page.h:118](../../include/settings_page.h#L118)

```c
typedef enum stp_store { STP_STORE_FIREFOX = 0, STP_STORE_CHROME, STP_STORE_COUNT } stp_store;
```

The stores the extensions page links to.

---

<a id="stp_kind"></a>

### `stp_kind`

`enum` | [include/settings_page.h:121](../../include/settings_page.h#L121)

```c
typedef enum stp_kind
```

---

<a id="stp_icon"></a>

### `stp_icon`

`enum` | [include/settings_page.h:137](../../include/settings_page.h#L137)

```c
typedef enum stp_icon
```

The line icon of an item.

The first ones are those of the settings categories, in order.

---

<a id="stp_font"></a>

### `stp_font`

`enum` | [include/settings_page.h:142](../../include/settings_page.h#L142)

```c
typedef enum stp_font { STP_FONT_BODY = 0, STP_FONT_SMALL, STP_FONT_H1, STP_FONT_H2, STP_FONT_COUNT } stp_font;
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [include/settings_page.h:146](../../include/settings_page.h#L146)

```c
typedef struct stp_rect { double x, y, w, h;
```

---

<a id="kind"></a>

### `kind`

`type_alias` | [include/settings_page.h:150](../../include/settings_page.h#L150)

```c
typedef struct stp_item { stp_kind kind;
```

Strings are borrowed: literals of the module or the caller's state.

---

<a id="cat"></a>

### `cat`

`type_alias` | [include/settings_page.h:165](../../include/settings_page.h#L165)

```c
typedef struct stp_state { stp_cat cat;
```

What the panel shows.

Plain values: the window copies its state in.

---

<a id="it"></a>

### `it`

`type_alias` | [include/settings_page.h:201](../../include/settings_page.h#L201)

```c
typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];
```

---

## Functions

<a id="stp_store_url"></a>

### `stp_store_url`

`function` `const` | [include/settings_page.h:119](../../include/settings_page.h#L119)

```c
const char *stp_store_url(int store);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `store` | `int` |  |  |

**Returns:** `char *`

---

<a id="stp_build"></a>

### `stp_build`

`function` | [include/settings_page.h:210](../../include/settings_page.h#L210)

```c
void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_build_unlock"></a>

### `stp_build_unlock`

`function` | [include/settings_page.h:215](../../include/settings_page.h#L215)

```c
void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx, stp_layout *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_hit"></a>

### `stp_hit`

`function` `const` | [include/settings_page.h:218](../../include/settings_page.h#L218)

```c
const stp_item *stp_hit(const stp_layout *l, double x, double y);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_step"></a>

### `stp_step`

`function` | [include/settings_page.h:222](../../include/settings_page.h#L222)

```c
int stp_step(const stp_layout *l, int from, int dir);
```

Keyboard focus: the next interactive item after index from in direction dir, wrapping. from = -1 starts at the edge. -1 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_layout *` |  |  |
| `from` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_find"></a>

### `stp_find`

`function` | [include/settings_page.h:225](../../include/settings_page.h#L225)

```c
int stp_find(const stp_layout *l, int act, int arg);
```

The item that does (act, arg), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_layout *` |  |  |
| `act` | `int` |  |  |
| `arg` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_wrap"></a>

### `stp_wrap`

`function` | [include/settings_page.h:229](../../include/settings_page.h#L229)

```c
size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);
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

---

<a id="stp_line_h"></a>

### `stp_line_h`

`function` | [include/settings_page.h:232](../../include/settings_page.h#L232)

```c
double stp_line_h(stp_font f);
```

Line height of a font, px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `stp_font` |  |  |

**Returns:** `double`

---

<a id="stp_cat_name"></a>

### `stp_cat_name`

`function` `const` | [include/settings_page.h:238](../../include/settings_page.h#L238)

```c
const char *stp_cat_name(stp_cat c);
```

The name of a category ("general"), never NULL, and its title.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

---

<a id="stp_cat_title"></a>

### `stp_cat_title`

`function` `const` | [include/settings_page.h:239](../../include/settings_page.h#L239)

```c
const char *stp_cat_title(stp_cat c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

---

<a id="stp_list_file"></a>

### `stp_list_file`

`function` `const` | [include/settings_page.h:242](../../include/settings_page.h#L242)

```c
const char *stp_list_file(stp_list l);
```

The file behind a list ("allow.conf"), never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `stp_list` |  |  |

**Returns:** `char *`

---

## Macros

<a id="stp_max_items"></a>

### `STP_MAX_ITEMS`

`macro` | [include/settings_page.h:17](../../include/settings_page.h#L17)

```c
#define STP_MAX_ITEMS
```

---

<a id="stp_max_hosts"></a>

### `STP_MAX_HOSTS`

`macro` | [include/settings_page.h:18](../../include/settings_page.h#L18)

```c
#define STP_MAX_HOSTS
```

bound on the items of one layout

---

<a id="stp_max_exts"></a>

### `STP_MAX_EXTS`

`macro` | [include/settings_page.h:19](../../include/settings_page.h#L19)

```c
#define STP_MAX_EXTS
```

host rows shown at once (the filter reaches the rest)

---

<a id="stp_max_engines"></a>

### `STP_MAX_ENGINES`

`macro` | [include/settings_page.h:20](../../include/settings_page.h#L20)

```c
#define STP_MAX_ENGINES
```

extension rows

---

<a id="stp_side_w"></a>

### `STP_SIDE_W`

`macro` | [include/settings_page.h:21](../../include/settings_page.h#L21)

```c
#define STP_SIDE_W
```

search engine rows

---

<a id="stp_side_narrow"></a>

### `STP_SIDE_NARROW`

`macro` | [include/settings_page.h:22](../../include/settings_page.h#L22)

```c
#define STP_SIDE_NARROW
```

sidebar

---

<a id="stp_compact_w"></a>

### `STP_COMPACT_W`

`macro` | [include/settings_page.h:23](../../include/settings_page.h#L23)

```c
#define STP_COMPACT_W
```

sidebar with icons only

---

<a id="stp_column_w"></a>

### `STP_COLUMN_W`

`macro` | [include/settings_page.h:24](../../include/settings_page.h#L24)

```c
#define STP_COLUMN_W
```

below this width the sidebar is narrow

---
