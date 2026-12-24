# `fuzz/fuzz_textfield.c`

> Source: [fuzz/fuzz_textfield.c:1](../../fuzz/fuzz_textfield.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_textfield -- random edits against a plain model: the text of a field is what replacing the selection gives, its ends stay in range, and undoing everything gives back each earlier text.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MODEL_MAX`](#model_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_textfield_h__tf_backspace["textfield.tf_backspace"]
    n_include_textfield_h__tf_delete["textfield.tf_delete"]
    n_include_textfield_h__tf_edge["textfield.tf_edge"]
    n_include_textfield_h__tf_free["textfield.tf_free"]
    n_include_textfield_h__tf_pick_word["textfield.tf_pick_word"]
    n_include_textfield_h__tf_redo["textfield.tf_redo"]
    n_include_textfield_h__tf_select_all["textfield.tf_select_all"]
    n_include_textfield_h__tf_selection["textfield.tf_selection"]
    n_include_textfield_h__tf_step["textfield.tf_step"]
    n_include_textfield_h__tf_take["textfield.tf_take"]
    n_include_textfield_h__tf_text["textfield.tf_text"]
    n_include_textfield_h__tf_to["textfield.tf_to"]
    n_include_textfield_h__tf_undo["textfield.tf_undo"]
    n_include_textfield_h__tf_word["textfield.tf_word"]
    n_src_shims_top_layer_js__check["top_layer.check"]
    n_src_textfield_c__tf_insert["textfield.tf_insert"]
    n_src_textfield_c__tf_insert_text["textfield.tf_insert_text"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_backspace
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_delete
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_edge
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_free
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_pick_word
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_redo
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_select_all
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_selection
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_step
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_take
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_text
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_to
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_undo
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_include_textfield_h__tf_word
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_src_shims_top_layer_js__check
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_src_textfield_c__tf_insert
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_src_textfield_c__tf_insert_text
    n_fuzz_fuzz_textfield_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_textfield.c:19](../../fuzz/fuzz_textfield.c#L19)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tf_backspace`](include.textfield.h.md#tf_backspace), [`tf_delete`](include.textfield.h.md#tf_delete), [`tf_edge`](include.textfield.h.md#tf_edge), [`tf_free`](include.textfield.h.md#tf_free), [`tf_pick_word`](include.textfield.h.md#tf_pick_word), [`tf_redo`](include.textfield.h.md#tf_redo), [`tf_select_all`](include.textfield.h.md#tf_select_all), [`tf_selection`](include.textfield.h.md#tf_selection), [`tf_step`](include.textfield.h.md#tf_step), [`tf_take`](include.textfield.h.md#tf_take), [`tf_text`](include.textfield.h.md#tf_text), [`tf_to`](include.textfield.h.md#tf_to) and 6 more

---

## Macros

<a id="model_max"></a>

### `MODEL_MAX`

`macro` | [fuzz/fuzz_textfield.c:10](../../fuzz/fuzz_textfield.c#L10)

```c
#define MODEL_MAX
```

---
