# `src/tab_view_out.c`

> Source: [src/tab_view_out.c:1](../../src/tab_view_out.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`write_view`](#write_view)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_view_out_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_src_tab_internal_h__tab_write_full["tab_internal.tab_write_full"]
    n_src_tab_internal_h__write_field["tab_internal.write_field"]
    n_src_tab_view_out_c__write_view(["write_view"])
    n_src_tab_internal_h__tab_wflush["tab_internal.tab_wflush"]
    n_src_tab_view_out_c___GNU_SOURCE -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_view_out_c___GNU_SOURCE -.-> n_src_tab_internal_h__write_field
    n_src_tab_view_out_c__write_view -.-> n_src_tab_internal_h__tab_wflush
```

## Functions

<a id="write_view"></a>

### `write_view`

`function` | [src/tab_view_out.c:34](../../src/tab_view_out.c#L34)

```c
int write_view(int wfd, const pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Calls:* [`tab_wflush`](src.tab_internal.h.md#tab_wflush)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_view_out.c:5](../../src/tab_view_out.c#L5)

```c
#define _GNU_SOURCE
```

tab_view_out -- the worker's writer of a derived view (spec/ipc_codec.md), the mirror of tab_view_in: a field added to one is added to the other in the same change.

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full), [`write_field`](src.tab_internal.h.md#write_field)

---
