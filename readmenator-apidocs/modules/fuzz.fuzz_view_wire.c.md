# `fuzz/fuzz_view_wire.c`

> Source: [fuzz/fuzz_view_wire.c:1](../../fuzz/fuzz_view_wire.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_view_wire_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_render_doc_h__rd_free["render_doc.rd_free"]
    n_src_render_doc_c__rd_build["render_doc.rd_build"]
    n_src_tab_internal_h__read_view["tab_internal.read_view"]
    n_src_tab_internal_h__write_view["tab_internal.write_view"]
    n_fuzz_fuzz_view_wire_c__LLVMFuzzerTestOneInput -.-> n_include_render_doc_h__rd_free
    n_fuzz_fuzz_view_wire_c__LLVMFuzzerTestOneInput -.-> n_src_render_doc_c__rd_build
    n_fuzz_fuzz_view_wire_c__LLVMFuzzerTestOneInput -.-> n_src_tab_internal_h__read_view
    n_fuzz_fuzz_view_wire_c__LLVMFuzzerTestOneInput -.-> n_src_tab_internal_h__write_view
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_view_wire.c:48](../../fuzz/fuzz_view_wire.c#L48)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`rd_free`](include.render_doc.h.md#rd_free), [`rd_build`](src.render_doc.c.md#rd_build), [`read_view`](src.tab_internal.h.md#read_view), [`write_view`](src.tab_internal.h.md#write_view)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [fuzz/fuzz_view_wire.c:6](../../fuzz/fuzz_view_wire.c#L6)

```c
#define _GNU_SOURCE
```

libFuzzer: the parent reads a view from a worker that was taken over (spec/ipc_codec.md).

Oracles: a refused stream leaves nothing; an accepted one has only links that exist and end, is a fixed point of write + read, and becomes a document whose walks finish (libFuzzer's -timeout).

---
