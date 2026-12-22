# `include/line_break.h`

> Source: [include/line_break.h:1](../../include/line_break.h#L1) | language `h` | coverage 85.7% | [API index](../index.md)

line_break.h - soft wrap opportunities inside a word (UAX 14, as Firefox takes them).

## Contents

- **Structs:** [`lbk_iter`](#lbk_iter)
- **Functions:** [`lbk_init`](#lbk_init), [`lbk_next`](#lbk_next), [`lbk_between`](#lbk_between), [`lbk_last`](#lbk_last), [`lbk_soft_hyphen`](#lbk_soft_hyphen)

## Structs

<a id="lbk_iter"></a>

### `lbk_iter`

`struct` | [include/line_break.h:15](../../include/line_break.h#L15)

```c
typedef struct lbk_iter
```

---

## Functions

<a id="lbk_init"></a>

### `lbk_init`

`function` | [include/line_break.h:25](../../include/line_break.h#L25)

```c
void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);
```

Starts at s[0, n), which holds no space.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `lbk_iter *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

---

<a id="lbk_next"></a>

### `lbk_next`

`function` | [include/line_break.h:29](../../include/line_break.h#L29)

```c
size_t lbk_next(lbk_iter *it);
```

Byte offset of the next opportunity: strictly growing, on a code point boundary, n at the end of the text and ever after.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `lbk_iter *` |  |  |

**Returns:** `size_t`

---

<a id="lbk_between"></a>

### `lbk_between`

`function` | [include/line_break.h:33](../../include/line_break.h#L33)

```c
int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);
```

1 when a line may break between the end of a and the start of b, two pieces of one word that different inline elements hold.

An empty piece never breaks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `na` | `size_t` |  |  |
| `b` | `char *` |  |  |
| `nb` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

**Returns:** `int`

---

<a id="lbk_last"></a>

### `lbk_last`

`function` | [include/line_break.h:36](../../include/line_break.h#L36)

```c
size_t lbk_last(const char *s, size_t n, int keep_all);
```

Offset of the last opportunity inside s[0, n), 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `keep_all` | `int` |  |  |

**Returns:** `size_t`

---

<a id="lbk_soft_hyphen"></a>

### `lbk_soft_hyphen`

`function` | [include/line_break.h:39](../../include/line_break.h#L39)

```c
int lbk_soft_hyphen(const char *s, size_t cut);
```

1 when s[0, cut) ends with a soft hyphen, which shows a hyphen when the line breaks there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `cut` | `size_t` |  |  |

**Returns:** `int`

---
