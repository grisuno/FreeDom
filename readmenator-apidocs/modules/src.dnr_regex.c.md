# `src/dnr_regex.c`

> Source: [src/dnr_regex.c:1](../../src/dnr_regex.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

## Contents

- **Structs:** [`node`](#node), [`instr`](#instr), [`cls`](#cls), [`drx`](#drx), [`parser`](#parser), [`vm`](#vm), [`kont`](#kont), [`bt`](#bt)
- **Type Aliases:** [`greedy`](#greedy), [`arg`](#arg), [`bits`](#bits), [`count`](#count)
- **Functions:** [`drx_free`](#drx_free), [`drx_compile`](#drx_compile), [`drx_search`](#drx_search), [`drx_search_slow`](#drx_search_slow)
- **Macros:** [`REP_INF`](#rep_inf), [`DRX_LITS`](#drx_lits), [`DRX_STACK_PROG`](#drx_stack_prog)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class greedy
    <<type_alias>> greedy
    class node
    <<struct>> node
    class arg
    <<type_alias>> arg
    class instr
    <<struct>> instr
    class bits
    <<type_alias>> bits
    class cls
    <<struct>> cls
    class drx
    <<struct>> drx
    class parser
    <<struct>> parser
    class vm
    <<struct>> vm
    class count
    <<type_alias>> count
    class kont
    <<struct>> kont
    class bt
    <<struct>> bt
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_dnr_regex_c__drx_compile(["drx_compile"])
    n_src_dnr_regex_c__drx_free(["drx_free"])
    n_src_dnr_regex_c__DRX_LITS(["DRX_LITS"])
    n_gui_bui_boxes_c__children["bui_boxes.children"]
    n_src_css_internal_h__emit["css_internal.emit"]
    n_src_dnr_regex_c__drx_search_slow(["drx_search_slow"])
    n_include_box_tree_h__bt_node["box_tree.bt_node"]
    n_src_dnr_regex_c__drx_compile --> n_src_dnr_regex_c__drx_free
    n_src_dnr_regex_c__DRX_LITS -.-> n_gui_bui_boxes_c__children
    n_src_dnr_regex_c__drx_compile -.-> n_src_css_internal_h__emit
    n_src_dnr_regex_c__drx_search_slow -.-> n_include_box_tree_h__bt_node
```

## Structs

<a id="node"></a>

### `node`

`struct` | [src/dnr_regex.c:21](../../src/dnr_regex.c#L21)

```c
typedef struct node
```

---

<a id="instr"></a>

### `instr`

`struct` | [src/dnr_regex.c:27](../../src/dnr_regex.c#L27)

```c
typedef struct instr { uint8_t op, arg; int x, y; } instr;
```

---

<a id="cls"></a>

### `cls`

`struct` | [src/dnr_regex.c:29](../../src/dnr_regex.c#L29)

```c
typedef struct cls { uint8_t bits[32]; } cls;
```

---

<a id="drx"></a>

### `drx`

`struct` | [src/dnr_regex.c:31](../../src/dnr_regex.c#L31)

```c
struct drx
```

---

<a id="parser"></a>

### `parser`

`struct` | [src/dnr_regex.c:44](../../src/dnr_regex.c#L44)

```c
typedef struct parser
```

---

<a id="vm"></a>

### `vm`

`struct` | [src/dnr_regex.c:448](../../src/dnr_regex.c#L448)

```c
typedef struct vm
```

---

<a id="kont"></a>

### `kont`

`struct` `const` | [src/dnr_regex.c:536](../../src/dnr_regex.c#L536)

```c
typedef struct kont { int node, count; size_t start; const struct kont *next; } kont;
```

---

<a id="bt"></a>

### `bt`

`struct` `const` | [src/dnr_regex.c:537](../../src/dnr_regex.c#L537)

```c
typedef struct bt { const drx *r; const unsigned char *t; size_t len; long budget; } bt;
```

---

## Type Aliases

<a id="greedy"></a>

### `greedy`

`type_alias` | [src/dnr_regex.c:20](../../src/dnr_regex.c#L20)

```c
typedef struct node { uint8_t type, c, greedy;
```

define REP_INF 0xffffu define DRX_LITS 4

---

<a id="arg"></a>

### `arg`

`type_alias` | [src/dnr_regex.c:26](../../src/dnr_regex.c#L26)

```c
typedef struct instr { uint8_t op, arg;
```

---

<a id="bits"></a>

### `bits`

`type_alias` | [src/dnr_regex.c:28](../../src/dnr_regex.c#L28)

```c
typedef struct cls { uint8_t bits[32];
```

---

<a id="count"></a>

### `count`

`type_alias` | [src/dnr_regex.c:535](../../src/dnr_regex.c#L535)

```c
typedef struct kont { int node, count;
```

--- reference: backtracking over the tree ---

---

## Functions

<a id="drx_free"></a>

### `drx_free`

`function` | [src/dnr_regex.c:400](../../src/dnr_regex.c#L400)

```c
void drx_free(drx *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |

*Called by:* [`drx_compile`](#drx_compile)

---

<a id="drx_compile"></a>

### `drx_compile`

`function` | [src/dnr_regex.c:408](../../src/dnr_regex.c#L408)

```c
drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pat` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `case_sensitive` | `int` |  |  |
| `out` | `drx **` |  |  |

**Returns:** `drx_status`

*Calls:* [`emit`](src.css_internal.h.md#emit), [`drx_free`](#drx_free)

---

<a id="drx_search"></a>

### `drx_search`

`function` | [src/dnr_regex.c:495](../../src/dnr_regex.c#L495)

```c
int drx_search(const drx *r, const char *text, size_t len)
```

1 when some substring of text[0..len) matches, else 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drx_search`](#drx_search) (include/dnr_regex.h:33).

---

<a id="drx_search_slow"></a>

### `drx_search_slow`

`function` | [src/dnr_regex.c:584](../../src/dnr_regex.c#L584)

```c
int drx_search_slow(const drx *r, const char *text, size_t len)
```

Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out.

Exponential: never call it on hostile input outside a fuzzer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drx_search_slow`](#drx_search_slow) (include/dnr_regex.h:37).

*Calls:* [`bt_node`](include.box_tree.h.md#bt_node)

---

## Macros

<a id="rep_inf"></a>

### `REP_INF`

`macro` | [src/dnr_regex.c:18](../../src/dnr_regex.c#L18)

```c
#define REP_INF
```

---

<a id="drx_lits"></a>

### `DRX_LITS`

`macro` | [src/dnr_regex.c:19](../../src/dnr_regex.c#L19)

```c
#define DRX_LITS
```

*Calls:* [`children`](gui.bui_boxes.c.md#children)

---

<a id="drx_stack_prog"></a>

### `DRX_STACK_PROG`

`macro` | [src/dnr_regex.c:493](../../src/dnr_regex.c#L493)

```c
#define DRX_STACK_PROG
```

---
