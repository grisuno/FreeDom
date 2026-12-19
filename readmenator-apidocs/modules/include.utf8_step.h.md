# `include/utf8_step.h`

> Source: [include/utf8_step.h:1](../../include/utf8_step.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`u8_prev`](#u8_prev), [`u8_next`](#u8_next)
- **Macros:** [`U8_MAX`](#u8_max)

## Functions

<a id="u8_prev"></a>

### `u8_prev`

`function` `inline` `static` | [include/utf8_step.h:21](../../include/utf8_step.h#L21)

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

*Called by:* [`browser_url_bar_backspace`](src.browser.c.md#browser_url_bar_backspace), [`tf_backspace`](src.textfield.c.md#tf_backspace), [`tf_move`](src.textfield.c.md#tf_move)

---

<a id="u8_next"></a>

### `u8_next`

`function` `inline` `static` | [include/utf8_step.h:29](../../include/utf8_step.h#L29)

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

*Called by:* [`settings_press`](gui.bui_settings.c.md#settings_press), [`browser_url_bar_delete`](src.browser.c.md#browser_url_bar_delete), [`stp_wrap`](src.settings_page.c.md#stp_wrap), [`tf_delete`](src.textfield.c.md#tf_delete), [`tf_move`](src.textfield.c.md#tf_move)

---

## Macros

<a id="u8_max"></a>

### `U8_MAX`

`macro` | [include/utf8_step.h:16](../../include/utf8_step.h#L16)

```c
#define U8_MAX
```

---
