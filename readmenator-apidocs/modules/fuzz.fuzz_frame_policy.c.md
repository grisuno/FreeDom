# `fuzz/fuzz_frame_policy.c`

> Source: [fuzz/fuzz_frame_policy.c:1](../../fuzz/fuzz_frame_policy.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

frame_policy: no crash; one more policy, header or ancestor never turns a refusal into a grant, and frame-ancestors 'none' always refuses.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_frame_policy_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_frame_policy_h__frp_embed_ok["frame_policy.frp_embed_ok"]
    n_include_frame_policy_h__frp_sandbox["frame_policy.frp_sandbox"]
    n_include_frame_policy_h__frp_sandbox_csp["frame_policy.frp_sandbox_csp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_frame_policy_c__LLVMFuzzerTestOneInput -.-> n_include_frame_policy_h__frp_embed_ok
    n_fuzz_fuzz_frame_policy_c__LLVMFuzzerTestOneInput -.-> n_include_frame_policy_h__frp_sandbox
    n_fuzz_fuzz_frame_policy_c__LLVMFuzzerTestOneInput -.-> n_include_frame_policy_h__frp_sandbox_csp
    n_fuzz_fuzz_frame_policy_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_frame_policy.c:10](../../fuzz/fuzz_frame_policy.c#L10)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`frp_embed_ok`](include.frame_policy.h.md#frp_embed_ok), [`frp_sandbox`](include.frame_policy.h.md#frp_sandbox), [`frp_sandbox_csp`](include.frame_policy.h.md#frp_sandbox_csp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
