# `include/css_counter.h`

> Source: [include/css_counter.h:1](../../include/css_counter.h#L1) | language `h` | coverage 39.1% | [API index](../index.md)

## Contents

- **Structs:** [`cnt_decl`](#cnt_decl)
- **Enums:** [`cnt_style`](#cnt_style)
- **Type Aliases:** [`name`](#name), [`cnt_state`](#cnt_state)
- **Functions:** [`cnt_hash`](#cnt_hash), [`written`](#written), [`cnt_parse_quotes`](#cnt_parse_quotes), [`cnt_parse_content`](#cnt_parse_content), [`cnt_is_marker`](#cnt_is_marker), [`cnt_format`](#cnt_format), [`cnt_state_new`](#cnt_state_new), [`cnt_state_free`](#cnt_state_free), [`cnt_reset`](#cnt_reset), [`cnt_increment`](#cnt_increment), [`cnt_set`](#cnt_set), [`cnt_leave`](#cnt_leave), [`cnt_quotes`](#cnt_quotes), [`cnt_resolve`](#cnt_resolve)
- **Macros:** [`CNT_MAX_DECL`](#cnt_max_decl), [`CNT_MAX_INSTANCES`](#cnt_max_instances), [`CNT_NAME_MAX`](#cnt_name_max), [`CNT_QUOTES_MAX`](#cnt_quotes_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class name
    <<type_alias>> name
    class cnt_decl
    <<struct>> cnt_decl
    class cnt_style
    <<enum>> cnt_style
    class cnt_state
    <<type_alias>> cnt_state
```

## Structs

<a id="cnt_decl"></a>

### `cnt_decl`

`struct` | [include/css_counter.h:22](../../include/css_counter.h#L22)

```c
typedef struct cnt_decl
```

---

## Enums

<a id="cnt_style"></a>

### `cnt_style`

`enum` | [include/css_counter.h:27](../../include/css_counter.h#L27)

```c
typedef enum cnt_style
```

---

## Type Aliases

<a id="name"></a>

### `name`

`type_alias` | [include/css_counter.h:21](../../include/css_counter.h#L21)

```c
typedef struct cnt_decl { unsigned name;
```

bytes of a normalized `quotes` value, NUL included

---

<a id="cnt_state"></a>

### `cnt_state`

`type_alias` | [include/css_counter.h:55](../../include/css_counter.h#L55)

```c
typedef struct cnt_state cnt_state;
```

---

## Functions

<a id="cnt_hash"></a>

### `cnt_hash`

`function` | [include/css_counter.h:35](../../include/css_counter.h#L35)

```c
unsigned cnt_hash(const char *name, size_t len);
```

FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are case-sensitive).

Never 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `unsigned`

---

<a id="written"></a>

### `written`

`function` | [include/css_counter.h:38](../../include/css_counter.h#L38)

```c
* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for increment. */ int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DEC
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `none` | `` 0 for ` ` `` |  |  |

**Returns:** `*`

---

<a id="cnt_parse_quotes"></a>

### `cnt_parse_quotes`

`function` | [include/css_counter.h:44](../../include/css_counter.h#L44)

```c
int cnt_parse_quotes(const char *val, char *out, size_t cap);
```

Normalizes a `quotes` value into [`out`](src.web_request.c.md#out): "n" (none), "a" (auto) or 'l' followed by the strings, each closed by a separator.

Returns 0, or -1 when invalid or longer than `cap`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_parse_content"></a>

### `cnt_parse_content`

`function` | [include/css_counter.h:49](../../include/css_counter.h#L49)

```c
int cnt_parse_content(const char *val, char *out, size_t cap);
```

Parses a `content` value that uses counter()/counters() or a quote keyword.

Writes a marker into [`out`](src.web_request.c.md#out) and returns 1; returns 0 when the value has neither (not this module's), -1 when it is malformed or does not fit in `cap`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_is_marker"></a>

### `cnt_is_marker`

`function` | [include/css_counter.h:50](../../include/css_counter.h#L50)

```c
int cnt_is_marker(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

---

<a id="cnt_format"></a>

### `cnt_format`

`function` | [include/css_counter.h:54](../../include/css_counter.h#L54)

```c
size_t cnt_format(int style, long value, char *out, size_t cap);
```

Formats [`value`](include.cookie.h.md#value) in `style` (unknown or unrepresentable falls back to decimal).

Returns the length written; always NUL-terminated when cap > 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `int` |  |  |
| `value` | `long` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_state_new"></a>

### `cnt_state_new`

`function` | [include/css_counter.h:57](../../include/css_counter.h#L57)

```c
cnt_state *cnt_state_new(void);
```

**Returns:** `cnt_state *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_state_free"></a>

### `cnt_state_free`

`function` | [include/css_counter.h:58](../../include/css_counter.h#L58)

```c
void cnt_state_free(cnt_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_reset"></a>

### `cnt_reset`

`function` | [include/css_counter.h:63](../../include/css_counter.h#L63)

```c
void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);
```

An element at tree depth [`depth`](src.tab_child_ev.c.md#depth) runs these in order: reset, increment, then set (CSS Lists 3 section 4.3). counter-set overwrites the innermost visible instance and, when there is none, creates one at [`depth`](src.tab_child_ev.c.md#depth) (starting at 0, then set).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |
| `d` | `cnt_decl *` |  |  |
| `n` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_increment"></a>

### `cnt_increment`

`function` | [include/css_counter.h:64](../../include/css_counter.h#L64)

```c
void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |
| `d` | `cnt_decl *` |  |  |
| `n` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_set"></a>

### `cnt_set`

`function` | [include/css_counter.h:65](../../include/css_counter.h#L65)

```c
void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |
| `d` | `cnt_decl *` |  |  |
| `n` | `int` |  |  |

---

<a id="cnt_leave"></a>

### `cnt_leave`

`function` | [include/css_counter.h:68](../../include/css_counter.h#L68)

```c
void cnt_leave(cnt_state *s, int depth);
```

The children of an element have all been walked: drop what they created (instances created at depth >= [`depth`](src.tab_child_ev.c.md#depth), i.e. the children's depth).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_quotes"></a>

### `cnt_quotes`

`function` | [include/css_counter.h:75](../../include/css_counter.h#L75)

```c
void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);
```

The quotation marks the next cnt_resolve writes: a normalized `quotes` value (NULL or "" is auto) and, for auto, the language they follow (NULL when unknown).

Both are copied.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `quotes` | `char *` |  |  |
| `lang` | `char *` |  |  |
| `lang_len` | `size_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

<a id="cnt_resolve"></a>

### `cnt_resolve`

`function` | [include/css_counter.h:79](../../include/css_counter.h#L79)

```c
size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);
```

Expands a marker against the live state, moving its quote depth.

A string that is not a marker is copied verbatim. Returns the length written, NUL-terminated, never beyond `cap`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `marker` | `char *` |  |  |
| `attr` | `cnt_attr_fn` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="cnt_max_decl"></a>

### `CNT_MAX_DECL`

`macro` | [include/css_counter.h:17](../../include/css_counter.h#L17)

```c
#define CNT_MAX_DECL
```

---

<a id="cnt_max_instances"></a>

### `CNT_MAX_INSTANCES`

`macro` | [include/css_counter.h:18](../../include/css_counter.h#L18)

```c
#define CNT_MAX_INSTANCES
```

---

<a id="cnt_name_max"></a>

### `CNT_NAME_MAX`

`macro` | [include/css_counter.h:19](../../include/css_counter.h#L19)

```c
#define CNT_NAME_MAX
```

---

<a id="cnt_quotes_max"></a>

### `CNT_QUOTES_MAX`

`macro` | [include/css_counter.h:20](../../include/css_counter.h#L20)

```c
#define CNT_QUOTES_MAX
```

---
