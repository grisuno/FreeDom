# `src/dnr_redirect.c`

> Source: [src/dnr_redirect.c:1](../../src/dnr_redirect.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

dnr_redirect -- see include/dnr_redirect.h and spec/dnr_redirect.md.

## Contents

- **Structs:** [`obuf`](#obuf), [`piece`](#piece)
- **Functions:** [`drd_parse`](#drd_parse), [`drd_apply`](#drd_apply)
- **Macros:** [`REC_END`](#rec_end), [`KV`](#kv), [`MAX_ADDS`](#max_adds)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class obuf
    <<struct>> obuf
    class piece
    <<struct>> piece
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_dnr_redirect_c__drd_parse(["drd_parse"])
    n_src_css_nest_c__put_358["css_nest.put"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_dnr_redirect_c__MAX_ADDS(["MAX_ADDS"])
    n_src_dnr_redirect_c__drd_apply(["drd_apply"])
    n_src_dnr_redirect_c__drd_parse -.-> n_src_css_nest_c__put_358
    n_src_dnr_redirect_c__drd_parse -.-> n_src_json_lite_c__jsl_type_of
    n_src_dnr_redirect_c__MAX_ADDS -.-> n_src_css_nest_c__put_358
    n_src_dnr_redirect_c__drd_apply -.-> n_src_css_nest_c__put_358
```

## Structs

<a id="obuf"></a>

### `obuf`

`struct` | [src/dnr_redirect.c:11](../../src/dnr_redirect.c#L11)

```c
typedef struct obuf { char *p; size_t n, cap; int bad; } obuf;
```

---

<a id="piece"></a>

### `piece`

`struct` `const` | [src/dnr_redirect.c:178](../../src/dnr_redirect.c#L178)

```c
typedef struct piece { const char *s; size_t n; } piece;
```

---

## Functions

<a id="drd_parse"></a>

### `drd_parse`

`function` | [src/dnr_redirect.c:139](../../src/dnr_redirect.c#L139)

```c
int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)
```

Compiles the action.redirect object `node` into a NUL-terminated plan (never holding a NUL inside). re: the compiled regexFilter of the rule, or NULL.

0, or -1 when it is malformed (the rule is dropped). DRD_PATH: the plan is the package path without its leading '/'.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `re` | `drx *` |  |  |
| `kind` | `drd_kind *` |  |  |
| `plan` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drd_parse`](#drd_parse) (include/dnr_redirect.h:27).

*Calls:* [`put`](src.css_nest.c.md#put), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

<a id="drd_apply"></a>

### `drd_apply`

`function` | [src/dnr_redirect.c:324](../../src/dnr_redirect.c#L324)

```c
int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap)
```

The address the plan gives for url, NUL-terminated into out.

1, or 0 when it gives none: not a usable address, too long, or the requested one again. Never for DRD_PATH.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` | `drd_kind` |  |  |
| `plan` | `char *` |  |  |
| `re` | `drx *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`drd_apply`](#drd_apply) (include/dnr_redirect.h:31).

*Calls:* [`put`](src.css_nest.c.md#put)

---

## Macros

<a id="rec_end"></a>

### `REC_END`

`macro` | [src/dnr_redirect.c:8](../../src/dnr_redirect.c#L8)

```c
#define REC_END
```

A transform plan is a list of records: a key letter, the value, REC_END.

A parameter record holds its key, KV and its value. Values are printable ASCII, so the two marks never occur in them.

---

<a id="kv"></a>

### `KV`

`macro` | [src/dnr_redirect.c:9](../../src/dnr_redirect.c#L9)

```c
#define KV
```

---

<a id="max_adds"></a>

### `MAX_ADDS`

`macro` | [src/dnr_redirect.c:200](../../src/dnr_redirect.c#L200)

```c
#define MAX_ADDS
```

*Calls:* [`put`](src.css_nest.c.md#put)

---
