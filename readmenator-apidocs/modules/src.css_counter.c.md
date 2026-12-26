# `src/css_counter.c`

> Source: [src/css_counter.c:1](../../src/css_counter.c#L1) | language `c` | coverage 36.4% | [API index](../index.md)

## Contents

- **Structs:** [`sink`](#sink), [`cnt_inst`](#cnt_inst), [`cnt_state`](#cnt_state)
- **Functions:** [`cnt_hash`](#cnt_hash), [`cnt_parse_decls`](#cnt_parse_decls), [`cnt_format`](#cnt_format), [`cnt_is_marker`](#cnt_is_marker), [`cnt_parse_content`](#cnt_parse_content), [`cnt_state_new`](#cnt_state_new), [`cnt_state_free`](#cnt_state_free), [`cnt_reset`](#cnt_reset), [`cnt_increment`](#cnt_increment), [`cnt_set`](#cnt_set), [`cnt_leave`](#cnt_leave), [`cnt_parse_quotes`](#cnt_parse_quotes), [`cnt_quotes`](#cnt_quotes), [`cnt_resolve`](#cnt_resolve)
- **Macros:** [`CNT_SEQ_MARK`](#cnt_seq_mark), [`CNT_ITEM_END`](#cnt_item_end), [`CNT_FIELD_SEP`](#cnt_field_sep), [`CNT_VALUE_LIMIT`](#cnt_value_limit), [`CNT_STR_MAX`](#cnt_str_max), [`QS`](#qs), [`Q_D`](#q_d), [`Q_S`](#q_s), [`Q_G`](#q_g), [`Q_A`](#q_a), [`Q_LD`](#q_ld), [`Q_LS`](#q_ls), [`Q_L9`](#q_l9), [`Q_9D`](#q_9d), [`Q_9S`](#q_9s)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sink
    <<struct>> sink
    class cnt_inst
    <<struct>> cnt_inst
    class cnt_state
    <<struct>> cnt_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_counter_c__cnt_parse_decls(["cnt_parse_decls"])
    n_src_css_counter_c__cnt_hash(["cnt_hash"])
    n_src_css_counter_c__cnt_resolve(["cnt_resolve"])
    n_src_css_counter_c__cnt_format(["cnt_format"])
    n_src_css_counter_c__cnt_is_marker(["cnt_is_marker"])
    n_src_csp_internal_h__is_ws["csp_internal.is_ws"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_counter_c__cnt_parse_content(["cnt_parse_content"])
    n_src_css_counter_c__cnt_parse_quotes(["cnt_parse_quotes"])
    n_src_css_counter_c__cnt_quotes(["cnt_quotes"])
    n_src_shims_dom_more_js__attr["dom_more.attr"]
    n_src_css_counter_c__cnt_parse_decls --> n_src_css_counter_c__cnt_hash
    n_src_css_counter_c__cnt_resolve --> n_src_css_counter_c__cnt_format
    n_src_css_counter_c__cnt_resolve --> n_src_css_counter_c__cnt_hash
    n_src_css_counter_c__cnt_resolve --> n_src_css_counter_c__cnt_is_marker
    n_src_css_counter_c__cnt_parse_decls -.-> n_src_csp_internal_h__is_ws
    n_src_css_counter_c__cnt_parse_decls -.-> n_src_css_color_c__strncmp
    n_src_css_counter_c__cnt_parse_decls -.-> n_src_wamr_glue_c__memcpy
    n_src_css_counter_c__cnt_is_marker -.-> n_src_css_color_c__strncmp
    n_src_css_counter_c__cnt_parse_content -.-> n_src_csp_internal_h__is_ws
    n_src_css_counter_c__cnt_parse_content -.-> n_src_wamr_glue_c__memcpy
    n_src_css_counter_c__cnt_parse_quotes -.-> n_src_csp_internal_h__is_ws
    n_src_css_counter_c__cnt_quotes -.-> n_src_wamr_glue_c__memcpy
    n_src_css_counter_c__cnt_resolve -.-> n_src_shims_dom_more_js__attr
    n_src_css_counter_c__cnt_resolve -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="sink"></a>

### `sink`

`struct` | [src/css_counter.c:190](../../src/css_counter.c#L190)

```c
typedef struct { char *o; size_t n, cap; int bad; } sink;
```

---

<a id="cnt_inst"></a>

### `cnt_inst`

`struct` | [src/css_counter.c:375](../../src/css_counter.c#L375)

```c
typedef struct { unsigned name; int value; int depth; } cnt_inst;
```

---

<a id="cnt_state"></a>

### `cnt_state`

`struct` | [src/css_counter.c:377](../../src/css_counter.c#L377)

```c
struct cnt_state
```

---

## Functions

<a id="cnt_hash"></a>

### `cnt_hash`

`function` | [src/css_counter.c:18](../../src/css_counter.c#L18)

```c
unsigned cnt_hash(const char *name, size_t len)
```

FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are case-sensitive).

Never 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`cnt_hash`](#cnt_hash) (include/css_counter.h:35).

*Called by:* [`cnt_parse_decls`](#cnt_parse_decls), [`cnt_resolve`](#cnt_resolve)

---

<a id="cnt_parse_decls"></a>

### `cnt_parse_decls`

`function` | [src/css_counter.c:59](../../src/css_counter.c#L59)

```c
int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dflt` | `int` |  |  |
| `CNT_MAX_DECL` | `cnt_decl out[ ]` |  |  |

**Returns:** `int`

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws), [`strncmp`](src.css_color.c.md#strncmp), [`cnt_hash`](#cnt_hash), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_counter.c.md#llvmfuzzertestoneinput), [`expand_counter_decls`](src.css_expand.c.md#expand_counter_decls), [`apply_decl`](src.css_rebase.c.md#apply_decl)

---

<a id="cnt_format"></a>

### `cnt_format`

`function` | [src/css_counter.c:120](../../src/css_counter.c#L120)

```c
size_t cnt_format(int style, long value, char *out, size_t cap)
```

Formats `value` in `style` (unknown or unrepresentable falls back to decimal).

Returns the length written; always NUL-terminated when cap > 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `int` |  |  |
| `value` | `long` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`cnt_format`](#cnt_format) (include/css_counter.h:54).

*Called by:* [`cnt_resolve`](#cnt_resolve)

---

<a id="cnt_is_marker"></a>

### `cnt_is_marker`

`function` | [src/css_counter.c:272](../../src/css_counter.c#L272)

```c
int cnt_is_marker(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`cnt_resolve`](#cnt_resolve)

---

<a id="cnt_parse_content"></a>

### `cnt_parse_content`

`function` | [src/css_counter.c:299](../../src/css_counter.c#L299)

```c
int cnt_parse_content(const char *val, char *out, size_t cap)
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

> **Inherited:** Documentation from [`cnt_parse_content`](#cnt_parse_content) (include/css_counter.h:49).

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cnt_state_new"></a>

### `cnt_state_new`

`function` | [src/css_counter.c:384](../../src/css_counter.c#L384)

```c
cnt_state *cnt_state_new(void)
```

**Returns:** `cnt_state *`

---

<a id="cnt_state_free"></a>

### `cnt_state_free`

`function` | [src/css_counter.c:385](../../src/css_counter.c#L385)

```c
void cnt_state_free(cnt_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |

---

<a id="cnt_reset"></a>

### `cnt_reset`

`function` | [src/css_counter.c:397](../../src/css_counter.c#L397)

```c
void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)
```

An element at tree depth [`depth`](src.tab_child_ev.c.md#depth) runs these in order: reset, increment, then set (CSS Lists 3 section 4.3). counter-set overwrites the innermost visible instance and, when there is none, creates one at [`depth`](src.tab_child_ev.c.md#depth) (starting at 0, then set).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |
| `d` | `cnt_decl *` |  |  |
| `n` | `int` |  |  |

> **Inherited:** Documentation from [`cnt_reset`](#cnt_reset) (include/css_counter.h:63).

---

<a id="cnt_increment"></a>

### `cnt_increment`

`function` | [src/css_counter.c:410](../../src/css_counter.c#L410)

```c
void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |
| `d` | `cnt_decl *` |  |  |
| `n` | `int` |  |  |

---

<a id="cnt_set"></a>

### `cnt_set`

`function` | [src/css_counter.c:425](../../src/css_counter.c#L425)

```c
void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)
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

`function` | [src/css_counter.c:439](../../src/css_counter.c#L439)

```c
void cnt_leave(cnt_state *s, int depth)
```

The children of an element have all been walked: drop what they created (instances created at depth >= [`depth`](src.tab_child_ev.c.md#depth), i.e. the children's depth).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cnt_state *` |  |  |
| `depth` | `int` |  |  |

> **Inherited:** Documentation from [`cnt_leave`](#cnt_leave) (include/css_counter.h:68).

---

<a id="cnt_parse_quotes"></a>

### `cnt_parse_quotes`

`function` | [src/css_counter.c:444](../../src/css_counter.c#L444)

```c
int cnt_parse_quotes(const char *val, char *out, size_t cap)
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

> **Inherited:** Documentation from [`cnt_parse_quotes`](#cnt_parse_quotes) (include/css_counter.h:44).

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws)

---

<a id="cnt_quotes"></a>

### `cnt_quotes`

`function` | [src/css_counter.c:505](../../src/css_counter.c#L505)

```c
void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)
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

> **Inherited:** Documentation from [`cnt_quotes`](#cnt_quotes) (include/css_counter.h:75).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cnt_resolve"></a>

### `cnt_resolve`

`function` | [src/css_counter.c:527](../../src/css_counter.c#L527)

```c
size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap)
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

> **Inherited:** Documentation from [`cnt_resolve`](#cnt_resolve) (include/css_counter.h:79).

*Calls:* [`cnt_format`](#cnt_format), [`cnt_hash`](#cnt_hash), [`cnt_is_marker`](#cnt_is_marker), [`attr`](src.shims.dom_more.js.md#attr), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="cnt_seq_mark"></a>

### `CNT_SEQ_MARK`

`macro` | [src/css_counter.c:12](../../src/css_counter.c#L12)

```c
#define CNT_SEQ_MARK
```

---

<a id="cnt_item_end"></a>

### `CNT_ITEM_END`

`macro` | [src/css_counter.c:13](../../src/css_counter.c#L13)

```c
#define CNT_ITEM_END
```

---

<a id="cnt_field_sep"></a>

### `CNT_FIELD_SEP`

`macro` | [src/css_counter.c:14](../../src/css_counter.c#L14)

```c
#define CNT_FIELD_SEP
```

---

<a id="cnt_value_limit"></a>

### `CNT_VALUE_LIMIT`

`macro` | [src/css_counter.c:15](../../src/css_counter.c#L15)

```c
#define CNT_VALUE_LIMIT
```

---

<a id="cnt_str_max"></a>

### `CNT_STR_MAX`

`macro` | [src/css_counter.c:16](../../src/css_counter.c#L16)

```c
#define CNT_STR_MAX
```

---

<a id="qs"></a>

### `QS`

`macro` | [src/css_counter.c:469](../../src/css_counter.c#L469)

```c
#define QS
```

---

<a id="q_d"></a>

### `Q_D`

`macro` | [src/css_counter.c:470](../../src/css_counter.c#L470)

```c
#define Q_D
```

---

<a id="q_s"></a>

### `Q_S`

`macro` | [src/css_counter.c:471](../../src/css_counter.c#L471)

```c
#define Q_S
```

double, high 6-9

---

<a id="q_g"></a>

### `Q_G`

`macro` | [src/css_counter.c:472](../../src/css_counter.c#L472)

```c
#define Q_G
```

---

<a id="q_a"></a>

### `Q_A`

`macro` | [src/css_counter.c:473](../../src/css_counter.c#L473)

```c
#define Q_A
```

guillemets

---

<a id="q_ld"></a>

### `Q_LD`

`macro` | [src/css_counter.c:474](../../src/css_counter.c#L474)

```c
#define Q_LD
```

---

<a id="q_ls"></a>

### `Q_LS`

`macro` | [src/css_counter.c:475](../../src/css_counter.c#L475)

```c
#define Q_LS
```

low 9, high 6

---

<a id="q_l9"></a>

### `Q_L9`

`macro` | [src/css_counter.c:476](../../src/css_counter.c#L476)

```c
#define Q_L9
```

---

<a id="q_9d"></a>

### `Q_9D`

`macro` | [src/css_counter.c:477](../../src/css_counter.c#L477)

```c
#define Q_9D
```

low 9, high 9

---

<a id="q_9s"></a>

### `Q_9S`

`macro` | [src/css_counter.c:478](../../src/css_counter.c#L478)

```c
#define Q_9S
```

---
