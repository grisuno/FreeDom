# `include/dnr_regex.h`

> Source: [include/dnr_regex.h:1](../../include/dnr_regex.h#L1) | language `h` | coverage 64.3% | [API index](../index.md)

## Contents

- **Enums:** [`drx_status`](#drx_status)
- **Type Aliases:** [`drx`](#drx)
- **Functions:** [`drx_groups`](#drx_groups), [`drx_match`](#drx_match), [`drx_search`](#drx_search), [`drx_search_slow`](#drx_search_slow), [`drx_free`](#drx_free)
- **Macros:** [`DRX_MAX_PATTERN`](#drx_max_pattern), [`DRX_MAX_PROG`](#drx_max_prog), [`DRX_MAX_DEPTH`](#drx_max_depth), [`DRX_MAX_REPEAT`](#drx_max_repeat), [`DRX_CAPS`](#drx_caps), [`DRX_NONE`](#drx_none)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class drx_status
    <<enum>> drx_status
    class drx
    <<type_alias>> drx
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_dnr_regex_h__DRX_NONE(["DRX_NONE"])
    n_include_csp_match_h__memory["csp_match.memory"]
    n_include_dnr_regex_h__DRX_NONE -.-> n_include_csp_match_h__memory
```

## Enums

<a id="drx_status"></a>

### `drx_status`

`enum` | [include/dnr_regex.h:23](../../include/dnr_regex.h#L23)

```c
typedef enum drx_status
```

---

## Type Aliases

<a id="drx"></a>

### `drx`

`type_alias` | [include/dnr_regex.h:28](../../include/dnr_regex.h#L28)

```c
typedef struct drx drx;
```

---

## Functions

<a id="drx_groups"></a>

### `drx_groups`

`function` | [include/dnr_regex.h:38](../../include/dnr_regex.h#L38)

```c
int drx_groups(const drx *r);
```

How many capturing groups the pattern has, at most 9.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |

**Returns:** `int`

---

<a id="drx_match"></a>

### `drx_match`

`function` | [include/dnr_regex.h:42](../../include/dnr_regex.h#L42)

```c
int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);
```

The leftmost match and its groups, preferring earlier alternatives as RE2 does.

1, 0, or -1 when its memory bound is exceeded. Visits each (instruction, position) once.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `DRX_CAPS` | `size_t cap[ ]` |  |  |

**Returns:** `int`

---

<a id="drx_search"></a>

### `drx_search`

`function` | [include/dnr_regex.h:45](../../include/dnr_regex.h#L45)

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

`function` | [include/dnr_regex.h:50](../../include/dnr_regex.h#L50)

```c
int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);
```

Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out. *at (may be NULL): where the leftmost match begins.

Exponential: never call it on hostile input outside a fuzzer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `at` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="drx_free"></a>

### `drx_free`

`function` | [include/dnr_regex.h:52](../../include/dnr_regex.h#L52)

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

<a id="drx_caps"></a>

### `DRX_CAPS`

`macro` | [include/dnr_regex.h:20](../../include/dnr_regex.h#L20)

```c
#define DRX_CAPS
```

n and m of {n,m}, as RE2

---

<a id="drx_none"></a>

### `DRX_NONE`

`macro` | [include/dnr_regex.h:21](../../include/dnr_regex.h#L21)

```c
#define DRX_NONE
```

offsets of a match: [2g, 2g+1) is group g, 0 the whole match

*Calls:* [`memory`](include.csp_match.h.md#memory)

---
