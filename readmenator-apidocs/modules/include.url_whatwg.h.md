# `include/url_whatwg.h`

> Source: [include/url_whatwg.h:1](../../include/url_whatwg.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`uw_span`](#uw_span), [`uw_url`](#uw_url)
- **Enums:** [`uw_status`](#uw_status), [`uw_part`](#uw_part)
- **Type Aliases:** [`part`](#part)
- **Functions:** [`setter`](#setter), [`uw_free`](#uw_free)
- **Macros:** [`UW_MAX_LEN`](#uw_max_len)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class uw_status
    <<enum>> uw_status
    class uw_part
    <<enum>> uw_part
    class uw_span
    <<struct>> uw_span
    class part
    <<type_alias>> part
    class uw_url
    <<struct>> uw_url
```

## Structs

<a id="uw_span"></a>

### `uw_span`

`struct` | [include/url_whatwg.h:23](../../include/url_whatwg.h#L23)

```c
typedef struct uw_span { char *s; size_t n; } uw_span;
```

---

<a id="uw_url"></a>

### `uw_url`

`struct` | [include/url_whatwg.h:26](../../include/url_whatwg.h#L26)

```c
typedef struct uw_url { uw_span part[UW_N]; } uw_url;
```

Serialized components; each string is NUL-terminated and owned by the struct.

---

## Enums

<a id="uw_status"></a>

### `uw_status`

`enum` | [include/url_whatwg.h:16](../../include/url_whatwg.h#L16)

```c
typedef enum uw_status { UW_OK = 0, UW_ERR_NULL_ARG, UW_ERR_INVALID, UW_ERR_NOMEM } uw_status;
```

---

<a id="uw_part"></a>

### `uw_part`

`enum` | [include/url_whatwg.h:18](../../include/url_whatwg.h#L18)

```c
typedef enum uw_part
```

---

## Type Aliases

<a id="part"></a>

### `part`

`type_alias` | [include/url_whatwg.h:26](../../include/url_whatwg.h#L26)

```c
typedef struct uw_url { uw_span part[UW_N];
```

Serialized components; each string is NUL-terminated and owned by the struct.

---

## Functions

<a id="setter"></a>

### `setter`

`function` | [include/url_whatwg.h:32](../../include/url_whatwg.h#L32)

```c
* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t value_len);
```

**Returns:** `* UW_ORIGIN has no`

---

<a id="uw_free"></a>

### `uw_free`

`function` | [include/url_whatwg.h:36](../../include/url_whatwg.h#L36)

```c
void uw_free(uw_url *u);
```

Idempotent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` | `uw_url *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url_whatwg.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="uw_max_len"></a>

### `UW_MAX_LEN`

`macro` | [include/url_whatwg.h:14](../../include/url_whatwg.h#L14)

```c
#define UW_MAX_LEN
```

---
