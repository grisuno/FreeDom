# `src/url_whatwg.c`

> Source: [src/url_whatwg.c:1](../../src/url_whatwg.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md.

## Contents

- **Structs:** [`sink`](#sink), [`mark`](#mark)
- **Type Aliases:** [`enc`](#enc)
- **Functions:** [`uw_parse`](#uw_parse), [`uw_set`](#uw_set), [`uw_free`](#uw_free)
- **Macros:** [`LX`](#lx), [`MARK_N`](#mark_n)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sink
    <<struct>> sink
    class enc
    <<type_alias>> enc
    class mark
    <<struct>> mark
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_url_whatwg_c__uw_parse(["uw_parse"])
    n_src_url_whatwg_c__LX(["LX"])
    n_src_url_whatwg_c__uw_set(["uw_set"])
    n_src_url_whatwg_c__uw_free(["uw_free"])
    n_gui_bui_stack_c__fill["bui_stack.fill"]
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_url_whatwg_c__uw_parse --> n_src_url_whatwg_c__LX
    n_src_url_whatwg_c__uw_set --> n_src_url_whatwg_c__LX
    n_src_url_whatwg_c__uw_set --> n_src_url_whatwg_c__uw_free
    n_src_url_whatwg_c__uw_set --> n_src_url_whatwg_c__uw_parse
    n_src_url_whatwg_c__uw_parse -.-> n_gui_bui_stack_c__fill
    n_src_url_whatwg_c__uw_set -.-> n_gui_bui_stack_c__fill
    n_src_url_whatwg_c__uw_set -.-> n_gui_bui_tabs_c__strcmp
```

## Structs

<a id="sink"></a>

### `sink`

`struct` | [src/url_whatwg.c:14](../../src/url_whatwg.c#L14)

```c
typedef struct sink { char *s; size_t n, cap; int bad; } sink;
```

Growable output of one serializer call; a failed append sticks.

---

<a id="mark"></a>

### `mark`

`struct` | [src/url_whatwg.c:44](../../src/url_whatwg.c#L44)

```c
typedef struct mark { char raw[4], enc[10]; } mark; /* raw[0] == 0: no lone '%' in the input */
```

Lexbor 3.0 copies the two bytes after a lone '%' in a path RAW, whatever they are ('?', '#', a space, half a UTF-8 sequence), so the result did not even parse back to itself.

A lone '%' never reaches it: it travels as a private-use character absent from the input, whose encoded form is turned back into '%' in every serialized component.  define MARK_N 64u

---

## Type Aliases

<a id="enc"></a>

### `enc`

`type_alias` | [src/url_whatwg.c:44](../../src/url_whatwg.c#L44)

```c
typedef struct mark { char raw[4], enc[10];
```

Lexbor 3.0 copies the two bytes after a lone '%' in a path RAW, whatever they are ('?', '#', a space, half a UTF-8 sequence), so the result did not even parse back to itself.

A lone '%' never reaches it: it travels as a private-use character absent from the input, whose encoded form is turned back into '%' in every serialized component.  define MARK_N 64u

---

## Functions

<a id="uw_parse"></a>

### `uw_parse`

`function` | [src/url_whatwg.c:212](../../src/url_whatwg.c#L212)

```c
uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `char *` |  |  |
| `in_len` | `size_t` |  |  |
| `base` | `char *` |  |  |
| `base_len` | `size_t` |  |  |
| `out` | `uw_url *` |  |  |

**Returns:** `uw_status`

*Calls:* [`fill`](gui.bui_stack.c.md#fill), [`LX`](#lx)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url_whatwg.c.md#llvmfuzzertestoneinput), [`uw_set`](#uw_set)

---

<a id="uw_set"></a>

### `uw_set`

`function` | [src/url_whatwg.c:241](../../src/url_whatwg.c#L241)

```c
uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` | `uw_url *` |  |  |
| `part` | `uw_part` |  |  |
| `v` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uw_status`

*Calls:* [`fill`](gui.bui_stack.c.md#fill), [`strcmp`](gui.bui_tabs.c.md#strcmp), [`LX`](#lx), [`uw_free`](#uw_free), [`uw_parse`](#uw_parse)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url_whatwg.c.md#llvmfuzzertestoneinput)

---

<a id="uw_free"></a>

### `uw_free`

`function` | [src/url_whatwg.c:292](../../src/url_whatwg.c#L292)

```c
void uw_free(uw_url *u)
```

Idempotent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` | `uw_url *` |  |  |

> **Inherited:** Documentation from [`uw_free`](#uw_free) (include/url_whatwg.h:36).

*Called by:* [`uw_set`](#uw_set)

---

## Macros

<a id="lx"></a>

### `LX`

`macro` | [src/url_whatwg.c:11](../../src/url_whatwg.c#L11)

```c
#define LX(s)
```

*Called by:* [`uw_parse`](#uw_parse), [`uw_set`](#uw_set)

---

<a id="mark_n"></a>

### `MARK_N`

`macro` | [src/url_whatwg.c:43](../../src/url_whatwg.c#L43)

```c
#define MARK_N
```

Lexbor 3.0 copies the two bytes after a lone '%' in a path RAW, whatever they are ('?', '#', a space, half a UTF-8 sequence), so the result did not even parse back to itself.

A lone '%' never reaches it: it travels as a private-use character absent from the input, whose encoded form is turned back into '%' in every serialized component.

---
