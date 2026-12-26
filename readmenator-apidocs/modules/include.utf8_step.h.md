# `include/utf8_step.h`

> Source: [include/utf8_step.h:1](../../include/utf8_step.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

## Contents

- **Functions:** [`u8_prev`](#u8_prev), [`u8_next`](#u8_next), [`u8_decode`](#u8_decode), [`u8_is_bidi`](#u8_is_bidi), [`u8_is_hidden`](#u8_is_hidden), [`u8_label`](#u8_label)
- **Macros:** [`U8_MAX`](#u8_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_utf8_step_h__u8_is_hidden(["u8_is_hidden"])
    n_include_utf8_step_h__u8_is_bidi(["u8_is_bidi"])
    n_include_utf8_step_h__u8_label(["u8_label"])
    n_include_utf8_step_h__u8_decode(["u8_decode"])
    n_include_utf8_step_h__u8_is_hidden --> n_include_utf8_step_h__u8_is_bidi
    n_include_utf8_step_h__u8_label --> n_include_utf8_step_h__u8_decode
    n_include_utf8_step_h__u8_label --> n_include_utf8_step_h__u8_is_hidden
```

## Functions

<a id="u8_prev"></a>

### `u8_prev`

`function` `inline` `static` | [include/utf8_step.h:24](../../include/utf8_step.h#L24)

```c
static inline size_t u8_prev(const char *s, size_t pos)
```

Start of the character that ends at pos (0 stays 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `pos` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`browser_url_bar_backspace`](src.browser.c.md#browser_url_bar_backspace), [`tf_step`](src.textfield.c.md#tf_step)

---

<a id="u8_next"></a>

### `u8_next`

`function` `inline` `static` | [include/utf8_step.h:32](../../include/utf8_step.h#L32)

```c
static inline size_t u8_next(const char *s, size_t len, size_t pos)
```

End of the character that starts at pos (len stays len).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `pos` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`panel_caret`](gui.bui_panel.c.md#panel_caret), [`browser_url_bar_delete`](src.browser.c.md#browser_url_bar_delete), [`stp_wrap`](src.settings_page.c.md#stp_wrap), [`tf_step`](src.textfield.c.md#tf_step)

---

<a id="u8_decode"></a>

### `u8_decode`

`function` `inline` `static` | [include/utf8_step.h:42](../../include/utf8_step.h#L42)

```c
static inline size_t u8_decode(const char *s, size_t n, uint32_t *cp)
```

Decodes the well-formed character at s[0..n): its bytes, or 0 (overlong, surrogate, truncated, stray byte) with *cp untouched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `cp` | `uint32_t *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_install.c.md#llvmfuzzertestoneinput), [`u8_label`](#u8_label), [`fpk_label`](src.file_picker.c.md#fpk_label)

---

<a id="u8_is_bidi"></a>

### `u8_is_bidi`

`function` `inline` `static` | [include/utf8_step.h:60](../../include/utf8_step.h#L60)

```c
static inline int u8_is_bidi(uint32_t c)
```

Marks that reorder the text around them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `uint32_t` |  |  |

**Returns:** `int`

*Called by:* [`u8_is_hidden`](#u8_is_hidden)

---

<a id="u8_is_hidden"></a>

### `u8_is_hidden`

`function` `inline` `static` | [include/utf8_step.h:67](../../include/utf8_step.h#L67)

```c
static inline int u8_is_hidden(uint32_t c)
```

Characters a reader cannot see or that change what is read: controls, bidi marks, zero-width and other default-ignorable format characters, line and paragraph separators, tags.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`u8_is_bidi`](#u8_is_bidi)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_install.c.md#llvmfuzzertestoneinput), [`u8_label`](#u8_label), [`fpk_label`](src.file_picker.c.md#fpk_label)

---

<a id="u8_label"></a>

### `u8_label`

`function` `inline` `static` | [include/utf8_step.h:77](../../include/utf8_step.h#L77)

```c
static inline size_t u8_label(const char *src, char *dst, size_t cap, int *cut)
```

src without hidden characters or broken bytes, whole characters only.

Returns its length; *cut (may be NULL) says that some of it did not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `cut` | `int *` |  |  |

**Returns:** `size_t`

*Calls:* [`u8_decode`](#u8_decode), [`u8_is_hidden`](#u8_is_hidden)

*Called by:* [`xi_check`](src.ext_install.c.md#xi_check)

---

## Macros

<a id="u8_max"></a>

### `U8_MAX`

`macro` | [include/utf8_step.h:19](../../include/utf8_step.h#L19)

```c
#define U8_MAX
```

---
