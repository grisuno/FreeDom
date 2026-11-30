# `include/settings_page.h`

> Source: [include/settings_page.h:1](../../include/settings_page.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`stp_state`](#stp_state), [`stp_changes`](#stp_changes)
- **Enums:** [`stp_cat`](#stp_cat), [`stp_theme`](#stp_theme), [`stp_js`](#stp_js)
- **Type Aliases:** [`cat`](#cat)
- **Functions:** [`stp_render`](#stp_render), [`stp_parse`](#stp_parse), [`stp_cat_name`](#stp_cat_name), [`stp_token_ok`](#stp_token_ok), [`stp_token_from_bytes`](#stp_token_from_bytes)
- **Macros:** [`STP_TOKEN_LEN`](#stp_token_len), [`STP_PAGE_MAX`](#stp_page_max)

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
    class cat
    <<type_alias>> cat
    class stp_state
    <<struct>> stp_state
    class stp_changes
    <<struct>> stp_changes
    class stp_changes_token_ok
    <<type_alias>> stp_changes_token_ok
```

## Structs

<a id="stp_state"></a>

### `stp_state`

`struct` | [include/settings_page.h:35](../../include/settings_page.h#L35)

```c
typedef struct stp_state
```

What the page shows.

Plain values: the window copies its state in.

---

<a id="stp_changes"></a>

### `stp_changes`

`struct` | [include/settings_page.h:68](../../include/settings_page.h#L68)

```c
typedef struct stp_changes
```

A decoded submission.

Nothing is set unless token_ok.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`token_ok`](#stp_changes-token_ok) | type_alias | A decoded submission. |

<a id="stp_changes-token_ok"></a>

#### `stp_changes.token_ok`

`type_alias` | [include/settings_page.h:68](../../include/settings_page.h#L68)

```c
typedef struct stp_changes { int token_ok;
```

A decoded submission.

Nothing is set unless token_ok.

---

## Enums

<a id="stp_cat"></a>

### `stp_cat`

`enum` | [include/settings_page.h:22](../../include/settings_page.h#L22)

```c
typedef enum stp_cat
```

---

<a id="stp_theme"></a>

### `stp_theme`

`enum` | [include/settings_page.h:31](../../include/settings_page.h#L31)

```c
typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA } stp_theme;
```

---

<a id="stp_js"></a>

### `stp_js`

`enum` | [include/settings_page.h:32](../../include/settings_page.h#L32)

```c
typedef enum stp_js { STP_JS_OFF = 0, STP_JS_ALLOWLIST, STP_JS_ON } stp_js;
```

---

## Type Aliases

<a id="cat"></a>

### `cat`

`type_alias` | [include/settings_page.h:35](../../include/settings_page.h#L35)

```c
typedef struct stp_state { stp_cat cat;
```

What the page shows.

Plain values: the window copies its state in.

---

## Functions

<a id="stp_render"></a>

### `stp_render`

`function` | [include/settings_page.h:81](../../include/settings_page.h#L81)

```c
size_t stp_render(const stp_state *s, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_parse"></a>

### `stp_parse`

`function` | [include/settings_page.h:85](../../include/settings_page.h#L85)

```c
void stp_parse(const char *query, const char *token, stp_changes *out);
```

Decodes a submitted query (the text after '?', may be NULL). token is the expected form token; without an exact match nothing but [`cat`](#cat) is decoded (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `query` | `char *` |  |  |
| `token` | `char *` |  |  |
| `out` | `stp_changes *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_settings_page.c.md#llvmfuzzertestoneinput)

---

<a id="stp_cat_name"></a>

### `stp_cat_name`

`function` `const` | [include/settings_page.h:91](../../include/settings_page.h#L91)

```c
const char *stp_cat_name(stp_cat c);
```

The name of a category ("general"), never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `stp_cat` |  |  |

**Returns:** `char *`

---

<a id="stp_token_ok"></a>

### `stp_token_ok`

`function` | [include/settings_page.h:95](../../include/settings_page.h#L95)

```c
int stp_token_ok(const char *a, const char *b);
```

1 when a and b are equal tokens of exactly STP_TOKEN_LEN lowercase hex characters, compared in constant time; 0 otherwise (NULL, short, non-hex).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

---

<a id="stp_token_from_bytes"></a>

### `stp_token_from_bytes`

`function` | [include/settings_page.h:99](../../include/settings_page.h#L99)

```c
void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1]);
```

Writes the hex form of 16 random bytes (caller supplies them) into out (STP_TOKEN_LEN + 1 bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `STP_TOKEN_LEN` | `unsigned char bytes[ / 2]` |  |  |
| `STP_TOKEN_LEN` | `char out[ + 1]` |  |  |

---

## Macros

<a id="stp_token_len"></a>

### `STP_TOKEN_LEN`

`macro` | [include/settings_page.h:19](../../include/settings_page.h#L19)

```c
#define STP_TOKEN_LEN
```

---

<a id="stp_page_max"></a>

### `STP_PAGE_MAX`

`macro` | [include/settings_page.h:20](../../include/settings_page.h#L20)

```c
#define STP_PAGE_MAX
```

hex characters of the per-process form token

---
