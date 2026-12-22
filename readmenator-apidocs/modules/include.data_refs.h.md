# `include/data_refs.h`

> Source: [include/data_refs.h:1](../../include/data_refs.h#L1) | language `h` | coverage 46.7% | [API index](../index.md)

## Contents

- **Structs:** [`dr_entry`](#dr_entry), [`dr_table`](#dr_table)
- **Type Aliases:** [`key`](#key)
- **Functions:** [`dr_add`](#dr_add), [`dr_find`](#dr_find), [`dr_is_ref`](#dr_is_ref), [`dr_clear`](#dr_clear), [`dr_lift`](#dr_lift), [`dr_expand`](#dr_expand)
- **Macros:** [`DR_SCHEME`](#dr_scheme), [`DR_KEY_MAX`](#dr_key_max), [`DR_MIN_LEN`](#dr_min_len), [`DR_MAX_ENTRIES`](#dr_max_entries), [`DR_MAX_BYTES`](#dr_max_bytes)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class key
    <<type_alias>> key
    class dr_entry
    <<struct>> dr_entry
    class dr_table
    <<struct>> dr_table
```

## Structs

<a id="dr_entry"></a>

### `dr_entry`

`struct` | [include/data_refs.h:20](../../include/data_refs.h#L20)

```c
typedef struct dr_entry
```

---

<a id="dr_table"></a>

### `dr_table`

`struct` | [include/data_refs.h:26](../../include/data_refs.h#L26)

```c
typedef struct dr_table
```

---

## Type Aliases

<a id="key"></a>

### `key`

`type_alias` | [include/data_refs.h:19](../../include/data_refs.h#L19)

```c
typedef struct dr_entry { char key[DR_KEY_MAX];
```

all the content of one table

---

## Functions

<a id="dr_add"></a>

### `dr_add`

`function` `const` | [include/data_refs.h:33](../../include/data_refs.h#L33)

```c
const char *dr_add(dr_table *t, const char *url, size_t len);
```

Stores url[0, len) once.

Its reference (borrowed from t), or NULL when refused: not a data:image/ URL, an embedded NUL, the table full, OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="dr_find"></a>

### `dr_find`

`function` `const` | [include/data_refs.h:36](../../include/data_refs.h#L36)

```c
const char *dr_find(const dr_table *t, const char *ref);
```

The content behind a reference; NULL when ref is none, or not of this table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `ref` | `char *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_data_refs.c.md#llvmfuzzertestoneinput)

---

<a id="dr_is_ref"></a>

### `dr_is_ref`

`function` | [include/data_refs.h:37](../../include/data_refs.h#L37)

```c
int dr_is_ref(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

---

<a id="dr_clear"></a>

### `dr_clear`

`function` | [include/data_refs.h:38](../../include/data_refs.h#L38)

```c
void dr_clear(dr_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_data_refs.c.md#llvmfuzzertestoneinput)

---

<a id="dr_lift"></a>

### `dr_lift`

`function` | [include/data_refs.h:42](../../include/data_refs.h#L42)

```c
char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);
```

css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text (*outlen bytes), or NULL when there is nothing to replace (or OOM) and css stands as it is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_data_refs.c.md#llvmfuzzertestoneinput)

---

<a id="dr_expand"></a>

### `dr_expand`

`function` | [include/data_refs.h:45](../../include/data_refs.h#L45)

```c
int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);
```

text with every reference of t written out again.

Length, or -1 (out empty) when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `dr_table *` |  |  |
| `text` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_data_refs.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="dr_scheme"></a>

### `DR_SCHEME`

`macro` | [include/data_refs.h:14](../../include/data_refs.h#L14)

```c
#define DR_SCHEME
```

---

<a id="dr_key_max"></a>

### `DR_KEY_MAX`

`macro` | [include/data_refs.h:15](../../include/data_refs.h#L15)

```c
#define DR_KEY_MAX
```

---

<a id="dr_min_len"></a>

### `DR_MIN_LEN`

`macro` | [include/data_refs.h:16](../../include/data_refs.h#L16)

```c
#define DR_MIN_LEN
```

bytes of a reference, NUL included

---

<a id="dr_max_entries"></a>

### `DR_MAX_ENTRIES`

`macro` | [include/data_refs.h:17](../../include/data_refs.h#L17)

```c
#define DR_MAX_ENTRIES
```

shorter values fit the parser's own buffers

---

<a id="dr_max_bytes"></a>

### `DR_MAX_BYTES`

`macro` | [include/data_refs.h:18](../../include/data_refs.h#L18)

```c
#define DR_MAX_BYTES
```

---
