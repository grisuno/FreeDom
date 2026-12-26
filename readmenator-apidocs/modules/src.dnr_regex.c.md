# `src/dnr_regex.c`

> Source: [src/dnr_regex.c:1](../../src/dnr_regex.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

## Contents

- **Structs:** [`node`](#node), [`instr`](#instr), [`cls`](#cls), [`drx`](#drx), [`parser`](#parser), [`vm`](#vm), [`job`](#job), [`walk`](#walk), [`kont`](#kont), [`bt`](#bt)
- **Type Aliases:** [`greedy`](#greedy), [`arg`](#arg), [`bits`](#bits), [`pc`](#pc), [`count`](#count)
- **Functions:** [`drx_free`](#drx_free), [`drx_compile`](#drx_compile), [`drx_compile_groups`](#drx_compile_groups), [`drx_groups`](#drx_groups), [`drx_search`](#drx_search), [`drx_match`](#drx_match), [`drx_search_slow`](#drx_search_slow)
- **Macros:** [`REP_INF`](#rep_inf), [`DRX_LITS`](#drx_lits), [`DRX_STACK_PROG`](#drx_stack_prog), [`DRX_MAX_VISITS`](#drx_max_visits), [`DRX_MAX_JOBS`](#drx_max_jobs)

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
    class pc
    <<type_alias>> pc
    class job
    <<struct>> job
    class walk
    <<struct>> walk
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
    n_src_dnr_regex_c__DRX_LITS(["DRX_LITS"])
    n_gui_bui_boxes_c__children["bui_boxes.children"]
    n_src_dnr_regex_c__drx_search(["drx_search"])
    n_src_csp_internal_h__lower["csp_internal.lower"]
    n_src_dnr_regex_c__drx_search_slow(["drx_search_slow"])
    n_include_box_tree_h__bt_node["box_tree.bt_node"]
    n_src_dnr_regex_c__DRX_LITS -.-> n_gui_bui_boxes_c__children
    n_src_dnr_regex_c__drx_search -.-> n_src_csp_internal_h__lower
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

`struct` | [src/dnr_regex.c:45](../../src/dnr_regex.c#L45)

```c
typedef struct parser
```

---

<a id="vm"></a>

### `vm`

`struct` | [src/dnr_regex.c:471](../../src/dnr_regex.c#L471)

```c
typedef struct vm
```

---

<a id="job"></a>

### `job`

`struct` | [src/dnr_regex.c:563](../../src/dnr_regex.c#L563)

```c
typedef struct job { int pc; size_t pos; } job; /* pc < 0: put pos back into cap[-pc - 1] */
```

---

<a id="walk"></a>

### `walk`

`struct` | [src/dnr_regex.c:565](../../src/dnr_regex.c#L565)

```c
typedef struct walk { job *j; size_t n, cap; } walk;
```

---

<a id="kont"></a>

### `kont`

`struct` `const` | [src/dnr_regex.c:632](../../src/dnr_regex.c#L632)

```c
typedef struct kont { int node, count; size_t start; const struct kont *next; } kont;
```

---

<a id="bt"></a>

### `bt`

`struct` `const` | [src/dnr_regex.c:633](../../src/dnr_regex.c#L633)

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

<a id="pc"></a>

### `pc`

`type_alias` | [src/dnr_regex.c:562](../../src/dnr_regex.c#L562)

```c
typedef struct job { int pc;
```

out: if (heap) { free(mark); free(cur); free(nxt); free(stack); } return found; } /* --- groups: a depth-first walk that never visits an (instruction, position) pair twice --- #define DRX_MAX_VISITS ((size_t)1 << 27)   /* bits define DRX_MAX_JOBS   ((size_t)1 << 20)

---

<a id="count"></a>

### `count`

`type_alias` | [src/dnr_regex.c:631](../../src/dnr_regex.c#L631)

```c
typedef struct kont { int node, count;
```

--- reference: backtracking over the tree ---

---

## Functions

<a id="drx_free"></a>

### `drx_free`

`function` | [src/dnr_regex.c:412](../../src/dnr_regex.c#L412)

```c
void drx_free(drx *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |

---

<a id="drx_compile"></a>

### `drx_compile`

`function` | [src/dnr_regex.c:448](../../src/dnr_regex.c#L448)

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

---

<a id="drx_compile_groups"></a>

### `drx_compile_groups`

`function` | [src/dnr_regex.c:452](../../src/dnr_regex.c#L452)

```c
drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pat` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `case_sensitive` | `int` |  |  |
| `out` | `drx **` |  |  |

**Returns:** `drx_status`

---

<a id="drx_groups"></a>

### `drx_groups`

`function` | [src/dnr_regex.c:456](../../src/dnr_regex.c#L456)

```c
int drx_groups(const drx *r)
```

How many capturing groups the pattern has, at most 9.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drx_groups`](#drx_groups) (include/dnr_regex.h:38).

---

<a id="drx_search"></a>

### `drx_search`

`function` | [src/dnr_regex.c:519](../../src/dnr_regex.c#L519)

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

> **Inherited:** Documentation from [`drx_search`](#drx_search) (include/dnr_regex.h:45).

*Calls:* [`lower`](src.csp_internal.h.md#lower)

---

<a id="drx_match"></a>

### `drx_match`

`function` | [src/dnr_regex.c:614](../../src/dnr_regex.c#L614)

```c
int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])
```

The leftmost match and its groups, preferring earlier alternatives as RE2 does.

1, 0, or -1 when its memory bound is exceeded. Visits each (instruction, position) once.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `DRX_CAPS` | `size_t cap[ ]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drx_match`](#drx_match) (include/dnr_regex.h:42).

---

<a id="drx_search_slow"></a>

### `drx_search_slow`

`function` | [src/dnr_regex.c:681](../../src/dnr_regex.c#L681)

```c
int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)
```

Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out. *at (may be NULL): where the leftmost match begins.

Exponential: never call it on hostile input outside a fuzzer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `drx *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `at` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drx_search_slow`](#drx_search_slow) (include/dnr_regex.h:50).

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

`macro` | [src/dnr_regex.c:517](../../src/dnr_regex.c#L517)

```c
#define DRX_STACK_PROG
```

---

<a id="drx_max_visits"></a>

### `DRX_MAX_VISITS`

`macro` | [src/dnr_regex.c:560](../../src/dnr_regex.c#L560)

```c
#define DRX_MAX_VISITS
```

---

<a id="drx_max_jobs"></a>

### `DRX_MAX_JOBS`

`macro` | [src/dnr_regex.c:561](../../src/dnr_regex.c#L561)

```c
#define DRX_MAX_JOBS
```

bits

---
