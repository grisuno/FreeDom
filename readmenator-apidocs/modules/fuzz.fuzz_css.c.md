# `fuzz/fuzz_css.c`

> Source: [fuzz/fuzz_css.c:1](../../fuzz/fuzz_css.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_css_h__css_free["css.css_free"]
    n_include_css_mq_h__cmq_container_surely["css_mq.cmq_container_surely"]
    n_src_css_cascade_c__css_parse_inline["css_cascade.css_parse_inline"]
    n_src_css_cascade_c__css_resolve["css_cascade.css_resolve"]
    n_src_css_cascade_c__css_resolve_el["css_cascade.css_resolve_el"]
    n_src_css_rebase_c__css_parse["css_rebase.css_parse"]
    n_src_css_rebase_c__css_parse_media["css_rebase.css_parse_media"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_include_css_h__css_free
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_include_css_mq_h__cmq_container_surely
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_css_cascade_c__css_parse_inline
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_css_cascade_c__css_resolve
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_css_cascade_c__css_resolve_el
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_css_rebase_c__css_parse
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_css_rebase_c__css_parse_media
    n_fuzz_fuzz_css_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_css.c:94](../../fuzz/fuzz_css.c#L94)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`css_free`](include.css.h.md#css_free), [`cmq_container_surely`](include.css_mq.h.md#cmq_container_surely), [`css_parse_inline`](src.css_cascade.c.md#css_parse_inline), [`css_resolve`](src.css_cascade.c.md#css_resolve), [`css_resolve_el`](src.css_cascade.c.md#css_resolve_el), [`css_parse`](src.css_rebase.c.md#css_parse), [`css_parse_media`](src.css_rebase.c.md#css_parse_media), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
