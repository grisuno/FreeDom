# `include/js_adopt.h`

> Source: [include/js_adopt.h:1](../../include/js_adopt.h#L1) | language `h` | coverage 40.0% | [API index](../index.md)

## Contents

- **Functions:** [`jad_install`](#jad_install), [`text`](#text), [`change`](#change)
- **Macros:** [`JAD_MAX_BYTES`](#jad_max_bytes)

## Functions

<a id="jad_install"></a>

### `jad_install`

`function` | [include/js_adopt.h:19](../../include/js_adopt.h#L19)

```c
int jad_install(js_context *ctx);
```

Installs CSSStyleSheet's constructor and the adoptedStyleSheets accessors.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="text"></a>

### `text`

`function` | [include/js_adopt.h:22](../../include/js_adopt.h#L22)

```c
* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminated` | `NUL-` |  |  |
| `len` | `possibly empty: *out may be NULL with * 0` |  |  |

**Returns:** `* composed`

---

<a id="change"></a>

### `change`

`function` | [include/js_adopt.h:23](../../include/js_adopt.h#L23)

```c
* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx, char **out, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `allocated` | `nothing` |  |  |

**Returns:** `*`

---

## Macros

<a id="jad_max_bytes"></a>

### `JAD_MAX_BYTES`

`macro` | [include/js_adopt.h:16](../../include/js_adopt.h#L16)

```c
#define JAD_MAX_BYTES
```

Upper bound of adopted CSS per page; past it the adopted text is dropped whole (fail closed).

---
