# `include/text_select.h`

> Source: [include/text_select.h:1](../../include/text_select.h#L1) | language `h` | coverage 44.4% | [API index](../index.md)

## Contents

- **Structs:** [`txs_block`](#txs_block), [`txs_pos`](#txs_pos), [`txs_sel`](#txs_sel), [`txs_piece`](#txs_piece)
- **Type Aliases:** [`off`](#off), [`focus`](#focus), [`h`](#h)
- **Functions:** [`txs_cmp`](#txs_cmp), [`txs_order`](#txs_order), [`txs_nearest`](#txs_nearest), [`txs_word`](#txs_word), [`txs_para`](#txs_para), [`txs_all`](#txs_all), [`txs_text`](#txs_text), [`txs_rebase`](#txs_rebase)
- **Macros:** [`TXS_NONE`](#txs_none), [`TXS_REBASE_MAX`](#txs_rebase_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class txs_block
    <<struct>> txs_block
    class off
    <<type_alias>> off
    class txs_pos
    <<struct>> txs_pos
    class focus
    <<type_alias>> focus
    class txs_sel
    <<struct>> txs_sel
    class h
    <<type_alias>> h
    class txs_piece
    <<struct>> txs_piece
```

## Structs

<a id="txs_block"></a>

### `txs_block`

`struct` | [include/text_select.h:18](../../include/text_select.h#L18)

```c
typedef struct txs_block
```

One text run of the document, in document order.

---

<a id="txs_pos"></a>

### `txs_pos`

`struct` | [include/text_select.h:27](../../include/text_select.h#L27)

```c
typedef struct txs_pos { size_t block, off; } txs_pos;
```

---

<a id="txs_sel"></a>

### `txs_sel`

`struct` | [include/text_select.h:28](../../include/text_select.h#L28)

```c
typedef struct txs_sel { txs_pos anchor, focus; } txs_sel;
```

---

<a id="txs_piece"></a>

### `txs_piece`

`struct` | [include/text_select.h:32](../../include/text_select.h#L32)

```c
typedef struct txs_piece
```

One painted fragment: its rectangle, the horizontal extent of the line that holds it and the bytes of the document it draws.

---

## Type Aliases

<a id="off"></a>

### `off`

`type_alias` | [include/text_select.h:26](../../include/text_select.h#L26)

```c
typedef struct txs_pos { size_t block, off;
```

---

<a id="focus"></a>

### `focus`

`type_alias` | [include/text_select.h:28](../../include/text_select.h#L28)

```c
typedef struct txs_sel { txs_pos anchor, focus;
```

---

<a id="h"></a>

### `h`

`type_alias` | [include/text_select.h:32](../../include/text_select.h#L32)

```c
typedef struct txs_piece { double x, y, w, h;
```

One painted fragment: its rectangle, the horizontal extent of the line that holds it and the bytes of the document it draws.

---

## Functions

<a id="txs_cmp"></a>

### `txs_cmp`

`function` | [include/text_select.h:39](../../include/text_select.h#L39)

```c
int txs_cmp(txs_pos a, txs_pos b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `txs_pos` |  |  |
| `b` | `txs_pos` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput), [`textsel_motion`](gui.bui_textsel.c.md#textsel_motion), [`textsel_paint_frag`](gui.bui_textsel.c.md#textsel_paint_frag)

---

<a id="txs_order"></a>

### `txs_order`

`function` | [include/text_select.h:42](../../include/text_select.h#L42)

```c
int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput), [`textsel_paint_frag`](gui.bui_textsel.c.md#textsel_paint_frag)

---

<a id="txs_nearest"></a>

### `txs_nearest`

`function` | [include/text_select.h:45](../../include/text_select.h#L45)

```c
size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput)

---

<a id="txs_word"></a>

### `txs_word`

`function` | [include/text_select.h:48](../../include/text_select.h#L48)

```c
int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput), [`textsel_press`](gui.bui_textsel.c.md#textsel_press)

---

<a id="txs_para"></a>

### `txs_para`

`function` | [include/text_select.h:49](../../include/text_select.h#L49)

```c
int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput), [`textsel_press`](gui.bui_textsel.c.md#textsel_press)

---

<a id="txs_all"></a>

### `txs_all`

`function` | [include/text_select.h:50](../../include/text_select.h#L50)

```c
int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `txs_block *` |  |  |
| `n` | `size_t` |  |  |
| `s` | `txs_pos *` |  |  |
| `e` | `txs_pos *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput), [`textsel_all`](gui.bui_textsel.c.md#textsel_all)

---

<a id="txs_text"></a>

### `txs_text`

`function` | [include/text_select.h:53](../../include/text_select.h#L53)

```c
size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput)

---

<a id="txs_rebase"></a>

### `txs_rebase`

`function` | [include/text_select.h:57](../../include/text_select.h#L57)

```c
int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_select.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="txs_none"></a>

### `TXS_NONE`

`macro` | [include/text_select.h:14](../../include/text_select.h#L14)

```c
#define TXS_NONE
```

---

<a id="txs_rebase_max"></a>

### `TXS_REBASE_MAX`

`macro` | [include/text_select.h:15](../../include/text_select.h#L15)

```c
#define TXS_REBASE_MAX
```

---
