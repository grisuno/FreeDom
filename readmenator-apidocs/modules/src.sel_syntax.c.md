# `src/sel_syntax.c`

> Source: [src/sel_syntax.c:1](../../src/sel_syntax.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

sel_syntax (sx_) -- is a selectors string well formed?

(spec/sel_syntax.md)

## Contents

- **Structs:** [`sx_in`](#sx_in)
- **Functions:** [`sx_valid`](#sx_valid)
- **Macros:** [`FAIL`](#fail)

## Structs

<a id="sx_in"></a>

### `sx_in`

`struct` `const` | [src/sel_syntax.c:11](../../src/sel_syntax.c#L11)

```c
typedef struct { const unsigned char *s; size_t n; int depth; } sx_in;
```

---

## Functions

<a id="sx_valid"></a>

### `sx_valid`

`function` | [src/sel_syntax.c:237](../../src/sel_syntax.c#L237)

```c
int sx_valid(const char *s, size_t n)
```

1 when s[0,n) is a syntactically valid selector list, 0 when not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sx_valid`](#sx_valid) (include/sel_syntax.h:14).

---

## Macros

<a id="fail"></a>

### `FAIL`

`macro` | [src/sel_syntax.c:9](../../src/sel_syntax.c#L9)

```c
#define FAIL
```

---
