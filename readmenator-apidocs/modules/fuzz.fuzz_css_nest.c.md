# `fuzz/fuzz_css_nest.c`

> Source: [fuzz/fuzz_css_nest.c:1](../../fuzz/fuzz_css_nest.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.

## Contents

- **Functions:** [`there`](#there)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_css_nest_c__there(["there"])
    n_include_css_nest_h__cn_has_nesting["css_nest.cn_has_nesting"]
    n_src_css_nest_c__cn_flatten["css_nest.cn_flatten"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_css_nest_c__there -.-> n_include_css_nest_h__cn_has_nesting
    n_fuzz_fuzz_css_nest_c__there -.-> n_src_css_nest_c__cn_flatten
    n_fuzz_fuzz_css_nest_c__there -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="there"></a>

### `there`

`function` | [fuzz/fuzz_css_nest.c:7](../../fuzz/fuzz_css_nest.c#L7)

```c
* safety and the bound are required there (spec/css_nest.md). */ #include <stddef.h> #include <st...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/css_nest.` |  |  |

**Returns:** `* safety and the bound are required`

*Calls:* [`cn_has_nesting`](include.css_nest.h.md#cn_has_nesting), [`cn_flatten`](src.css_nest.c.md#cn_flatten), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
