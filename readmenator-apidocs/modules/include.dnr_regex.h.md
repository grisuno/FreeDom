# `include/dnr_regex.h`

> Source: [include/dnr_regex.h:1](../../include/dnr_regex.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Enums:** [`drx_status`](#drx_status)
- **Type Aliases:** [`drx`](#drx)
- **Functions:** [`drx_search`](#drx_search), [`drx_search_slow`](#drx_search_slow), [`drx_free`](#drx_free)
- **Macros:** [`DRX_MAX_PATTERN`](#drx_max_pattern), [`DRX_MAX_PROG`](#drx_max_prog), [`DRX_MAX_DEPTH`](#drx_max_depth), [`DRX_MAX_REPEAT`](#drx_max_repeat)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class drx_status
    <<enum>> drx_status
    class drx
    <<type_alias>> drx
```

## Enums

<a id="drx_status"></a>

### `drx_status`

`enum` | [include/dnr_regex.h:21](../../include/dnr_regex.h#L21)

```c
typedef enum drx_status
```

---

## Type Aliases

<a id="drx"></a>

### `drx`

`type_alias` | [include/dnr_regex.h:26](../../include/dnr_regex.h#L26)

```c
typedef struct drx drx;
```

---

## Functions

<a id="drx_search"></a>

### `drx_search`

`function` | [include/dnr_regex.h:33](../../include/dnr_regex.h#L33)

```c
int drx_search(const drx *r, const char *text, size_t len);
```

1 when some substring of text[0..len) matches, else 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="drx_search_slow"></a>

### `drx_search_slow`

`function` | [include/dnr_regex.h:37](../../include/dnr_regex.h#L37)

```c
int drx_search_slow(const drx *r, const char *text, size_t len);
```

Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out.

Exponential: never call it on hostile input outside a fuzzer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="drx_free"></a>

### `drx_free`

`function` | [include/dnr_regex.h:39](../../include/dnr_regex.h#L39)

```c
void drx_free(drx *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |

*Called by:* [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`dnr_free`](src.dnr.c.md#dnr_free)

---

## Macros

<a id="drx_max_pattern"></a>

### `DRX_MAX_PATTERN`

`macro` | [include/dnr_regex.h:16](../../include/dnr_regex.h#L16)

```c
#define DRX_MAX_PATTERN
```

---

<a id="drx_max_prog"></a>

### `DRX_MAX_PROG`

`macro` | [include/dnr_regex.h:17](../../include/dnr_regex.h#L17)

```c
#define DRX_MAX_PROG
```

bytes of a pattern (= DNR_MAX_FILTER)

---

<a id="drx_max_depth"></a>

### `DRX_MAX_DEPTH`

`macro` | [include/dnr_regex.h:18](../../include/dnr_regex.h#L18)

```c
#define DRX_MAX_DEPTH
```

instructions after counted repetitions are expanded

---

<a id="drx_max_repeat"></a>

### `DRX_MAX_REPEAT`

`macro` | [include/dnr_regex.h:19](../../include/dnr_regex.h#L19)

```c
#define DRX_MAX_REPEAT
```

nested groups

---
