# `fuzz/fuzz_text_select.c`

> Source: [fuzz/fuzz_text_select.c:1](../../fuzz/fuzz_text_select.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

libFuzzer harness for text_select (spec/text_select.md).

Input: 8 bytes of ends, then runs split at 0x00, each led by a flag byte. The copied text is checked against a plain second writer.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MAXB`](#maxb), [`CAP`](#cap)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_text_select_h__txs_all["text_select.txs_all"]
    n_include_text_select_h__txs_cmp["text_select.txs_cmp"]
    n_include_text_select_h__txs_nearest["text_select.txs_nearest"]
    n_include_text_select_h__txs_order["text_select.txs_order"]
    n_include_text_select_h__txs_para["text_select.txs_para"]
    n_include_text_select_h__txs_rebase["text_select.txs_rebase"]
    n_include_text_select_h__txs_text["text_select.txs_text"]
    n_include_text_select_h__txs_word["text_select.txs_word"]
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_all
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_cmp
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_nearest
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_order
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_para
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_rebase
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_text
    n_fuzz_fuzz_text_select_c__LLVMFuzzerTestOneInput -.-> n_include_text_select_h__txs_word
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_text_select.c:37](../../fuzz/fuzz_text_select.c#L37)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`txs_all`](include.text_select.h.md#txs_all), [`txs_cmp`](include.text_select.h.md#txs_cmp), [`txs_nearest`](include.text_select.h.md#txs_nearest), [`txs_order`](include.text_select.h.md#txs_order), [`txs_para`](include.text_select.h.md#txs_para), [`txs_rebase`](include.text_select.h.md#txs_rebase), [`txs_text`](include.text_select.h.md#txs_text), [`txs_word`](include.text_select.h.md#txs_word)

---

## Macros

<a id="maxb"></a>

### `MAXB`

`macro` | [fuzz/fuzz_text_select.c:8](../../fuzz/fuzz_text_select.c#L8)

```c
#define MAXB
```

---

<a id="cap"></a>

### `CAP`

`macro` | [fuzz/fuzz_text_select.c:9](../../fuzz/fuzz_text_select.c#L9)

```c
#define CAP
```

---
