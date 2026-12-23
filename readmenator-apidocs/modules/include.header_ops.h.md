# `include/header_ops.h`

> Source: [include/header_ops.h:1](../../include/header_ops.h#L1) | language `h` | coverage 71.4% | [API index](../index.md)

## Contents

- **Structs:** [`ho_op`](#ho_op)
- **Functions:** [`ho_allowed`](#ho_allowed), [`ho_add`](#ho_add), [`ho_merge`](#ho_merge), [`ho_removes`](#ho_removes), [`ho_apply`](#ho_apply), [`ho_value`](#ho_value), [`ho_cors_admits`](#ho_cors_admits), [`ho_next`](#ho_next)
- **Macros:** [`HO_BLOCK_MAX`](#ho_block_max), [`HO_NAME_MAX`](#ho_name_max), [`HO_VALUE_MAX`](#ho_value_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ho_op
    <<struct>> ho_op
    class ho_op_op
    <<type_alias>> ho_op_op
```

## Structs

<a id="ho_op"></a>

### `ho_op`

`struct` `const` | [include/header_ops.h:52](../../include/header_ops.h#L52)

```c
typedef struct ho_op { char op; const char *name; size_t name_len; const char *value; size_t value_len; } ho_op;
```

Next operation of a block. *p starts at the block; returns 0 at its end.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`op`](#ho_op-op) | type_alias | Next operation of a block. *p starts at the block; returns 0 at its end. |

<a id="ho_op-op"></a>

#### `ho_op.op`

`type_alias` `const` | [include/header_ops.h:52](../../include/header_ops.h#L52)

```c
typedef struct ho_op { char op;
```

Next operation of a block. *p starts at the block; returns 0 at its end.

---

## Functions

<a id="ho_allowed"></a>

### `ho_allowed`

`function` | [include/header_ops.h:26](../../include/header_ops.h#L26)

```c
int ho_allowed(ho_side side, char op, const char *name, size_t name_len);
```

1 when an extension may apply op ('-', '=', '+') to header name on that side.

Never the headers that frame the message or route it; a request's Cookie can only be removed, a response's Set-Cookie not touched; append on a request only where Chrome allows it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `side` | `ho_side` |  |  |
| `op` | `char` |  |  |
| `name` | `char *` |  |  |
| `name_len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="ho_add"></a>

### `ho_add`

`function` | [include/header_ops.h:30](../../include/header_ops.h#L30)

```c
int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len, const char *value, size_t value_len);
```

Appends one operation to block (NUL-terminated, cap bytes). value is ignored for '-'.

0, or -1 when it is not allowed, malformed, or does not fit (the block is then unchanged).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `side` | `ho_side` |  |  |
| `op` | `char` |  |  |
| `name` | `char *` |  |  |
| `name_len` | `size_t` |  |  |
| `value` | `char *` |  |  |
| `value_len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="ho_merge"></a>

### `ho_merge`

`function` | [include/header_ops.h:35](../../include/header_ops.h#L35)

```c
void ho_merge(char *dst, size_t cap, const char *src, int same_ext);
```

Merges the operations of src into dst, the lower-priority ones: a header dst already removes is left alone, and one it sets or appends to only takes more appends, and only when same_ext.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `src` | `char *` |  |  |
| `same_ext` | `int` |  |  |

---

<a id="ho_removes"></a>

### `ho_removes`

`function` | [include/header_ops.h:38](../../include/header_ops.h#L38)

```c
int ho_removes(const char *block, const char *name);
```

1 when block removes header name (lowercase).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

---

<a id="ho_apply"></a>

### `ho_apply`

`function` | [include/header_ops.h:41](../../include/header_ops.h#L41)

```c
char *ho_apply(const char *lines, const char *block);
```

The header lines ("Name: value\n") after block, in a new string; NULL when out of memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `block` | `char *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput), [`wxs_response_headers`](src.webext_store.c.md#wxs_response_headers)

---

<a id="ho_value"></a>

### `ho_value`

`function` | [include/header_ops.h:45](../../include/header_ops.h#L45)

```c
long ho_value(const char *lines, const char *name, char *out, size_t cap);
```

The value of header name (any case) in lines, copied to out.

Its length, or -1 when absent or longer than cap allows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `long`

---

<a id="ho_cors_admits"></a>

### `ho_cors_admits`

`function` | [include/header_ops.h:49](../../include/header_ops.h#L49)

```c
int ho_cors_admits(const char *lines, const char *origin);
```

1 when the answer whose header lines these are lets origin read it without credentials (Fetch 4.10): exactly one Access-Control-Allow-Origin, "*" or that origin.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `origin` | `char *` |  |  |

**Returns:** `int`

---

<a id="ho_next"></a>

### `ho_next`

`function` | [include/header_ops.h:53](../../include/header_ops.h#L53)

```c
int ho_next(const char **p, ho_op *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char **` |  |  |
| `out` | `ho_op *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="ho_block_max"></a>

### `HO_BLOCK_MAX`

`macro` | [include/header_ops.h:17](../../include/header_ops.h#L17)

```c
#define HO_BLOCK_MAX
```

---

<a id="ho_name_max"></a>

### `HO_NAME_MAX`

`macro` | [include/header_ops.h:18](../../include/header_ops.h#L18)

```c
#define HO_NAME_MAX
```

bytes of a block, NUL included

---

<a id="ho_value_max"></a>

### `HO_VALUE_MAX`

`macro` | [include/header_ops.h:19](../../include/header_ops.h#L19)

```c
#define HO_VALUE_MAX
```

---
