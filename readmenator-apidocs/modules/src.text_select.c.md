# `src/text_select.c`

> Source: [src/text_select.c:1](../../src/text_select.c#L1) | language `c` | coverage 70.0% | [API index](../index.md)

text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md.

## Contents

- **Structs:** [`sink`](#sink)
- **Functions:** [`txs_cmp`](#txs_cmp), [`txs_order`](#txs_order), [`txs_nearest`](#txs_nearest), [`txs_word`](#txs_word), [`txs_para`](#txs_para), [`txs_all`](#txs_all), [`txs_text`](#txs_text), [`txs_rebase`](#txs_rebase)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_text_select_c__txs_order(["txs_order"])
    n_src_text_select_c__txs_cmp(["txs_cmp"])
    n_src_text_select_c__txs_para(["txs_para"])
    n_src_text_select_c__txs_rebase(["txs_rebase"])
    n_include_js_location_h__reads["js_location.reads"]
    n_src_text_select_c__txs_order --> n_src_text_select_c__txs_cmp
    n_src_text_select_c__txs_para --> n_src_text_select_c__txs_cmp
    n_src_text_select_c__txs_rebase -.-> n_include_js_location_h__reads
```

## Structs

<a id="sink"></a>

### `sink`

`struct` `const` | [src/text_select.c:135](../../src/text_select.c#L135)

```c
typedef struct sink { char *out; size_t cap, n; const char *want; size_t wlen; int differs; } sink;
```

Where the text goes: into out, or against want (differs is then set at the first other byte).

---

## Functions

<a id="txs_cmp"></a>

### `txs_cmp`

`function` | [src/text_select.c:6](../../src/text_select.c#L6)

```c
int txs_cmp(txs_pos a, txs_pos b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `txs_pos` |  |  |
| `b` | `txs_pos` |  |  |

**Returns:** `int`

*Called by:* [`txs_order`](#txs_order), [`txs_para`](#txs_para)

---

<a id="txs_order"></a>

### `txs_order`

`function` | [src/text_select.c:11](../../src/text_select.c#L11)

```c
int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)
```

The ends in document order.

1 when something lies between them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `txs_sel *` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`txs_order`](#txs_order) (include/text_select.h:42).

*Calls:* [`txs_cmp`](#txs_cmp)

---

<a id="txs_nearest"></a>

### `txs_nearest`

`function` | [src/text_select.c:22](../../src/text_select.c#L22)

```c
size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)
```

The piece a press at (x, y) means, or TXS_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `txs_piece *` |  |  |
| `n` | `size_t` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`txs_nearest`](#txs_nearest) (include/text_select.h:45).

---

<a id="txs_word"></a>

### `txs_word`

`function` | [src/text_select.c:97](../../src/text_select.c#L97)

```c
int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)
```

The word / the paragraph around pos.

0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `pos` | `txs_pos` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`txs_word`](#txs_word) (include/text_select.h:48).

---

<a id="txs_para"></a>

### `txs_para`

`function` | [src/text_select.c:113](../../src/text_select.c#L113)

```c
int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `pos` | `txs_pos` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

*Calls:* [`txs_cmp`](#txs_cmp)

---

<a id="txs_all"></a>

### `txs_all`

`function` | [src/text_select.c:123](../../src/text_select.c#L123)

```c
int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

---

<a id="txs_text"></a>

### `txs_text`

`function` | [src/text_select.c:173](../../src/text_select.c#L173)

```c
size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)
```

The plain text of [s, e) into out (at most cap bytes, no NUL).

Returns the bytes it needs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `s` | `txs_pos` |  |  |
| `e` | `txs_pos` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`txs_text`](#txs_text) (include/text_select.h:53).

---

<a id="txs_rebase"></a>

### `txs_rebase`

`function` | [src/text_select.c:187](../../src/text_select.c#L187)

```c
int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e)
```

Moves [*s, *e) to where the same text (want, wlen) is in these blocks; node is the element the selection started in.

1, or 0 with the ends untouched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `want` | `char *` |  |  |
| `wlen` | `size_t` |  |  |
| `node` | `long` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`txs_rebase`](#txs_rebase) (include/text_select.h:57).

*Calls:* [`reads`](include.js_location.h.md#reads)

---
