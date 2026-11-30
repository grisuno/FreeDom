# `src/settings_page.c`

> Source: [src/settings_page.c:1](../../src/settings_page.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Structs:** [`stp_buf`](#stp_buf), [`stp_cat_info`](#stp_cat_info), [`stp_box`](#stp_box)
- **Functions:** [`stp_cat_from_name`](#stp_cat_from_name), [`stp_cat_name`](#stp_cat_name), [`stp_token_ok`](#stp_token_ok), [`stp_token_from_bytes`](#stp_token_from_bytes), [`stp_render`](#stp_render), [`stp_parse`](#stp_parse)
- **Macros:** [`STP_OK`](#stp_ok), [`STP_NBOX`](#stp_nbox), [`STP_KEY_MAX`](#stp_key_max), [`STP_VAL_MAX`](#stp_val_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class stp_buf
    <<struct>> stp_buf
    class stp_cat_info
    <<struct>> stp_cat_info
    class stp_box
    <<struct>> stp_box
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_settings_page_c__STP_OK(["STP_OK"])
    n_src_settings_page_c__stp_cat_name(["stp_cat_name"])
    n_src_settings_page_c__stp_render(["stp_render"])
    n_src_settings_page_c__stp_parse(["stp_parse"])
    n_src_settings_page_c__stp_cat_from_name(["stp_cat_from_name"])
    n_src_settings_page_c__stp_token_ok(["stp_token_ok"])
    n_src_css_nest_c__put_357["css_nest.put"]
    n_gui_browser_ui_c__strcmp["browser_ui.strcmp"]
    n_src_settings_page_c__STP_OK --> n_src_settings_page_c__stp_cat_name
    n_src_settings_page_c__stp_render --> n_src_settings_page_c__stp_cat_name
    n_src_settings_page_c__stp_parse --> n_src_settings_page_c__stp_cat_from_name
    n_src_settings_page_c__stp_parse --> n_src_settings_page_c__stp_token_ok
    n_src_settings_page_c__STP_OK -.-> n_src_css_nest_c__put_357
    n_src_settings_page_c__stp_render -.-> n_src_css_nest_c__put_357
    n_src_settings_page_c__stp_parse -.-> n_gui_browser_ui_c__strcmp
```

## Structs

<a id="stp_buf"></a>

### `stp_buf`

`struct` | [src/settings_page.c:18](../../src/settings_page.c#L18)

```c
typedef struct stp_buf
```

---

<a id="stp_cat_info"></a>

### `stp_cat_info`

`struct` | [src/settings_page.c:60](../../src/settings_page.c#L60)

```c
typedef struct stp_cat_info
```

---

<a id="stp_box"></a>

### `stp_box`

`struct` | [src/settings_page.c:458](../../src/settings_page.c#L458)

```c
typedef struct stp_box
```

---

## Functions

<a id="stp_cat_from_name"></a>

### `stp_cat_from_name`

`function` | [src/settings_page.c:85](../../src/settings_page.c#L85)

```c
stp_cat stp_cat_from_name(const char *name, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `stp_cat`

*Called by:* [`stp_parse`](#stp_parse)

---

<a id="stp_cat_name"></a>

### `stp_cat_name`

`function` `const` | [src/settings_page.c:92](../../src/settings_page.c#L92)

```c
const char *stp_cat_name(stp_cat c)
```

The name of a category ("general"), never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`stp_cat_name`](#stp_cat_name) (include/settings_page.h:91).

*Called by:* [`STP_OK`](#stp_ok), [`stp_render`](#stp_render)

---

<a id="stp_token_ok"></a>

### `stp_token_ok`

`function` | [src/settings_page.c:107](../../src/settings_page.c#L107)

```c
int stp_token_ok(const char *a, const char *b)
```

1 when a and b are equal tokens of exactly STP_TOKEN_LEN lowercase hex characters, compared in constant time; 0 otherwise (NULL, short, non-hex).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`stp_token_ok`](#stp_token_ok) (include/settings_page.h:95).

*Called by:* [`stp_parse`](#stp_parse)

---

<a id="stp_token_from_bytes"></a>

### `stp_token_from_bytes`

`function` | [src/settings_page.c:114](../../src/settings_page.c#L114)

```c
void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])
```

Writes the hex form of 16 random bytes (caller supplies them) into out (STP_TOKEN_LEN + 1 bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `STP_TOKEN_LEN` | `unsigned char bytes[ / 2]` |  |  |
| `STP_TOKEN_LEN` | `char out[ + 1]` |  |  |

> **Inherited:** Documentation from [`stp_token_from_bytes`](#stp_token_from_bytes) (include/settings_page.h:99).

---

<a id="stp_render"></a>

### `stp_render`

`function` | [src/settings_page.c:389](../../src/settings_page.c#L389)

```c
size_t stp_render(const stp_state *s, char *out, size_t cap)
```

Builds the page into out (cap bytes).

Returns its length, or 0 (out[0] = '\0') when s/out is NULL or the page does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `stp_state *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`stp_render`](#stp_render) (include/settings_page.h:81).

*Calls:* [`put`](src.css_nest.c.md#put), [`stp_cat_name`](#stp_cat_name)

---

<a id="stp_parse"></a>

### `stp_parse`

`function` | [src/settings_page.c:498](../../src/settings_page.c#L498)

```c
void stp_parse(const char *query, const char *token, stp_changes *out)
```

Decodes a submitted query (the text after '?', may be NULL). token is the expected form token; without an exact match nothing but [`cat`](include.settings_page.h.md#cat) is decoded (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `query` | `char *` |  |  |
| `token` | `char *` |  |  |
| `out` | `stp_changes *` |  |  |

> **Inherited:** Documentation from [`stp_parse`](#stp_parse) (include/settings_page.h:85).

*Calls:* [`strcmp`](gui.browser_ui.c.md#strcmp), [`stp_cat_from_name`](#stp_cat_from_name), [`stp_token_ok`](#stp_token_ok)

---

## Macros

<a id="stp_ok"></a>

### `STP_OK`

`macro` | [src/settings_page.c:199](../../src/settings_page.c#L199)

```c
#define STP_OK
```

The check mark of an "always on" guarantee.

*Calls:* [`put`](src.css_nest.c.md#put), [`stp_cat_name`](#stp_cat_name)

---

<a id="stp_nbox"></a>

### `STP_NBOX`

`macro` | [src/settings_page.c:473](../../src/settings_page.c#L473)

```c
#define STP_NBOX
```

---

<a id="stp_key_max"></a>

### `STP_KEY_MAX`

`macro` | [src/settings_page.c:495](../../src/settings_page.c#L495)

```c
#define STP_KEY_MAX
```

---

<a id="stp_val_max"></a>

### `STP_VAL_MAX`

`macro` | [src/settings_page.c:496](../../src/settings_page.c#L496)

```c
#define STP_VAL_MAX
```

---
