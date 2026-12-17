# `src/css_nest.c`

> Source: [src/css_nest.c:1](../../src/css_nest.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`cn_out`](#cn_out), [`cn_item`](#cn_item), [`cn_sels`](#cn_sels)
- **Functions:** [`put`](#put), [`cn_flatten`](#cn_flatten), [`cn_has_nesting`](#cn_has_nesting)
- **Macros:** [`CN_STACK_MAX`](#cn_stack_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cn_out
    <<struct>> cn_out
    class cn_item
    <<struct>> cn_item
    class cn_item_next
    <<type_alias>> cn_item_next
    class cn_sels
    <<struct>> cn_sels
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_nest_c__cn_flatten(["cn_flatten"])
    n_src_css_nest_c__put_357(["put"])
    n_src_css_nest_c__cn_flatten --> n_src_css_nest_c__put_357
```

## Structs

<a id="cn_out"></a>

### `cn_out`

`struct` | [src/css_nest.c:13](../../src/css_nest.c#L13)

```c
typedef struct cn_out
```

---

<a id="cn_item"></a>

### `cn_item`

`struct` | [src/css_nest.c:107](../../src/css_nest.c#L107)

```c
typedef struct cn_item { size_t a, b, open, close, next; } cn_item;
```

One item of a block body: a declaration [a,b) (open == 0) or a nested block with prelude [a,b) and body [open+1, close). *next is where scanning resumes.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`next`](#cn_item-next) | type_alias | One item of a block body: a declaration [a,b) (open == 0) or a nested block with prelude [a,b) and body [open+1, close). *next is where scanning resumes. |

<a id="cn_item-next"></a>

#### `cn_item.next`

`type_alias` | [src/css_nest.c:107](../../src/css_nest.c#L107)

```c
typedef struct cn_item { size_t a, b, open, close, next;
```

One item of a block body: a declaration [a,b) (open == 0) or a nested block with prelude [a,b) and body [open+1, close). *next is where scanning resumes.

---

<a id="cn_sels"></a>

### `cn_sels`

`struct` | [src/css_nest.c:169](../../src/css_nest.c#L169)

```c
typedef struct cn_sels
```

---

## Functions

<a id="put"></a>

### `put`

`function` | [src/css_nest.c:357](../../src/css_nest.c#L357)

```c
put(o, s + it.open + 1, e - (it.open + 1)) != 0 || put(o, "}", 1) != 0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `open` | `s + it. + 1` |  |  |
| `open` | `e - (it. + 1)` |  |  |

*Called by:* [`cnt_format`](src.css_counter.c.md#cnt_format), [`cn_flatten`](#cn_flatten), [`XA_IMG_MAGIC`](src.ext_api.c.md#xa_img_magic), [`xa_inject_message`](src.ext_api.c.md#xa_inject_message), [`xa_net_state`](src.ext_api.c.md#xa_net_state), [`xa_scripts_manifest`](src.ext_api.c.md#xa_scripts_manifest), [`xa_storage_dump`](src.ext_api.c.md#xa_storage_dump), [`STP_OK`](src.settings_page.c.md#stp_ok), [`stp_render`](src.settings_page.c.md#stp_render)

---

<a id="cn_flatten"></a>

### `cn_flatten`

`function` | [src/css_nest.c:377](../../src/css_nest.c#L377)

```c
cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `cn_status`

*Calls:* [`put`](#put)

*Called by:* [`there`](fuzz.fuzz_css_nest.c.md#there), [`css_parse_logged`](src.css_rebase.c.md#css_parse_logged)

---

<a id="cn_has_nesting"></a>

### `cn_has_nesting`

`function` | [src/css_nest.c:419](../../src/css_nest.c#L419)

```c
int cn_has_nesting(const char *css, size_t len)
```

1 iff some style rule's block holds a nested block (a rule or a conditional at-rule).

Linear, allocation-free. 0 => the caller keeps the text as it is. NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cn_has_nesting`](#cn_has_nesting) (include/css_nest.h:27).

---

## Macros

<a id="cn_stack_max"></a>

### `CN_STACK_MAX`

`macro` | [src/css_nest.c:11](../../src/css_nest.c#L11)

```c
#define CN_STACK_MAX
```

---
